// Functions of Umbra/KDRankLUT in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include <new>

// @f4 0x1428e2190
static int leafCount(unsigned pairs) {
    // Leaves have both bits set. Count one low bit for each such pair.
    pairs &= (pairs >> 1) & 0x55555555;
    pairs = (pairs & 0x33333333) + ((pairs >> 2) & 0x33333333);
    pairs = (pairs + (pairs >> 4)) & 0x0f0f0f0f;
    pairs += pairs >> 8;
    return (pairs + (pairs >> 16)) & 255;
}

struct RankDirectory {
    unsigned* table;
    unsigned count;

    unsigned largeCount() const { return count >> 16; }
    unsigned mediumCount() const { return (count >> 8) - largeCount(); }
    unsigned smallCount() const { return (count >> 4) - (count >> 8); }
    unsigned mediumWords() const { return (mediumCount() + 1) >> 1; }
    unsigned smallWords() const { return (smallCount() + 3) >> 2; }
    void Umbra_KDRankLUT_construct(const unsigned* input);
};

void RankDirectory::Umbra_KDRankLUT_construct(const unsigned* input) {
    if (!count) return;
    unsigned words = static_cast<int>(2 * count + 31) >> 5;
    int large = 0;
    int medium = 0;
    int small = 0;
    unsigned largeBase = 0;
    unsigned mediumBase = 0;
    unsigned total = 16 - leafCount(input[0]);
    memset(table, 0, sizeof(unsigned) * (largeCount() + mediumWords() + smallWords()));
    for (unsigned word = 1; word < words; ++word) {
        if (!(word & 4095)) {
            table[large++] = total;
            largeBase = total;
            mediumBase = total;
        } else if (!(word & 15)) {
            unsigned offset = static_cast<unsigned short>(total - largeBase);
            mediumBase = total;
            int shift = (medium & 1) * 16;
            unsigned& destination = table[static_cast<int>(largeCount()) + (medium >> 1)];
            destination |= ((offset & 255) << shift) | ((offset >> 8) << (shift + 8));
            ++medium;
        } else {
            unsigned offset = static_cast<unsigned char>(total - mediumBase);
            table[static_cast<int>(largeCount() + mediumWords()) + (small >> 2)] |= offset << ((small & 3) * 8);
            ++small;
        }
        total += 16 - leafCount(input[word]);
    }
}

// @f4 0x1428e32d0
struct RankTable
{
    const uint32_t* entries;
    uint32_t layout;

    int32_t Umbra_KDRankLUT_lookup(int32_t index) const;
};

int32_t RankTable::Umbra_KDRankLUT_lookup(int32_t index) const
{
    int32_t result = 0;
    if (index & 0xffff0000)
        result = entries[(index >> 16) - 1];
    if (index & 0xff00)
    {
        int32_t offset = (index >> 8) - (index >> 16) - 1;
        uint32_t shift = (offset & 1) << 4;
        uint32_t value = entries[static_cast<int32_t>((layout >> 16) + (offset >> 1))];
        result += (static_cast<uint8_t>(value >> (shift + 8)) << 8) | static_cast<uint8_t>(value >> shift);
    }
    if (index & 0xf0)
    {
        int32_t offset = (index >> 4) - (index >> 8) - 1;
        uint32_t start = layout >> 16;
        int32_t base = start + (((layout >> 8) - start + 1) >> 1);
        uint32_t value = entries[(offset >> 2) + base];
        uint32_t shift = (offset & 3) << 3;
        result += static_cast<uint8_t>(value >> shift);
    }
    return result;
}
