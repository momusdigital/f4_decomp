#include "f4_common.h"
#include "hkPlanarPrelude.h"

// Havok 2014.1 hkString.h (toLower)
static inline char lowerCaseOf(char c)
{
	return (c >= 'A' && c <= 'Z') ? c + ('a' - 'A') : c;
}

// Havok 2014.1 hkStringBuf.h
// src: PC_PDB_2019 0x14175bc90
int hkStringBuf::indexOfCase(const char* needle) const
{
	const char* str = m_string.begin();
	for (int i = 0; str[i]; ++i)
	{
		int j = 0;
		while (needle[j] && lowerCaseOf(str[i + j]) == lowerCaseOf(needle[j]))
		{
			++j;
		}
		if (needle[j] == 0)
		{
			return i;
		}
	}
	return -1;
}
