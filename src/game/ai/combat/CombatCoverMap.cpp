// Functions of game/ai/combat/CombatCoverMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include <intrin.h>
#include "shared/ArrayCount.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTHashMapTraits.h"
#include "shared/BSTScatterTableTraits.h"
#include "shared/EntryManager.h"
#include "shared/HandleEntry.h"
#include "shared/HandleOwner.h"
#include "shared/HandleRefObject.h"
#include "shared/HashMap.h"
#include "shared/HashMapEntry.h"
#include "shared/InitializedOwner.h"
#include "shared/ManagedObject.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/RemovedEntry.h"
#include "shared/ScatterEntry.h"
#include "shared/BSTArrayIterator.h"
#include "BSTSingletonSDM.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSNavmeshEdgeHandle.h"
#include "types/CombatCoverEdge.h"
#include "types/CombatCoverSearchData.h"
#include "types/BSNavmeshTriHandle.h"
#include "types/CombatCoverSegment.h"
#include "types/CombatCoverReservation.h"
#include "types/ScrapHeap.h"
#include "enums/BSContainer.h"

// @f4 0x141003950  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatCoverMap_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool CombatCoverMap_lambda_3917b636_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_CombatCoverMap_lambda_3917b636_operator_call

// @f4 0x1410039a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatCoverMap_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatCoverMap_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatCoverMap_lambda_4b841932_operator_call

// @f4 0x141003a30  game/ai/combat/CombatPathingRequest.h:70
namespace ns_CombatCoverMap_lambda_a5aa8a6a_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatCoverMap_lambda_a5aa8a6a_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatCoverMap_lambda_a5aa8a6a_operator_call

// @f4 0x141003aa0  game/ai/combat/CombatPathingRequest.h:71
namespace ns_CombatCoverMap_lambda_5e200629_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatCoverMap_lambda_5e200629_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatCoverMap_lambda_5e200629_operator_call

// @f4 0x141003b10  game/ai/combat/CombatPathingRequest.h:72
namespace ns_CombatCoverMap_lambda_e34e79dd_operator_call {
struct ShapeKey;

typedef bool (*PairTest)(ShapeKey* first, ShapeKey* second);

// Pair tests indexed by the two shapes' types.
extern PairTest** CombatMathUtilities_pCheckIntersectionFunctionArray;

// Shape descriptor: type at 2; flags at 3 (bit 7 = test required, bit 0 = expected result).
struct ShapeKey
{
    uint8_t pad00[2];
    uint8_t type;   // 0x02
    uint8_t flags;  // 0x03
};

struct ShapeFilter
{
    ShapeKey* shape;  // 0x00

    int CombatCoverMap_lambda_e34e79dd_operator_call(ShapeKey* other);
};

// Passes unless the other shape requires a pair test whose result differs from the expected one.
int ShapeFilter::CombatCoverMap_lambda_e34e79dd_operator_call(ShapeKey* arShape)
{
    if (arShape->flags & 0x80)
    {
        bool result = CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][shape->type](arShape, shape);
        if (result != (bool)(arShape->flags & 1))
            return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatCoverMap_lambda_e34e79dd_operator_call

// @f4 0x141003c00  game/ai/combat/CombatCoverMap.cpp:62

extern "C" bool CombatCoverSegment_CheckOverlap(const CombatCoverSegment* self, const CombatCoverSegment& other)
{
    if (self->fEnd >= other.fStart)
    {
        if (other.fEnd >= self->fStart)
        {
            return true;
        }
    }

    return false;
}

// @f4 0x141003c30  game/ai/combat/CombatCoverMap.cpp:70
struct FloatRange
{
    uint8_t m_auGap00[8];
    float m_fMin;  // 0x08
    float m_fMax;  // 0x0c
};

float CombatCoverSegment_CalculateDistance(FloatRange* self, float value)
{
    if (value > self->m_fMax)
        return value - self->m_fMax;
    if (!(value >= self->m_fMin))
        return self->m_fMin - value;
    return 0.0f;
    return self->m_fMin - value;
}

// @f4 0x141003c60  game/ai/combat/CombatCoverMap.cpp:85
namespace ns_CombatCoverSegment_SetData {
struct CombatCoverSegment;

struct CombatCoverSegment
{
	unsigned __int64 pCoverLocation;
	float fStart;
	float fEnd;
    void SetData(float afArg1, float afArg2, unsigned __int64 auiArg3);
};

void CombatCoverSegment::SetData(float afStart, float afEnd, unsigned __int64 apCoverLocation)
{
	fStart = afStart;
	fEnd = afEnd;
	pCoverLocation = apCoverLocation;
}
}   // namespace ns_CombatCoverSegment_SetData

// @f4 0x141003c80  game/ai/combat/CombatCoverMap.cpp:100
namespace ns_CombatCoverReservation_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};


class BSNavmesh;

class BSNavmeshTriangleHandle
{
public:
    BSNavmeshTriangleHandle(const BSNavmeshTriangleHandle& arHandle) : pNavmesh(arHandle.pNavmesh), usTriangle(arHandle.usTriangle) {}

    BSNavmesh* pNavmesh;
    unsigned short usTriangle;
};

class BSNavmeshEdgeHandle : public BSNavmeshTriangleHandle
{
public:
    BSNavmeshEdgeHandle(const BSNavmeshEdgeHandle& arHandle) : BSNavmeshTriangleHandle(arHandle), uiEdge(arHandle.uiEdge) {}

    unsigned int uiEdge;
};

class CombatCoverEdge
{
public:
    BSNavmeshEdgeHandle hEdge;
    NiPoint3 VertexArray[2];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    unsigned int uiCoverKey;
    unsigned short usCoverEdgeIndexArray[2];
};

struct CombatCoverSegment;

class CombatCoverReservation
{
public:
    CombatCoverReservation(const CombatCoverEdge& arCoverEdge);

    CombatCoverEdge CoverEdge;
    BSTArray<CombatCoverSegment> SegmentArray;
};

// src: PC_PDB_2019 0x141003c80
CombatCoverReservation::CombatCoverReservation(const CombatCoverEdge& arCoverEdge) : CoverEdge(arCoverEdge)
{
}
}   // namespace ns_CombatCoverReservation_ctor

// @f4 0x141004320  game/ai/combat/CombatCoverMap.cpp:247
namespace ns_CombatCoverReservation_ReserveCover_CombatCoverEdgeSegment {
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

extern float fCombatCoverReservationRadius_uValue_str;
static const float fReservationEpsilon = 0.0001f;

class CombatCoverUtilities {
public:
    static float CalculateReservationWidth(float afActorWidth) throw();
};



class CombatCoverEdgeSegment {
public:
    int eType;
    short sIndex;
    short sFlags;
    float fStart[2];
    float fMinOffset;
    float fMaxOffset;
    bool IsFlagSet(int iBit) const { return ((static_cast<unsigned int>(sFlags) >> iBit) & 1) != 0; }
};


class CombatCoverSearch {
public:
    void* vtbl;
    void* pad08;
    CombatCoverSearchData SearchData;
};

class CombatCoverLocation {
public:
    CombatCoverLocation(const CombatCoverEdge& arCoverEdge, const CombatCoverEdgeSegment& arCoverEdgeSegment,
                        const CombatCoverSearchData& arSearchData, float afCoverOffset) throw();
    static void* operator new(size_t aSize) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(aSize, 0, false);
    }
    static void operator delete(void*) throw();
    char data[0xc0];
};

struct CombatCoverSegment {
    CombatCoverLocation* pCoverLocation;
    float fStart;
    float fEnd;
    CombatCoverSegment(float afStart, float afEnd) : pCoverLocation(0), fStart(afStart), fEnd(afEnd) {}
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](unsigned int i) { return static_cast<T*>(data)[i]; }
    void Add(const T& value) {
        uint32_t uiCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        unsigned int index = AddUninitialized(functor, uiCapacity, sizeof(T));
        new (static_cast<T*>(data) + index) T(value);
    }
};

class CombatCoverReservation {
public:
    CombatCoverLocation* ReserveCover(const CombatCoverEdgeSegment& arCoverEdgeSegment,
                                      const CombatCoverSearch* apCoverSearch, float afCoverOffset);
protected:
    void ReserveCoverSegment(CombatCoverLocation* apCoverLocation, unsigned int auiSegment, float afWidth) throw();
public:
    CombatCoverEdge CoverEdge;
    BSTArray<CombatCoverSegment> SegmentArray;
};

// src: PC_PDB_2019 0x141004320
CombatCoverLocation* CombatCoverReservation::ReserveCover(const CombatCoverEdgeSegment& arCoverEdgeSegment,
                                                          const CombatCoverSearch* apCoverSearch, float afCoverOffset)
{
    const CombatCoverSearchData& searchData = apCoverSearch->SearchData;
    float fWidth;
    if (arCoverEdgeSegment.IsFlagSet(2))
        fWidth = arCoverEdgeSegment.fStart[1] - arCoverEdgeSegment.fStart[0];
    else
        fWidth = searchData.fActorRadius * 2.0f;
    float fReservationWidth = CombatCoverUtilities::CalculateReservationWidth(fWidth);
    CombatCoverLocation* pCoverLocation = 0;
    if (SegmentArray.size == 0)
        SegmentArray.Add(CombatCoverSegment(-fCombatCoverReservationRadius_uValue_str, CoverEdge.fLength + fCombatCoverReservationRadius_uValue_str));
    for (unsigned int i = 0; i < SegmentArray.size; ++i) {
        CombatCoverSegment& segment = SegmentArray[i];
        if (!segment.pCoverLocation) {
            float fHalfWidth = fReservationWidth * 0.5f - fReservationEpsilon;
            if (afCoverOffset - fHalfWidth >= segment.fStart && !(fHalfWidth + afCoverOffset > segment.fEnd)) {
                pCoverLocation = new CombatCoverLocation(CoverEdge, arCoverEdgeSegment, searchData, afCoverOffset);
                ReserveCoverSegment(pCoverLocation, i, fReservationWidth);
                break;
            }
        }
    }
    return pCoverLocation;
}
}   // namespace ns_CombatCoverReservation_ReserveCover_CombatCoverEdgeSegment

// @f4 0x1410044e0  game/ai/combat/CombatCoverMap.cpp:277
namespace ns_CombatCoverReservation_UnreserveCover {
// src: PC_PDB_2019 0x1410044e0

class CombatCoverLocation;




struct CombatCoverSegment {
	CombatCoverLocation* pCoverLocation;
	float fStart;
	float fEnd;
};

// BSTArray<CombatCoverSegment, BSTArrayHeapAllocator>
struct CombatCoverSegmentArray : public BSTArrayHeapAllocator, public BSTArrayBase {
	CombatCoverSegment& operator[](uint32_t aIndex) { return static_cast<CombatCoverSegment*>(data)[aIndex]; }

	void RemoveAt(uint32_t aIndex)
	{
		if (size == 1) {
			if (data)
				size = 0;
		} else {
			MoveItems(data, aIndex, aIndex + 1, size - aIndex - 1, sizeof(CombatCoverSegment));
			--size;
		}
	}
};

class CombatCoverReservation {
public:
	bool UnreserveCover(CombatCoverLocation* apCoverLocation);

	CombatCoverEdge CoverEdge;
	CombatCoverSegmentArray SegmentArray;
};

bool CombatCoverReservation::UnreserveCover(CombatCoverLocation* apCoverLocation)
{
	for (uint32_t index = 0; index < SegmentArray.size; ++index) {
		if (SegmentArray[index].pCoverLocation == apCoverLocation) {
			bool prevFree = index != 0 && SegmentArray[index - 1].pCoverLocation == 0;
			bool nextFree = index < SegmentArray.size - 1 && SegmentArray[index + 1].pCoverLocation == 0;

			float fStart = prevFree ? SegmentArray[index - 1].fStart : SegmentArray[index].fStart;
			float fEnd = nextFree ? SegmentArray[index + 1].fEnd : SegmentArray[index].fEnd;

			CombatCoverSegment& segment = SegmentArray[index];
			segment.fStart = fStart;
			segment.fEnd = fEnd;
			segment.pCoverLocation = 0;

			if (nextFree)
				SegmentArray.RemoveAt(index + 1);
			if (prevFree)
				SegmentArray.RemoveAt(index - 1);
			break;
		}
	}

	return SegmentArray.size == 1 && SegmentArray[0].pCoverLocation == 0;
}
}   // namespace ns_CombatCoverReservation_UnreserveCover

// @f4 0x141004840  game/ai/combat/CombatCoverMap.cpp:470
namespace ns_CombatCoverReservation_FindUnreservedSegment {
// addr: 0x141004840
// src: PC_PDB_2019 0x141004840
// src: public symbol name, PC_PDB_2019 0x141004840

template <class T>
struct SegArray {
    T* pData;
    uint32_t uiCapacity;
    uint32_t uiPad;
    uint32_t uiSize;
    uint32_t size() const { return uiSize; }
    T* data() const { return pData; }
};

struct CombatCoverLocation;


struct CombatCoverEdge {
    uint8_t pad00[72];
    float fMaxOffset;
    uint8_t pad4C[12];
};

class CombatCoverReservation {
    CombatCoverEdge CoverEdge;
    SegArray<CombatCoverSegment> SegmentArray;

public:
    // CombatCoverReservation::FindUnreservedSegment
    void CombatCoverReservation_FindUnreservedSegment(float afOffset, CombatCoverSegment& arSegment) const;
};

void CombatCoverReservation::CombatCoverReservation_FindUnreservedSegment(float afOffset, CombatCoverSegment& arSegment) const
{
    uint32_t count = SegmentArray.size();
    int before = count - 1;
    uint32_t after = 0;

    if (!(afOffset > 0.0f)) {
        before = -1;
    } else if (afOffset >= CoverEdge.fMaxOffset) {
        after = count;
    } else {
        int found = -1;
        if (count != 0) {
            const CombatCoverSegment* segment = SegmentArray.data();
            while (true) {
                if (afOffset >= segment->fStart && !(afOffset > segment->fEnd)) {
                    found = after;
                    break;
                }
                ++after;
                ++segment;
                if (after >= count)
                    break;
            }
        }
        before = found - 1;
        after = found + 1;
    }

    __int64 i = before;
    if (before >= 0) {
        const CombatCoverSegment* seg1 = SegmentArray.data() + i;
        for (;;) {
            if (seg1->pCoverLocation == nullptr) {
                --seg1;
                if (--i >= 0)
                    continue;
            } else {
                arSegment.fStart = seg1->fEnd;
            }
            break;
        }
    }
    uint32_t total = SegmentArray.size();
    uint64_t j = after;
    if ((uint32_t)j < total) {
        const CombatCoverSegment* seg2 = SegmentArray.data() + j;
        for (;;) {
            if (seg2->pCoverLocation == nullptr) {
                ++seg2;
                if (++after < total)
                    continue;
            } else {
                arSegment.fEnd = seg2->fStart;
            }
            break;
        }
    }
}
}   // namespace ns_CombatCoverReservation_FindUnreservedSegment

// @f4 0x141004900  game/ai/combat/CombatCoverMap.cpp:515
namespace ns_CombatCoverReservation_ValidateCoverEdge {

class CombatCoverEdge {
public:
    CombatCoverEdge& operator=(const CombatCoverEdge& rhs)
    {
        pLocation = rhs.pLocation;
        usFlags = rhs.usFlags;
        uiNavmeshIndex = rhs.uiNavmeshIndex;
        kLeftPoint = rhs.kLeftPoint;
        kRightPoint = rhs.kRightPoint;
        kLeftNormal = rhs.kLeftNormal;
        kRightNormal = rhs.kRightNormal;
        fHeight = rhs.fHeight;
        fWidth = rhs.fWidth;
        usLeftType = rhs.usLeftType;
        usRightType = rhs.usRightType;
        return *this;
    }

    BSNavmeshInfo* pLocation;
    uint16_t usFlags;
    __declspec(align(8)) uint32_t uiNavmeshIndex;
    __declspec(align(8)) NiPoint3 kLeftPoint;
    NiPoint3 kRightPoint;
    NiPoint3 kLeftNormal;
    NiPoint3 kRightNormal;
    float fHeight;
    float fWidth;
    uint16_t usLeftType;
    uint16_t usRightType;
};

class CombatCoverLocation {
public:
    void* vtable;
    uint64_t uiRefCount;
    CombatCoverEdge CoverEdge;
    uint32_t CoverEdgeSegment_eCoverType;
    uint64_t CoverEdgeSegment_fOffsetArray;
    uint64_t CoverEdgeSegment_fLOSOffsetArray;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint32_t eActorStance;
    uint32_t Flags;
};

struct CombatCoverSegment {
    CombatCoverLocation* pCoverObject;
    uint64_t uiData;
};

class CombatCoverUtilities {
public:
    static bool CheckCoverEdge(const CombatCoverEdge& arEdge);
    static bool FixCoverEdge(CombatCoverEdge& arEdge);
};


template <class T>
class SegmentArray {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = 0;
        if (uiSize) {
            first = pData;
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (!uiSize) {
            last = 0;
        } else {
            last = pData + uiSize;
        }
        return BSTArrayIterator<T>(last);
    }

    T* pData;
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;
};

class CombatCoverReservation {
public:
    bool ValidateCoverEdge();

    CombatCoverEdge CoverEdge;
    SegmentArray<CombatCoverSegment> SegmentArray;
};

// src: PC_PDB_2019 0x141004900
bool CombatCoverReservation::ValidateCoverEdge()
{
    if (CombatCoverUtilities::CheckCoverEdge(CoverEdge)) {
        return false;
    }
    if (CombatCoverUtilities::FixCoverEdge(CoverEdge)) {
        for (CombatCoverSegment& segment : SegmentArray) {
            if (segment.pCoverObject) {
                segment.pCoverObject->CoverEdge = CoverEdge;
            }
        }
        return true;
    }
    for (CombatCoverSegment& segment : SegmentArray) {
        if (segment.pCoverObject) {
            segment.pCoverObject->Flags |= 0x8000;
        }
    }
    return false;
}
}   // namespace ns_CombatCoverReservation_ValidateCoverEdge

// @f4 0x141004c20  game/ai/combat/CombatCoverMap.cpp:387
// Slack taken off each side of the span before it is compared with an entry.
const float kTolerance = 0.0001f;

struct RangeEntry
{
    void* owner;
    float minimum;
    float maximum;

    bool Fits(float center, float width) const
    {
        float halfWidth = width * 0.5f - kTolerance;
        return center - halfWidth >= minimum && !(halfWidth + center > maximum);
    }
};

struct RangeSet
{
    uint8_t unk00[0x58];
    RangeEntry* entries;
    uint64_t unk60;
    uint32_t count;

    bool CombatCoverReservation_CheckOffset(float center, float width);
};

// Returns true when the span around center fits inside one unowned entry; an empty set accepts anything.
bool RangeSet::CombatCoverReservation_CheckOffset(float center, float width)
{
    uint32_t count = this->count;
    bool result = (count == 0);
    for (uint32_t i = 0; i < count; ++i) {
        RangeEntry& entry = entries[i];
        if (entry.owner == 0 && entry.Fits(center, width))
            return true;
    }
    return result;
}

// @f4 0x141004e60  game/ai/combat/CombatCoverMap.cpp:628
namespace ns_CombatCoverMap_ctor {
class CombatCoverMap;
extern "C" CombatCoverMap* BSTSingletonSDMBase_pinstanceS_CombatCoverMap;

template <class T, class Policy> struct BSTSDMTraits { typedef Policy Storage; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Storage {};
template <class T> class BSTSingletonSDM
    : BSTSingletonSDMBase<BSTSDMTraits<T, BSTSingletonSDMOpStaticBuffer<T>>> {
protected:
    BSTSingletonSDM() { Instance() = static_cast<T*>(this); }

private:
    static T*& Instance();
};

template <> inline CombatCoverMap*& BSTSingletonSDM<CombatCoverMap>::Instance()
{
    return BSTSingletonSDMBase_pinstanceS_CombatCoverMap;
}

class BSReadWriteLock {
    uint32_t writerThread;
    volatile uint32_t lockState;

public:
    BSReadWriteLock();
};

template <class Key, class Value> struct BSTScatterTableEntry;
template <class Key> struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value> class BSTScatterTableKernel
    : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key> {
    typedef BSTScatterTableEntry<Key, Value> Entry;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const Entry* terminator;

protected:
    explicit BSTScatterTableKernel(const Entry* endEntry)
        : uiSize(0), uiFree(0), uiLastFree(0), terminator(endEntry) {}
};

template <class Key, class Value> class BSTDefaultScatterTable : BSTScatterTableKernel<Key, Value> {
    typedef BSTScatterTableEntry<Key, Value> Entry;
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* entries;

protected:
    explicit BSTDefaultScatterTable(const Entry* endEntry)
        : BSTScatterTableKernel<Key, Value>(endEntry), entries(nullptr) {}
};

template <class Key, class Value> class BSTHashMap
    : BSTHashMapTraits<Key, Value>, BSTDefaultScatterTable<Key, Value> {
public:
    explicit BSTHashMap(const BSTScatterTableEntry<Key, Value>* terminator)
        : BSTDefaultScatterTable<Key, Value>(terminator) {}
};

class CombatCoverMap : public BSTSingletonSDM<CombatCoverMap> {
    BSTHashMap<uint32_t, CombatCoverReservation*> reservations;
    BSReadWriteLock lock;

public:
    CombatCoverMap();
};

extern "C" const BSTScatterTableEntry<uint32_t, CombatCoverReservation*> BSTScatterTableKernel_deadbeef_CombatCoverReservation;

// src: PC_PDB_2019 0x141004e60
CombatCoverMap::CombatCoverMap()
    : reservations(&BSTScatterTableKernel_deadbeef_CombatCoverReservation), lock(BSReadWriteLock())
{
    static_assert(offsetof(CombatCoverMap, lock) == 0x38, "cover map lock layout");
}
}   // namespace ns_CombatCoverMap_ctor

// @f4 0x141004eb0  game/ai/combat/CombatCoverMap.cpp:633
namespace ns_CombatCoverMap_dtor {
// src: reasoned layout from this function: the owner (the list at +0x10)
struct CombatCoverMap {
    uint8_t unk00[0x10];
    uint8_t list[8];   // 10
};

void BSTScatterTableBase_KillTable_CombatCoverReservation_BSContainer(void* list, void** removed, void* extra);   // takes from the list
void BSTScatterTableBase_dtor_CombatCoverReservation(void* list);                                // then finishes it
extern void* BSTSingletonSDMBase_pinstanceS_CombatCoverMap;                                     // cleared afterwards

// src: the function's name is not known. Runs BSTScatterTableBase_KillTable_CombatCoverReservation_BSContainer (into a local) and BSTScatterTableBase_dtor_CombatCoverReservation on the +0x10 list, then clears
// BSTSingletonSDMBase_pinstanceS_CombatCoverMap.
void CombatCoverMap_dtor(CombatCoverMap* owner)
{
    void* list = owner->list;
    void* removed;
    BSTScatterTableBase_KillTable_CombatCoverReservation_BSContainer(list, &removed, 0);
    BSTScatterTableBase_dtor_CombatCoverReservation(list);
    BSTSingletonSDMBase_pinstanceS_CombatCoverMap = 0;
}
}   // namespace ns_CombatCoverMap_dtor

// @f4 0x141005930  game/ai/combat/CombatCoverMap.cpp:109
namespace ns_CalculateCoverDirection {
// A 3D point.  src: modding community (NiPoint3)
struct NiPoint3
{
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3(float x_, float y_, float z_) : x(x_), y(y_), z(z_) {}
    NiPoint3 operator+(const NiPoint3& other) const { return NiPoint3(x + other.x, y + other.y, z + other.z); }
    NiPoint3 operator-(const NiPoint3& other) const { return NiPoint3(x - other.x, y - other.y, z - other.z); }
    NiPoint3 operator*(float scale) const { return NiPoint3(x * scale, y * scale, z * scale); }
    float Dot(const NiPoint3& other) const { return x * other.x + y * other.y + z * other.z; }
};

// A moving body: where it started, two working vectors and the direction it travels in.
struct CombatCoverSearchData
{
    void* vtable;
    void* OptimalRange;
    void* MaximumRange;
    NiPoint3 origin;
    NiPoint3 velocity;
    NiPoint3 ActorLocation;
    NiPoint3 direction;

    uint32_t CalculateCoverDirection(const CombatCoverSearchData* other, float t) const;
};

// Returns 1 when other's direction point lies ahead of (or level with) this body at time t, measured along its direction. (0 otherwise)
uint32_t CombatCoverSearchData::CalculateCoverDirection(const CombatCoverSearchData* arSearchData, float afCoverOffset) const
{
    NiPoint3 position = direction * afCoverOffset + origin;
    return direction.Dot(arSearchData->direction - position) >= 0.0f;
}
}   // namespace ns_CalculateCoverDirection

// @f4 0x1410059c0  game/ai/combat/CombatCoverMap.cpp:122
namespace ns_AddCoverOffset {
extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_128_vftable;

extern void CombatCoverUtilities_SetCoverOffsetData(float*, uint32_t, uint8_t);
extern uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);

struct Functor {
    void* vftable;
    void* allocator;
};

struct Obj {
    uint32_t m_o0;
    uint32_t m_o4;
    void* m_o8;
    uint8_t m_o10[0x78];
    uint8_t m_o88[1];
};

void AddCoverOffset(Obj* arOffsetArray, float afOffset, uint32_t auiDirection, bool abEdge) {
    CombatCoverUtilities_SetCoverOffsetData(&afOffset, auiDirection, abEdge);
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_128_vftable;
    functor.allocator = arOffsetArray;
    uint32_t idx = BSTArrayBase_AddUninitialized(arOffsetArray->m_o88, &functor, arOffsetArray->m_o0 & 0x7FFFFFFF, 4);
    if (idx != 0xFFFFFFFF) {
        float* base = (arOffsetArray->m_o0 & 0x80000000) ? (float*)&arOffsetArray->m_o8 : (float*)arOffsetArray->m_o8;
        float* elem = base + idx;
        if (elem) {
            *elem = afOffset;
        }
    }
}
}   // namespace ns_AddCoverOffset

// @f4 0x141005a60  game/ai/combat/CombatCoverMap.cpp:525
namespace ns_CombatCoverMap_lambda_df021635_operator_call {
struct CombatCoverSegment;

__int64 __fastcall CombatCoverMap_lambda_df021635_operator_call(CombatCoverSegment *arCoverSegment, __int64 *a2)
{
    __int64 v2 = *a2;
    if (*a2 != 0)
    {
        __int64 pCoverLocation = *(__int64 *)arCoverSegment;
        *(__int64 *)(v2 + 0x10) = *(__int64 *)pCoverLocation;
        *(uint16_t *)(v2 + 0x18) = *(uint16_t *)(pCoverLocation + 8);
        *(uint32_t *)(v2 + 0x20) = *(uint32_t *)(pCoverLocation + 0x10);
        *(uint32_t *)(v2 + 0x28) = *(uint32_t *)(pCoverLocation + 0x18);
        *(uint32_t *)(v2 + 0x2C) = *(uint32_t *)(pCoverLocation + 0x1C);
        *(uint32_t *)(v2 + 0x30) = *(uint32_t *)(pCoverLocation + 0x20);
        *(uint32_t *)(v2 + 0x34) = *(uint32_t *)(pCoverLocation + 0x24);
        *(uint32_t *)(v2 + 0x38) = *(uint32_t *)(pCoverLocation + 0x28);
        *(uint32_t *)(v2 + 0x3C) = *(uint32_t *)(pCoverLocation + 0x2C);
        *(uint32_t *)(v2 + 0x40) = *(uint32_t *)(pCoverLocation + 0x30);
        *(uint32_t *)(v2 + 0x44) = *(uint32_t *)(pCoverLocation + 0x34);
        *(uint32_t *)(v2 + 0x48) = *(uint32_t *)(pCoverLocation + 0x38);
        *(uint32_t *)(v2 + 0x4C) = *(uint32_t *)(pCoverLocation + 0x3C);
        *(uint32_t *)(v2 + 0x50) = *(uint32_t *)(pCoverLocation + 0x40);
        *(uint32_t *)(v2 + 0x54) = *(uint32_t *)(pCoverLocation + 0x44);
        *(uint32_t *)(v2 + 0x58) = *(uint32_t *)(pCoverLocation + 0x48);
        *(uint32_t *)(v2 + 0x5C) = *(uint32_t *)(pCoverLocation + 0x4C);
        *(uint16_t *)(v2 + 0x60) = *(uint16_t *)(pCoverLocation + 0x50);
        *(uint16_t *)(v2 + 0x62) = *(uint16_t *)(pCoverLocation + 0x52);
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatCoverMap_lambda_df021635_operator_call

// @f4 0x141005b10  game/ai/combat/CombatCoverMap.cpp:529
struct TargetStruct
{
    uint8_t unk00[0xac];
    uint32_t flags;
};

extern "C" int32_t CombatCoverMap_lambda_37417139_operator_call(void* rcx, TargetStruct** rdx)
{
    TargetStruct* obj = rdx[0];

    if (obj != nullptr)
    {
        obj->flags |= 0x8000;
    }

    return 1;
}

// @f4 0x141005b30  game/ai/combat/CombatCoverMap.cpp:529
namespace ns_CombatCoverMap_lambda_37417139_helper_func_cdecl {
struct CombatCoverMap_lambda_37417139_helper_func_cdecl_Struct {
    uint8_t unk00[0xac];
    uint32_t flags;
};

extern "C" int CombatCoverMap_lambda_37417139_helper_func_cdecl(CombatCoverMap_lambda_37417139_helper_func_cdecl_Struct* arCoverSegment)
{
    CombatCoverMap_lambda_37417139_helper_func_cdecl_Struct* target = *reinterpret_cast<CombatCoverMap_lambda_37417139_helper_func_cdecl_Struct**>(arCoverSegment);
    if (target != nullptr) {
        target->flags |= 0x8000;
    }
    return BSContainer::Continue;
}
}   // namespace ns_CombatCoverMap_lambda_37417139_helper_func_cdecl

// @f4 0x141005b50  game/ai/combat/CombatCoverMap.cpp:529
namespace ns_CombatCoverMap_lambda_37417139_operator_enum_BSContainer_ForEachResult_cdecl_CombatCoverSegment_ptr64 {
// CombatCoverMap_lambda_37417139_operator_enum_BSContainer_ForEachResult_cdecl_CombatCoverSegment_ptr64: returns the address of CombatCoverMap_lambda_37417139_helper_func_cdecl.
// src: reasoned â€” RIP-relative lea of a known function (L43).
extern "C" void CombatCoverMap_lambda_37417139_helper_func_cdecl();
void* CombatCoverMap_lambda_37417139_operator_enum_BSContainer_ForEachResult_cdecl_CombatCoverSegment_ptr64(void* self) { return (void*)&CombatCoverMap_lambda_37417139_helper_func_cdecl; }
}   // namespace ns_CombatCoverMap_lambda_37417139_operator_enum_BSContainer_ForEachResult_cdecl_CombatCoverSegment_ptr64

// @f4 0x141005b60  game/ai/combat/CombatCoverMap.cpp:758
void* CombatCoverMap_lambda_96b28801_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x141005b70  game/ai/combat/CombatCoverMap.cpp:758
namespace ns_CombatCoverMap_lambda_96b28801_operator_call {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0;
};

struct Object2
{
    uint8_t pad0[0x10];
    Object3* m10;
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20;
};

struct Object4
{
    uint8_t pad0[0x4c];
    uint32_t m4c;
};

extern "C" void BSCRC32_GenerateCRC_2(void*, int, int);
extern "C" unsigned char BSTScatterTableKernel_SetAt_CombatCoverReservation_NoOpPreviousValueFunctor(Object3*, void*, uint32_t, void*, void*, void*);
extern "C" void BSTScatterTableBase_Rehash_CombatCoverReservation(Object3*);

int CombatCoverMap_lambda_96b28801_operator_call(Object* apArg1, Object4* apReservation)
{
    uint32_t key = apReservation->m4c;
    uint32_t hash;
    char prev;
    Object3* table = (Object3*)((uint8_t*)apArg1->m0 + 0x10);

    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t hashValue = hash;

    if (BSTScatterTableKernel_SetAt_CombatCoverReservation_NoOpPreviousValueFunctor(table, table->m20, hashValue, &key, &apReservation, &prev) == 0)
    {
        do
        {
            BSTScatterTableBase_Rehash_CombatCoverReservation(table);
        } while (BSTScatterTableKernel_SetAt_CombatCoverReservation_NoOpPreviousValueFunctor(table, table->m20, hashValue, &key, &apReservation, &prev) == 0);
    }

    return BSContainer::Continue;
}
}   // namespace ns_CombatCoverMap_lambda_96b28801_operator_call

// @f4 0x141005c20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatCoverMap_lambda_c41c8535_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatCoverMap_lambda_c41c8535_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatCoverMap_lambda_c41c8535_operator_call

// @f4 0x141005ca0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatCoverMap_lambda_537e6419_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatCoverMap_lambda_537e6419_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatCoverMap_lambda_537e6419_operator_call

// @f4 0x141005d30  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatCoverMap_lambda_56edf268_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x141005d50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatCoverMap_lambda_56edf268_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatCoverMap_lambda_56edf268_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatCoverMap_lambda_56edf268_helper_func_cdecl

// @f4 0x141005da0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatCoverMap_lambda_ba9d2494_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatCoverMap_lambda_ba9d2494_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_CombatCoverMap_lambda_ba9d2494_operator_call

// @f4 0x141005df0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatCoverMap_lambda_ba9d2494_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatCoverMap_lambda_ba9d2494_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatCoverMap_lambda_ba9d2494_helper_func_cdecl

// @f4 0x141005ec0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_CombatCoverReservation {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_CombatCoverReservation

// @f4 0x1410060b0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_CombatCoverReservation {
class Item;

class ItemVisitor
{
public:
    uint32_t CombatCoverMap_lambda_96b28801_operator_call(Item* item);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_ForEach_CombatCoverReservation(ItemVisitor* visitor);

    uint8_t unknown000[0x8];
    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach_CombatCoverReservation(ItemVisitor* functor)
{
    uint32_t result = 1;
    for (Item* item : *this)
    {
        result = functor->CombatCoverMap_lambda_96b28801_operator_call(item);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_CombatCoverReservation

// @f4 0x141006120  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_CombatCoverSegment {
class CombatCoverLocation;
struct CombatCoverSegment
{
    CombatCoverLocation* pInner;
    uint64_t unknown08;
};

struct InnerRecord
{
    uint64_t f0;
    uint16_t f8;
    uint8_t pad[6];
    uint32_t f10[16];
    uint16_t f50;
    uint16_t f52;
};

struct InnerData
{
    uint8_t pad[0x10];
    InnerRecord rec;
};

struct MorphFunctor
{
    const InnerRecord* pSrc;
};

static int CombatCoverMap_lambda_df021635_operator_call(const void* functor, CombatCoverSegment* segment, ...)
{
    InnerData* dst = (InnerData*)segment->pInner;
    if (!dst)
        return 1;
    dst->rec = ((const MorphFunctor*)functor)->pSrc[0];
    return 1;
}

struct CoverArray
{
    CombatCoverSegment* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

int BSTArray_ForEach_CombatCoverSegment(CoverArray* arr, const void* functor)
{
    CombatCoverSegment* end = nullptr;
    CombatCoverSegment* current = nullptr;
    if (arr->size)
        current = arr->data;
    if (arr->size)
        end = arr->data + arr->size;
    int result = 1;
    for (; current != end; ++current)
    {
        result = CombatCoverMap_lambda_df021635_operator_call(functor, current);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_CombatCoverSegment

// @f4 0x141006170  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_CombatCoverMap {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_CombatCoverMap(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	TableEntry* found = NULL;
	if (apTable)
	{
		TableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_CombatCoverMap

// @f4 0x1410061e0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_uint_CombatCoverReservation {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_uint_CombatCoverReservation(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_CombatCoverReservation

// @f4 0x1410063d0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_CombatCoverReservation_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_CombatCoverReservation(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_CombatCoverReservation_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uintptr_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, aKey, aValue);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_CombatCoverReservation(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, aKey, aValue);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_CombatCoverReservation_NoOpPreviousValueFunctor

// @f4 0x141006540  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_CombatCoverReservation_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_CombatCoverReservation_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_CombatCoverReservation(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_CombatCoverReservation_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_CombatCoverReservation_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_CombatCoverReservation(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_CombatCoverReservation_BSTScatterTableKernel

// @f4 0x1410065e0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_CombatCoverReservation_ctor {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_CombatCoverReservation_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_CombatCoverReservation_ctor

// @f4 0x141006610  bscore/BSTArray.inl:43
namespace ns_BSTArray_CombatCoverReservation_BSScrapArrayAllocator_ctor {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_CombatCoverReservation_BSScrapArrayAllocator_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_CombatCoverReservation_BSScrapArrayAllocator_ctor

// @f4 0x141006640  bscore/BSTArray.inl:43
namespace ns_BSTArray_CombatCoverSegment_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_CombatCoverSegment_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_CombatCoverSegment_BSTArrayHeapAllocator_ctor

// @f4 0x1410068e0
namespace ns_BSScrapArray_CombatCoverReservation_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_CombatCoverReservation_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_CombatCoverReservation_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_CombatCoverReservation_dtor

// @f4 0x141006910  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatCoverReservation_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_CombatCoverReservation_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_CombatCoverReservation_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_CombatCoverReservation_BSScrapArrayAllocator_dtor

// @f4 0x141006940  bscore/BSTArray.inl:155
namespace ns_BSTArray_CombatCoverSegment_BSTArrayHeapAllocator_dtor {
struct CombatCoverSegment;  // CombatCoverSegment
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<CombatCoverSegment, BSTArrayHeapAllocator>
struct CombatCoverSegmentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_CombatCoverSegment_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CombatCoverSegmentArray::BSTArray_CombatCoverSegment_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_CombatCoverSegment_BSTArrayHeapAllocator_dtor

// @f4 0x141006a00  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_CombatCoverReservation {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_CombatCoverReservation(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_CombatCoverReservation(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_CombatCoverReservation(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_CombatCoverReservation

// @f4 0x141006b20
namespace ns_CombatCoverReservation_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<T, BSTArrayHeapAllocator> with its two parts.
struct HeapArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

class BSNavmeshInfo;
struct CombatCoverReservation {
    BSNavmeshInfo* CoverEdge_hEdge_pNavMeshInfo;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    HeapArray array;

    void CombatCoverReservation_dtor();
};

// Destroys the array member at +0x58.
void CombatCoverReservation::CombatCoverReservation_dtor()
{
    array.Destroy();
}
}   // namespace ns_CombatCoverReservation_dtor

// @f4 0x141006d10  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_CombatCoverReservation {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A plain element of the array.
struct Element {
    uint64_t unk00;
};

// An array of plain elements, laid out as the engine's dynamic array.
struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase {
    ~ElementArray()
    {
        if (data) {
            Element* elements = static_cast<Element*>(data);
            for (uint32_t i = 0; i < size; ++i) {
                elements[i].~Element();
            }
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct Record {
    void operator delete(void* block) { MemoryManager_Deallocate(GetMemoryManager(), block, false); }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    ElementArray elements;
};

// Deletes the record, when there is one. Always returns 1 so the walk goes on.
uint32_t BSContainer_HashMapDeleter_operator_call_CombatCoverReservation(void* owner, void* key, Record* apItem)
{
    delete apItem;
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_CombatCoverReservation

// @f4 0x141006da0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CombatCoverReservation {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* a, void* b, void* c);

extern int MemoryManager_Instance_uiinitFence;
extern int MemoryManager_Instance_cbuffer;

// Stand-in for the object this function initializes; the only field touched is the
// 64-bit handle at offset 0x10, which is cleared on entry.
struct TrackedObject {
    int unk00;
    int unk04;
    void* unk08;
    uint64_t handle10;
};

TrackedObject* BSTScatterTableEntry_scalar_deleting_dtor_CombatCoverReservation(TrackedObject* self, unsigned char flags)
{
    self->handle10 = 0;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_CombatCoverReservation

// @f4 0x141006df0
namespace ns_CombatCoverReservation_scalar_deleting_dtor {
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned);

struct ItemArray : BSTArrayHeapAllocator {
    BSTArrayBase items;

    void Destroy()
    {
        if (data) {
            Deallocate();
            items.size = 0;
        }
        BSTArrayBase_dtor(&items);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct CombatCoverReservation {
    uint64_t CoverEdge_hEdge_pNavMeshInfo;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    ItemArray SegmentArray;
};

CombatCoverReservation* CombatCoverReservation_scalar_deleting_dtor(CombatCoverReservation* object, int flags)
{
    object->SegmentArray.Destroy();

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }

    return object;
}
}   // namespace ns_CombatCoverReservation_scalar_deleting_dtor

// @f4 0x141006e80  bscore/BSTArray.inl:584
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_128_Add {
// The block of a BSTSmallArray: N bytes stored inline while the top bit of capacity is set.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) ? local : heap; }

    uint32_t capacity;  // 00
    uint32_t pad04;
    union {
        void* heap;     // 08
        char local[N];
    };
};

// A BSTSmallArray of 4-byte items.
struct SmallArray {
    BSTSmallArrayHeapAllocator<128> allocator;  // 00
    BSTArrayBase base;                        // 18

    uint32_t BSTArray_float_BSTSmallArrayHeapAllocator_128_Add(const uint32_t& item);
};

// BSTSmallArray<T>::push_back: append a copy of `item`; returns its index, or -1 when the array could not grow.
uint32_t SmallArray::BSTArray_float_BSTSmallArrayHeapAllocator_128_Add(const uint32_t& aValue)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<128> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity & 0x7fffffff, sizeof(uint32_t));
    if (index != 0xffffffff)
    {
        new (static_cast<uint32_t*>(allocator.GetData()) + index) uint32_t(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_128_Add

// @f4 0x141006f00  bscore/BSTArray.inl:584
namespace ns_BSTArray_CombatCoverReservation_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_CombatCoverReservation_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& aValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(aValue));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_CombatCoverReservation_BSScrapArrayAllocator_Add

// @f4 0x141006f60  bscore/BSTArray.inl:602
namespace ns_BSTArray_CombatCoverSegment_BSTArrayHeapAllocator_Add {
// The same machine code as BSTArray<TESObjectARMO::ArmorAddon,BSTArrayHeapAllocator>::Add(TESObjectARMO::ArmorAddon&&) (0x140335240); the declarations below are named after that copy's types.

// TESObjectARMO::ArmorAddon
struct TESObjectARMO_ArmorAddon {
    TESObjectARMO_ArmorAddon(const TESObjectARMO_ArmorAddon& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint64_t value1;
};

// BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>
struct TESObjectARMO_ArmorAddonArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_CombatCoverSegment_BSTArrayHeapAllocator_Add(TESObjectARMO_ArmorAddon&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t TESObjectARMO_ArmorAddonArray::BSTArray_CombatCoverSegment_BSTArrayHeapAllocator_Add(TESObjectARMO_ArmorAddon&& amValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectARMO_ArmorAddon));
    new (&static_cast<TESObjectARMO_ArmorAddon*>(data)[index]) TESObjectARMO_ArmorAddon(amValue);
    return index;
}
}   // namespace ns_BSTArray_CombatCoverSegment_BSTArrayHeapAllocator_Add

// @f4 0x141006fc0  bscore/BSTArray.inl:731
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_128_AddUninitialized {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x80>, public BSTArrayBase {
public:
    uint32_t BSTArray_float_BSTSmallArrayHeapAllocator_128_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_float_BSTSmallArrayHeapAllocator_128_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x80> > functor(this);
    return AddUninitialized(functor, oldCapacity, 4);
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_128_AddUninitialized

// @f4 0x141007000  bscore/BSTArray.inl:731
namespace ns_BSTArray_CombatCoverReservation_BSScrapArrayAllocator_AddUninitialized {
struct CombatCoverReservation;  // CombatCoverReservation
class ScrapHeap;

// BSTArray<CombatCoverReservation*, BSScrapArrayAllocator>
struct CombatCoverReservationPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatCoverReservationPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CombatCoverReservation*));
}
}   // namespace ns_BSTArray_CombatCoverReservation_BSScrapArrayAllocator_AddUninitialized

// @f4 0x141007040  bscore/BSTArray.inl:731
namespace ns_BSTArray_CombatCoverSegment_BSTArrayHeapAllocator_AddUninitialized {
struct CombatCoverSegment;  // CombatCoverSegment

// BSTArray<CombatCoverSegment, BSTArrayHeapAllocator>
struct CombatCoverSegmentArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatCoverSegmentArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(CombatCoverSegment) */);
}
}   // namespace ns_BSTArray_CombatCoverSegment_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141007080  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_CombatCoverReservation {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_CombatCoverReservation(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_CombatCoverReservation

// @f4 0x141007150  bscore/BSTArray.inl:1188
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_128_Clear {
struct SmallArray {
    uint32_t capacity;    // 0x00: high bit = inline storage
    uint32_t pad04;
    void* heap;           // 0x08
    char pad10[0x88 - 0x10];
    uint32_t size;        // 0x88

    void* GetData() { return (capacity & 0x80000000) ? (void*)&heap : heap; }
    void BSTArray_float_BSTSmallArrayHeapAllocator_128_Clear(bool clear);
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* self, bool clear);

void SmallArray::BSTArray_float_BSTSmallArrayHeapAllocator_128_Clear(bool abFreeMemory)
{
    if (GetData()) {
        if (abFreeMemory)
            BSTSmallArrayHeapAllocatorCore_Deallocate(this, abFreeMemory);
        size = 0;
    }
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_128_Clear

// @f4 0x141007190  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatCoverReservation_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_CombatCoverReservation_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_CombatCoverReservation_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_CombatCoverReservation_BSScrapArrayAllocator_Clear

// @f4 0x1410071c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_CombatCoverSegment_BSTArrayHeapAllocator_Clear {
struct CombatCoverSegment;  // CombatCoverSegment

// BSTArray<CombatCoverSegment, BSTArrayHeapAllocator>
struct CombatCoverSegmentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatCoverSegmentArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_CombatCoverSegment_BSTArrayHeapAllocator_Clear

// @f4 0x141007210  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_CombatCoverReservation {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_CombatCoverReservation(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_CombatCoverReservation

// @f4 0x141007310  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_CombatCoverMap_2 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_CombatCoverMap_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_CombatCoverMap_2(TableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_CombatCoverMap_2

// @f4 0x141007370  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_CombatCoverReservation {
void BSCRC32_GenerateCRC_2(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry* sentinel;
    uint64_t unk18;
    HashMapEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_CombatCoverReservation(const HashMap* a_map, const uint32_t& aKey, void*& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, aKey, 0);

    const HashMapEntry* found = 0;
    if (a_map->entries) {
        const HashMapEntry* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        aValue = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_CombatCoverReservation

// @f4 0x141007440  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<uint, CombatCoverReservation*>: one slot of the hash table.
struct UintCombatCoverReservationEntry {
    uint32_t key;
    void* value;
    UintCombatCoverReservationEntry* next;
};

// BSTScatterTableKernel for keys uint and values CombatCoverReservation*: the counts of a hash table.
struct UintCombatCoverReservationEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintCombatCoverReservationEntry* GetNewEntry(UintCombatCoverReservationEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintCombatCoverReservationEntry* UintCombatCoverReservationEntryKernel::GetNewEntry(UintCombatCoverReservationEntry* entries)
{
    UintCombatCoverReservationEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}

// @f4 0x141007570  bscore/BSTArray.inl:763
namespace ns_BSTArray_CombatCoverSegment_BSTArrayHeapAllocator_Insert {
// BSTArray_CombatCoverSegment_BSTArrayHeapAllocator_Insert: inserts a 16-byte element at a given index of an engine array.
// src: RTTI (?$BSTArrayAllocatorFunctor@VBSTArrayHeapAllocator@@@@6B@)

class CombatCoverLocation;

class ElementArray {
public:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor,
                   void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_CombatCoverSegment_BSTArrayHeapAllocator_Insert(ElementArray* array, uint32_t aiIndex, const CombatCoverSegment& amValue)
{
    void* data = array->allocator.data;
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, &functor, data, capacity, aiIndex, sizeof(CombatCoverSegment));
    if (inserted) {
        CombatCoverSegment* slot = static_cast<CombatCoverSegment*>(array->allocator.data) + aiIndex;
        if (slot)
            *slot = amValue;
    }
    return inserted;
}
}   // namespace ns_BSTArray_CombatCoverSegment_BSTArrayHeapAllocator_Insert

// @f4 0x1410075f0  bscore/BSTArray.inl:1024
namespace ns_BSTArray_CombatCoverSegment_BSTArrayHeapAllocator_InsertUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_CombatCoverSegment_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_CombatCoverSegment_BSTArrayHeapAllocator_InsertUninitialized(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 16);
}
}   // namespace ns_BSTArray_CombatCoverSegment_BSTArrayHeapAllocator_InsertUninitialized

// @f4 0x141007630  bscore/BSTArray.inl:1478
namespace ns_BSTArray_CombatCoverSegment_BSTArrayHeapAllocator_MoveItems {
struct CombatCoverSegment;  // CombatCoverSegment

// BSTArray<CombatCoverSegment, BSTArrayHeapAllocator>
struct CombatCoverSegmentArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CombatCoverSegmentArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 16  /* sizeof(CombatCoverSegment) */);
}
}   // namespace ns_BSTArray_CombatCoverSegment_BSTArrayHeapAllocator_MoveItems

// @f4 0x141007660  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_CombatCoverReservation {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_CombatCoverReservation()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_CombatCoverReservation

// @f4 0x141007670  game/ai/combat/CombatCoverUtilities.h:494
namespace ns_CombatCoverLocation_QActor {
// CombatCoverLocation_QActor: returns the 32-bit handle at +0xA4 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct CombatCoverLocation {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t CoverEdge_hEdge_pNavMeshInfo;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t CoverEdgeSegment_fOffsetArray;  // 70
    uint64_t CoverEdgeSegment_fLOSOffsetArray;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint32_t ThreatLocation_z;  // A0
    uint32_t hActor;  // A4

    Handle CombatCoverLocation_QActor();
};

Handle CombatCoverLocation::CombatCoverLocation_QActor()
{
    return Handle(hActor);
}
}   // namespace ns_CombatCoverLocation_QActor

// @f4 0x141007680  game/ai/combat/CombatCoverUtilities.h:266
// An object holding a float value at +0x18.
struct ScaledValueObject
{
	void* unk00;
	void* unk08;
	void* unk10;
	float m_value;  // 18

	float CombatCoverSearchData_QActorWidth() const;
};

// Returns twice the value at +0x18.
float ScaledValueObject::CombatCoverSearchData_QActorWidth() const
{
	return m_value * 2.0f;
}

// @f4 0x141007690  game/ai/combat/CombatCoverMap.h:62
void* CombatCoverReservation_QCoverEdge(void* value)
{
    return value;
}

// @f4 0x1410076a0  game/ai/combat/CombatCoverUtilities.h:493
namespace ns_CombatCoverLocation_QCoverEdgeSegment {
struct CombatCoverLocation {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t CoverEdge_hEdge_pNavMeshInfo;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint8_t unk68;
    void* QCoverEdgeSegment();
};

void* CombatCoverLocation::QCoverEdgeSegment() {
    return &unk68;
}
}   // namespace ns_CombatCoverLocation_QCoverEdgeSegment

// @f4 0x1410076b0  game/ai/combat/CombatCoverUtilities.h:501
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
};
int CombatCoverLocation_QCoverKey(const UnknownRecord* record)
{
    return record->unk5c;
}

// @f4 0x1410076c0  game/ai/combat/CombatCoverMap.h:43
__int64 CombatCoverSegment_QCoverLocation(const __int64* value)
{
    return *value;
}

// @f4 0x1410076d0  game/ai/combat/CombatCoverUtilities.h:502
namespace ns_CombatCoverLocation_QCoverOffset {
struct CombatCoverLocation {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8;
    float fCoverOffset;
    float QCoverOffset();
};

// src: reasoned - field accessor at offset 0xb0
float CombatCoverLocation::QCoverOffset()
{
    return fCoverOffset;
}
}   // namespace ns_CombatCoverLocation_QCoverOffset

// @f4 0x1410076e0  game/ai/combat/CombatCoverUtilities.h:415
namespace ns_CombatCoverSearch_QCurrentCoverOffset {
struct CombatCoverSearch {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8; void* f0b0; void* f0b8; void* f0c0; void* f0c8; void* f0d0; void* f0d8; void* f0e0; void* f0e8; void* f0f0; void* f0f8; void* f100; void* f108; void* f110; void* f118; void* f120; void* f128; void* f130; void* f138; void* f140; void* f148; void* f150; void* f158; void* f160;
    float fCurrentCoverOffset;
    float QCurrentCoverOffset();
};

// src: reasoned - field accessor at offset 0x168
float CombatCoverSearch::QCurrentCoverOffset()
{
    return fCurrentCoverOffset;
}
}   // namespace ns_CombatCoverSearch_QCurrentCoverOffset

// @f4 0x1410076f0  game/ai/combat/CombatCoverUtilities.h:172
namespace ns_CombatCoverEdge_QEdgeVector {
struct CombatCoverEdge {
    uint64_t hEdge_pNavMeshInfo;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t Normal_z;
    uint8_t unk3C;
    void* QEdgeVector();
};

void* CombatCoverEdge::QEdgeVector() {
    return &unk3C;
}
}   // namespace ns_CombatCoverEdge_QEdgeVector

// @f4 0x141007700  game/ai/combat/CombatCoverMap.h:46
// The object whose third float member is read.
struct FloatHolder
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    float value;
};

float CombatCoverSegment_QEnd(FloatHolder* self)
{
    return self->value;
}

// @f4 0x141007710  game/ai/combat/CombatCoverUtilities.h:108
// CombatCoverData_QFlag: true if any mask bit is set in the word at 0x6.
// src: reasoned â€” test/setne pair is a bool bit test (Q4).
bool CombatCoverData_QFlag(void* self, unsigned short mask) {
    return (*(unsigned short*)((char*)self + 6) & mask) != 0;
}

// @f4 0x141007720  game/ai/combat/CombatCoverMap.h:44
namespace ns_CombatCoverSegment_QFree {
class CombatCoverLocation;
struct CombatCoverSegment {
    CombatCoverLocation* pCoverLocation;
    bool QFree();
};

// src: reasoned — true when the pointer field is null
bool CombatCoverSegment::QFree()
{
    return !pCoverLocation;
}
}   // namespace ns_CombatCoverSegment_QFree

// @f4 0x141007730  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_CombatCoverMap {
extern char BSTSingletonSDMBase_pinstanceS_CombatCoverMap;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_CombatCoverMap() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_CombatCoverMap() const
{
    return &BSTSingletonSDMBase_pinstanceS_CombatCoverMap;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_CombatCoverMap

// @f4 0x141007740  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_unsigned_int_CombatCoverReservation_QKey(void* value)
{
    return value;
}

// @f4 0x141007750  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_CombatCoverReservation(void* value)
{
    return value;
}

// @f4 0x141007760  game/ai/combat/CombatCoverUtilities.h:114
// CombatCoverData_QLeftEdgeOpen: low bit of the signed word at 0x6.
// src: reasoned â€” movsx of a signed short field (Q4).
int CombatCoverData_QLeftEdgeOpen(void* self) {
    return (*(short*)((char*)self + 6)) & 1;
}

// @f4 0x141007770  game/ai/combat/CombatCoverUtilities.h:173
// The object whose float at 0x48 is read.
struct WideFloatHolder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    float value;
};

float CombatCoverEdge_QLength(WideFloatHolder* self)
{
    return self->value;
}

// @f4 0x141007780  game/ai/combat/CombatCoverUtilities.h:216
// An object holding a float interval at +0x8 (start) and +0xC (end).
struct FloatInterval
{
	void* unk00;
	float m_start;  // 08
	float m_end;    // 0C

	float CombatCoverEdgeSegment_QLength() const;
};

// Returns the length of the interval, end minus start.
float FloatInterval::CombatCoverEdgeSegment_QLength() const
{
	return m_end - m_start;
}

// @f4 0x141007790  game/ai/combat/CombatCoverUtilities.h:122
// An object with a signed 16-bit flag word at +0x6 (its earlier fields are not known here).
struct ShortFlagObject
{
	int unk00;
	short unk04;
	short m_flags;  // 06

	unsigned int CombatCoverData_QNarrowCover() const;
};

// Bit 2 of the flag word, as 0 or 1.
unsigned int ShortFlagObject::CombatCoverData_QNarrowCover() const
{
	return (m_flags & 4u) >> 2;
}

// @f4 0x1410077a0  game/ai/combat/CombatCoverUtilities.h:213
struct CombatCoverEdgeSegment {
    void* f00;
    float value;
    float QOffset(unsigned int index);
};

// src: reasoned — indexed float array read
float CombatCoverEdgeSegment::QOffset(unsigned int index)
{
    return (&value)[index];
}

// @f4 0x1410077b0  game/ai/combat/CombatCoverUtilities.h:115
namespace ns_CombatCoverData_QRightEdgeOpen {
struct Record
{
    unsigned int field00;
    unsigned short field04;
    short flags;
};

// src: reasoned - extracts bit one from the signed 16-bit flag field.
int GetShortSecondFlag(const Record* record)
{
    return (static_cast<unsigned int>(record->flags) & 2u) >> 1;
}
}   // namespace ns_CombatCoverData_QRightEdgeOpen

// @f4 0x1410077c0  game/ai/combat/CombatCoverMap.h:45
struct C {
    long long unk00;
    float unk08;
};

float CombatCoverSegment_QStart(C* self)
{
    return self->unk08;
}

// @f4 0x1410077d0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_CombatCoverReservation {
extern char BSTScatterTableKernel_deadbeef_CombatCoverReservation;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_CombatCoverReservation() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_CombatCoverReservation() const
{
    return &BSTScatterTableKernel_deadbeef_CombatCoverReservation;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_CombatCoverReservation

// @f4 0x1410077e0  bscore/BSTScatterTable.h:1616
namespace ns_BSTScatterTableDefaultKVStorage_QValue_CombatCoverReservation {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_CombatCoverReservation(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_CombatCoverReservation

// @f4 0x1410077f0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_CombatCoverReservation {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_CombatCoverReservation(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_CombatCoverReservation

// @f4 0x141007800  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_CombatCoverReservation {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};


// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_CombatCoverReservation_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_CombatCoverReservation();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_CombatCoverReservation() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_CombatCoverReservation_BSTScatterTableHeapAllocator(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_CombatCoverReservation

// @f4 0x141007910  bscore/BSTArray.inl:1040
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
};

void BSTArray_CombatCoverSegment_BSTArrayHeapAllocator_Remove(ArrayStorage* array, uint32_t first, uint32_t count)
{
    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 16);
        array->elements.size -= count;
    }
}

// @f4 0x141007970  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_CombatCoverReservation {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_CombatCoverReservation(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_CombatCoverReservation(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_CombatCoverReservation(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_CombatCoverReservation

// @f4 0x1410079c0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_CombatCoverReservation {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_CombatCoverReservation(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_CombatCoverReservation(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_CombatCoverReservation(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_CombatCoverReservation

// @f4 0x1410079e0  bscore/bsthashmap.h:410
namespace ns_BSTHashMapBase_RemoveAt_CombatCoverReservation {
void BSTScatterTableBase_RemoveAtImpl_CombatCoverReservation(void*, void*);

void* BSTHashMapBase_RemoveAt_CombatCoverReservation(void* apArg1, void* apArg2)
{
    BSTScatterTableBase_RemoveAtImpl_CombatCoverReservation(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace ns_BSTHashMapBase_RemoveAt_CombatCoverReservation

// @f4 0x141007a00  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_CombatCoverReservation {
// BSTScatterTableBase_RemoveAtImpl_CombatCoverReservation: erases the entry an iterator points at from a scatter table keyed by 32-bit values and returns the
// iterator to the next entry. At the end of a chain the entry is unlinked from its predecessor; otherwise its
// successor is moved into its slot (and visited again when it came from a later slot); then the iterator skips the
// unused entries. A private stand-in of BSTScatterTable (CommonLibF4 BSTHashMap.h) with field names in own words until
// include/ has the type.

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);  // the engine's hash of a 32-bit key

// True while an iterator is inside the entry array on an unused entry.
template <class Entry>
inline bool IsEmptySlot(const Entry* entry, const Entry* end)
{
    return entry < end && entry->next == 0;
}

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        uint64_t value;
        Entry* next;
    };

    struct Iterator
    {
        Iterator(Entry* entry, Entry* end) : entry(entry), end(end) {}

        Entry* entry;
        Entry* end;
    };

    Iterator BSTScatterTableBase_RemoveAtImpl_CombatCoverReservation(Iterator position);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[8];
    Entry* entries;
};

ScatterTable::Iterator ScatterTable::BSTScatterTableBase_RemoveAtImpl_CombatCoverReservation(Iterator aWhere)
{
    Entry* entry = aWhere.entry;
    if (entry)
    {
        if (entry->next)
        {
            Entry* freed;
            if (entry->next == sentinel)
            {
                Entry* previous = &entries[HashKey(entry->key) & (capacity - 1)];
                if (previous != entry)
                {
                    while (previous->next != entry)
                        previous = previous->next;
                    previous->next = sentinel;
                }
                freed = entry;
                ++entry;
            }
            else
            {
                Entry* next = entry->next;
                entry->key = next->key;
                entry->value = next->value;
                entry->next = next->next;
                if (next < entry)
                    ++entry;
                freed = next;
            }
            freed->next = 0;
            ++freeCount;
        }
        while (IsEmptySlot(entry, aWhere.end))
            ++entry;
    }
    return Iterator(entry, aWhere.end);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_CombatCoverReservation

// @f4 0x141007b00  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_CombatCoverReservation {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_CombatCoverReservation(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_CombatCoverReservation(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_CombatCoverReservation(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_CombatCoverReservation

// @f4 0x141007b80  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_CombatCoverReservation_BSTScatterTableHeapAllocator {

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_CombatCoverReservation(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_CombatCoverReservation_BSTScatterTableHeapAllocator(ScatterTable* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_CombatCoverReservation(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_CombatCoverReservation_BSTScatterTableHeapAllocator

// @f4 0x141007cd0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_CombatCoverReservation_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_CombatCoverReservation_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_CombatCoverReservation(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_CombatCoverReservation_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_CombatCoverReservation_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_CombatCoverReservation(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_CombatCoverReservation_BSTScatterTableHeapAllocator

// @f4 0x142ab7bb0  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatCoverMap();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatCoverMap() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatCoverMap);
}

// @f4 0x142ab7be0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatCoverMap()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ab7bf0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatCoverMap {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatCoverMap();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatCoverMap()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatCoverMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatCoverMap

// @f4 0x142ab7c00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatCoverMap {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatCoverMap();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatCoverMap()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatCoverMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatCoverMap

// @f4 0x142ab7c10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatCoverMap {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatCoverMap();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatCoverMap()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatCoverMap);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatCoverMap

// @f4 0x142ab7c20  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatCoverMap {
extern float DEG_1_CombatCoverMap;
extern float DEG_15_CombatCoverMap;

// Derives one global setting from another at startup.
void init_DEG_15_CombatCoverMap()
{
    DEG_15_CombatCoverMap = DEG_1_CombatCoverMap * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatCoverMap

// @f4 0x142ab7c40  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatCoverMap {
extern float DEG_TO_RAD_CombatCoverMap;
extern float DEG_1_CombatCoverMap;

void init_DEG_1_CombatCoverMap()
{
    DEG_1_CombatCoverMap = DEG_TO_RAD_CombatCoverMap;
}
}   // namespace ns_init_DEG_1_CombatCoverMap

// @f4 0x142ab7c60  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatCoverMap[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatCoverMap()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatCoverMap, 0);
}

// @f4 0x142ab7cd0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_CombatCoverMap;
extern float fBS2HkScaleSC_CombatCoverMap;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatCoverMap()
{
    fBS2HkScaleSC_CombatCoverMap = 1.0f / fHk2BSScaleSC_CombatCoverMap;
}

// @f4 0x142ab7cf0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatCoverMap {
extern float DEG_15_CombatCoverMap;
extern float fMaxAngleToConsiderForwardC_CombatCoverMap;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatCoverMap()
{
    fMaxAngleToConsiderForwardC_CombatCoverMap = DEG_15_CombatCoverMap;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatCoverMap

// @f4 0x142ab7d10  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatCoverMap {
extern float DEG_1_CombatCoverMap;
extern float fSmallAngleS_CombatCoverMap;

void init_Movement_Constants_fSmallAngleS_CombatCoverMap()
{
    fSmallAngleS_CombatCoverMap = DEG_1_CombatCoverMap;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatCoverMap

// @f4 0x142ab7d30  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatCoverMap {
extern float DEG_1_CombatCoverMap;
extern float fSmallAngleSpeedS_CombatCoverMap;

void init_Movement_Constants_fSmallAngleSpeedS_CombatCoverMap()
{
    fSmallAngleSpeedS_CombatCoverMap = DEG_1_CombatCoverMap;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatCoverMap

// @f4 0x142ab7d50  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatCoverMap {
extern float fBS2HkScaleSC_CombatCoverMap;
extern float vBS2HkScaleSC_CombatCoverMap;
extern float vBS2HkScaleSC_m128_f32_1_CombatCoverMap;
extern float vBS2HkScaleSC_m128_f32_2_CombatCoverMap;

void init_bhkConvert_vBS2HkScaleSC_CombatCoverMap()
{
	vBS2HkScaleSC_CombatCoverMap = fBS2HkScaleSC_CombatCoverMap;
	vBS2HkScaleSC_m128_f32_1_CombatCoverMap = fBS2HkScaleSC_CombatCoverMap;
	vBS2HkScaleSC_m128_f32_2_CombatCoverMap = fBS2HkScaleSC_CombatCoverMap;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatCoverMap

// @f4 0x142ab7d80  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatCoverMap {
extern float fHk2BSScaleSC_CombatCoverMap;
extern float vHk2BSScaleSC_CombatCoverMap;
extern float vHk2BSScaleSC_m128_f32_1_CombatCoverMap;
extern float vHk2BSScaleSC_m128_f32_2_CombatCoverMap;

void init_bhkConvert_vHk2BSScaleSC_CombatCoverMap()
{
	vHk2BSScaleSC_CombatCoverMap = fHk2BSScaleSC_CombatCoverMap;
	vHk2BSScaleSC_m128_f32_1_CombatCoverMap = fHk2BSScaleSC_CombatCoverMap;
	vHk2BSScaleSC_m128_f32_2_CombatCoverMap = fHk2BSScaleSC_CombatCoverMap;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatCoverMap

// @f4 0x142be9f60
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatCoverMap {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatCoverMap()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatCoverMap

// @f4 0x142be9fc0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatCoverMap {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatCoverMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatCoverMap

// @f4 0x142be9fd0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatCoverMap()
{
}

// @f4 0x142be9fe0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatCoverMap {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatCoverMap()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatCoverMap
