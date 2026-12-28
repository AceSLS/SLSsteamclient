#include "utils.hpp"

#include "input.hpp"

#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstring>
#include <iomanip>
#include <regex>
#include <sstream>

#include <dbus/dbus.h>


std::string Utils::bytesToString(const uint64_t num)
{
	constexpr auto UNIT_SIZE = 1000;
	const std::vector<std::string> units { "B", "KB", "MB", "GB", "TB", "PT" };

	auto i = 0u;
	while (i < units.size())
	{
		const auto unitSize = num / pow(UNIT_SIZE, i);
		if (unitSize < UNIT_SIZE)
		{
			break;
		}

		i++;
	}

	const auto unitSize = num / pow(1024, i);
	char format[32];
	snprintf(format, sizeof(format), "%.2f%s", unitSize, units[i].c_str());
	return format;
}

std::string Utils::durationToString(const double ms)
{
	const std::vector<std::pair<std::string, uint64_t>> units
	{
		std::make_pair("Y", 1000lu * 60 * 60 * 24 * 30 * 12),
		std::make_pair("M", 1000lu * 60 * 60 * 24 * 30),
		std::make_pair("D", 1000lu * 60 * 60 * 24),
		std::make_pair("h", 1000lu * 60 * 60),
		std::make_pair("m", 1000lu * 60),
		std::make_pair("s", 1000lu),
		//std::make_pair("ms", 1)
	};

	std::ostringstream out;
	auto left = ms;

	for (const auto& unit : units)
	{
		const auto floored = floor(left / unit.second);
		if (floored < 1.0)
		{
			continue;
		}

		if (out.str().size() > 0)
		{
			out << ", ";
		}

		out << floored << unit.first;
		left -= floored * unit.second;
	}

	return out.str();
}

std::string Utils::format(const char* format, ...)
{
	va_list args, copy;
	va_start(args, format);
	va_copy(copy, args);

	const auto size = vsnprintf(nullptr, 0, format, copy) + 1; //Add space for null terminator

	std::string ret;
	ret.resize(size);
	vsnprintf(ret.data(), ret.size(), format, args);

	ret.resize(size - 1);

	va_end(args);
	va_end(copy);

	return ret;
}

std::string Utils::ipAddrToString(const uint32_t addr, const int32_t port)
{
	std::ostringstream out;

	out << ((addr << 24) & 0xFF) << "."
		<< ((addr << 16) & 0xFF) << "."
		<< ((addr << 8) & 0xFF) << "."
		<< ((addr << 0) & 0xFF);

	if (port > 0)
	{
		out << ":" << port;
	}

	return out.str();
}

bool Utils::isNumber(const std::string& str)
{
	if (str.size() < 1)
	{
		return false;
	}

	for (unsigned int i = 0; i < str.size(); i++)
	{
		const char c = str[i];

		if (i == 0 && (c == '-' || c == '+'))
		{
			continue;
		}

		if (!isdigit(c))
		{
			return false;
		}
	}

	return true;
}

std::string Utils::hexdump(const void* address, const size_t size)
{
	constexpr unsigned int ROWS = 0x10;
	std::ostringstream ss;

	ss << std::setfill(' ') << std::hex;

	for (unsigned int i = 0; i < ROWS; i++)
	{
		if (i == 0)
		{
			ss << std::setw(16) << i;
		}
		else
		{
			ss << std::setw(3) << i;
		}
	}

	for (uintptr_t i = 0; i < size; i += ROWS)
	{
		const unsigned long byteStart = reinterpret_cast<uintptr_t>(address) + i;
		const unsigned int num = ROWS > size - i ? size - i : ROWS;

		ss << "\n0x" << byteStart;

		for (uintptr_t j = 0; j < num; j++)
		{
			const unsigned int byte = *reinterpret_cast<uint8_t*>(byteStart + j);
			ss << " " << std::setfill('0') << std::setw(2) << byte;
		}

		ss << std::setfill(' ') << std::setw((ROWS - num) * 3 + 1) << " ";

		for (uintptr_t j = 0; j < num; j++)
		{
			const unsigned char byte = *reinterpret_cast<unsigned char*>(byteStart + j);
			if (std::isprint(byte))
			{
				ss << byte;
			}
			else
			{
				ss << ".";
			}
		}
	}

	return ss.str();
}

bool Utils::notify(const char* title, const char* text, const int timeOut)
{
	constexpr const char *app_name = "SLSsteamclient";
	constexpr const char *app_icon = "";

	DBusError error;
	DBusMessage* msg = nullptr;
	dbus_uint32_t replaces_id = 0;
	DBusMessageIter args, array;
	bool success = false;

	dbus_error_init(&error);
	DBusConnection* conn = dbus_bus_get(DBUS_BUS_SESSION, &error);

	if (dbus_error_is_set(&error))
	{
		Input::print("DBus connection error: %s\n", error.message);
		goto failed;
	}

	msg = dbus_message_new_method_call
	(
		"org.freedesktop.Notifications",
		"/org/freedesktop/Notifications",
		"org.freedesktop.Notifications",
		"Notify"
	);

	if (!msg)
	{
		Input::print("Failed to create new dbus method call!\n");
		goto failed;
	}

	//TODO: Add support for urgency

	dbus_message_iter_init_append(msg, &args);

	dbus_message_iter_append_basic(&args, DBUS_TYPE_STRING, &app_name);
	dbus_message_iter_append_basic(&args, DBUS_TYPE_UINT32, &replaces_id);
	dbus_message_iter_append_basic(&args, DBUS_TYPE_STRING, &app_icon);
	dbus_message_iter_append_basic(&args, DBUS_TYPE_STRING, &title);
	dbus_message_iter_append_basic(&args, DBUS_TYPE_STRING, &text);

	dbus_message_iter_open_container(&args, DBUS_TYPE_ARRAY, "s", &array);
	dbus_message_iter_close_container(&args, &array);

	dbus_message_iter_open_container(&args, DBUS_TYPE_ARRAY, "{sv}", &array);
	dbus_message_iter_close_container(&args, &array);

	dbus_message_iter_append_basic(&args, DBUS_TYPE_INT32, &timeOut);

	if (!dbus_connection_send(conn, msg, nullptr))
	{
		Input::print("Failed to send msg to dbus connection!\n");
		goto failed;
	}

	dbus_connection_flush(conn);
	success = true;

failed:
	if (conn)
	{
		dbus_connection_unref(conn);
	}

	if (msg)
	{
		dbus_message_unref(msg);
	}

	dbus_error_free(&error);
	return success;
}

std::vector<std::string> Utils::strsplit(const std::string& str, const std::string& delimeter)
{
	std::vector<std::string> splits;

	std::regex delimeterRe(delimeter);
	std::sregex_token_iterator it(str.begin(), str.end(), delimeterRe, -1);
	std::sregex_token_iterator end;

	while (it != end)
	{
		splits.emplace_back(*it);
		it++;
	}

	return splits;
}

std::string Utils::tolower(const std::string& str)
{
	auto ret = str;
	std::transform(ret.begin(), ret.end(), ret.begin(), [](const auto& ch) { return std::tolower(ch); });

	return ret;
}
