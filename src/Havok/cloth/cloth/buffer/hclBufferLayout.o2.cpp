// Functions of Havok/cloth/cloth/buffer/hclBufferLayout in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x142010160  Havok/cloth/cloth/buffer/hclBufferLayout.cpp:14
struct hclBufferLayout
{
    uint8_t m_elementsLayout[16];
    uint8_t m_slots[8];
    uint8_t m_numSlots;
    uint8_t m_triangleFormat;
};

hclBufferLayout* hclBufferLayout_ctor(hclBufferLayout* apArg1)
{
    *(unsigned int*)((uint8_t*)apArg1 + 0x16) = 0x2000000;
    *(uint32_t*)apArg1 = 0xfa;
    *(uint64_t*)((uint8_t*)apArg1 + 0xc) = 0xfa;
    *(uint32_t*)((uint8_t*)apArg1 + 4) = 0xfa;
    *(uint32_t*)((uint8_t*)apArg1 + 8) = 0xfa;
    apArg1->m_slots[4] = 0x0;
    apArg1->m_slots[5] = 0x0;
    return apArg1;
}
