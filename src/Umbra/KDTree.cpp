// Functions of Umbra/KDTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include <stdint.h>
#include <stdlib.h>
#include "NiPoint3.h"
#include <float.h>

// @f4 0x1428a4040
int32_t Umbra_KDTree_getLUTSize(int32_t value);

// Words needed for the value: Umbra_KDTree_getLUTSize's count / 4 plus the bit words for value*2 bits.
int32_t Umbra_KDTree_getDataDwords(int32_t value)
{
    return (Umbra_KDTree_getLUTSize(value) >> 2) + ((value * 2 + 31) >> 5);
}

// @f4 0x1428a42c0
// Number of 32-bit words needed for value*2 bits, rounded up.
int32_t Umbra_KDTree_getNodeArraySize(int32_t value)
{
    return (value * 2 + 31) >> 5;
}

// @f4 0x1428e20b0
struct Options {
  void *object;
  uint32_t value;
};

void Umbra_KDRankLUT_construct(Options *options);

void Umbra_KDTree_buildLut(void *object, void *source, uint32_t value) {
  Options options;
  options.object = object;
  options.value = value;
  Umbra_KDRankLUT_construct(&options);
}

// @f4 0x1428e28f0
namespace Umbra
{
class KDTree
{
 public:
    static int getLUTSize(int numNodes);
};

// src: PDB 1.10.155 0x1428e28f0 (Umbra::KDTree::getLUTSize)
int KDTree::getLUTSize(int numNodes)
{
    unsigned int n = (unsigned int)numNodes;
    unsigned int level16 = n >> 16;
    unsigned int level8 = n >> 8;
    unsigned int level4 = n >> 4;
    return (int)((level16 + ((level8 - level16 + 1) >> 1) + ((level4 - level8 + 3) >> 2)) * sizeof(unsigned int));
}
}

// @f4 0x1428e2920
namespace ns_Umbra_KDTree_getLeftChildIdx {
struct Local {
    uint64_t unk00;
    uint32_t count;
};

struct Source {
    uint32_t count;
    uint32_t unk04;
    uint32_t* words;
    uint64_t unk10;
};

uint32_t Umbra_KDRankLUT_lookup(Local* local, uint32_t index);

uint32_t Umbra_KDTree_getLeftChildIdx(Source* source, uint32_t index)
{
    uint64_t unk10 = source->unk10;
    uint32_t i = index + 1;
    uint32_t* words = source->words;
    Local local;
    local.unk00 = unk10;
    uint32_t count = source->count;
    local.count = count;

    uint32_t doubled = i * 2;
    uint32_t low = i & 0xf;
    uint32_t mask = (1u << (low * 2)) - 1;
    int64_t wordIndex = (int64_t)(int)doubled >> 5;
    uint32_t bits = words[wordIndex] & mask;

    uint32_t packed = bits;
    packed &= (packed >> 1) & 0x55555555u;
    packed = (packed & 0x33333333u) + ((packed >> 2) & 0x33333333u);
    packed = (packed + (packed >> 4)) & 0x0f0f0f0fu;
    packed = packed + (packed >> 8);

    uint32_t base = Umbra_KDRankLUT_lookup(&local, i);
    uint32_t sum = packed + (packed >> 16);
    uint32_t used = sum & 0xff;
    uint32_t result = base + (low - used);
    return result * 2 - 1;
}
}   // namespace ns_Umbra_KDTree_getLeftChildIdx

// @f4 0x1428e2f90
namespace ns_Umbra_KDTree_getRightChildIdx {
// The rank bit-vector context.  src: reasoned name
struct RankContext
{
    void* m_pBits;       // 0x00
    uint32_t m_uiCount;  // 0x08
};

// The 2-bit tag table.  src: reasoned name
struct TagTable
{
    uint32_t m_uiCount;   // 0x00
    uint32_t m_uiPad04;   // 0x04
    uint32_t* m_pTags;    // 0x08
    void* m_pBits;        // 0x10
};

// Counts the full 2-bit tags before the given position.  src: reasoned name
extern "C" int32_t Umbra_KDRankLUT_lookup(RankContext* pContext, int32_t iIndex);

// Counts the full 2-bit tags in a word.  src: reasoned name
inline uint32_t CountFullTags(uint32_t uiValue)
{
    uiValue &= (uiValue >> 1) & 0x55555555u;
    uiValue = (uiValue & 0x33333333u) + ((uiValue >> 2) & 0x33333333u);
    uiValue = (uiValue + (uiValue >> 4)) & 0x0F0F0F0Fu;
    uiValue = uiValue + (uiValue >> 8);
    uiValue = uiValue + (uiValue >> 16);
    return uiValue;
}

// Maps a table index to its compacted slot.  src: reasoned name
int32_t Umbra_KDTree_getRightChildIdx(TagTable* self, int32_t iIndex)
{
    RankContext kContext;
    kContext.m_pBits = self->m_pBits;
    kContext.m_uiCount = self->m_uiCount;

    int32_t i = iIndex + 1;
    uint32_t uiMask = 1u << ((i & 0xf) * 2);
    uint32_t uiTags = self->m_pTags[(i * 2) >> 5] & (uiMask - 1);
    uint32_t uiFull = CountFullTags(uiTags);

    int32_t iRank = Umbra_KDRankLUT_lookup(&kContext, i);
    return (iRank + ((i & 0xf) - (int32_t)(uiFull & 0xFF))) * 2;
}
}   // namespace ns_Umbra_KDTree_getRightChildIdx

// @f4 0x1428e3630
namespace ns_Umbra_KDTree_rank {
struct Descriptor
{
    uint32_t count;
    uint32_t m_imageHeight;
    uint32_t* words;
    void* aux;
};

struct Local
{
    void* aux;
    uint32_t count;
    uint32_t unk0c;
};

uint32_t Umbra_KDRankLUT_lookup(Local* local, int32_t index);

uint32_t Umbra_KDTree_rank(Descriptor* descriptor, int32_t arg)
{
    Local local;
    local.aux = descriptor->aux;
    int32_t index = arg + 1;
    uint32_t* words = descriptor->words;
    local.count = descriptor->count;
    int32_t bitPos = index & 0xf;

    uint32_t x = words[((int64_t)(2 * index)) >> 5] & ((1u << (2 * bitPos)) - 1u);
    x &= (x >> 1) & 0x55555555u;
    x = (x & 0x33333333u) + ((x >> 2) & 0x33333333u);
    x = (x + (x >> 4)) & 0x0f0f0f0fu;
    x += x >> 8;
    uint32_t base = Umbra_KDRankLUT_lookup(&local, index);
    uint32_t setBits = (x + (x >> 16)) & 0xffu;
    return base + ((uint32_t)bitPos - setBits);
}
}   // namespace ns_Umbra_KDTree_rank

// @f4 0x1428ecb10
int32_t Umbra_KDTree_rank(void* object);

// value minus what Umbra_KDTree_rank returns for the object.
int32_t Umbra_KDTree_getLeafIdx(void* object, int32_t value)
{
    return value - Umbra_KDTree_rank(object);
}
