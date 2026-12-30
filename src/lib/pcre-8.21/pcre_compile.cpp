// Functions of lib/pcre-8.21/pcre_compile in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x14234bab0
void pcre_compile2(unsigned __int64, unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned __int64);

void pcre_compile(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	pcre_compile2(auiArg0, auiArg1, 0, auiArg2, auiArg3, auiArg4);
}
