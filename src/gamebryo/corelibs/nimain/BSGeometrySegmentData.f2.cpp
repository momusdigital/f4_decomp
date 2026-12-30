// Functions of gamebryo/corelibs/nimain/BSGeometrySegmentData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <math.h>
#include <float.h>
#include <cmath>
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/ScrapHeap.h"

// @f4 0x141b9dd10  gamebryo/corelibs/nimain/BSGeometrySegmentData.cpp:519
// src: PC_PDB_2019 0x141b9dd10
extern float real_7f7fffff;
struct BSGeometrySegmentSharedData {
    unsigned int uiRefCount; unsigned int unk04; unsigned int unk08; unsigned int unk0c; unsigned int unk10; unsigned int unk14;
    unsigned int* piSegmentStarts; // +0x18
    float* pfCutOffsets;           // +0x20
    volatile long refCount;
};
struct Segment { unsigned int a0; unsigned int a1; unsigned int a2; unsigned int uiNumSubSegments; unsigned int a4; };
class BSGeometrySegmentData {
public:
    virtual ~BSGeometrySegmentData();
    char pad[8];
    BSGeometrySegmentSharedData* spSharedData; // +0x10
    Segment* pSegments;              // +0x18
    void* pSegmentDrawData;                    // +0x20
    unsigned int uiNumDraws;                   // +0x28
    unsigned int uiNumSegments;                // +0x2c
    unsigned int uiTotalNumSegments;           // +0x30
    unsigned int uiTotalNumPrimitives;         // +0x34
    unsigned int uiSegToZeroMap;               // +0x38
    unsigned int FindFirstEmptyCutOffsetEntry(unsigned int auiSegmentIndex, unsigned int auiSubsegmentIndex);
};
unsigned int BSGeometrySegmentData::FindFirstEmptyCutOffsetEntry(unsigned int auiSegmentIndex, unsigned int auiSubsegmentIndex)
{
    unsigned int seg = auiSegmentIndex;
    if (seg == uiSegToZeroMap) seg = 0;
    unsigned int entry = 0xFFFFFFFF;
    if (seg < uiNumSegments) {
        if (spSharedData) {
            unsigned int start = spSharedData->piSegmentStarts[seg];
            if (auiSubsegmentIndex == 0xFF) entry = start;
            else if (pSegments[start].uiNumSubSegments > auiSubsegmentIndex) entry = start + auiSubsegmentIndex + 1;
        } else if (auiSubsegmentIndex == 0xFF) entry = seg;
    }
    size_t idx = entry;
    float* p = (float*)((char*)spSharedData->pfCutOffsets + (idx * 5 + 1) * 8);
    for (unsigned int i = 0; i < 8; i++) {
        if (real_7f7fffff == p[i]) return i;
    }
    return 0xFFFFFFFF;
}

// @f4 0x141b9f180  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_lambda_b81da4bb {
namespace BSContainer { enum ForEachResult { Stop, Continue }; }

template<unsigned Alignment>
struct BSTObjectArenaScrapAlignAlloc : BSTObjectArenaScrapAllocBase {};

template<class T, class Alloc, unsigned N>
class BSTObjectArena : public Alloc {
    struct Page {
        T items[N]; // Objects held by this page.
        Page* pNext;
    };
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned Size;
public:
    template<class F> BSContainer::ForEachResult ForEach(const F& aFunctor) const;
};

namespace BSStringPool { class Entry; }
class BSGeometrySegmentSharedData : public BSIntrusiveRefCounted {
public:
    struct PerSegmentSharedData {
        unsigned userIndex;
        unsigned uiUnknown04; // meaning unknown
        float cutOffsets[8]; // Candidate cut positions.
    };
    BSFixedString SSFFileName;
    unsigned uiNumSegments;
    unsigned uiTotalNumSegments;
    unsigned* pSegmentStarts;
    PerSegmentSharedData* pPerSegmentSharedData;
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
    T* pPtr;
public:
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
};

// Segment and draw field names inferred from their readers and writers.
class BSGeometrySegmentData : public NiObject {
public:
    struct Segment {
        unsigned startIndex;
        unsigned numPrimitives;
        unsigned parentIndex;
        unsigned numSubSegments;
        unsigned char disableCount;
    };
    struct DrawRange;
    BSTSmartPointer<BSGeometrySegmentSharedData> sharedData;
    Segment* segments;
    DrawRange* draws;
    unsigned drawCount;
    unsigned numSegments;
    unsigned totalNumSegments;
    unsigned totalNumPrimitives;
    unsigned uiUnknown38; // meaning unknown
};

struct lambda_b81da4bb1dc3d543ff31717ba426f6bc {
    const BSGeometrySegmentData* geometry;
    const unsigned& segment;
    const float& target;
    float& bestDistance;
    float& bestOffset;

    BSContainer::ForEachResult operator()(unsigned subSegment) const
    {
        unsigned id = segment == geometry->uiUnknown38 ? 0 : segment;
        unsigned index = ~0u;

        if (id < geometry->numSegments) {
            if (geometry->sharedData) {
                unsigned start = geometry->sharedData->pSegmentStarts[id];
                if (subSegment == 0xff)
                    index = start;
                else if (geometry->segments[start].numSubSegments > subSegment)
                    index = start + 1 + subSegment;
            } else if (subSegment == 0xff) {
                index = id;
            }
        }
        for (int i = 0; i < 8; ++i) {
            float offset = geometry->sharedData->pPerSegmentSharedData[index].cutOffsets[i];
            if (offset != FLT_MAX) {
                float distance = fabs(offset - target);
                if (distance < bestDistance) {
                    bestDistance = distance;
                    bestOffset = offset;
                }
            }
        }
        return BSContainer::Continue;
    }
};

// src: PC_PDB_2019 0x141b9f180
template<class T, class Alloc, unsigned N>
template<class F>
BSContainer::ForEachResult BSTObjectArena<T, Alloc, N>::ForEach(const F& aFunctor) const
{
    Page* page = pHead;
    T* pos = reinterpret_cast<T*>(pCurrHeadPos);
    T* end = page->items + N;
    unsigned remaining = Size;
    while (remaining--) {
        if (aFunctor(*pos) == BSContainer::Stop)
            return BSContainer::Stop;
        if (++pos >= end) {
            page = page->pNext;
            if (page) {
                pos = page->items;
                end = page->items + N;
            }
        }
    }
    return BSContainer::Continue;
}

typedef BSTObjectArena<unsigned, BSTObjectArenaScrapAlignAlloc<16>, 32> IndexArena;
template BSContainer::ForEachResult IndexArena::ForEach(
    const lambda_b81da4bb1dc3d543ff31717ba426f6bc&) const;
}   // namespace ns_BSTObjectArena_ForEach_lambda_b81da4bb

// @f4 0x142aeeb00  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern float real_3f758559;
extern float real_3f800a31;
extern float ISQRT_ADDITIVE_CONSTANT_BSGeometrySegmentData;

// Stores the factor globals' ratio, scaled by the square root of the first.
void init_ISQRT_ADDITIVE_CONSTANT_BSGeometrySegmentData()
{
    float divisor = real_3f758559;
    float factor = real_3f800a31;
    ISQRT_ADDITIVE_CONSTANT_BSGeometrySegmentData = factor / sqrtf(divisor);
}

// @f4 0x142aeeb20  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_BSGeometrySegmentData;

void init_ISQRT_FACTOR_BSGeometrySegmentData()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_BSGeometrySegmentData = result;
}
