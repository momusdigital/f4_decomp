// Functions of Umbra/BitDataArray in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stdlib.h>
#include <new>

// @f4 0x1428e3dc0
namespace Umbra
{
// Extracts a bit field of the given width that may straddle two 32-bit words.
inline unsigned int ExtractBits(const unsigned int* words, int bit, int width)
{
    unsigned int word = bit >> 5;
    int shift = bit & 31;
    unsigned int low = words[word] >> shift;
    unsigned int high = (words[word + 1] << (32 - shift)) & ~((1u << (31 - shift)) - 1);
    return (high | low) & ((1u << width) - 1);
}

class BitDataArray
{
 public:
    unsigned int getElem(int bit, int width) const;

 private:
    const char* m_base;      // +0x00
    volatile unsigned int m_offset;   // +0x08
    int m_unk0c;             // +0x0c
    int m_unk10;             // +0x10
    int m_unk14;             // +0x14
    volatile int m_bitOffset;         // +0x18
};

// Reads an element of the given bit width at a bit position relative to the array start.
unsigned int BitDataArray::getElem(int bit, int width) const
{
    int position = m_bitOffset + bit;
    bool wide = position >= 0;
    long long idx = wide ? (long long)(position >> 5) : (long long)(position >> 5);
    const unsigned int* data = (const unsigned int*)(m_base + (m_offset + idx * 4));
    unsigned int words[2];
    *(unsigned long long*)words = *(const unsigned long long*)data;
    return ExtractBits(words, position & 31, width);
}
}
