// Functions of game/ai/combat/CombatCoverUtilities in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "shared/CombatCoverEdgeLocation.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSNavmeshTriHandle.h"
#include "types/BSNavmeshEdgeHandle.h"
#include "types/CombatCoverEdge.h"

// @f4 0x14100e6e0  game/ai/combat/CombatCoverUtilities.cpp:1413
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS

class CombatCoverMap;
class CombatCoverSearch;




enum COVER_TYPE : int
{
    COVER_NONE = 0
};

// src: PDB 1.10.155
class CombatCoverData
{
public:
    COVER_TYPE eCoverType;
    unsigned char ucMinCoverHeight;
    unsigned char ucMaxCoverHeight;
    unsigned short Flags;
};

// src: PDB 1.10.155
class CombatCoverEdgeSegment : public CombatCoverData
{
public:
    float fOffsetArray[2];
    float fLOSOffsetArray[2];
};

// src: PDB 1.10.155
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }
    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;

    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

template <int Size>
class BSTSmallArrayHeapAllocator;

// src: PDB 1.10.155
template <>
class BSTSmallArrayHeapAllocator<128>
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char BufferSpaceExtension[136];
    } ExtendedBuffer;
};

template <class T, int Count>
class BSTSmallArray;

// src: PDB 1.10.155
template <>
class BSTSmallArray<float, 32> : public BSTArray<float, BSTSmallArrayHeapAllocator<128> >
{
public:
    ~BSTSmallArray()
    {
        if (ExtendedBuffer.Core.uiUsingInternalBuffer || ExtendedBuffer.Core.Buffer.pExternal)
        {
            ExtendedBuffer.Core.Deallocate();
            size = 0;
        }
    }

    float* data()
    {
        return ExtendedBuffer.Core.uiUsingInternalBuffer
            ? reinterpret_cast<float*>(ExtendedBuffer.Core.Buffer.InternalA)
            : reinterpret_cast<float*>(ExtendedBuffer.Core.Buffer.pExternal);
    }

    float* begin()
    {
        float* first;
        if (size == 0)
            first = nullptr;
        else
            first = data();
        return first;
    }

    float* end()
    {
        float* last;
        if (size == 0)
            last = nullptr;
        else
            last = data() + size;
        return last;
    }
};

class CombatCoverMap
{
public:
    bool FindCoverReservations(const CombatCoverEdge& arCoverEdge, const CombatCoverEdgeSegment& arCoverEdgeSegment, const CombatCoverSearch* apCoverSearch, BSTSmallArray<float, 32>& arCoverOffsetArray) const;
};

class CombatCoverSearch
{
public:
    bool CheckCoverLocationKey(unsigned __int64 auiLocationKey) const;
    const CombatCoverEdgeLocation& AddCoverEdgeLocation(const CombatCoverEdge& arCoverEdge, const CombatCoverEdgeSegment& arCoverEdgeSegment, float afCoverOffset);
    void AddCoverLocationKey(unsigned __int64 auiLocationKey);
};

extern CombatCoverMap* BSTSingletonSDMBase_pinstanceS_CombatCoverMap;   // CombatCoverMap::pinstanceS
extern unsigned int uioffset_CombatCoverUtilities_2;      // CombatCoverUtilities::GetCoverOffsetDirection uioffset
extern unsigned int S28_CombatCoverUtilities;      // CombatCoverUtilities::GetCoverOffsetDirection $S28 guard

// Q14: explicit guard check against S28_CombatCoverUtilities/uioffset_CombatCoverUtilities_2 because the shared symbol map does not bind
// CombatCoverUtilities::GetCoverOffsetDirection's function-local static uioffset or its init guard.
static inline unsigned int GetCoverOffsetDirectionInline(float afCoverOffset)
{
    if ((S28_CombatCoverUtilities & 1) == 0)
    {
        S28_CombatCoverUtilities |= 1;
        uioffset_CombatCoverUtilities_2 = 0;
    }
    return reinterpret_cast<const unsigned char*>(&afCoverOffset)[uioffset_CombatCoverUtilities_2] & 1u;
}

static inline unsigned __int64 BuildCoverLocationKey(unsigned int auiCoverKey, COVER_TYPE aeCoverType, float afCoverOffset)
{
    unsigned int uiDirection = GetCoverOffsetDirectionInline(afCoverOffset);
    return static_cast<int>(aeCoverType)
        | ((uiDirection
            | ((static_cast<unsigned short>(static_cast<unsigned int>(afCoverOffset))
                | (static_cast<unsigned __int64>(auiCoverKey) << 16)) << 8)) << 8);
}

class CombatCoverUtilities
{
protected:
    static bool CheckCoverEdgeSegment(const CombatCoverEdge& arCoverEdge, const CombatCoverEdgeSegment& arCoverEdgeSegment, CombatCoverSearch* apCoverSearch);
};

// src: PC_PDB_2019 0x14100e6e0
bool CombatCoverUtilities::CheckCoverEdgeSegment(const CombatCoverEdge& arCoverEdge, const CombatCoverEdgeSegment& arCoverEdgeSegment, CombatCoverSearch* apCoverSearch)
{
    int result = 0;
    BSTSmallArray<float, 32> coverOffsetArray;
    if (!BSTSingletonSDMBase_pinstanceS_CombatCoverMap->FindCoverReservations(arCoverEdge, arCoverEdgeSegment, apCoverSearch, coverOffsetArray))
    {
        result = 7;
    }
    else
    {
        // Q14: __restrict pointers state non-aliasing against uioffset_CombatCoverUtilities_2/S28_CombatCoverUtilities so the loads of
        // uiCoverKey and eCoverType sink past the local-static guard while keeping the game's register ranking.
        const CombatCoverEdge* __restrict pEdge = &arCoverEdge;
        const CombatCoverEdgeSegment* __restrict pSeg = &arCoverEdgeSegment;
        float* pItr = coverOffsetArray.begin();
        float* pEnd = coverOffsetArray.end();
        if (pItr != pEnd)
        {
            do
            {
                float fCoverOffset = *pItr;
                unsigned __int64 uiLocationKey = BuildCoverLocationKey(pEdge->uiCoverKey, pSeg->eCoverType, fCoverOffset);
                if (!apCoverSearch->CheckCoverLocationKey(uiLocationKey))
                {
                    apCoverSearch->AddCoverEdgeLocation(*pEdge, *pSeg, fCoverOffset);
                    apCoverSearch->AddCoverLocationKey(uiLocationKey);
                    result = 0x15;
                }
                ++pItr;
            } while (pItr != pEnd);
        }
    }
    return result == 0x15;
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
