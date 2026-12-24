#include "keyvalues.hpp"
#include <sstream>


const KeyValues_t* KeyValues_t::findKey(const std::string& name) const
{
	for (const auto& chld : children)
	{
		if (chld.name == name)
		{
			return &chld;
		}
	}

	return nullptr;
}

std::string KeyValues_t::toString(const std::string& prefix) const
{
	std::ostringstream out;

	out << prefix << name << ": ";

	switch (type)
	{
		case KEY_VALUE_TYPE_NONE:
			for (const auto& chlild : children)
			{
				out << "\n" << chlild.toString(prefix + name + "/");
			}
			break;

		case KEY_VALUE_TYPE_STRING:
			out << str;
			break;

		case KEY_VALUE_TYPE_INT:
			out << i;
			break;

		case KEY_VALUE_TYPE_FLOAT:
			out << f;
			break;

		case KEY_VALUE_TYPE_POINTER:
			out << p;
			break;

		case KEY_VALUE_TYPE_WIDESTRING:
			//TODO: Convert, then print
			//Only function i found was deprecated
			//Using the c library has something to convert
			//wchar_t, however those allegedly are usually 32 bits
			break;

		case KEY_VALUE_TYPE_COLOR:
			out << color[0] << ", " << color[1] << ", "<< color[2] << ", "<< color[3];
			break;

		case KEY_VALUE_TYPE_UINT64:
			out << ui64;
			break;

		case KEY_VALUE_TYPE_BINARY_STRING:
			out << str;
			break;

		case KEY_VALUE_TYPE_INT64:
			out << i64;
			break;

		default:
			break;
	}
	
	return out.str();
}
