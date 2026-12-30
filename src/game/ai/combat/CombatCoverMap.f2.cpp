// Functions of game/ai/combat/CombatCoverMap in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <float.h>
#include <math.h>
#include "BSPointerHandle.h"
#include <new>
#include <string.h>
#include "Actor.h"
#include "types/CombatCoverEdge.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSNavmeshTriHandle.h"
#include "types/BSNavmeshEdgeHandle.h"
#include "types/CombatCoverEdgeSegment.h"
#include "types/CombatCoverSegment.h"
#include "types/CombatCoverReservation.h"

// @f4 0x141003ba0  game/ai/combat/CombatCoverMap.cpp:43
struct TargetStruct
{
    uint8_t unk00[8];
    float min;
    float max;
};

extern "C" bool CombatCoverSegment_CheckOffset(TargetStruct* self, float value)
{
    if (value >= self->min && value <= self->max)
    {
        return true;
    }
    return false;
}

// @f4 0x141003bc0  game/ai/combat/CombatCoverMap.cpp:52
// src: PC_PDB_2019 0x141003bc0

class Range
{
public:
    char cPad[8];
    float fMin;              // 0x8
    float fMax;              // 0xC

    bool Contains(float afStart, float afWidth);
};

bool Range::Contains(float afStart, float afWidth)
{
    float fEnd = afWidth * 0.5f - 0.0001f;

    if (afStart - fEnd < this->fMin || afStart + fEnd > this->fMax)
        return false;

    return true;
}

// @f4 0x141003d30  game/ai/combat/CombatCoverMap.cpp:134
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_CombatCoverReservation_FindCoverReservations {
extern const float real_3f800000;
extern const float real_38d1b717;
#define NIPOINT3OPS_SPECIAL_MEMBERS

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    bool empty() const { return size == 0; }
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer()
    {
        return (uiCapacity & 0x80000000u) ? aLocalBuffer : pData;
    }
    unsigned int uiCapacity;
    unsigned int uiPad;
    union
    {
        void* pData;
        char aLocalBuffer[N];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
public:
    void Clear()
    {
        if (this->QBuffer())
            this->size = 0;
    }
};

class CombatCoverData
{
public:
    unsigned int uiType;
    unsigned short usPad;
    short sFlags;

    __forceinline bool TestFlag(unsigned int auiBit) const
    {
        return (bool)(((unsigned int)(int)sFlags >> auiBit) & 1);
    }
};

class CombatCoverEdgeSegment : public CombatCoverData
{
public:
    float fOffsetArray[2];
    float fLOSOffsetArray[2];
};


class CombatCoverLocation;

class CombatCoverSegment
{
public:
    CombatCoverLocation* pCoverLocation;
    float fOffsetArray[2];
};

class CombatCoverSearchData
{
public:
    unsigned int hActor;
    unsigned int uiFlags;
    unsigned char pad08[0x10];
    float fNavmeshRadius;
    unsigned char pad1C[0x20];
    NiPoint3 ThreatLocation;
    unsigned char pad48[0x78 - 0x48];

    __forceinline bool TestSearchFlag(unsigned int auiBit) const
    {
        return (bool)((uiFlags >> auiBit) & 1);
    }
    bool CheckUseEdges(const CombatCoverData& arData) const;
    bool CheckUseEdgeMiddle(const CombatCoverData& arData) const;
    float GetEdgeOffset(const CombatCoverEdgeSegment& arSegment, unsigned int auiEdge) const;
};

class CombatCoverSearch
{
public:
    unsigned char pad00[0x10];
    CombatCoverSearchData SearchData;
    unsigned char pad88[0x168 - 0x88];
    float fCurrentCoverOffset;
};

class CombatCoverUtilities
{
public:
    static float CalculateReservationWidth(float afWidth);
};

unsigned int CalculateCoverDirection(const CombatCoverEdge& arCoverEdge, const CombatCoverSearchData& arSearchData, float afOffset);
void AddCoverOffset(BSTSmallArray<float, 32>& arOffsetArray, float afOffset, unsigned int auiDirection, bool abEdge);

static __forceinline unsigned int CalculateCoverDirectionInline(const CombatCoverEdge& arCoverEdge, const CombatCoverSearchData& arSearchData, float afOffset)
{
    NiPoint3 kPos = arCoverEdge.VertexArray[0] + arCoverEdge.EdgeVector * afOffset;
    NiPoint3 kDiff = arSearchData.ThreatLocation - kPos;
    return kDiff.Dot(arCoverEdge.EdgeVector) >= 0.0f ? 1u : 0u;
}

static __forceinline float FloorFloat(float afVal)
{
    float f = (float)(int)afVal;
    if (afVal - f < 0.0f)
        f -= real_3f800000;
    return f;
}

static __forceinline float CeilFloat(float afVal)
{
    float f = (float)(int)afVal;
    return (f - afVal < 0.0f) ? (f + real_3f800000) : f;
}

static __forceinline float ClampFloat(float afVal, float afMin, float afMax)
{
    if (afVal > afMax)
        return afMax;
    if (afVal < afMin)
        return afMin;
    return afVal;
}

class CombatCoverReservation
{
public:
    CombatCoverEdge CoverEdge;
    BSTArray<CombatCoverSegment, BSTArrayHeapAllocator> SegmentArray;

    bool FindCoverReservations(const CombatCoverEdge& arCoverEdge,
                               const CombatCoverEdgeSegment& arCoverEdgeSegment,
                               const CombatCoverSearch* apCoverSearch,
                               BSTSmallArray<float, 32>& arOffsetArray) const;
protected:
    bool CheckOffset(float afOffset, float afWidth) const;
    bool FindClosestFreeSegment(const CombatCoverSegment& arCoverSegment, float afWidth, float afOffset,
                                CombatCoverSegment& arClosestSegment) const;
};

// src: PC_PDB_2019 0x141003d30
bool CombatCoverReservation::FindCoverReservations(const CombatCoverEdge& arCoverEdge,
                                                   const CombatCoverEdgeSegment& arCoverEdgeSegment,
                                                   const CombatCoverSearch* apCoverSearch,
                                                   BSTSmallArray<float, 32>& arOffsetArray) const
{
    arOffsetArray.Clear();

    const CombatCoverSearchData& rSearchData = apCoverSearch->SearchData;
    float fWidth;
    if (arCoverEdgeSegment.TestFlag(2))
        fWidth = arCoverEdgeSegment.fOffsetArray[1] - arCoverEdgeSegment.fOffsetArray[0];
    else
        fWidth = rSearchData.fNavmeshRadius * 2.0f;
    float fReservationWidth = CombatCoverUtilities::CalculateReservationWidth(fWidth);

    if (rSearchData.CheckUseEdges(arCoverEdgeSegment))
    {
        float fOffset0 = rSearchData.GetEdgeOffset(arCoverEdgeSegment, 0);
        if (arCoverEdgeSegment.TestFlag(0) && CheckOffset(fOffset0, fReservationWidth))
            AddCoverOffset(arOffsetArray, fOffset0, 0, true);

        float fOffset1 = rSearchData.GetEdgeOffset(arCoverEdgeSegment, 1);
        if (arCoverEdgeSegment.TestFlag(1) && CheckOffset(fOffset1, fReservationWidth))
            AddCoverOffset(arOffsetArray, fOffset1, 1, true);
    }

    if (rSearchData.CheckUseEdgeMiddle(arCoverEdgeSegment))
    {
        float fLength = arCoverEdgeSegment.fOffsetArray[1] - arCoverEdgeSegment.fOffsetArray[0];
        float fCount = FloorFloat(fLength / fReservationWidth);
        if (fCount <= real_3f800000)
            fCount = real_3f800000;
        float fStep = fLength / fCount;
        float fHalfStep = fStep * 0.5f;

        CombatCoverSegment coverSegment;
        coverSegment.pCoverLocation = 0;
        coverSegment.fOffsetArray[0] = arCoverEdgeSegment.fOffsetArray[0];
        coverSegment.fOffsetArray[1] = arCoverEdgeSegment.fOffsetArray[1];

        float fDesired = apCoverSearch->fCurrentCoverOffset;
        if (!rSearchData.TestSearchFlag(9))
        {
            if (fDesired >= 0.0f)
                fDesired = ClampFloat(fDesired, arCoverEdgeSegment.fOffsetArray[0], arCoverEdgeSegment.fOffsetArray[1]);
            else
                fDesired = (arCoverEdgeSegment.fOffsetArray[0] + arCoverEdgeSegment.fOffsetArray[1]) * 0.5f;

            float fMaxStart = fLength - fStep;
            float fScaled = ((fDesired - arCoverEdgeSegment.fOffsetArray[0]) - fHalfStep) / fStep;
            int iIdx = (int)fScaled;
            iIdx += (int)(fScaled - (float)iIdx >= 0.5f);
            float fOffset = (float)iIdx * fStep;
            if (fOffset >= fMaxStart)
                fOffset = fMaxStart;
            fOffset = (fOffset + fHalfStep) + arCoverEdgeSegment.fOffsetArray[0];

            if (SegmentArray.empty())
            {
                fOffset = ClampFloat(fOffset, arCoverEdgeSegment.fOffsetArray[0], arCoverEdgeSegment.fOffsetArray[1]);
                unsigned int uiDir = CalculateCoverDirectionInline(arCoverEdge, rSearchData, fOffset);
                AddCoverOffset(arOffsetArray, fOffset, uiDir, false);
            }
            else { CombatCoverSegment closestSegment; if (FindClosestFreeSegment(coverSegment, fReservationWidth, fOffset, closestSegment))
            {
                fOffset = ClampFloat(fOffset, closestSegment.fOffsetArray[0], closestSegment.fOffsetArray[1]);
                unsigned int uiDir = CalculateCoverDirection(arCoverEdge, rSearchData, fOffset);
                AddCoverOffset(arOffsetArray, fOffset, uiDir, false);
            } }
        }
        else
        {
            float fBase = (arCoverEdgeSegment.fOffsetArray[0] + fStep) - real_38d1b717;
            float fInvStep = real_3f800000 / fStep;
            int iStart = (int)CeilFloat((arCoverEdgeSegment.fOffsetArray[0] - fBase) * fInvStep);
            int iEnd = (int)FloorFloat((arCoverEdgeSegment.fOffsetArray[1] - fBase) * fInvStep);
            float fLastOffset = -FLT_MAX;
            for (int i = iStart; i <= iEnd; ++i)
            {
                float fOffset = ((float)i * fStep + fHalfStep) + arCoverEdgeSegment.fOffsetArray[0];
                if (SegmentArray.empty())
                {
                    unsigned int uiDir = CalculateCoverDirectionInline(arCoverEdge, rSearchData, fOffset);
                    AddCoverOffset(arOffsetArray, fOffset, uiDir, false);
                }
                else { CombatCoverSegment closestSegment; if (FindClosestFreeSegment(coverSegment, fReservationWidth, fOffset, closestSegment))
                {
                    fOffset = ClampFloat(fOffset, closestSegment.fOffsetArray[0], closestSegment.fOffsetArray[1]);
                    if (fabsf(fOffset - fLastOffset) > real_38d1b717)
                    {
                        unsigned int uiDir = CalculateCoverDirectionInline(arCoverEdge, rSearchData, fOffset);
                        AddCoverOffset(arOffsetArray, fOffset, uiDir, false);
                        fLastOffset = fOffset;
                    }
                } }
            }
        }
    }

    return arOffsetArray.GetSize() > 0;
}
}   // namespace ns_CombatCoverReservation_FindCoverReservations
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x141004a40  game/ai/combat/CombatCoverMap.cpp:341
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_CombatCoverReservation_ReserveCoverSegment {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x141004a40 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member, enumeration and layout names of the stand-in types; gaps named by offset)

class CombatObject;




// src: PDB 1.10.155 (enumeration)
enum ACTOR_STANCE
{
    STANCE_NORMAL = 0,
    STANCE_SNEAKING = 1,
    STANCE_COVER_VERY_LOW = 2,
    STANCE_COVER_LOW = 3,
    STANCE_COVER_MID = 4,
    STANCE_COVER_HIGH = 5,
    STANCE_COUNT = 6
};

// src: PDB 1.10.155 (enumeration)
enum COVER_TYPE
{
    COVER_NONE = 0,
    COVER_LEDGE = 1,
    COVER_CROUCH = 2,
    COVER_VERY_LOW = 3,
    COVER_LOW = 4,
    COVER_MID = 5,
    COVER_HIGH = 6,
    COVER_TYPE_COUNT = 7,
    COVER_TYPE_MASK = 0xffffff,
    COVER_PARTIAL = 2,
    COVER_NARROW = 3,
    COVER_FULL = 4,
    COVER_DIRECTION_LEFT = 0x40000000,
    COVER_DIRECTION_RIGHT = -2147483647 - 1,
    COVER_DIRECTION_MASK = -1073741824
};

// src: PDB 1.10.155 (class template, member)
template <class T0>
class CombatFlagsT
{
public:
    T0 Flags;
};

// src: PDB 1.10.155 (members at their offsets, the size, 0x8)
class CombatCoverData
{
public:
    COVER_TYPE eCoverType;                    // 00
    unsigned char ucMinCoverHeight;           // 04
    unsigned char ucMaxCoverHeight;           // 05
    CombatFlagsT<short> Flags;                // 06
};


class CombatCoverLocation;

// src: PDB 1.10.155 (the constructors, parameter names, members at their offsets, the size, 0x10)
class CombatCoverSegment
{
public:
    CombatCoverSegment(float afStart, float afEnd)
    {
        pCoverLocation = 0;
        fStart = afStart;
        fEnd = afEnd;
    }
    CombatCoverSegment();
    void SetData(float afStart, float afEnd, CombatCoverLocation* apCoverLocation)
    {
        fStart = afStart;
        pCoverLocation = apCoverLocation;
        fEnd = afEnd;
    }

    CombatCoverLocation* pCoverLocation;      // 00
    float fStart;                             // 08
    float fEnd;                               // 0c
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: operator[], InsertUninitialized and Insert with their parameters)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int aiIndex) { return static_cast<T*>(this->QBuffer())[aiIndex]; }

    bool InsertUninitialized(unsigned int aiIndex)
    {
        return BSTArrayBase::InsertUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QBuffer(), this->QAllocSize(), aiIndex, sizeof(T));
    }

    bool Insert(unsigned int aiIndex, T&& amValue)
    {
        bool bResult = InsertUninitialized(aiIndex);
        if (bResult)
            new (&(*this)[aiIndex]) T(static_cast<T&&>(amValue));
        return bResult;
    }
};

// src: PDB 1.10.155 (base, members at their offsets, the size, 0xc0)
class CombatCoverLocation
{
public:
    float QCoverOffset() const { return fCoverOffset; }

    unsigned char unknown000[0x10];
    CombatCoverEdge CoverEdge;                // 10
    CombatCoverEdgeSegment CoverEdgeSegment;  // 68
    NiPoint3 CoverLocation;                   // 80
    NiPoint3 AttackLocation;                  // 8c
    NiPoint3 ThreatLocation;                  // 98
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor; // a4
    ACTOR_STANCE eActorStance;                // a8
    CombatFlagsT<int> Flags;                  // ac
    float fCoverOffset;                       // b0
    float fAttackOffset;                      // b4
    unsigned char ucMinHeight;                // b8
    unsigned char ucMaxHeight;                // b9
};

// src: PDB 1.10.155 (members at their offsets, the size, 0x70)
class CombatCoverReservation
{
protected:
    void ReserveCoverSegment(CombatCoverLocation* apCoverLocation, unsigned int auiSegment, float afWidth);

public:

    CombatCoverEdge CoverEdge;                                      // 00
    BSTArray<CombatCoverSegment, BSTArrayHeapAllocator> SegmentArray; // 58
};

// src: PC_PDB_2019 0x141004a40
void CombatCoverReservation::ReserveCoverSegment(CombatCoverLocation* apCoverLocation, unsigned int auiSegment, float afWidth)
{
    const float fOldStart = SegmentArray[auiSegment].fStart;
    const float fOldEnd = SegmentArray[auiSegment].fEnd;
    const float fHalfWidth = afWidth * 0.5f;
    SegmentArray[auiSegment].SetData(apCoverLocation->QCoverOffset() - fHalfWidth, apCoverLocation->QCoverOffset() + fHalfWidth, apCoverLocation);
    if (fabsf(apCoverLocation->fCoverOffset + fHalfWidth - fOldEnd) > 0.1f)
        SegmentArray.Insert(auiSegment + 1, CombatCoverSegment(apCoverLocation->fCoverOffset + fHalfWidth, fOldEnd));
    if (fabsf(apCoverLocation->fCoverOffset - fHalfWidth - fOldStart) > 0.1f)
        SegmentArray.Insert(auiSegment, CombatCoverSegment(fOldStart, apCoverLocation->fCoverOffset - fHalfWidth));
}
}   // namespace ns_CombatCoverReservation_ReserveCoverSegment
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")

// @f4 0x141004ca0  game/ai/combat/CombatCoverMap.cpp:411
namespace ns_CombatCoverReservation_FindClosestFreeSegment {
class CombatCoverLocation;



class CombatCoverSegment {
public:
    CombatCoverSegment(CombatCoverLocation* apCoverLocation, float afStart, float afEnd)
        : pCoverLocation(apCoverLocation), fStart(afStart), fEnd(afEnd) {}

    CombatCoverLocation* pCoverLocation;
    float fStart;
    float fEnd;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t uiIndex) const { return static_cast<const T*>(this->data)[uiIndex]; }
};

class CombatCoverReservation {
public:
    CombatCoverEdge CoverEdge;
    BSTArray<CombatCoverSegment, BSTArrayHeapAllocator> SegmentArray;

protected:
    bool FindClosestFreeSegment(const CombatCoverSegment& arSegment, float afWidth, float afCoverOffset,
                                CombatCoverSegment& arClosestSegment) const;
};

// src: PC_PDB_2019 0x141004ca0
bool CombatCoverReservation::FindClosestFreeSegment(const CombatCoverSegment& arSegment, float afWidth,
                                                    float afCoverOffset, CombatCoverSegment& arClosestSegment) const
{
    bool bFound = false;
    float fBestDistance = FLT_MAX;
    for (uint32_t i = 0; i < SegmentArray.size; ++i) {
        const CombatCoverSegment& rSegment = SegmentArray[i];
        if (rSegment.pCoverLocation == 0 && rSegment.fEnd - rSegment.fStart >= afWidth) {
            float fDistance = 0.0f;
            if (afCoverOffset > rSegment.fEnd) {
                fDistance = afCoverOffset - rSegment.fEnd;
            } else if (afCoverOffset < rSegment.fStart) {
                fDistance = rSegment.fStart - afCoverOffset;
            }
            if (fDistance < fBestDistance) {
                float fHalfWidth = afWidth * 0.5f;
                float fMinStart = rSegment.fStart + fHalfWidth;
                float fStart = arSegment.fStart > fMinStart ? arSegment.fStart : fMinStart;
                float fMaxEnd = rSegment.fEnd - fHalfWidth;
                float fEnd = arSegment.fEnd < fMaxEnd ? arSegment.fEnd : fMaxEnd;
                if (fStart < fEnd) {
                    arClosestSegment = CombatCoverSegment(0, fStart, fEnd);
                    bFound = true;
                    fBestDistance = fDistance;
                    if (fDistance == 0.0f) {
                        break;
                    }
                }
            }
        }
    }
    return bFound;
}
}   // namespace ns_CombatCoverReservation_FindClosestFreeSegment

// @f4 0x141004de0  game/ai/combat/CombatCoverMap.cpp:450
struct CombatCoverLocation;



extern "C" float real_3f000000;

// src: PC_PDB_2019 0x141004de0
bool CombatCoverReservation::FindSegmentIntersection(const CombatCoverSegment& arSegment1,
                                                     const CombatCoverSegment& arSegment2,
                                                     float afWidth,
                                                     CombatCoverSegment& arIntersectionSegment) const
{
    afWidth *= real_3f000000;
    float start = arSegment1.fStart;
    float lower = afWidth + arSegment2.fStart;
    if (!(start > lower))
        start = lower;
    float end = arSegment1.fEnd;
    float upper = arSegment2.fEnd - afWidth;
    if (!(end < upper))
        end = upper;
    if (!(start >= end))
    {
        CombatCoverSegment segment;
        segment.pCoverLocation = nullptr;
        segment.fStart = start;
        segment.fEnd = end;
        memcpy(&arIntersectionSegment, &segment, sizeof(CombatCoverSegment));
        return true;
    }
    else
    {
        return false;
    }
}
