#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "Workshop_PlacementItemData.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "NiTransform.h"
#include "ActorValue.h"
#include "BSReadWriteLock.h"
#include "BSScrapArray.h"
#include <new>
#include "BSExtraData.h"
#include "NiAVObject.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTArrayIterator.h"
#include "types/BaseExtraList.h"

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;

struct HandleEntry {
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// The static lookup takes the mutable handle and output by reference with no receiver.
// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(RefHandle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut) {
    const unsigned bits = aHandle.iBits;
    if (bits) {
        const unsigned index = bits & 0x1fffff;
        const unsigned age = bits & 0x3e00000;
        HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        spSmartPointerOut = static_cast<TESObjectREFR*>(static_cast<BSHandleRefObject*>(entry.spPointer));
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
            (spSmartPointerOut->m_uiRefCount >> 11) != index) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut != nullptr;
}


class bhkWorld;

// Get3D occupies the virtual slot at byte offset 0x460.
struct ReferenceMethods {
    void *earlierMethods[140];
    NiAVObject *(*Get3D)(const TESObjectREFR *);
};

static inline NiAVObject *Get3D(const TESObjectREFR &ref) {
    return (*reinterpret_cast<ReferenceMethods *const *>(&ref))->Get3D(&ref);
}

// The member call passes the reference first and the handle result buffer second.
extern RefHandle *TESObjectREFR_GetHandle(TESObjectREFR *self, RefHandle *result);

typedef __declspec(align(16)) NiPoint3A AlignedPoint;

static inline AlignedPoint TransformPoint(const NiTransform &transform, const NiPoint3 &point) {
    AlignedPoint translation(transform.m_Translate);
    AlignedPoint rotated;
    rotated.x = transform.m_Rotate.m_pEntry[0].v.x * point.x + transform.m_Rotate.m_pEntry[1].v.x * point.y +
                transform.m_Rotate.m_pEntry[2].v.x * point.z;
    rotated.y = transform.m_Rotate.m_pEntry[0].v.y * point.x + transform.m_Rotate.m_pEntry[1].v.y * point.y +
                transform.m_Rotate.m_pEntry[2].v.y * point.z;
    rotated.z = transform.m_Rotate.m_pEntry[0].v.z * point.x + transform.m_Rotate.m_pEntry[1].v.z * point.y +
                transform.m_Rotate.m_pEntry[2].v.z * point.z;
    AlignedPoint product;
    _mm_store_ps(&product.x, _mm_mul_ps(_mm_load_ps(&rotated.x), _mm_set1_ps(transform.m_fScale)));
    AlignedPoint sum;
    _mm_store_ps(&sum.x, _mm_load_ps(&translation.x));
    _mm_store_ps(&sum.x, _mm_add_ps(_mm_load_ps(&sum.x), _mm_load_ps(&product.x)));
    AlignedPoint result;
    _mm_store_ps(&result.x, _mm_load_ps(&sum.x));
    return result;
}

struct BSAutoReadLock {
    BSReadWriteLock* lock;
    BSAutoReadLock(BSReadWriteLock& l) : lock(&l) { lock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock)
            lock->UnlockRead();
    }
};

extern BSExtraData* BaseExtraList_GetExtraData(const BaseExtraList* self, unsigned char acType);

class ExtraDataList {
public:
    void* refCount;
    BaseExtraList list;
    mutable BSReadWriteLock lock;

    BSExtraData* GetByType(unsigned char type) const
    {
        BSAutoReadLock l(lock);
        return BaseExtraList_GetExtraData(&list, type);
    }
};

class RefrPointer : public NiPointer<TESObjectREFR> {
public:
    explicit RefrPointer(RefHandle &handle) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, *this); }
};

// The second argument addresses the two-word allocator functor on the stack.
extern unsigned int BSTArrayBase_AddUninitialized(BSTArrayBase* self, void* arFunctor, unsigned int auiAllocSize, unsigned int auiElemSize);

extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];   // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];   // BSTArrayBase::IAllocatorFunctor vtable

struct ScrapFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};



template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;
    static void DestructItems(T* next, unsigned count)
    {
        for (unsigned i = 0; i < count; ++i, ++next)
            next->~T();
    }
    ~BSScrapArray()
    {
        if (T* p = static_cast<T*>(data)) {
            DestructItems(p, size);
            Deallocate();
            size = 0;
        }
    }
    T* Data() const { return static_cast<T*>(data); }
    iterator begin()
    {
        T* p = Data();
        if (!size)
            p = 0;
        return iterator(p);
    }
    iterator end()
    {
        T* p = 0;
        if (size)
            p = Data() + size;
        return iterator(p);
    }
    template <class U>
    unsigned Find(const U& item) const
    {
        unsigned index = 0xffffffff;
        for (int i = 0; static_cast<unsigned>(i) < size && index == 0xffffffff; ++i) {
            if (Data()[i] == item)
                index = i;
        }
        return index;
    }
    unsigned Add(const T& item)
    {
        ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        unsigned index = BSTArrayBase_AddUninitialized(this, &functor, capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff)
            new (&Data()[index]) T(item);
        return index;
    }
};

namespace BSConnectPoint {
class Parent {
public:
    char attachment[0x28];
    NiPoint3 position;
};
}
typedef BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> SnapPointPtr;

namespace Workshop {
struct ContextData;
class ExtraData;
}

struct GatherDirectlyConnectedSplines {
    BSScrapArray<RefHandle> splines;
};

struct PowerLinkEndpoints {
    RefHandle* hendpoint1;
    unsigned* linkType1;
    RefHandle* hendpoint2;
    unsigned* linkType2;
};
// The call passes the four captured endpoint addresses in a stack object.
extern void ExtraDataList_ForEachPowerLink_lambda_f072903c(ExtraDataList* self, PowerLinkEndpoints& arFunc);

extern ActorValue& BSTSingletonImplicit_ActorValue_QInstance();
extern bhkWorld* TESObjectCELL_GetbhkWorld(const TESObjectCELL* self);
extern TESObjectREFR* GetSnappedReference_Workshop(const TESObjectREFR& arRefr, const NiPoint3& arConnectPointWS, const bhkWorld& arPhysicsWorld, float aRadius);
extern bool PowerUtils_TransmitsPowerWhenSnapped(const TESObjectREFR& arItem);
extern bool PowerUtils_ItemIsPowerConnection(const TESObjectREFR& arRefr);
// The callback object starts with the array traversed after the call.
extern void ExtraDataList_ForEachPowerLink(ExtraDataList* self, GatherDirectlyConnectedSplines& arFunc);
// The second argument points to the current smart pointer in the wire array.
extern void Workshop_DestroyItem(const Workshop::ContextData& arContext, RefrPointer& arspRefr, bool aPreExisting, bool aRemovingAttachedWire, bool aBatch);
extern void SendHUDMessage_ShowHUDMessage(const char* apcMessageA, const char* apcSoundA, bool abThrottle, bool abWarning);
extern void Workshop_ExtraData_AddConnection(Workshop::ExtraData* self, TESObjectREFR& arRefr0, TESObjectREFR& arRefr1, TESObjectREFR* apConnectionRefr);
extern void PowerUtils_UpdateMovingWirelessItem(TESObjectREFR& arItem, Workshop::ExtraData& arExtra);

extern RefHandle Workshop_hCurrentWorkshop;
extern RefHandle BSUntypedPointerHandle_21_5_hNull;
extern const char* Workshop_sWorkshopRedundantWiresRemoved_uValue_str;

// Our iterator helper (SnapIterator) and ADL begin/end for BSTArray<SnapPointPtr, BSTArrayHeapAllocator>
// (shared Workshop_PlacementItemData.h declares SnapPointsA with layout-only BSTArray).
struct SnapIterator {
    const SnapPointPtr* p;
    explicit SnapIterator(const SnapPointPtr* it) : p(it) {}
    const SnapPointPtr& operator*() const { return *p; }
    SnapIterator& operator++() { ++p; return *this; }
    bool operator!=(const SnapIterator& rhs) const { return p != rhs.p; }
};

static inline SnapIterator begin(const BSTArray<SnapPointPtr, BSTArrayHeapAllocator>& points) {
    return SnapIterator(points.size == 0 ? 0 : static_cast<const SnapPointPtr*>(points.data));
}
static inline SnapIterator end(const BSTArray<SnapPointPtr, BSTArrayHeapAllocator>& points) {
    return SnapIterator(points.size == 0 ? 0 : static_cast<const SnapPointPtr*>(points.data) + points.size);
}

namespace Workshop {
// src: PC_PDB_2019 0x140218740
void CheckSnappedPowerConnections(const Workshop::ContextData& arContext, TESObjectREFR& arItem, const Workshop::PlacementItemData& arItemData)
{
    NiPointer<TESObjectREFR> spworkshop;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(Workshop_hCurrentWorkshop, spworkshop);
    if (spworkshop) {
        Workshop::ExtraData* pExtra = reinterpret_cast<Workshop::ExtraData*>(spworkshop->spExtraList.pPtr->GetByType(0xbf));
        if (!pExtra)
            return;
        const ActorValueInfo& power = *BSTSingletonImplicit_ActorValue_QInstance().pWORKSHOP_SNAP_TRANSMITS_POWER;
        if (arItem.GetActorValue(power) != 0.0f && arItemData.SnapPointsA.size != 0 && Get3D(arItem)) {
            TESObjectCELL* pcell = arItem.pParentCell;
            bhkWorld* pworld = pcell ? TESObjectCELL_GetbhkWorld(pcell) : 0;
            if (Get3D(arItem) && pworld) {
                NiTransform itemTransform;
                BSScrapArray<TESObjectREFR*> snappedRefsA;
                // Q14: position copied before the rotation is built; this local is not in the PDB list.
                const NiPoint3 pos = arItem.data.Location;
                NiMatrix3 rot;
                rot.FromEulerAnglesZXY(arItem.data.Angle.z, arItem.data.Angle.x, arItem.data.Angle.y);
                itemTransform.m_Rotate = rot;
                itemTransform.m_Translate = pos;
                itemTransform.m_fScale = 1.0f;

                for (const SnapPointPtr& snapPoint : arItemData.SnapPointsA) {
                    AlignedPoint worldPoint = TransformPoint(itemTransform, snapPoint.pPtr->position);
                    NiPoint3 snapPointPosition = worldPoint;
                    TESObjectREFR* psnapped = GetSnappedReference_Workshop(arItem, snapPointPosition, *pworld, 8.0f);
                    if (psnapped && PowerUtils_TransmitsPowerWhenSnapped(*psnapped)) {
                        if (snappedRefsA.Find(psnapped) == 0xffffffff)
                            snappedRefsA.Add(psnapped);
                    }
                }

                if (snappedRefsA.size != 0) {
                    BSScrapArray<RefrPointer> wiresToDeleteA;
                    if (PowerUtils_ItemIsPowerConnection(arItem)) {
                        GatherDirectlyConnectedSplines gatherWiresFunc;
                        ExtraDataList_ForEachPowerLink(arItem.spExtraList.pPtr, gatherWiresFunc);
                        for (RefHandle hwire : gatherWiresFunc.splines) {
                            RefrPointer spwire(hwire);
                            if (spwire) {
                                unsigned linkType1 = 0;
                                RefHandle hendpoint2(BSUntypedPointerHandle_21_5_hNull);
                                unsigned linkType2 = 0;
                                RefHandle hendpoint1(BSUntypedPointerHandle_21_5_hNull);
                                // Q14: extra list read before the endpoint callback is built, to match the load order; not in the PDB list.
                                ExtraDataList *links = spwire->spExtraList.pPtr;
                                PowerLinkEndpoints getEndpoints;
                                getEndpoints.hendpoint1 = &hendpoint1;
                                getEndpoints.linkType1 = &linkType1;
                                getEndpoints.hendpoint2 = &hendpoint2;
                                getEndpoints.linkType2 = &linkType2;
                                ExtraDataList_ForEachPowerLink_lambda_f072903c(links, getEndpoints);
                                RefHandle itemHandle;
                                RefrPointer spotherEnd(hendpoint1 == *TESObjectREFR_GetHandle(&arItem, &itemHandle) ? hendpoint2 : hendpoint1);
                                if (spotherEnd && PowerUtils_TransmitsPowerWhenSnapped(*spotherEnd)) {
                                    if (snappedRefsA.Find(spotherEnd) < 0xffffffff)
                                        wiresToDeleteA.Add(spwire);
                                }
                            }
                        }
                    }

                    for (RefrPointer& spwire : wiresToDeleteA)
                        Workshop_DestroyItem(arContext, spwire, true, false, true);

                    if (wiresToDeleteA.size != 0) {
                        const char* pmessage = Workshop_sWorkshopRedundantWiresRemoved_uValue_str;
                        if (pmessage && *pmessage)
                            SendHUDMessage_ShowHUDMessage(pmessage, 0, true, true);
                    }

                    for (TESObjectREFR* psnapped : snappedRefsA) {
                        Workshop_ExtraData_AddConnection(pExtra, arItem, *psnapped, 0);
                        PowerUtils_UpdateMovingWirelessItem(*psnapped, *pExtra);
                    }
                    PowerUtils_UpdateMovingWirelessItem(arItem, *pExtra);
                }
            }
        }
    }
}
}
