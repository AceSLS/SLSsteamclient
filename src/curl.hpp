#pragma once

#include <string>

#include <curl/curl.h>


namespace Curl
{
	CURLcode downloadString(const std::string& url, std::string& result);
}
