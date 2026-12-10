#include "utils.hpp"

#include <cmath>
#include <cstdarg>
#include <cstdint>
#include <cstring>
#include <iomanip>
#include <regex>
#include <sstream>


std::string Utils::format(const char* format, ...)
{
	va_list args, copy;
	va_start(args, format);
	va_copy(copy, args);

	const auto size = vsnprintf(nullptr, 0, format, copy) + 1; //Add space for null terminator

	auto ret = std::string();
	ret.resize(size);
	vsnprintf(ret.data(), ret.size(), format, args);

	ret.resize(size - 1);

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

std::string Utils::bytesToString(const uint64_t num)
{
	constexpr auto UNIT_SIZE = 1000;
	const auto UNITS = std::vector<std::string>{ "B", "KB", "MB", "GB", "TB", "PT" };

	auto i = 0u;
	while (i < UNITS.size())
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
	snprintf(format, sizeof(format), "%.2f%s", unitSize, UNITS[i].c_str());
	return format;
}

std::vector<std::string> Utils::strsplit(const std::string& str, const std::string& delimeter)
{
	auto splits = std::vector<std::string>();

	std::regex delimeterRe(delimeter);
	auto it = std::sregex_token_iterator(str.begin(), str.end(), delimeterRe, -1);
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
