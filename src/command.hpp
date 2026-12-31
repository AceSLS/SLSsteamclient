#pragma once

#include "helpers/apps.hpp"
#include "helpers/compat.hpp"
#include "helpers/friends.hpp"


#include <array>
#include <cstddef>
#include <cxxabi.h>
#include <memory>
#include <string>
#include <tuple>
#include <type_traits>
#include <typeinfo>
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

class InvalidArgumentException : public std::exception
{
	std::string message;

public:
	InvalidArgumentException(const std::string& what) : message(what) { }

	const char* what() const noexcept
	{
		return message.c_str();
	}
};

class MissingArgumentException : public std::exception
{
	std::string message;

public:
	MissingArgumentException(const std::string& what) : message(what) { }

	const char* what() const noexcept
	{
		return message.c_str();
	}
};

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
	void __tryAutocomplete(std::size_t index, const std::vector<std::string>& args, std::vector<std::string>& out) const
	{
		if (index == I)
		{
			using T = std::decay_t<std::tuple_element_t<I, Tuple>>;
			const auto values = collectOptions<T>(index, args);
			for (const auto& tpl : values)
			{
				out.emplace_back(std::get<0>(tpl));
			}
		}
	}

	template<std::size_t ...Is>
	std::vector<std::string> __autocomplete(const std::size_t index, const std::vector<std::string>& args, std::index_sequence<Is...>) const
	{
		if constexpr (sizeof...(Args) > 0)
		{
			try
			{
				std::vector<std::string> out;
				(__tryAutocomplete<std::tuple<Args...>, Is>(index, args, out), ...);
				return out;
			}
			catch (...)
			{
				return { };
			}
		}

		return { };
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
		catch (const InvalidArgumentException& e)
		{
			return e.what();
		}
		catch (const MissingArgumentException& e)
		{
			return getHelp();
		}
	}

public:
	using RunFn_t = std::string (*)(const CommandBase& cmd, Args...);
	const RunFn_t callbackFn;

	Command(const std::string& name, const std::string& description, std::array<std::string_view, sizeof...(Args)> arguments, const RunFn_t runFn)
	: __name(name), __description(description), arguments(arguments), callbackFn(runFn)  { }

	virtual std::vector<std::string> autocomplete(const std::vector<std::string>& args) const override
	{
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

struct InstalledApp : public App { };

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
	else if constexpr (std::is_same_v<App, T> || std::is_same_v<InstalledApp, T>)
	{
		const auto apps = Apps::getApps(std::is_same_v<InstalledApp, T>);

		for (const auto& app : apps)
		{
			options.emplace_back(app.name, app);
			options.emplace_back(std::to_string(app.gameId), app);
		}
	}
	else if constexpr (std::is_same_v<CompatTool, T>)
	{
		const auto tools = Compat::getTools();
		for (const auto& tool : tools)
		{
			options.emplace_back(tool.displayName, tool);
			options.emplace_back(tool.name, tool);
		}
	}
	else if constexpr (std::is_same_v<LaunchOption, T>)
	{
		const auto app = parse<App>(index - 1, args);
		const auto launchOpts = Apps::getLaunchOptions(app.gameId);

		for (const auto& opt : launchOpts)
		{
			options.emplace_back(std::to_string(opt.index), opt);
			options.emplace_back(opt.descrption, opt);
			options.emplace_back(opt.exe, opt);
		}
	}
	else if constexpr (std::is_same_v<Library, T>)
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
	else if constexpr (std::is_same_v<Friend, T>)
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
		|| std::is_same_v<App, T> || std::is_same_v<InstalledApp, T>
		|| std::is_same_v<const CommandBase*, T>
		|| std::is_same_v<CompatTool, T>
		|| std::is_same_v<LaunchOption, T>
		|| std::is_same_v<Library, T>
		|| std::is_same_v<EConfigStore, T>
		|| std::is_same_v<ERemoteStorageSyncDirection, T>
		|| std::is_same_v<EPersonaState, T>
		|| std::is_same_v<Friend, T>)
	{

		if (input.size() < 1)
		{
			throw InvalidArgumentException("Can't parse empty value as " + getTypeName<T>());
		}

		const auto options = collectOptions<T>(index, args);
		for (const auto& option : options)
		{
			if (std::get<0>(option) == input)
			{
				return std::get<1>(option);
			}
		}

		throw InvalidArgumentException("Failed to parse " + input + " as " + getTypeName<T>());
	}
	else if constexpr (std::is_floating_point_v<T> || std::is_integral_v<T>)
	{
		T val { };
		std::istringstream is(input);
		is >> val;
		
		if (is.eof())
		{
			return val;
		}

		throw InvalidArgumentException("Failed to parse " + input + " as " + getTypeName<T>());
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
					throw MissingArgumentException("Missing required field " + std::to_string(i));
				}

				out = parse<value_type>(i, args);
			}

			i++;
		};

		(assign(std::forward<Out>(out)), ...);
	}
}
