// Functions of shared/regions/TESRegionPointList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint2.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <new>
#include "BSSimpleList.h"
#include <float.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <emmintrin.h>
#include "shared/ListNode.h"
#include "shared/ManagedObject.h"
#include "shared/ValueChainNode.h"

// @f4 0x140296fa0  shared/regions/TESRegionPointList.cpp:32
namespace ns_TESRegionPointList_ScaleResult_Matches {
class TESRegionPoint;
extern float real_3a83126f;
extern bool TESRegionPoint_operator_eq(void* a, void* b);

struct ScaleResult {
    int point_Point_x;
    int point_Point_y;
    float fdist;
    bool Matches(void* other, float value);
};

bool ScaleResult::Matches(void* apPoint, float afDistance)
{
    if (apPoint == 0) {
        return false;
    }
    bool inRange;
    if (afDistance > fdist) {
        float diff = afDistance - fdist;
        inRange = !(diff >= real_3a83126f);
    } else {
        float diff = fdist - afDistance;
        inRange = !(diff >= real_3a83126f);
    }
    if (inRange) {
        if (TESRegionPoint_operator_eq(apPoint, this)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_TESRegionPointList_ScaleResult_Matches

// @f4 0x140297000  shared/regions/TESRegionPointList.cpp:51
struct S {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint8_t flag;
    char pad19[3];
    uint32_t f1c;
    uint32_t f20;
    uint32_t f24;
    uint32_t f28;
    uint32_t f2c;
    uint32_t f30;
};

S* TESRegionPointList_ctor(S* self, uint8_t v)
{
    self->flag = v;
    self->f2c = 0x400;
    self->f30 = 0;
    self->a = 0;
    self->b = 0;
    self->c = 0;
    S* result = self;
    self->f20 = 0x7f7fffff;
    self->f1c = 0x7f7fffff;
    self->f28 = 0xff7fffff;
    self->f24 = 0xff7fffff;
    return result;
}

// @f4 0x140297040  shared/regions/TESRegionPointList.cpp:63
namespace ns_TESRegionPointList_dtor {
struct MemoryManager
{
	void MemoryManager_UpdateInitState(int32_t* a_state);  // one-time singleton setup
	void Deallocate(void* a_block, bool a_aligned);

	static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;  // the MemoryManager singleton
extern int32_t MemoryManager_Instance_uiinitFence;        // its init state (2 = ready)

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
	return MemoryManager_Instance_cbuffer;
}

// src: reasoned - tears down the owner: clears it, frees the buffer at +0x10, then finishes the base teardown.
struct TESRegionPointList
{
	void TESRegionPointList_Clear();
	void BSSimpleList_TESRegionPoint_dtor();
	void TESRegionPointList_dtor();

	uint64_t unk00;   // 00
	uint64_t unk08;   // 08
	void*    buffer;  // 10
};

void TESRegionPointList::TESRegionPointList_dtor()
{
	TESRegionPointList_Clear();
	void* block = buffer;
	if (block)
		MemoryManager::GetSingleton().Deallocate(block, false);
	BSSimpleList_TESRegionPoint_dtor();
}
}   // namespace ns_TESRegionPointList_dtor

// @f4 0x1402972c0  shared/regions/TESRegionPointList.cpp:182
namespace ns_TESRegionPointList_GetDistanceInsideAtMax {
// Stand-in for the pointed-to type until include/ defines it.
struct TESRegionPointList {
    uint8_t unknown0[44];
    int iDistanceInsideAtMax;
    int GetDistanceInsideAtMax();
};

// Reads the value through argument 1.
int TESRegionPointList::GetDistanceInsideAtMax() { return iDistanceInsideAtMax; }
}   // namespace ns_TESRegionPointList_GetDistanceInsideAtMax

// @f4 0x1402972d0  shared/regions/TESRegionPointList.cpp:190
namespace ns_TESRegionPointList_SetDistanceInsideAtMax {
// Stand-in for the owner class until include/ defines it.
struct TESRegionPointList {
    uint8_t unknown0[44];
    int value;
    void SetDistanceInsideAtMax(unsigned int value);
};

// Stores the incoming value into the object's field.
void TESRegionPointList::SetDistanceInsideAtMax(unsigned int aiDistance) { this->value = aiDistance; }
}   // namespace ns_TESRegionPointList_SetDistanceInsideAtMax

// @f4 0x140297670  shared/regions/TESRegionPointList.cpp:309
namespace ns_TESRegionPointList_RemoveRPL {
class TESRegionPoint{public:NiPoint2 Point;};
extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Heap MemoryManager_Instance_cbuffer;
void BSSimpleList_TESRegionPoint_RemoveAll(BSSimpleList<TESRegionPoint*>*,bool,bool);void operator_delete_BGSAIWorldLocation(void*);
class TESRegionPointList:public BSSimpleList<TESRegionPoint*>{public:void*pLastScaleResult;bool bOwnsPointMemory;NiPoint2 Minimums,Maximums;unsigned iDistanceInsideAtMax,iCount;TESRegionPoint*Find(TESRegionPoint*,float);bool RemoveRPL(TESRegionPoint*,float);};
bool TESRegionPointList::RemoveRPL(TESRegionPoint*apPoint,float afMaxDelta){if(!apPoint)return false;BSSimpleList<TESRegionPoint*>*found=this;while(found){if(found->m_item==apPoint)break;found=found->m_pkNext;}if(!found)apPoint=Find(apPoint,afMaxDelta);if(!apPoint)return false;
BSSimpleList<TESRegionPoint*>*next=m_pkNext;if(next||m_item){BSSimpleList<TESRegionPoint*>*current=this;BSSimpleList<TESRegionPoint*>*previous=current;while(current){if(current->m_item==apPoint)break;previous=current;current=current->m_pkNext;}if(current){if(current==this){if(next){m_pkNext=next->m_pkNext;m_item=next->m_item;next->m_pkNext=0;BSSimpleList_TESRegionPoint_RemoveAll(next,false,false);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(next,false);}else m_item=0;}else{previous->m_pkNext=current->m_pkNext;current->m_pkNext=0;BSSimpleList_TESRegionPoint_RemoveAll(current,false,false);if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(current,false);}}}
--iCount;if(bOwnsPointMemory)operator_delete_BGSAIWorldLocation(apPoint);Minimums.x=Minimums.y=FLT_MAX;Maximums.x=Maximums.y=-FLT_MAX;return true;}
}   // namespace ns_TESRegionPointList_RemoveRPL

// @f4 0x1402977f0  shared/regions/TESRegionPointList.cpp:336
namespace ns_TESRegionPointList_Clear {
extern "C" void BSSimpleList_TESRegionPoint_RemoveAll(void* self, void* a, void* b);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct TESRegionPointList {
    void* unk00;
    void* unk08;
    uint8_t unk10[8];
    uint8_t unk18;
    uint8_t unk19[3];
    float unk1c;
    float unk20;
    float unk24;
    float unk28;
    uint8_t unk2c[4];
    uint32_t unk30;
};

extern "C" void TESRegionPointList_Clear(TESRegionPointList* self)
{
    if (self->unk30 > 0) {
        do {
            void* rdi = self->unk08;
            void* rsi = self->unk00;
            if (rdi != nullptr) {
                void* rax = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 8);
                self->unk08 = rax;
                void* rax2 = *reinterpret_cast<void**>(rdi);
                self->unk00 = rax2;
                *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rdi) + 8) = nullptr;
                BSSimpleList_TESRegionPoint_RemoveAll(rdi, nullptr, nullptr);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rdi, false);
            } else {
                self->unk00 = nullptr;
            }
            --self->unk30;
            if (rsi != nullptr && self->unk18 != 0) {
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rsi, false);
            }
        } while (self->unk30 > 0);
    }
    self->unk30 = 0;
    self->unk20 = 3.402823466e+38f;
    self->unk1c = 3.402823466e+38f;
    self->unk28 = -3.402823466e+38f;
    self->unk24 = -3.402823466e+38f;
}
}   // namespace ns_TESRegionPointList_Clear

// @f4 0x140297ae0  shared/regions/TESRegionPointList.cpp:552
namespace ns_TESRegionPointList_RecalculateExtents {
struct TESRegionPointList {
    char pad00[0x1c];
    uint32_t f1c;
    uint32_t f20;
    uint32_t f24;
    uint32_t f28;
    void RecalculateExtents();
};

void TESRegionPointList::RecalculateExtents()
{
    f20 = 0x7f7fffff;
    f1c = 0x7f7fffff;
    f28 = 0xff7fffff;
    f24 = 0xff7fffff;
}
}   // namespace ns_TESRegionPointList_RecalculateExtents

// @f4 0x140297b10  shared/regions/TESRegionPointList.cpp:467
namespace ns_TESRegionPointList_GetMinX {
extern float real_7f7fffff;

struct TESRegionPoint {
    float Point_x;
    float Point_y;
};

struct TESRegionPointList {
    TESRegionPoint* m_item;
    TESRegionPointList* m_pkNext;
    char pad0c[0xc];
    float Minimums_y;
    float GetMinX();
};

float TESRegionPointList::GetMinX()
{
    float m = real_7f7fffff;
    float b = Minimums_y;
    if (!(b >= m))
        return b;
    TESRegionPointList* it = this;
    while (it) {
        TESRegionPoint* n = it->m_item;
        if (!n)
            break;
        float v = n->Point_x;
        if (!(v >= m))
            m = v;
        it = it->m_pkNext;
    }
    return m;
}
}   // namespace ns_TESRegionPointList_GetMinX

// @f4 0x140297b50  shared/regions/TESRegionPointList.cpp:489
namespace ns_TESRegionPointList_GetMaxX {
extern const float real_ff7fffff;
// src: reasoned cached maximum over an optional chain of scalar entries.
float GetMaximumLinkedScalar(const void *owner) {
  const uint8_t *data = static_cast<const uint8_t *>(owner);
  float maximum = real_ff7fffff;
  float cached = *reinterpret_cast<const float *>(data + 0x24);
  if (cached > maximum)
    return cached;
  while (data) {
    const float *value = *reinterpret_cast<const float *const *>(data);
    if (!value)
      break;
    if (*value > maximum)
      maximum = *value;
    data = *reinterpret_cast<const uint8_t *const *>(data + 8);
  }
  return maximum;
}
}   // namespace ns_TESRegionPointList_GetMaxX

// @f4 0x140297b90  shared/regions/TESRegionPointList.cpp:511
namespace ns_TESRegionPointList_GetMinY {
extern float real_7f7fffff;

struct TESRegionPoint {
    float x;
    float y;
};

struct TESRegionPointList {
    TESRegionPoint* data;
    TESRegionPointList* next;
    char pad10[0x10];
    float bound;
    float GetMinY();
};

float TESRegionPointList::GetMinY()
{
    float m = real_7f7fffff;
    float b = bound;
    if (!(b >= m))
        return b;
    TESRegionPointList* it = this;
    while (it) {
        TESRegionPoint* n = it->data;
        if (!n)
            break;
        float v = n->y;
        if (!(v >= m))
            m = v;
        it = it->next;
    }
    return m;
}
}   // namespace ns_TESRegionPointList_GetMinY

// @f4 0x140297bd0  shared/regions/TESRegionPointList.cpp:533
namespace ns_TESRegionPointList_GetMaxY {
extern float real_ff7fffff;

struct TESRegionPoint
{
    uint8_t unknown000[4];
    float unknown004;
};

struct TESRegionPointList
{
    TESRegionPoint* unknown000;
    TESRegionPointList* unknown008;
    uint8_t unknown010[0x18];
    float unknown028;
    float GetMaxY();
};

float TESRegionPointList::GetMaxY()
{
    float best = real_ff7fffff;
    float value = unknown028;
    if (value > best)
        return value;
    TESRegionPointList* current = this;
    do
    {
        TESRegionPoint* node = current->unknown000;
        if (!node)
            break;
        float item = node->unknown004;
        if (item > best)
            best = item;
        current = current->unknown008;
    } while (current);
    return best;
}
}   // namespace ns_TESRegionPointList_GetMaxY

// @f4 0x140297f70  shared/regions/TESRegionPointList.cpp:650
namespace ns_TESRegionPointList_Copy {
// TESRegionPointList::Copy  // src: PDB 1.10.155

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

struct TESRegionPoint;


struct TESRegionPointList
{
    TESRegionPoint* m_item;
    TESRegionPointList* m_pkNext;
    void* pLastScaleResult;
    bool bOwnsPointMemory;
    NiPoint2 Minimums;
    NiPoint2 Maximums;
    unsigned int iDistanceInsideAtMax;
    unsigned int iCount;
    TESRegionPointList* Copy(TESRegionPointList* apCopyInto);
};

TESRegionPoint* TESRegionPoint_Copy(TESRegionPoint* apPoint, void* apUnused);
char TESRegionPointList_Add(TESRegionPointList* apList, TESRegionPoint* apPoint, float afMaxDelta);
void* MemoryManager_Allocate(void* apBuffer, int aSize, int aAlign, bool aZero);
void MemoryManager_Deallocate(void* apBuffer, void* apPtr, bool aZero);
void MemoryManager_UpdateInitState(void* apBuffer, void* apFence);

TESRegionPointList* TESRegionPointList::Copy(TESRegionPointList* apCopyInto)
{
    TESRegionPointList* destination = apCopyInto;
    if (apCopyInto == nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        TESRegionPointList* allocated = (TESRegionPointList*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x38, 0, false);
        if (allocated != nullptr)
        {
            destination = allocated;
            bool ownsMemory = bOwnsPointMemory;
            destination->m_item = nullptr;
            destination->m_pkNext = nullptr;
            destination->iDistanceInsideAtMax = 0x400;
            destination->iCount = 0;
            destination->Minimums.y = FLT_MAX;
            destination->Minimums.x = FLT_MAX;
            destination->bOwnsPointMemory = ownsMemory;
            destination->Maximums.y = -FLT_MAX;
            destination->Maximums.x = -FLT_MAX;
            destination->pLastScaleResult = nullptr;
        }
        else
        {
            destination = nullptr;
        }
    }
    for (TESRegionPointList* current = this; current != nullptr; current = current->m_pkNext)
    {
        if (destination->bOwnsPointMemory)
        {
            TESRegionPoint* copied = TESRegionPoint_Copy(current->m_item, nullptr);
            if (!TESRegionPointList_Add(destination, copied, 0.0f))
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, copied, false);
            }
        }
        else
        {
            TESRegionPointList_Add(destination, current->m_item, 0.0f);
        }
    }
    return destination;
}
}   // namespace ns_TESRegionPointList_Copy

// @f4 0x140298090  shared/regions/TESRegionPointList.cpp:682
namespace ns_TESRegionPointList_Validate {

class TESRegionPoint {
public:
    static bool LineSegmentsIntersect(const TESRegionPoint* apP1, const TESRegionPoint* apP2,
                                      const TESRegionPoint* apP3, const TESRegionPoint* apP4);
};

class TESRegionPointList : public BSSimpleList<TESRegionPoint*> {
public:
    struct ScaleResult;

    bool Validate(bool abMinPointsTest) const;

    ScaleResult* pLastScaleResult;
    bool bOwnsPointMemory;
    NiPoint2 Minimums;
    NiPoint2 Maximums;
    uint32_t iDistanceInsideAtMax;
    uint32_t iCount;
};

// src: PC_PDB_2019 0x140298090
bool TESRegionPointList::Validate(bool abMinPointsTest) const {
    if (abMinPointsTest && iCount < 3) {
        goto fail;
    }

    if (iCount >= 4) {
        const BSSimpleList<TESRegionPoint*>* pNode1 = this;
        const BSSimpleList<TESRegionPoint*>* pNode2 = m_pkNext;
        while (pNode2) {
            const BSSimpleList<TESRegionPoint*>* pNode3 = pNode2->m_pkNext;
            if (!pNode3) {
                break;
            }
            const BSSimpleList<TESRegionPoint*>* pNode4 = pNode3->m_pkNext;
            bool bDone = false;
            do {
                if (!pNode4) {
                    if (pNode1 != this) {
                        pNode4 = this;
                        bDone = true;
                    } else {
                        bDone = true;
                    }
                }
                if (pNode1 && pNode2 && pNode3 && pNode4) {
                    if (TESRegionPoint::LineSegmentsIntersect(pNode1->m_item, pNode2->m_item, pNode3->m_item, pNode4->m_item)) {
                        goto fail;
                    }
                }
                pNode3 = pNode4;
                if (pNode4) {
                    pNode4 = pNode4->m_pkNext;
                }
            } while (!bDone);
            pNode1 = pNode2;
            pNode2 = pNode2->m_pkNext;
        }
    }

    return true;
fail:
    return false;
}
}   // namespace ns_TESRegionPointList_Validate

// @f4 0x140298160  shared/regions/TESRegionPointList.cpp:697
namespace ns_TESRegionPointList_CanAddBetweenPoints {

class TESRegionPoint
{
public:
    static bool PointLiesOnLine(const TESRegionPoint* apLineStart, const TESRegionPoint* apLineEnd, const TESRegionPoint* apPoint, float afDelta);

    NiPoint2 Point;
};

class TESRegionPointList : public BSSimpleList<TESRegionPoint*>
{
public:
    struct ScaleResult;

    TESRegionPoint* Find(TESRegionPoint* apPoint, float afDelta) const;
    bool CanAddBetweenPoints(const TESRegionPoint* apPoint, float afDelta) const;

    ScaleResult* pLastScaleResult;
    bool bOwnsPointMemory;
    NiPoint2 Minimums;
    NiPoint2 Maximums;
    unsigned int iDistanceInsideAtMax;
    unsigned int iCount;
};

// src: PC_PDB_2019 0x140298160
bool TESRegionPointList::CanAddBetweenPoints(const TESRegionPoint* apPoint, float afDelta) const
{
    const BSSimpleList<TESRegionPoint*>* pIter = this;
    if (!apPoint || !(afDelta >= 0.0f) || Find(const_cast<TESRegionPoint*>(apPoint), afDelta))
        return false;
    while (pIter && pIter->m_item)
    {
        const BSSimpleList<TESRegionPoint*>* pNext = pIter->m_pkNext;
        if (pNext && pNext->m_item)
        {
            if (TESRegionPoint::PointLiesOnLine(pIter->m_item, pIter->m_pkNext->m_item, apPoint, afDelta))
                return true;
        }
        else
        {
            if (TESRegionPoint::PointLiesOnLine(pIter->m_item, m_item, apPoint, afDelta))
                return true;
        }
        pIter = pIter->m_pkNext;
    }
    return false;
}
}   // namespace ns_TESRegionPointList_CanAddBetweenPoints

// @f4 0x140298200  shared/regions/TESRegionPointList.cpp:730
namespace ns_TESRegionPointList_SelfIntersects {
// addr: 0x140298200
// src: public PC_PDB_2019 0x140298200

struct TESRegionPoint;

bool TESRegionPoint_LineSegmentsIntersect(const TESRegionPoint* p1, const TESRegionPoint* p2,
                   const TESRegionPoint* p3, const TESRegionPoint* p4);

typedef BSSimpleList<TESRegionPoint*> PointNode;

class TESRegionPointList : public PointNode
{
public:
    bool SelfIntersects(bool abClosePolygon) const;

private:
    void* pLastScaleResult;
    bool bOwnsPointMemory;
    float Minimums[2];
    float Maximums[2];
    unsigned int iDistanceInsideAtMax;
    unsigned int iCount;
};

bool TESRegionPointList::SelfIntersects(bool abClosePolygon) const
{
    if (iCount < 4)
        return false;

    PointNode* next = m_pkNext;
    PointNode* first = (PointNode*)this;

    while (next != nullptr)
    {
        PointNode* second = next->m_pkNext;
        if (second == nullptr)
            break;

        PointNode* third = second->m_pkNext;
        bool wrapped = false;

        do
        {
            if (third == nullptr)
            {
                if (abClosePolygon && first != this)
                {
                    third = (PointNode*)this;
                    wrapped = true;
                }
                else
                {
                    wrapped = true;
                }
            }

            if (first != nullptr && second != nullptr && third != nullptr &&
                TESRegionPoint_LineSegmentsIntersect(first->m_item, next->m_item, second->m_item, third->m_item))
                return true;

            second = third;
            if (third != nullptr)
                third = third->m_pkNext;
        } while (!wrapped);

        first = next;
        next = next->m_pkNext;
    }

    return false;
}
}   // namespace ns_TESRegionPointList_SelfIntersects

// @f4 0x140298800  shared/regions/TESRegionPointList.cpp:950

class TESRegionPoint {
public:
    NiPoint2 position;

    static bool LineSegmentsIntersect(const TESRegionPoint* start, const TESRegionPoint* end,
        const TESRegionPoint* edgeStart, const TESRegionPoint* edgeEnd);
};

class TESRegionPointList : public BSSimpleList<TESRegionPoint*> {
public:
    bool SegmentIntersects(const TESRegionPoint* start, const TESRegionPoint* end) const;

private:
    struct CachedScale;
    CachedScale* cachedScale;
    bool ownsPoints;
    NiPoint2 min, max;
    unsigned int edgeFalloff;
    unsigned int pointCount;
};

// src: PC_PDB_2019 0x140298800
bool TESRegionPointList::SegmentIntersects(const TESRegionPoint* start, const TESRegionPoint* end) const
{
    if (!start || !end || pointCount < 3)
        return false;

    const BSSimpleList<TESRegionPoint*>* node = this;
    do {
        const BSSimpleList<TESRegionPoint*>* next = node->m_pkNext;
        if (!next)
            next = this;
        if (TESRegionPoint::LineSegmentsIntersect(start, end, node->m_item, next->m_item))
            return true;
        node = next;
    } while (node != this);
    return false;
}

// @f4 0x1402989e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESRegionPointList_lambda_0e671296_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESRegionPointList_lambda_0e671296_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESRegionPointList_lambda_0e671296_operator_call

// @f4 0x140298a60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESRegionPointList_lambda_e10049c8_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESRegionPointList_lambda_e10049c8_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESRegionPointList_lambda_e10049c8_operator_call

// @f4 0x140298af0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESRegionPointList_lambda_e9d86f48_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESRegionPointList_lambda_e9d86f48_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESRegionPointList_lambda_e9d86f48_operator_call

// @f4 0x140298b40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESRegionPointList_lambda_e9d86f48_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESRegionPointList_lambda_e9d86f48_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESRegionPointList_lambda_e9d86f48_helper_func_cdecl

// @f4 0x140298bc0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESRegionPointList_lambda_9278667e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESRegionPointList_lambda_9278667e_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESRegionPointList_lambda_9278667e_operator_call

// @f4 0x140298be0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESRegionPointList_lambda_9278667e_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESRegionPointList_lambda_9278667e_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESRegionPointList_lambda_9278667e_helper_func_cdecl

// @f4 0x140298c40
void TESRegionPoint_ctor(void* apThis);

void* TESRegionPointList_ScaleResult_ctor(void* apThis)
{
	TESRegionPoint_ctor(apThis);
	return apThis;
}

// @f4 0x140298c60  bscore/BSSimpleList.inl:40
namespace ns_BSSimpleList_TESRegionPoint_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_TESRegionPoint_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_TESRegionPoint_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_TESRegionPoint_dtor

// @f4 0x140298d00
namespace ns_BSSimpleList_TESRegionPoint_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_TESRegionPoint_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls* BSSimpleList_TESRegionPoint_scalar_deleting_dtor(int flags);
};

Cls* Cls::BSSimpleList_TESRegionPoint_scalar_deleting_dtor(int flags)
{
    BSSimpleList_TESRegionPoint_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_TESRegionPoint_scalar_deleting_dtor

// @f4 0x140298d60  bscore/BSSimpleList.inl:93
namespace ns_BSSimpleList_TESRegionPoint_AddHead {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_TESRegionPoint_AddHead(ValueChainNode* head, void** item, ValueChainNode* (*apAllocateFn)(void* value, void* apArg),
                   void* apArg)
{
    void* value = *item;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (apAllocateFn != 0) {
        node = apAllocateFn(head->value, apArg);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *item;
}
}   // namespace ns_BSSimpleList_TESRegionPoint_AddHead

// @f4 0x140298e00  shared/regions/TESRegionPointList.h:85
// TESRegionPointList_Find_2: 20 bytes.
// Nullary predicate: reports whether the callee returns a non-null result.

void* TESRegionPointList_Find();

bool TESRegionPointList_Find_2()
{
    return TESRegionPointList_Find() != 0;
}

// @f4 0x140298e90  bscore/BSSimpleList.inl:125
namespace ns_BSSimpleList_TESRegionPoint_Remove {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);

// Singly linked list whose first node is stored inline in the list.
struct ListNode
{
    void* item;
    ListNode* next;
};

typedef void (*NodeDeleter)(ListNode* node, void* context);

void BSSimpleList_TESRegionPoint_RemoveAll(ListNode* node, int flags);

// Removes the first node holding *item; the removed node goes to deleter, or is freed when there is none.
void BSSimpleList_TESRegionPoint_Remove(ListNode* list, void* const* item, NodeDeleter apDeallocateFn, void* apArg)
{
    void* value = *item;
    if (!value)
        return;
    ListNode* second = list->next;
    if (!second && !list->item)
        return;
    ListNode* prev = list;
    ListNode* node = list;
    do {
        if (node->item == value)
            break;
        prev = node;
        node = node->next;
    } while (node);
    if (!node)
        return;
    if (node == list) {
        if (second) {
            list->next = second->next;
            list->item = second->item;
            second->next = 0;
            if (apDeallocateFn)
                apDeallocateFn(second, apArg);
            else
            {
                BSSimpleList_TESRegionPoint_RemoveAll(second, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, second, false);
            }
        } else {
            list->item = 0;
        }
    } else {
        prev->next = node->next;
        node->next = 0;
        if (apDeallocateFn)
            apDeallocateFn(node, apArg);
        else
        {
            BSSimpleList_TESRegionPoint_RemoveAll(node, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
        }
    }
}
}   // namespace ns_BSSimpleList_TESRegionPoint_Remove

// @f4 0x140298fc0  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_TESRegionPoint_RemoveAll {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ListNode
{
    void* value;
    ListNode* next;
};

typedef void (*ReleaseNode)(ListNode* node, void* context);

void BSSimpleList_TESRegionPoint_RemoveAll(ListNode* head, ReleaseNode apDeallocateFn, void* apArg)
{
    while (head->next)
    {
        ListNode* following = head->next->next;
        head->next->next = 0;
        if (apDeallocateFn)
        {
            apDeallocateFn(head->next, apArg);
        }
        else
        {
            ListNode* node = head->next;
            if (node)
            {
                BSSimpleList_TESRegionPoint_RemoveAll(node, 0, 0);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
            }
        }
        head->next = following;
    }
    head->value = 0;
}
}   // namespace ns_BSSimpleList_TESRegionPoint_RemoveAll

// @f4 0x140299090  bscore/BSSimpleList.inl:190
namespace ns_BSSimpleList_TESRegionPoint_RemoveHead {
struct ListNode
{
    void* item;
    ListNode* next;
};

// Hands out the first node's item and unlinks the node.
struct ItemList
{
    void* current;
    ListNode* head;
};

struct NodePool;

typedef void (*NodeCallback)(ListNode* node, void* context);

void BSSimpleList_TESRegionPoint_RemoveAll(ListNode* node, int arg1, int arg2);
void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void MemoryManager_Deallocate(NodePool* pool, void* memory, int flags);

extern NodePool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSSimpleList_TESRegionPoint_RemoveHead(ItemList* list, NodeCallback apDeallocateFn, void* apArg)
{
    ListNode* node = list->head;
    if (node != NULL)
    {
        list->head = node->next;
        list->current = node->item;
        node->next = NULL;

        if (apDeallocateFn != NULL)
        {
            apDeallocateFn(node, apArg);
        }
        else
        {
            BSSimpleList_TESRegionPoint_RemoveAll(node, 0, 0);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
    }
    else
    {
        list->current = NULL;
    }
}
}   // namespace ns_BSSimpleList_TESRegionPoint_RemoveHead

// @f4 0x1429bf790  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESRegionPointList[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESRegionPointList()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESRegionPointList, 0);
}
