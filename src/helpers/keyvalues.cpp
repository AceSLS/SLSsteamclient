#include "keyvalues.hpp"
#include <sstream>


std::string KeyValues_t::toString(const std::string& prefix) const
{
	auto out = std::ostringstream();

	out << prefix << name << ": ";

	switch (type)
	{
		case KEY_VALUE_TYPE_NONE:
			for (const auto& chlild : children)
			{
				out << "\n" << chlild.toString(prefix + name + "->");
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
			break;

		case KEY_VALUE_TYPE_COLOR:
			break;

		case KEY_VALUE_TYPE_UINT64:
			out << ui64;
			break;

		case KEY_VALUE_TYPE_BINARY_STRING:
			break;

		case KEY_VALUE_TYPE_INT64:
			out << i64;
			break;

		default:
			break;
	}
	
	return out.str();
}
