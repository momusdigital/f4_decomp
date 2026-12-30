// Functions of Umbra/RangeIterator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <xmmintrin.h>

// @f4 0x142908600
// src: reasoned names from the word buffer and bit cursor.
struct PackedWordReader
{
    const uint32_t* words;
    int bitsRemaining;
    int bitPosition;

    static inline uint32_t ShortField(const uint32_t* data, int position, int width)
    {
        const uint32_t index = static_cast<uint32_t>(position >> 5);
        const int offset = position & 31;
        const uint32_t lower = data[index] >> offset;
        const uint32_t upper = data[index + 1] << (32 - offset);
        return (lower | (upper & ~((1 << (31 - offset)) - 1))) & ((1 << width) - 1);
    }

    static inline uint32_t FullWord(const uint32_t* data, int position)
    {
        const uint32_t index = static_cast<uint32_t>(position >> 5);
        const int offset = position & 31;
        const uint32_t lower = data[index] >> offset;
        const uint32_t upper = data[index + 1] << (32 - offset);
        return lower | ((upper & ~((1 << (32 - offset)) - 1))
                        & static_cast<uint32_t>(-offset >> 31));
    }

    __forceinline uint32_t ReadShortField(int width)
    {
        const int position = bitPosition;
        const uint32_t* data = words;
        const int offset = position & 31;
        const uint32_t index = static_cast<uint32_t>(position >> 5);
        const uint32_t lower = data[index];
        const uint32_t upper = data[index + 1];
        const uint32_t lowerBits = lower >> offset;
        const uint32_t upperMask = ~((1u << (31 - offset)) - 1);
        const uint32_t upperBits = (upper << (32 - offset)) & upperMask;

        // Q14: Preserve the cursor updates before applying the field width.
        bitsRemaining -= width;
        bitPosition += width;
        uint32_t field = upperBits | lowerBits;
        field &= (1u << width) - 1;
        return field;
    }

    __forceinline uint32_t ReadField(int width)
    {
        uint32_t field;
        if (width < 32) {
            field = ShortField(words, bitPosition, width);
        } else {
            field = FullWord(words, bitPosition);
        }
        bitsRemaining -= width;
        bitPosition += width;
        return field;
    }
};

// src: reasoned names from the packed run layout and iterator state.
struct PackedRunIterator
{
    PackedWordReader reader;
    int valueBitCount;
    int runBitCount;
    int valuesRemaining;
    uint32_t nextValue;
    uint32_t runRemaining;
    bool separateFields;
};

// src: reasoned name for advancing to the next value in a packed run.
uint32_t NextPackedRunValue(PackedRunIterator* runs)
{
    if (runs->runRemaining == 0) {
        if (!runs->separateFields) {
            const uint32_t fields = runs->reader.ReadShortField(runs->runBitCount + runs->valueBitCount);
            runs->nextValue = fields & ((1 << runs->valueBitCount) - 1);
            runs->runRemaining = fields >> runs->valueBitCount;
        } else {
            runs->nextValue = runs->reader.ReadField(runs->valueBitCount);
            runs->runRemaining = runs->reader.ReadField(runs->runBitCount);
        }
    }

    --runs->valuesRemaining;
    --runs->runRemaining;
    return runs->nextValue++;
}

// @f4 0x142908bd0
struct Src
{
    uint8_t* data;      // 0x00
    uint32_t offset;    // 0x08
    uint32_t pad;       // 0x0c
    uint32_t words;     // 0x10
};

struct Dst
{
    uint8_t* ptr;       // 0x00
    uint32_t bitsLeft;  // 0x08
    uint32_t bitsUsed;  // 0x0c
    uint32_t a;         // 0x10
    uint32_t b;         // 0x14
    uint32_t d;         // 0x18
    uint32_t pad;       // 0x1c
    uint32_t zero;      // 0x20
    bool wide;          // 0x24

    void Umbra_RangeIterator_setArray(const Src* src, uint32_t a, uint32_t b, uint32_t c, uint32_t d);
};

void Dst::Umbra_RangeIterator_setArray(const Src* src, uint32_t a_, uint32_t b_, uint32_t c, uint32_t d_)
{
    int n = a_ + b_;
    uint32_t used = n * c;
    uint32_t left = (src->words << 5) - used;
    if (left != 0)
    {
        ptr = src->data + src->offset;
        bitsLeft = left;
        bitsUsed = used;
    }
    a = a_;
    b = b_;
    zero = 0;
    wide = n > 31;
    d = d_;
}
