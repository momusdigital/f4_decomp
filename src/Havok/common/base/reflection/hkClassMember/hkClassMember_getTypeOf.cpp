#include "f4_common.h"
#include "hkPlanarPrelude.h"

// hkString::strChr / hkString::strRchr (not bound yet)
const char* hkString_strChr(const char* haystack, int needle);
const char* hkString_strRchr(const char* haystack, int needle);

// hkClassMember type property table (name, size, alignment per type)
extern const hkClassMember::TypeProperties ClassMemberProperties[hkClassMember::TYPE_MAX];

// src: PC_PDB_2019 0x1417c4d60
hkClassMember::Type hkClassMember::getTypeOf(const char* name)
{
	if (hkString::strNcmp(name, "enum ", 5) == 0)
	{
		return TYPE_ENUM;
	}
	if (hkString::strNcmp(name, "flags ", 6) == 0)
	{
		return TYPE_FLAGS;
	}
	if (hkString::strNcmp(name, "hkArray<", 8) == 0)
	{
		return TYPE_ARRAY;
	}
	if (hkString::strNcmp(name, "hkRelArray<", 11) == 0)
	{
		return TYPE_RELARRAY;
	}
	if (hkString::strNcmp(name, "hkSimpleArray<", 14) == 0)
	{
		return TYPE_SIMPLEARRAY;
	}
	if (hkString::strNcmp(name, "char*", 5) == 0)
	{
		return TYPE_CSTRING;
	}
	if (hkString::strNcmp(name, "hkStringPtr", 11) == 0)
	{
		return TYPE_STRINGPTR;
	}
	const char* star = hkString_strRchr(name, '*');
	if (star && star[1] == 0)
	{
		return TYPE_POINTER;
	}

	hkStringBuf sname(name);
	if (const char* bracket = hkString_strChr(name, '['))
	{
		sname.slice(0, static_cast<int>(bracket - name));
	}
	for (int i = 0; i < TYPE_MAX; ++i)
	{
		if (sname == ClassMemberProperties[i].m_name)
		{
			return static_cast<Type>(i);
		}
	}
	return TYPE_VOID;
}
