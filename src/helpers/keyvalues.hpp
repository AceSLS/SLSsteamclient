#pragma once

#include "../sdk/sdk.hpp"

#include <cstring>
#include <string>
#include <vector>


struct KeyValues_t
{
public:

	EKeyValueType type;
	std::string name;
	std::vector<KeyValues_t> children;

	//This is ugly
	//TODO: Use union somehow
	std::string str;
	int32_t i;
	float f;
	void* p;
	std::u16string wstr;
	uint8_t color[4];
	uint64_t ui64;
	uint32_t ui32;
	int64_t i64;

	const KeyValues_t* findKey(const std::string& name) const;

	std::string toString(const std::string& prefix = "") const;

	static bool readAsBinary(uint8_t* buf, KeyValues_t& out)
	{
		const auto kvs = __readAsBinary(buf);

		if (kvs.size() < 1)
		{
			return false;
		}

		out = kvs[0];
		return true;
	}

	static std::vector<KeyValues_t> __readAsBinary(uint8_t*& buf)
	{
		auto kvs = std::vector<KeyValues_t>();

		for (;;)
		{
			KeyValues_t kv { };

			kv.type = *reinterpret_cast<const EKeyValueType*>(buf);
			buf++;

			//Steamclient checks for both
			if (kv.type == KEY_VALUE_TYPE_STOP || kv.type > EKeyValueType::KEY_VALUE_TYPE_UINT64)
			{
				break;
			}

			kv.name = reinterpret_cast<const char*>(buf);
			buf += kv.name.size() + 1; //Skip \0

			switch (kv.type)
			{
				case KEY_VALUE_TYPE_NONE:
				{
					const auto childs = __readAsBinary(buf);

					for (auto& child : childs)
					{
						kv.children.emplace_back(std::move(child));
					}

					break;
				}

				case KEY_VALUE_TYPE_STRING:
					kv.str = reinterpret_cast<const char*>(buf);
					buf += kv.str.size() + 1; //Skip \0
					break;

				case KEY_VALUE_TYPE_INT:
					kv.i = *reinterpret_cast<const int32_t*>(buf);
					buf += sizeof(kv.i);
					break;

				case KEY_VALUE_TYPE_FLOAT:
					kv.f = *reinterpret_cast<const float*>(buf);
					buf += sizeof(kv.f);
					break;

				case KEY_VALUE_TYPE_POINTER:
					kv.p = *reinterpret_cast<void**>(buf);
					buf += sizeof(kv.p);
					break;

				case KEY_VALUE_TYPE_WIDESTRING:
				{
					//Steam stores these as char32_t in the KeyValues type
					//Before writing into a binary buffer
					//it gets converted to utf 16
					const auto size = *reinterpret_cast<const uint32_t*>(buf);
					buf += sizeof(size);

					kv.wstr = std::u16string(reinterpret_cast<char16_t*>(buf), size);
					buf += kv.wstr.size() * sizeof(char16_t);
					break;
				}

				case KEY_VALUE_TYPE_COLOR:
					memcpy(kv.color, buf, sizeof(color));
					buf += sizeof(color);
					break;

				case KEY_VALUE_TYPE_UINT64:
					kv.ui64 = *reinterpret_cast<const uint64_t*>(buf);
					buf += sizeof(kv.ui64);
					break;

				case KEY_VALUE_TYPE_BINARY_STRING:
				{
					const auto size = *reinterpret_cast<const uint32_t*>(buf);
					buf += sizeof(size);

					kv.str = std::string(reinterpret_cast<const char*>(buf), size);
					buf += kv.str.size();
					break;
				}

				case KEY_VALUE_TYPE_INT64:
					kv.i64 = *reinterpret_cast<const int64_t*>(buf);
					buf += sizeof(kv.i64);
					break;

				default:
					break;
			}

			kvs.emplace_back(std::move(kv));
		}

		return kvs;
	}

	static bool loadFromBuffer(const std::string& buf, KeyValues_t& out)
	{
		auto comment = false;
		std::ostringstream sanitizedSS;

		//Remove whitespaces (newlines included) & comments
		for (auto i = 0u; i < buf.size(); i++)
		{
			const auto ch = buf[i];
			const auto next = i >= buf.size() ? '\r' : buf[i + 1];

			if (ch == '/' && next == '/')
			{
				comment = true;
			}
			else if (ch == '\n')
			{
				comment = false;
			}

			if (comment)
			{
				continue;
			}
		
			if (std::isspace(ch))
			{
				continue;
			}

			sanitizedSS << ch;
		}

		auto sanitized = sanitizedSS.str();
		size_t offset = 0;

		const auto kv = __loadFromBuffer(sanitized, offset);

		if (kv.size() < 1)
		{
			return false;
		}

		out = kv[0];
		return true;
	}

	static std::vector<KeyValues_t> __loadFromBuffer(const std::string& buf, size_t& offset)
	{
		std::vector<KeyValues_t> kvs;
		std::istringstream is(buf);

		//Extract value & return total bytes read to advance offset
		const auto extractVal = [](const std::string& str, std::string& val)
		{
			for (auto i = 1ul; i < str.size(); i++)
			{
				const auto& prev = str[i - 1];
				const auto& cur = str[i];

				if (cur == '"' && prev != '\\')
				{
					val = str.substr(1, i - 1);
					return i;
				}
			}

			return std::string::npos;
		};

		while (offset < buf.size())
		{
			if (buf[offset] == '}')
			{
				offset++;
				break;
			}

			KeyValues_t kv { };
			const auto nameSize = extractVal(buf.substr(offset), kv.name);

			if (nameSize == std::string::npos)
			{
				offset = buf.size();
				break;
			}

			offset += nameSize + 1;

			if (buf[offset] == '{')
			{
				kv.type = KEY_VALUE_TYPE_NONE;

				offset++;
				kv.children = __loadFromBuffer(buf, offset);
			}
			else if (buf[offset] == '"')
			{
				kv.type = KEY_VALUE_TYPE_STRING;

				const auto valueSize = extractVal(buf.substr(offset), kv.str);
				if (valueSize == std::string::npos)
				{
					offset = buf.size();
					break;
				}

				offset += valueSize + 1;
				//Input::print("%s: %s\n", kv.name.c_str(), kv.str.c_str());
			}

			kvs.emplace_back(std::move(kv));
		}

		return kvs;
	}
};
