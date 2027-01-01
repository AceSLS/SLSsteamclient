#include "curl.hpp"
#include "io.hpp"

#include <curl/curl.h>


static size_t writeCallback(const char* content, const size_t memberCount, const size_t memberSize, std::string* data)
{
	const auto totalSize = memberSize * memberCount;
	data->append(content, totalSize);

	return totalSize;
}

CURLcode Curl::downloadString(const std::string& url, std::string& result)
{
	auto curl = curl_easy_init();
	if (!curl)
	{
		IO::print("Failed to initialize curl!\n");
		return CURLE_FAILED_INIT;
	}

	curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
	curl_easy_setopt(curl, CURLOPT_TIMEOUT, 5);
	curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
	curl_easy_setopt(curl, CURLOPT_WRITEDATA, &result);

	const auto res = curl_easy_perform(curl);

	if (res != CURLE_OK)
	{
		IO::print("Curl %s failed with curlcode %i\n", url.c_str(), res);
	}

	curl_easy_cleanup(curl);

	return res;
}
