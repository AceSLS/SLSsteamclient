#pragma once

#include <cstdint>
#include <string>
#include <vector>


namespace Utils
{
	std::string bytesToString(const uint64_t num);
	std::string durationToString(const double ms);
	__attribute__((__format__(printf, 1, 2)))
	std::string format(const char* format, ...);
	std::string ipAddrToString(const uint32_t addr, const int32_t port = -1);
	bool notify(const char* title, const char* text, const int timeOut = -1);
	std::string hexdump(const void* address, const size_t size);
	std::vector<std::string> strsplit(const std::string& str, const std::string& delimeter);
	std::string tolower(const std::string& str);
}
