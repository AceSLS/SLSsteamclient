#pragma once

#include <cstdint>
#include <string>
#include <vector>


namespace Utils
{
	__attribute__((__format__(printf, 1, 2)))
	std::string format(const char* format, ...);
	std::string ipAddrToString(const uint32_t addr, const int32_t port = -1);
	bool isNumber(const std::string& str);
	std::string hexdump(const void* address, const size_t size);
	std::string bytesToString(const uint64_t num);
	std::vector<std::string> strsplit(const std::string& str, const std::string& delimeter);
	std::string tolower(const std::string& str);

	template<typename T>
	bool tryConvertToNumber(const std::string& str, T& out)
	{
		if (!isNumber(str))
		{
			return false;
		}

		if constexpr (std::is_same_v<T, int32_t>)
		{
			out = std::stoi(str);
		}

		else if constexpr (std::is_same_v<T, uint32_t>)
		{
			out = std::stoul(str);
		}

		else if constexpr (std::is_same_v<T, int64_t>)
		{
			out = std::stoll(str);
		}

		else if constexpr (std::is_same_v<T, uint64_t>)
		{
			out = std::stoull(str);
		}

		else if constexpr (std::is_same_v<T, float>)
		{
			out = std::stof(str);
		}

		else
		{
			return false;
		}

		return true;
	}
}
