#pragma once

#include "helpers/apps.hpp"
#include "helpers/compat.hpp"
#include "helpers/friends.hpp"

#include "io.hpp"
#include "utils.hpp"

#include <array>
#include <cstddef>
#include <cxxabi.h>
#include <memory>
#include <span>
#include <string>
#include <tuple>
#include <type_traits>
#include <typeinfo>
#include <unordered_map>
#include <utility>
#include <vector>


template <typename T> struct is_optional : std::false_type { };
template <typename T> struct is_optional<std::optional<T>> : std::true_type { };
template <typename T> struct is_optional<const std::optional<T>> : std::true_type { };
template <typename T> constexpr bool is_optional_v = is_optional<T>::value;
template <typename T> constexpr bool always_false = false;

template<typename T>
static std::string getTypeName()
{
	int status;
	const std::type_info& ti = typeid(T);
	const auto demangled = abi::__cxa_demangle(ti.name(), nullptr, nullptr, &status);

	const std::string ret(demangled);
	free(demangled);

	return ret;
}

//Forward declerations for collectOptions & parse
template<typename T>
static T parse(const std::size_t index, const std::vector<std::string>& input);
template<typename T>
static std::vector<std::tuple<std::string, T>> collectOptions(const std::size_t index, const std::vector<std::string>& args);
template<typename ...Out>
static void parseAll(const std::vector<std::string>& args, Out&... out);

class CommandBase
{
public:
	virtual std::string execute(const std::vector<std::string>& args) const = 0;

	constexpr virtual std::vector<std::string> autocomplete(const std::vector<std::string>& args) const = 0;
	constexpr virtual const std::string& getName() const = 0;
	constexpr virtual const std::string& getDescription() const = 0;
	constexpr virtual std::string getHelp() const = 0;
};

template<typename ...Args>
class Command : public CommandBase
{
	const std::string __name;
	const std::string __description;
	const std::array<std::string_view, sizeof...(Args)> arguments;

	template<typename Tuple, std::size_t I>
	void __tryAutocomplete(std::size_t index, const std::vector<std::string>& args, std::vector<std::string>& out, bool& found) const
	{
		if (!found && index == I)
		{
			using T = std::decay_t<std::tuple_element_t<I, Tuple>>;
			const auto values = collectOptions<T>(index, args);
			for (const auto& tpl : values)
			{
				out.emplace_back(std::get<0>(tpl));
			}

			found = true;
		}
	}

	template<std::size_t ...Is>
	std::vector<std::string> __autocomplete(const std::size_t index, const std::vector<std::string>& args, std::index_sequence<Is...>) const
	{
		std::vector<std::string> out;

		if constexpr (sizeof...(Args) > 0)
		{
			try
			{
				bool found = false;
				(__tryAutocomplete<std::tuple<Args...>, Is>(index, args, out, found), ...);
			}
			catch (const std::runtime_error& err)
			{
				return { };
			}
		}

		return out;
	}

	template<std::size_t ...Is>
	constexpr std::string __execute(const std::vector<std::string>& args, std::index_sequence<Is...>) const
	{
		try
		{
			std::tuple<std::decay_t<Args>...> vars;
			parseAll(args, std::get<Is>(vars)...);

			return callbackFn(*this, std::get<Is>(vars)...);
		}
		catch (const std::runtime_error& e)
		{
			return e.what();
		}
	}

public:
	typedef std::string (*RunFn_t)(const CommandBase& cmd, Args...);
	const RunFn_t callbackFn;

	Command(const std::string& name, const std::string& description, std::array<std::string_view, sizeof...(Args)> arguments, const RunFn_t runFn)
	: __name(name), __description(description), arguments(arguments), callbackFn(runFn)  { }

	virtual std::vector<std::string> autocomplete(const std::vector<std::string>& args) const override
	{
		if constexpr (sizeof...(Args) < 1)
		{
			return { };
		}

		if (args.size() > sizeof...(Args))
		{
			return { };
		}

		return __autocomplete(args.size() - 1, args, std::index_sequence_for<Args...> { });
	}

	constexpr std::string execute(const std::vector<std::string>& args) const override
	{
		return __execute(args, std::index_sequence_for<Args...> { });
	}

	constexpr virtual const std::string& getName() const { return __name; }
	constexpr virtual const std::string& getDescription() const { return __description; }

	std::string getHelp() const override
	{
		std::ostringstream help;
		help << __name;

		for (const auto& arg : arguments)
		{
			help << " " << arg;
		}

		help << ": " << __description;

		return help.str();
	}
};

namespace Commands
{
	extern std::vector<std::shared_ptr<const CommandBase>> commands;

	template<typename ...Args>
	void addCommand(const std::string& cmd, const std::string& desc, std::string(*fn)(const CommandBase&, Args...), std::array<std::string_view, sizeof...(Args)> args = {})
	{
		commands.emplace_back(std::make_shared<Command<Args...>>(cmd, desc, args, fn));
	}

	void init();
	std::shared_ptr<const CommandBase> getCmd(const std::string& input, std::vector<std::string>& args, std::vector<std::string>* grep = nullptr, const bool stripQuotes = true, const bool keepTrailingSpace = false);

}

template<typename T>
static std::vector<std::tuple<std::string, T>> collectOptions(const std::size_t index, const std::vector<std::string>& args)
{
	std::vector<std::tuple<std::string, T>> options;

	if constexpr (is_optional_v<T>)
	{
		using value_type = typename T::value_type;
		auto values = collectOptions<value_type>(index, args);

		for (auto& value : values)
		{
			options.emplace_back(std::move(value));
		}
	}
	else if constexpr (std::is_same_v<bool, T>)
	{
		options.emplace_back("yes", true);
		options.emplace_back("true", true);
		options.emplace_back("no", false);
		options.emplace_back("false", false);
	}
	else if constexpr (std::is_same_v<const CommandBase*, T>)
	{
		for (const auto& option : Commands::commands)
		{
			options.emplace_back(option->getName(), option.get());
		}
	}
	else if constexpr (std::is_same_v<App_t, T>) //TODO: Add InstalledApp_t
	{
		const auto apps = Apps::getApps();

		for (const auto& app : apps)
		{
			options.emplace_back(app.name, app);
			options.emplace_back(std::to_string(app.gameId), app);
		}
	}
	else if constexpr (std::is_same_v<CompatTool_t, T>)
	{
		const auto tools = Compat::getTools();
		for (const auto& tool : tools)
		{
			options.emplace_back(tool.displayName, tool);
			options.emplace_back(tool.name, tool);
		}
	}
	else if constexpr (std::is_same_v<LaunchOption_t, T>)
	{
		const auto app = parse<App_t>(index - 1, args);
		const auto launchOpts = Apps::getLaunchOptions(app.gameId);

		for (const auto& opt : launchOpts)
		{
			options.emplace_back(std::to_string(opt.index), opt);
			options.emplace_back(opt.descrption, opt);
			options.emplace_back(opt.exe, opt);
		}
	}
	else if constexpr (std::is_same_v<Library_t, T>)
	{
		const auto libraries = Apps::getLibraries();

		for (const auto& library : libraries)
		{
			options.emplace_back(library.path, library);
			options.emplace_back(std::to_string(library.index), library);
		}
	}
	else if constexpr (std::is_same_v<EConfigStore, T>)
	{
		for (const auto& store : EConfigStoreStrings)
		{
			options.emplace_back(store.second, store.first);
		}
	}
	else if constexpr (std::is_same_v<ERemoteStorageSyncDirection, T>)
	{
		options.emplace_back("up", ERemoteStorageSyncDirection::Up);
		options.emplace_back("down", ERemoteStorageSyncDirection::Down);
	}
	else if constexpr (std::is_same_v<EPersonaState, T>)
	{
		for (const auto& state : EPersonaStateStrings)
		{
			options.emplace_back(state.second, state.first);
		}
	}
	else if constexpr (std::is_same_v<Friend_t, T>)
	{
		const auto friends = Friends::getFriends(true);
		for (const auto& frnd : friends)
		{
			options.emplace_back(frnd.name, frnd);
			options.emplace_back(std::to_string(frnd.steamId.id64), frnd);
		}
	}

	return options;
}

template<typename T>
static T parse(const std::size_t index, const std::vector<std::string>& args)
{
	const auto& input = args[index];

	if (input.size() < 1)
	{
		throw std::runtime_error("Can't parse empty value!");
	}

	if constexpr (is_optional_v<T>)
	{
		using value_t = typename T::value_type;
		return parse<value_t>(index, args);
	}
	else if constexpr (std::is_same_v<std::string, T>)
	{
		return args[index];
	}
	else if constexpr (std::is_same_v<bool, T>
		|| std::is_same_v<App_t, T>
		|| std::is_same_v<const CommandBase*, T>
		|| std::is_same_v<CompatTool_t, T>
		|| std::is_same_v<LaunchOption_t, T>
		|| std::is_same_v<Library_t, T>
		|| std::is_same_v<EConfigStore, T>
		|| std::is_same_v<ERemoteStorageSyncDirection, T>
		|| std::is_same_v<EPersonaState, T>
		|| std::is_same_v<Friend_t, T>)
	{
		const auto options = collectOptions<T>(index, args);
		for (const auto& option : options)
		{
			if (std::get<0>(option) == input)
			{
				return std::get<1>(option);
			}
		}

		throw std::runtime_error(input + " is not a " + getTypeName<T>().c_str());
	}
	else if constexpr (std::is_floating_point_v<T> || std::is_integral_v<T>)
	{
		T val { };
		std::istringstream is(input);
		is >> val;

		if (!is.eof()) throw std::runtime_error(input + " is not a " + getTypeName<T>().c_str());

		return val;
	}
	else
	{
		static_assert(always_false<T>, "Invalid type passed to parse!");
	}
}

template<typename ...Out>
static void parseAll(const std::vector<std::string>& args, Out&... out)
{
	//Don't reverse statement
	if constexpr (sizeof...(Out) > 0)
	{
		auto i = 0u;

		const auto assign = [&](auto&& out)
		{
			using value_type = std::decay_t<decltype(out)>;
			if constexpr (is_optional_v<value_type>)
			{
				out = i < args.size() ? parse<value_type>(i, args) : std::nullopt;
			}
			else
			{
				if (i >= args.size())
				{
					throw std::runtime_error("Missing required field " + std::to_string(i));
				}

				out = parse<value_type>(i, args);
			}

			i++;
		};

		(assign(std::forward<Out>(out)), ...);
	}
}

enum class ECommandArgument
{
	Boolean,
	Number,
	String,

	Command,

	//Apps
	App,
	InstalledApp,
	CompatTool,
	LaunchOption,
	Library,

	ConfigStore,

	//Cloud
	CloudDirection,

	//Friends
	Friend,
	PersonaState
};

extern const std::unordered_map<ECommandArgument, const char*> ECommandArgumentStrings;
const char* ECommandArgument_ToString(const ECommandArgument type);

struct Argument_t
{
	const ECommandArgument type;
	const std::string description;
	const bool optional;

	Argument_t(const ECommandArgument type, const std::string& description, const bool optional = false);

	//Apps
	bool parseApp(const std::string& arg, App_t& out, std::string& err) const;
	bool parseCompat(const std::string& arg, CompatTool_t& out, std::string& err) const;
	bool parseLaunchOption(const std::string& arg, const App_t& app, LaunchOption_t& out, std::string& err) const;
	bool parseLibrary(const std::string& arg, Library_t& out, std::string& err) const;

	//Cloud
	bool parseCloudDirection(const std::string& arg, ERemoteStorageSyncDirection& out, std::string& err) const;

	//ConfigStore
	bool parseConfigStore(const std::string& arg, EConfigStore& out, std::string& err) const;

	//Friends
	bool parseFriend(const std::string& arg, Friend_t& out, std::string& err) const;
	bool parsePersonaState(const std::string& arg, EPersonaState& out, std::string& err) const;

	bool parseBoolean(const std::string& arg, bool& out, std::string& err) const;
	template<typename T> constexpr bool parseNumber(const std::string& arg, T& out, std::string& err) const
	{
		if (!Utils::tryConvertToNumber(arg, out))
		{
			err = Utils::format("%s is not a number!\n", arg.c_str());
			return false;
		}

		return true;
	}

	std::string toString(const bool verbose = false) const;
};

class CCommand
{
public:
	typedef std::string (*RunFn_t)(const CCommand& cmd, const std::vector<std::string>& args);

	const std::string command;
	const std::string description;
	const std::vector<Argument_t> args;
	const RunFn_t runFn;

	CCommand(const std::string& cmd, const std::string& description, const std::vector<Argument_t>& args, const RunFn_t runFn);

	std::vector<std::string> autocomplete(const std::vector<std::string>& args, const std::string& input) const;
	std::string getHelp(const bool verbose = false) const;
	std::string run(const std::vector<std::string>& args) const;
};
