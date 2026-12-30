// Functions of Havok/common/base/container/string/hkUtf8 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141896590  Havok/common/base/container/string/hkUtf8.cpp:253
namespace hkUtf8
{
	__declspec(noalias) int __cdecl utf8FromWide(char* const dst, wchar_t c);

	class Utf8FromWide
	{
	public:
		Utf8FromWide(const wchar_t* s);
		hkArray<char, hkContainerTempAllocator> m_utf8;
	};
}

// src: PC_PDB_2019 0x141896590
hkUtf8::Utf8FromWide::Utf8FromWide(const wchar_t* s)
{
	if( s )
	{
		char buf[4];
		int len = 0;
		for( int i = 0; s[i] != 0; ++i )
		{
			len += utf8FromWide(buf, s[i]);
		}
		m_utf8.setSize(len + 1);
		char* p = m_utf8.begin();
		for( int i = 0; s[i] != 0; ++i )
		{
			p += utf8FromWide(p, s[i]);
		}
		*p = 0;
	}
}
