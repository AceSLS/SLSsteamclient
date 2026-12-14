#pragma once

#include "../sdk/sdk.hpp"

#include "../input.hpp"

#include <cstring>
#include <string>
#include <vector>


class KeyValues_t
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
	std::wstring wstr;
	uint8_t color[4];
	uint64_t ui64;
	uint32_t ui32;
	std::string bstr;
	int64_t i64;

	std::string toString(const std::string& prefix = "") const;

	static bool readAsBinary(uint8_t* buf, KeyValues_t& out)
	{
		auto kvs = std::vector<KeyValues_t>();
		if (!__readAsBinary(buf, kvs))
		{
			return false;
		}

		out = kvs[0];
		return true;
	}

	static bool __readAsBinary(uint8_t*& buf, std::vector<KeyValues_t>& out)
	{
		for (;;)
		{
			auto kv = KeyValues_t { };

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
					auto childs = std::vector<KeyValues_t>();
					if (!__readAsBinary(buf, childs))
					{
						return false;
					}

					for (const auto& child : childs)
					{
						kv.children.emplace_back(child);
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
					kv.wstr = *reinterpret_cast<wchar_t*>(buf);
					buf += kv.wstr.size() * sizeof(wchar_t);
					break;

				case KEY_VALUE_TYPE_COLOR:
					memcpy(kv.color, buf, sizeof(color));
					buf += sizeof(color);
					break;

				case KEY_VALUE_TYPE_UINT64:
					kv.ui64 = *reinterpret_cast<const uint64_t*>(buf);
					buf += sizeof(kv.ui64);
					break;

				case KEY_VALUE_TYPE_BINARY_STRING:
					//TODO:
					break;

				case KEY_VALUE_TYPE_INT64:
					kv.i64 = *reinterpret_cast<const int64_t*>(buf);
					buf += sizeof(kv.i64);
					break;

				default:
					return false;

			}

			out.emplace_back(kv);
		}

		return out.size() > 0;
	}
};
