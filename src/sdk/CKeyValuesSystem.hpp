#pragma once

#include "types.hpp"


typedef uint32_t keyvaluessym_t;

enum EKeyValueType : uint8_t
{
	KEY_VALUE_TYPE_NONE = 0,
	KEY_VALUE_TYPE_STRING = 1,
	KEY_VALUE_TYPE_INT = 2,
	KEY_VALUE_TYPE_FLOAT = 3,
	KEY_VALUE_TYPE_POINTER = 4,
	KEY_VALUE_TYPE_WIDESTRING = 5,
	KEY_VALUE_TYPE_COLOR = 6,
	KEY_VALUE_TYPE_UINT64 = 7,
	KEY_VALUE_TYPE_STOP = 8,
	KEY_VALUE_TYPE_BINARY_STRING = 9,
	KEY_VALUE_TYPE_INT64 = 10
};

extern const std::unordered_map<EKeyValueType, const char*> EKeyValueType_Strings;
const char* EKeyValueTypeToString(const EKeyValueType type);

SDK_Struct SteamKeyValues_t
{
	union
	{
		SteamKeyValues_t* child;
		const char* str;
		int32_t i;
		float f;
		void* p;
		const char32_t* wstr;
		uint8_t color[4];
		uint64_t ui64;
		uint32_t ui32;
		int64_t i64;
	} v;

	SteamKeyValues_t* linked; //Used for binary strings

	struct
	{
		unsigned int symbol : 25;
		unsigned int type : 4;
		unsigned int __unk29 : 3;
	} data;

	uint32_t field0x14;
	SteamKeyValues_t* sibling;
};

SDK_Class CKeyValuesSystem
{
public:

	virtual void __unk0() = 0;
	virtual keyvaluessym_t getSymbolForName(const char* name, const bool create) = 0;
	virtual const char* getNameForSymbol(const keyvaluessym_t symbol) = 0;
	virtual void __unk3() = 0;
	virtual void __unk4() = 0;
	virtual void __unk5() = 0;
	virtual void __unk6() = 0;
	virtual void __unk7() = 0;
	virtual void __unk8() = 0;
	virtual void __unk9() = 0;
	virtual void __unk10() = 0;
	virtual void __unk11() = 0;
	virtual void __unk12() = 0;
};
