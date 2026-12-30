// Functions of bnet/ConversionUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>

// @f4 0x14267fdd0
extern char str_0123456789abcdef[8];
extern char str_89abcdef[8];
extern uint8_t bnet_ConversionUtil_HexDigest_data;

// src: PC_PDB_2019 0x14267fdd0
bool bnet_ConversionUtil_HexDigest(const void* src, size_t len, void* dst, size_t dstSize)
{
    char table[17];
    memcpy(table, str_0123456789abcdef, 8);
    memcpy(table + 8, str_89abcdef, 8);
    table[16] = static_cast<char>(bnet_ConversionUtil_HexDigest_data);

    if (dstSize < len * 2) {
        return false;
    }

    const uint8_t* s = static_cast<const uint8_t*>(src);
    uint8_t* d = static_cast<uint8_t*>(dst);

    for (size_t i = 0; i < len; ++i) {
        uint8_t b = s[i];
        d[i * 2] = static_cast<uint8_t>(table[b >> 4]);
        d[i * 2 + 1] = static_cast<uint8_t>(table[b & 0x0F]);
    }

    return true;
}
