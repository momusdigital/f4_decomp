// Functions of Scaleform/kernel/SF_AllocAddr in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x1424440e0
void big2_toUtf16(void* a1, const unsigned char** a2, const unsigned char* a3, unsigned char** a4, unsigned char* a5)
{
	const unsigned char* src = *a2;
	__int64 dstAvail = (a5 - *a4) & ~1LL;
	if (a3 - src > dstAvail)
	{
		if ((a3[-2] & 0xF8) == 0xD8)
		{
			a3 -= 2;
		}
	}

	while (src != a3)
	{
		unsigned char* dst = *a4;
		if (dst == a5)
		{
			break;
		}
		const unsigned char* p = *a2;
		unsigned short v = static_cast<unsigned short>((static_cast<unsigned short>(p[0]) << 8) | p[1]);
		*reinterpret_cast<unsigned short*>(dst) = v;
		*a4 += 2;
		*a2 += 2;
		src = *a2;
	}
}
