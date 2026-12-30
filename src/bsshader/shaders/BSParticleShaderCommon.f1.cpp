// Functions of bsshader/shaders/BSParticleShaderCommon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>

// @f4 0x14291d070
// SHA-1 block transform used by Umbra::sha1Hash (0x14291d230): processes one
// 64-byte block and adds the result into the five-word digest.
// Real name unknown; identified from its caller sha1Hash and the SHA-1 constants.

namespace Umbra
{
    struct Sha1Digest
    {
        uint32_t h[5];   // the five SHA-1 state words (a real array, not filler)
    };
}

extern const uint32_t Umbra_sha1Hash_helper_data[4];   // SHA-1 round constants K[0..3]

void Umbra_sha1Hash_helper_2(const uint8_t* pBlock, Umbra::Sha1Digest* pDigest)
{
    uint32_t W[80];   // SHA-1 message schedule size; only 16 entries are used (ring index)

    uint32_t a = pDigest->h[0];
    uint32_t b = pDigest->h[1];
    uint32_t c = pDigest->h[2];
    uint32_t d = pDigest->h[3];
    uint32_t e = pDigest->h[4];

    for (int i = 0; i < 16; i++)
    {
        uint32_t uiWord = *(const uint32_t*)pBlock;
        pBlock += 4;
        const uint8_t* pBytes = (const uint8_t*)&uiWord;
        W[i] = (((((uint32_t)pBytes[0] << 8) | pBytes[1]) << 8 | pBytes[2]) << 8) | pBytes[3];
    }

    for (int t = 0; t < 80; t++)
    {
        int s = t & 15;
        if (t >= 16)
            W[s] = _rotl(W[(s - 8) & 15] ^ W[(s - 3) & 15] ^ W[(s + 2) & 15] ^ W[s], 1);

        uint32_t f;
        if (t < 20)
            f = (b & c) | (~b & d);
        else if (t < 40)
            f = b ^ c ^ d;
        else if (t < 60)
            f = (b & c) | ((b | c) & d);
        else
            f = b ^ c ^ d;

        uint32_t temp = _rotl(a, 5) + Umbra_sha1Hash_helper_data[t / 20] + W[s] + f + e;
        e = d;
        d = c;
        c = _rotr(b, 2);
        b = a;
        a = temp;
    }

    pDigest->h[0] += a;
    pDigest->h[1] += b;
    pDigest->h[2] += c;
    pDigest->h[3] += d;
    pDigest->h[4] += e;
}
