// hkClassMember::getSubtypeOf
// src: PC_PDB_2019 0x1417c4f60
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// Returns the first occurrence of needle in haystack, or null.
const char* __cdecl hkString_strChr(const char* haystack, int needle);

hkClassMember::Type hkClassMember::getSubtypeOf(const char* name)
{
    if (hkString::strNcmp(name, "hkArray<", 8) == 0) {
        hkStringBuf type(name + 8, hkString::strLen(name + 8) - 1);
        return getTypeOf(type);
    } else if (hkString::strNcmp(name, "hkRelArray<", 11) == 0) {
        hkStringBuf type(name + 11, hkString::strLen(name + 11) - 1);
        return getTypeOf(type);
    } else if (hkString::strNcmp(name, "hkSimpleArray<", 14) == 0) {
        hkStringBuf type(name + 14, hkString::strLen(name + 14) - 1);
        return getTypeOf(type);
    } else if (const char* open = hkString_strChr(name, '[')) {
        const char* close = hkString_strChr(name, ']');
        hkStringBuf size(open + 1, int(close - open) - 1);
        return static_cast<hkClassMember::Type>(hkString::atoi(size, 0));
    }
    return TYPE_VOID;
}
