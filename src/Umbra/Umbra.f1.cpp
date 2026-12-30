// Functions of Umbra/Umbra in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>

// @f4 0x14291d230
namespace Umbra
{
struct Sha1Digest
{
    unsigned int m_words[5];
};

size_t Umbra_sha1Hash_helper(const unsigned char* data, size_t size, unsigned char* tail);
void Umbra_sha1Hash_helper_2(const unsigned char* block, unsigned int* state);

// src: PDB 1.10.155 0x14291d230 (Umbra::sha1Hash); shape from the CK twin 0x142c8a9f0
Sha1Digest sha1Hash(const unsigned char* data, size_t size)
{
    unsigned int state[5];
    state[0] = 0x67452301;
    state[1] = 0xefcdab89;
    state[2] = 0x98badcfe;
    state[3] = 0x10325476;
    state[4] = 0xc3d2e1f0;
    size_t totalBlocks = (size + 72) / 64;
    unsigned char tail[128];
    size_t tailBlocks = Umbra_sha1Hash_helper(data, size, tail);
    for (size_t i = 0; i < totalBlocks - tailBlocks; i++)
        Umbra_sha1Hash_helper_2(data + i * 64, state);
    for (size_t i = 0; i < tailBlocks; i++)
        Umbra_sha1Hash_helper_2(tail + i * 64, state);
    Sha1Digest digest;
    digest.m_words[0] = state[0];
    digest.m_words[1] = state[1];
    digest.m_words[2] = state[2];
    digest.m_words[3] = state[3];
    digest.m_words[4] = state[4];
    return digest;
}
}
