// Functions of bscore/BSSHA1 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// @f4 0x14296e990  bscore/BSSHA1.cpp:157
void BSSHA1_Generate(void* apThis);

void* BSSHA1_Value_ctor_uint64(void* apThis)
{
	BSSHA1_Generate(apThis);
	return apThis;
}

// @f4 0x14296e9b0  bscore/BSSHA1.cpp:40
void BSSHA1_Generate(unsigned char *apDest, const unsigned char *apData, size_t aLen) {
    unsigned h[5] = {0x67452301, 0xefcdab89, 0x98badcfe, 0x10325476, 0xc3d2e1f0};
    unsigned __int64 bitLength = 0;
    unsigned padding = 0;
    unsigned writingLength = 0;
    while (padding || aLen) {
        unsigned chunk[80];
        for (unsigned i = 0; i < 64; ++i) {
            unsigned &word = chunk[size_t(i) / 4];
            unsigned octet = 0;
            if (aLen > i) {
                octet = *apData++;
                bitLength += 8;
            } else if (!padding) {
                if (i == aLen) {
                    padding = 1;
                    octet = 0x80;
                }
            } else if (i < 56) {
                octet = 0;
            } else {
                if (i == 56)
                    writingLength = 1;
                if (writingLength) {
                    octet = (unsigned char)(bitLength >> ((8 - (i - 55)) * 8));
                    if (i == 63)
                        padding = 0;
                }
            }
            unsigned shift = (3 - (i & 3)) * 8;
            word = (word & ~(0xffu << shift)) | (octet << shift);
        }
        aLen -= aLen < 64 ? aLen : 64;
        for (unsigned i = 16; i < 80; ++i)
            chunk[i] =
                _rotl(chunk[i - 3] ^ chunk[i - 8] ^ chunk[i - 14] ^ chunk[i - 16], 1);
        unsigned v[5];
        memcpy(v, h, sizeof(v));
        for (unsigned i = 0; i < 80; ++i) {
            unsigned f, k;
            if (i < 20) {
                f = (v[1] & v[2]) | (~v[1] & v[3]);
                k = 0x5a827999;
            } else if (i < 40) {
                f = v[1] ^ v[2] ^ v[3];
                k = 0x6ed9eba1;
            } else if (i < 60) {
                f = (v[1] & v[3]) | ((v[1] | v[3]) & v[2]);
                k = 0x8f1bbcdc;
            } else {
                f = v[1] ^ v[2] ^ v[3];
                k = 0xca62c1d6;
            }
            unsigned next = _rotl(v[0], 5) + v[4] + f + k + chunk[i];
            v[4] = v[3];
            v[3] = v[2];
            v[2] = _rotr(v[1], 2);
            v[1] = v[0];
            v[0] = next;
        }
        for (unsigned j = 0; j < 5; ++j)
            h[j] += v[j];
    }
    for (unsigned j = 0; j < 5; ++j) {
        const unsigned &word = h[j];
        *apDest++ = (unsigned char)(word >> 24);
        *apDest++ = (unsigned char)(word >> 16);
        *apDest++ = (unsigned char)(word >> 8);
        *apDest++ = (unsigned char)word;
    }
}
