// Functions of Umbra/BitStreamReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <xmmintrin.h>

// @f4 0x142908530
// Umbra bit-stream reader (stand-in for the library's reader object; the unit's neighbours are
// Umbra::Iter and the Tome decoders): 197 bytes at 0x142908530, an out-of-line copy of an inline
// member (nothing references it). Layout: +0x00 the 32-bit words, +0x08 bits left, +0x0c bit position.
class UmbraBitStreamReader
{
public:
    const unsigned int* mWords;        // +0x00
    int mBitsRemaining;                // +0x08
    int mBitPosition;                  // +0x0c

    unsigned int Umbra_BitStreamReader_next(int count);
};

// Reads `count` bits at the current bit position (little endian inside the word stream) and
// advances the position by `count`.
unsigned int UmbraBitStreamReader::Umbra_BitStreamReader_next(int count)
{
    // Q14: the words pointer is a local assigned in each arm (one load before the branch), and the
    // arms declare word index and bit offset in opposite orders, which keeps index and offset in
    // the arms as two hoisted copies of the bit position.
    const unsigned int* data;
    unsigned int value;

    if (count < 32) {
        data = mWords;
        unsigned int index = mBitPosition >> 5;
        unsigned int offset = mBitPosition & 31;
        unsigned int high = data[index + 1] << (32 - offset) & ~((1 << (31 - offset)) - 1);
        unsigned int low = data[index] >> offset;
        value = (high | low) & ((1 << count) - 1);
    } else {
        data = mWords;
        int offset = mBitPosition & 31;
        unsigned int index = mBitPosition >> 5;
        // Q14: the `-(offset) >> 31` term is all ones for a non-zero bit offset and zero for a
        // word-aligned position, where the `<< 32` leaves the next word unchanged.
        unsigned int high = data[index + 1] << (32 - offset) & ~((1 << (32 - offset)) - 1) & (unsigned int)(-offset >> 31);
        unsigned int low = data[index] >> offset;
        value = high | low;
    }

    mBitsRemaining -= count;
    mBitPosition += count;
    return value;
}

// @f4 0x1429087f0
struct BitStream
{
    uint32_t* words;
    uint32_t remainingBits;
    int32_t bitPos;

    uint32_t Umbra_BitStreamReader_nextNarrow(int32_t bitCount);
};

uint32_t BitStream::Umbra_BitStreamReader_nextNarrow(int32_t bitCount)
{
    int32_t pos = bitPos;
    const uint32_t* w = words;
    uint32_t wordIdx = static_cast<uint32_t>(pos >> 5);
    int32_t bitOffset = pos & 31;
    uint32_t lo = w[wordIdx] >> bitOffset;
    uint32_t hi = (w[wordIdx + 1] << (32 - bitOffset)) & ~((1u << (31 - bitOffset)) - 1u);
    remainingBits -= bitCount;
    bitPos = pos + bitCount;
    return (lo | hi) & ((1u << bitCount) - 1u);
}
