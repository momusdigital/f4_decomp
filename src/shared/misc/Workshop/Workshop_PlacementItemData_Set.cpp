#define NIPOINT3_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "NiAVObject.h"
#include "NiExtraData.h"
#include "Workshop_PlacementItemData.h"
#include "Setting.h"
#include "TESObjectREFR.h"
#include "ActorValue.h"
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"
#include "NiMatrix3.h"
#include <intrin.h>
#include <math.h>
#include <float.h>
#include <stdlib.h>
#include <new>
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "types/BGSKeyword.h"
#include "types/Projectile.h"
#include "shared/NiQuaternion.h"
#include "types/BSTObjectArenaScrapAlloc.h"

class TESBoundObject : public TESForm {};
namespace BSConnectPoint {
class Parent : public BSIntrusiveRefCounted {
public:
    BSFixedString ParentName, Name;
    NiQuaternion Rotation;
    static __forceinline void operator delete(void *memory) {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;
typedef BSTSmartPointer<BSConnectPoint::Parent, BSTSmartPointerIntrusiveRefCount> SnapPoint;
// GetHandle returns its result through the second argument after the reference.
extern RefHandle *TESObjectREFR_GetHandle(TESObjectREFR *self, RefHandle *result);
extern bool TESContainer_ContainerCanHoldForm(const TESForm *form);
extern bool TESObjectREFR_IsSpline(const TESObjectREFR *self);
extern bool GetSpecialCoordinate(const TESObjectREFR &, const BSFixedString &, NiPoint3 &, float *);
extern bool GetSpecialSnapPoint(const TESObjectREFR &, const BSFixedString &, SnapPoint &);
extern TESObjectREFR *TESObjectREFR_FindReferenceFor3D(NiAVObject *object);
extern bool bhkNPCollisionObject_GetAabb(const bhkNPCollisionObject *self, hkAabb &bounds);
extern TESBoundObject *TESObjectREFR_GetOriginalObjectReference(const TESObjectREFR *self);
extern NiExtraData *NiObjectNET_GetExtraData(const NiObjectNET *self, const BSFixedString &key);

// The primary table continues past the form methods.
struct ReferenceSlots {
    void *formAndReferenceMethods[140];
    NiAVObject *(*Get3D)(TESObjectREFR *);
    void *sceneMethods[6];
    // Both bound queries take a temporary result buffer after the object.
    NiPoint3 *(*GetBoundMin)(TESObjectREFR *, NiPoint3 *);
    NiPoint3 *(*GetBoundMax)(TESObjectREFR *, NiPoint3 *);
    void *placementMethods[32];
    const Projectile *(*IsProjectile)(const TESObjectREFR *);
};
static inline const ReferenceSlots &ReferenceMethods(TESObjectREFR &ref) {
    return **reinterpret_cast<const ReferenceSlots *const *>(&ref);
}
struct KeywordSlots {
    void *destroy;
    bool (*HasKeyword)(IKeywordFormBase *, BGSKeyword *, const void *);
};
static inline bool HasKeyword(IKeywordFormBase &keywords, BGSKeyword *key) {
    return (*reinterpret_cast<const KeywordSlots *const *>(&keywords))->HasKeyword(&keywords, key, 0);
}
static inline TESBoundObject *Original(TESObjectREFR *ref) {
    TESObjectREFR *placed = ref->cFormType == 0x41 ? ref : 0;
    return placed ? TESObjectREFR_GetOriginalObjectReference(ref) : ref->data.pObjectReference;
}
static inline bool CanStore(TESObjectREFR &ref) {
    bool nonProjectile = !ReferenceMethods(ref).IsProjectile(&ref);
    return TESContainer_ContainerCanHoldForm(ref.data.pObjectReference) && nonProjectile;
}

template<class T, class Alloc, unsigned N>
class BSTObjectArena : private Alloc {
    struct Page { T values[N]; Page *next; };
    Page *head, **next, *tail, *free;
    T *endValue, *firstValue;
    unsigned size;
public:
    BSTObjectArena() : head(0), next(&head), tail(0), free(0), endValue(0), firstValue(0), size(0) {}
    ~BSTObjectArena();
};
class bhkNPCollisionObject {
public:
    void *vtable;
    unsigned refCount;
    NiAVObject *target;
};
struct ShapeSlots {
    void *baseMethods[6];
    void (*GetAabb)(hknpShape *, const hkTransformf &, hkAabb &);
};
class hknpShape {
public:
    const ShapeSlots *vtable;
};
typedef BSTObjectArena<bhkNPCollisionObject *, BSTObjectArenaScrapAlloc, 32> BodyArena;
extern void bhkUtilFunctions_GatherNPCollisionObjects(NiAVObject *, BodyArena &);
extern void CreateDropProxy(const BodyArena &, bool, float, BSTArray<hknpShape *, BSTArrayHeapAllocator> &);
extern bool BSTObjectArena_CopyTo_bhkNPCollisionObject(const BodyArena *, BSTArray<bhkNPCollisionObject *, BSTArrayHeapAllocator> &);
struct SnapVisitor {
    BSConnectPoint::Parent **previous;
    Workshop::PlacementItemData **item;
};
struct ConnectPointData : NiExtraData {
    BSTArray<SnapPoint, BSTArrayHeapAllocator> points;
};
extern void BSTArray_ForEach_lambda_83bbf3b8(BSTArray<SnapPoint, BSTArrayHeapAllocator> *, SnapVisitor &);

extern ActorValueInfo *WorkshopOverrideXYBoundAV_pForm, *WorkshopOverrideXBoundMinAV_pForm, *WorkshopOverrideXBoundMaxAV_pForm, *WorkshopOverrideYBoundMinAV_pForm;
extern ActorValueInfo *WorkshopOverrideYBoundMaxAV_pForm, *WorkshopOverrideZBoundMinAV_pForm, *WorkshopOverrideZBoundMaxAV_pForm, *WorkshopStacksWhenSnappedAV_pForm, *MustSnapAVObject_pForm;
extern BGSKeyword *MustSnapObject_pForm;
extern float fBS2HkScaleSC_Workshop;
extern SettingT<GameSettingCollection> Workshop_fWorkshopItemConnectPointQueryRadius, Workshop_fWorkshopSnapIntersectTolerance, Workshop_fMinIntersectToleranceMult;
extern BSFixedString FixedStrings_strOriginPointString, FixedStrings_strRotationPointString, FixedStrings_strSinkMaxPointString, FixedStrings_strForwardCastPointString, BSConnectPoint_Parents_TagS;
extern const hkTransformf g_vectorfConstants_29_m128_f32_0;
extern unsigned anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_09033b36;
extern BSFixedString anonymous_namespace_ForEachConnectPoint_lambda_09033b36_parentNameStr;
extern void atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_lambda_09033b36();

template<class T>
static inline bool Empty(const BSTArray<T, BSTArrayHeapAllocator> &items) { return items.size == 0; }
template<class T>
static inline T *First(BSTArray<T, BSTArrayHeapAllocator> &items) {
    return Empty(items) ? 0 : static_cast<T *>(items.QBuffer());
}
template<class T>
static inline T *Last(BSTArray<T, BSTArrayHeapAllocator> &items) {
    return Empty(items) ? 0 : static_cast<T *>(items.QBuffer()) + items.size;
}

static __forceinline bool Matches(TESObjectREFR &ref, const RefHandle &item) {
    RefHandle current;
    return *TESObjectREFR_GetHandle(&ref, &current) == item;
}

static __forceinline NiPoint3 BoundExtent(TESObjectREFR &ref, NiPoint3 &&low = NiPoint3(), NiPoint3 &&high = NiPoint3()) {
    const NiPoint3 &minimum = *ReferenceMethods(ref).GetBoundMin(&ref, &low);
    return *ReferenceMethods(ref).GetBoundMax(&ref, &high) - minimum;
}

// src: PC_PDB_2019 0x14024b8a0
void Workshop::PlacementItemData::Set(TESObjectREFR &arPlacementItem) {
    RefHandle handle;
    if (Matches(arPlacementItem, hPlacementItem))
        return;
    Clear();
    IsSet = true;
    hPlacementItem = *TESObjectREFR_GetHandle(&arPlacementItem, &handle);
    ActorValueInfo *avAnythingIsGround = ActorValue::QInstance().pWORKSHOP_ANYTHING_IS_GROUND;
    AnythingIsGround = arPlacementItem.GetActorValue(*avAnythingIsGround) != 0 || CanStore(arPlacementItem);
    ActorValueInfo *avClampUp = ActorValue::QInstance().pWORKSHOP_ITEM_CLAMP_DIRECTION;
    ClampUp = arPlacementItem.GetActorValue(*avClampUp) > 0;
    ActorValueInfo *avIgnoreSimpleIntersection = ActorValue::QInstance().pWORKSHOP_IGNORE_SIMPLE_INTERSECTIONS;
    IgnoreSimpleIntersection = arPlacementItem.GetActorValue(*avIgnoreSimpleIntersection) ? true : false;
    ActorValueInfo *avAllowUnsupportedStacking = ActorValue::QInstance().pWORKSHOP_ALLOW_UNSUPPORTED_STACKING;
    AllowUnsupportedStacking = arPlacementItem.GetActorValue(*avAllowUnsupportedStacking) ? true : false;
    if (TESObjectREFR_IsSpline(&arPlacementItem))
        return;

    XYBoundOverride = 0;
    XBoundMinOverride = 0;
    XBoundMaxOverride = 0;
    YBoundMinOverride = 0;
    YBoundMaxOverride = 0;
    ZBoundMinOverride = 0;
    ZBoundMaxOverride = 0;
    if (WorkshopOverrideXYBoundAV_pForm) XYBoundOverride = arPlacementItem.GetActorValue(*WorkshopOverrideXYBoundAV_pForm);
    if (WorkshopOverrideXBoundMinAV_pForm) XBoundMinOverride = arPlacementItem.GetActorValue(*WorkshopOverrideXBoundMinAV_pForm);
    if (WorkshopOverrideXBoundMaxAV_pForm) XBoundMaxOverride = arPlacementItem.GetActorValue(*WorkshopOverrideXBoundMaxAV_pForm);
    if (WorkshopOverrideYBoundMinAV_pForm) YBoundMinOverride = arPlacementItem.GetActorValue(*WorkshopOverrideYBoundMinAV_pForm);
    if (WorkshopOverrideYBoundMaxAV_pForm) YBoundMaxOverride = arPlacementItem.GetActorValue(*WorkshopOverrideYBoundMaxAV_pForm);
    if (WorkshopOverrideZBoundMinAV_pForm) ZBoundMinOverride = arPlacementItem.GetActorValue(*WorkshopOverrideZBoundMinAV_pForm);
    if (WorkshopOverrideZBoundMaxAV_pForm) ZBoundMaxOverride = arPlacementItem.GetActorValue(*WorkshopOverrideZBoundMaxAV_pForm);
    ActorValueInfo *avSnapPointQueryRadius = ActorValue::QInstance().pWORKSHOP_SNAP_POINT_RADIUS;
    SnapPointQueryRadius = arPlacementItem.GetActorValue(*avSnapPointQueryRadius);
    if (SnapPointQueryRadius <= 0)
        SnapPointQueryRadius = Workshop_fWorkshopItemConnectPointQueryRadius.Float();
    MustSnap = HasKeyword(arPlacementItem, MustSnapObject_pForm);
    bool stacks = false;
    if (WorkshopStacksWhenSnappedAV_pForm && arPlacementItem.GetActorValue(*WorkshopStacksWhenSnappedAV_pForm) != 0)
        stacks = true;
    StacksWhenSnapped = stacks;
    if (!MustSnap && MustSnapAVObject_pForm)
        MustSnap = arPlacementItem.GetActorValue(*MustSnapAVObject_pForm) != 0;

    NiAVObject *root = ReferenceMethods(arPlacementItem).Get3D(&arPlacementItem);
    if (!root)
        return;
    NiPoint3 korigin, maxPoint;
    korigin.z = arPlacementItem.data.Location.z;
    GetSpecialCoordinate(arPlacementItem, FixedStrings_strOriginPointString, korigin, 0);
    float groundZ = korigin.z;
    ZOffset = arPlacementItem.data.Location.z - groundZ;
    if (GetSpecialCoordinate(arPlacementItem, FixedStrings_strSinkMaxPointString, maxPoint, 0))
        SinkDepth = fabsf(maxPoint.z - groundZ);
    if (!ClampUp) {
        SnapPoint ppoint = {0};
        ForwardCast = GetSpecialSnapPoint(arPlacementItem, FixedStrings_strForwardCastPointString, ppoint);
        BSConnectPoint::Parent *point = ppoint.pPtr;
        if (ForwardCast && point) {
            NiMatrix3 rot;
            point->Rotation.ToRotation(rot);
            float rx, ry;
            rot.ToEulerAnglesZXY(ForwardCastZRot, rx, ry);
        }
        if (point && _InterlockedDecrement(reinterpret_cast<long *>(&point->uiRefCount)) == 0) {
            BSConnectPoint::Parent *released = ppoint.pPtr;
            released->~Parent();
            BSConnectPoint::Parent::operator delete(released);
        }
    }

    BodyArena scrapBodyA;
    bhkUtilFunctions_GatherNPCollisionObjects(root, scrapBodyA);
    CreateDropProxy(scrapBodyA, ClampUp, ZOffset, DropProxyA);
    DropProxyExtents.setEmpty();
    for (hknpShape **it = First(DropProxyA), **end = Last(DropProxyA); it != end; ++it) {
        if (*it) {
            hkAabb box;
            (*it)->vtable->GetAabb(*it, g_vectorfConstants_29_m128_f32_0, box);
            DropProxyExtents.includeAabb(box);
        }
    }
    BSTObjectArena_CopyTo_bhkNPCollisionObject(&scrapBodyA, BodyA);
    DropProxyIndex = 0;
    if (BodyA.size > 1) {
        float lowest = FLT_MAX;
        unsigned index = 0;
        bool found = false;
        for (bhkNPCollisionObject **it = First(BodyA), **end = Last(BodyA); it != end; ++it) {
            bhkNPCollisionObject *body = *it;
            if (TESObjectREFR_FindReferenceFor3D(body->target) == &arPlacementItem) {
                found = true;
                hkAabb box;
                if (bhkNPCollisionObject_GetAabb(body, box)) {
                    hkVector4 extent;
                    extent.setSub(box.m_max, box.m_min);
                    float height = extent.getComponent<2>().getReal();
                    if (height < lowest) {
                        lowest = height;
                        DropProxyIndex = index;
                    }
                }
                ++index;
            } else if (found)
                break;
        }
    }
    ActorValueInfo *avIntersectTolerance = ActorValue::QInstance().pWORKSHOP_ITEM_OVERLAP;
    IntersectTolerance = arPlacementItem.GetActorValue(*avIntersectTolerance);
    float tolerance = IntersectTolerance;
    if (tolerance == 0)
        tolerance = Workshop_fWorkshopSnapIntersectTolerance.Float();
    IntersectTolerance = tolerance * fBS2HkScaleSC_Workshop;
    float smallest = FLT_MAX;
    if (BodyA.size > 1) {
        NiPoint3 extent = BoundExtent(arPlacementItem);
        float yz = extent.y < extent.z ? extent.y : extent.z;
        smallest = (extent.x < yz ? extent.x : yz) * fBS2HkScaleSC_Workshop;
    } else if (BodyA.size) {
        hkAabb box;
        bhkNPCollisionObject_GetAabb(static_cast<bhkNPCollisionObject **>(BodyA.QBuffer())[0], box);
        hkVector4 extent;
        extent.setSub(box.m_max, box.m_min);
        smallest = extent.horizontalMin<3>().getReal();
    }
    if (smallest < IntersectTolerance) {
        float scale = Workshop_fMinIntersectToleranceMult.Float();
        IntersectTolerance = scale * smallest;
    }

    TESObjectREFR *ref = &arPlacementItem;
    if (!CanStore(arPlacementItem) ||
        (Original(ref)->sInGameFormFlags & 1)) {
        PlacementItemData *item = this;
        BSConnectPoint::Parent *previous = 0;
        NiAVObject *object = ReferenceMethods(*ref).Get3D(ref);
        if (object) {
            ConnectPointData *data = static_cast<ConnectPointData *>(NiObjectNET_GetExtraData(object, BSConnectPoint_Parents_TagS));
            if (data) {
                if (!(anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_09033b36 & 1)) {
                    anonymous_namespace_ForEachConnectPoint_local_static_guard_lambda_09033b36 |= 1;
                    new (&anonymous_namespace_ForEachConnectPoint_lambda_09033b36_parentNameStr) BSFixedString("WorkshopConnectPoints");
                    atexit(atexit_anonymous_namespace_ForEachConnectPoint_parentNameStr_lambda_09033b36);
                }
                SnapVisitor visitor = {&previous, &item};
                BSTArray_ForEach_lambda_83bbf3b8(&data->points, visitor);
            }
        }
    }
    Recenter = GetSpecialSnapPoint(arPlacementItem, FixedStrings_strRotationPointString, spRecenterPoint);
}
