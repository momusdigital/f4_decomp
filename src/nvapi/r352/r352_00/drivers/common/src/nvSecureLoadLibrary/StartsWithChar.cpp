#include "f4_common.h"

// src: PC_PDB_2019 0x14296cb00
int StartsWithChar(const wchar_t* szString, wchar_t ch)
{
    if (szString && *szString == ch)
        return 1;
    return 0;
}

