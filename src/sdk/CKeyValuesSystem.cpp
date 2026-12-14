#include "CKeyValuesSystem.hpp"


extern const std::unordered_map<EKeyValueType, const char*> EKeyValueType_Strings
{
		std::make_pair(KEY_VALUE_TYPE_NONE, "None"),
		std::make_pair(KEY_VALUE_TYPE_STRING, "String"),
		std::make_pair(KEY_VALUE_TYPE_INT, "Int"),
		std::make_pair(KEY_VALUE_TYPE_FLOAT, "Float"),
		std::make_pair(KEY_VALUE_TYPE_POINTER, "Pointer"),
		std::make_pair(KEY_VALUE_TYPE_WIDESTRING, "Wide string"),
		std::make_pair(KEY_VALUE_TYPE_COLOR, "Color"),
		std::make_pair(KEY_VALUE_TYPE_UINT64, "UInt64"),
		std::make_pair(KEY_VALUE_TYPE_STOP, "Stop"),
		std::make_pair(KEY_VALUE_TYPE_BINARY_STRING, "String"),
		std::make_pair(KEY_VALUE_TYPE_INT64, "Int64"),
};
const char* EKeyValueTypeToString(const EKeyValueType type)
{
	if (EKeyValueType_Strings.contains(type))
	{
		return EKeyValueType_Strings.at(type);
	}

	return "Unknown";
}
