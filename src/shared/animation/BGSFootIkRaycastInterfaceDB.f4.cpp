// Functions of shared/animation/BGSFootIkRaycastInterfaceDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include "NiRefObject.h"
#include <string.h>
#include <new>
#include "TESObjectREFR.h"
#include "shared/hkbSpatialQueryInterface.h"
#include "BSHandleRefObject.h"
#include "NiAVObject.h"
#include "shared/HandleManager.h"

// @f4 0x140807ab0  shared/animation/BGSFootIkRaycastInterfaceDB.cpp:615
namespace ns_BGSFootIkRaycastInterfaceDB_QueryFootIKGraphVar {
// src: PC_PDB_2019 0x140807ab0 (Shared/Animation/BGSFootIkRaycastInterfaceDB.cpp)
// Under the cached-character lock, visits every behaviour graph of the reference's animation graph manager to read
// its foot IK graph variables (sync, cast results, enable) into the caller's flags.

// BSSpinLock CachedCharacterMapLockS (not bound yet)
extern BSSpinLock CachedCharacterMapLockS;

// src: PC_PDB_2019 (AnimationSystemUtils::VisithkbGraphFunctor<F>)
template <class F>
struct VisithkbGraphFunctor
{
    F* pFunctor;
};

class BSAnimationGraphManager;

// The query functor (anonymous namespace in the original): where to cache and the flags to fill.
struct QueryFootIKGraphVarFunctor
{
    void* pCharacterCastMap;      // 00 BGSFootIkRaycastInterfaceDB::CharacterCastM
    void* pCachedRaycastArray;    // 08 BGSFootIkRaycastInterfaceDB::CachedRaycastA
    bool* pbSync;                 // 10
    bool* pbCastResults;          // 18
    bool* pbFootIKEnable;         // 20
};

// src: PC_PDB_2019 (BSAnimationGraphManager, reduced)
class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();

    // ForEachAnimationGraph<VisithkbGraphFunctor<QueryFootIKGraphVarFunctor> >
    void ForEachAnimationGraph(VisithkbGraphFunctor<QueryFootIKGraphVarFunctor>& arFunctor);

    volatile long uiRefCount;     // 08
};

// src: PC_PDB_2019 (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>, reduced)
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }

    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (IAnimationGraphManagerHolder)
class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const void* arEventName);
    virtual void EventSuccessfullyProcessed();
    virtual void ModifyInitialAnimationStateImpl(bool abFlag);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspManager) const;
};

// src: PC_PDB_2019 (TESObjectREFR, reduced: the animation graph holder base)
class TESObjectREFR
{
public:
    IAnimationGraphManagerHolder* GetAnimationGraphManagerHolder() { return (IAnimationGraphManagerHolder*)(this + 0x48); }
};

// src: PC_PDB_2019 (BGSFootIkRaycastInterfaceDB)
class BGSFootIkRaycastInterfaceDB
{
public:
    void QueryFootIKGraphVar(TESObjectREFR& arRefr, bool& arbSync, bool& arbCastResults, bool& arbFootIKEnable);

    void* vtable;                     // 00 BSIFootIkRaycastInterfaceDB
    void* pSingletonPad;              // 08 BSTSingletonSDM
    char CharacterCastM[0x30];        // 10
    char CachedRaycastA[0x18];        // 40
};

void BGSFootIkRaycastInterfaceDB::QueryFootIKGraphVar(TESObjectREFR& arRefr, bool& arbSync, bool& arbCastResults, bool& arbFootIKEnable)
{
    BSAutoLock<BSSpinLock> lock(CachedCharacterMapLockS);
    BSTSmartPointer<BSAnimationGraphManager> spmanager;
    if (arRefr.GetAnimationGraphManagerHolder()->GetAnimationGraphManagerImpl(spmanager))
    {
        QueryFootIKGraphVarFunctor queryFootIKGraphVarFunctor = { CharacterCastM, CachedRaycastA, &arbSync, &arbCastResults, &arbFootIKEnable };
        VisithkbGraphFunctor<QueryFootIKGraphVarFunctor> hkbgraphVisitor = { &queryFootIKGraphVarFunctor };
        spmanager->ForEachAnimationGraph(hkbgraphVisitor);
    }
}
}   // namespace ns_BGSFootIkRaycastInterfaceDB_QueryFootIKGraphVar

// @f4 0x140807f10  shared/animation/BGSFootIkRaycastInterfaceDB.cpp:311
namespace ns_CachedRaycastData_castRay_BGSFootIkRaycastInterfaceDB {
// Layouts carry only what this function touches; offsets are real.
// The field named uiUnknown50: meaning unknown.

extern float fBS2HkScaleSC_BGSFootIkRaycastInterfaceDB;  // fBS2HkScaleSC (game-to-Havok scale)

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.h and hkcdRay.inl
struct hkcdRay
{
    __forceinline void setEndPoints(hkVector4fParameter start, hkVector4fParameter end,
                                    hkSimdFloat32Parameter fraction = hkSimdFloat32::getConstant(HK_QUADREAL_1));

    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.inl
__forceinline void hkcdRay_setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction,
                                        hkcdRay* ray)
{
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equalZero());
    hkVector4f invDirection;
    invDirection.setReciprocal<HK_ACC_MID, HK_DIV_SET_MAX>(directionV);
    invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
    ray->m_direction = directionV;
    ray->m_invDirection = invDirection;
}

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.inl
__forceinline void hkcdRay::setEndPoints(hkVector4fParameter start, hkVector4fParameter end,
                                         hkSimdFloat32Parameter fraction)
{
    hkVector4f direction;
    direction.setSub(end, start);
    hkcdRay_setDirection(direction, fraction, this);
    m_origin = start;
}

// src: PDB 1.10.155 (the Bethesda physics world: its base)
class hknpBSWorld : public hkReferencedObject
{
};

// src: PDB 1.10.155 (the filter wrapper: its one word and the constructor)
class CFilter
{
public:
    CFilter(unsigned int iV) { uiFilter = iV; }

    unsigned int uiFilter;
};

// src: PDB 1.10.155 (struct, presets)
struct hknpMaterialId : public hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 0xffff,
        PRESET_DEFAULT = 0
    };

    hknpMaterialId() {}
    hknpMaterialId(Preset aePreset) : hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>(aePreset) {}
};

// src: PDB 1.10.155 (struct, presets)
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 0x7fffffff,
        PRESET_WORLD = 0
    };

    hknpBodyId() {}
    hknpBodyId(Preset aePreset) : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>(aePreset) {}
};

class hknpCollisionFilter;

// src: PDB 1.10.155 (struct, member, the defaults)
struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(hknpMaterialId::INVALID), m_collisionFilterInfo(0), m_userData(0) {}

    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

// src: PDB 1.10.155 (struct, members, the defaults)
struct hknpCollisionQuery
{
    hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }

    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

// src: PDB 1.10.155 (the ray cast query: its base, the ray and the flags word at 0x50)
struct hknpRayCastQuery : public hknpCollisionQuery
{
    hknpRayCastQuery()
    {
        m_flags = 0;
    }

    hkcdRay m_ray;
    uint32_t m_flags;
};

// src: PDB 1.10.155 (struct, enum)
struct hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0
    };
};

// src: PDB 1.10.155 (struct, members, the defaults)
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUint64> m_shapeUserData;
    };

    hknpCollisionResult() { clear(); }

    void clear()
    {
        m_queryType = hknpCollisionQueryType::UNDEFINED;
        m_position.setZero();
        m_normal.setZero();
        m_hitResult = 0;
        m_fraction = 3.40282e+38f;
        m_queryBodyInfo.m_bodyId = hknpBodyId::INVALID;
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::INVALID;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = hknpBodyId::INVALID;
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::INVALID;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
    }

    hkVector4 m_position;
    hkVector4 m_normal;
    hkPadSpu<hkReal> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

// src: PDB 1.10.155 (the ray cast query result: its base)
struct hknpRayCastQueryResult : public hknpCollisionResult
{
};

// src: Havok 2014.1.0 SDK, Physics/Physics/Collide/Query/Collector/hknpCollisionQueryCollector.h
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    // HK_DECLARE_CLASS_ALLOCATOR (HK_FORCE_INLINE in the SDK): frees sizeof(this class), size parameter unnamed
    __forceinline void* __cdecl operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)); }
    __forceinline void __cdecl operator delete(void* p, hk_size_t) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hknpCollisionQueryCollector)); } }
    __forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; }
    __forceinline void __cdecl operator delete(void*, void*) {}

    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>(); }
    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: Havok 2014.1.0 SDK, Physics/Physics/Collide/Query/Collector/hknpClosestHitCollector.h (+ .inl: HK_FORCE_INLINE
// constructor calls reset(); HK_DECLARE_CLASS_ALLOCATOR)
class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    __forceinline void __cdecl operator delete(void* p, hk_size_t) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hknpClosestHitCollector)); } }
    __forceinline void* __cdecl operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)); }
    __forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; }
    __forceinline void __cdecl operator delete(void*, void*) {}

    __forceinline hknpClosestHitCollector() { reset(); }
    virtual ~hknpClosestHitCollector() {}

    virtual void reset() { m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>(); m_hit.clear(); m_hasHit = false; }
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hknpCollisionResult m_hit;
    hkBool m_hasHit;
};

// src: PDB 1.10.155 (the pick data: its members at their offsets, the collector type enumeration, the constructor, HasHit and GetHitFraction)
class bhkPickData
{
public:
    enum COLLECTOR_TYPE
    {
        ALL_HIT = 0,
        CLOSEST_HIT = 1,
        ALL_HIT_TEMP = 2,
        INVALID = 3
    };

    bhkPickData(CFilter aiFilter, const hkVector4f& arFrom, const hkVector4f& arTo) :
        CustomCollideLayers(0),
        pnpCollector(0),
        eCollectorType(INVALID),
        IncrementPickTime(true),
        AllowFailedPicks(true),
        bPickFailed(false)
    {
        npCastQuery.m_filterData.m_collisionFilterInfo = aiFilter.uiFilter;
        npCastQuery.m_ray.setEndPoints(arFrom, arTo);
    }

    bool HasHit() const;
    float GetHitFraction() const;

    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector* pnpCollector;
    COLLECTOR_TYPE eCollectorType;
    bool IncrementPickTime;
    bool AllowFailedPicks;
    bool bPickFailed;
};

// src: PDB 1.10.155 (the world: PickObject)
class bhkWorld
{
public:
    bool PickObject(bhkPickData& arPickData);
};

namespace
{
    // src: PDB 1.10.155 (the foot IK collector: its closest hit base, the world pointer and addHit)
    class hknpBSFootIKCollector : public hknpClosestHitCollector
    {
    public:
        hknpBSFootIKCollector(bhkWorld* apWorld) : pWorld(apWorld) {}
        virtual void addHit(const hknpCollisionResult& hit);

        bhkWorld* pWorld;
    };
}


template<int iIndexBits, int iAgeBits> class BSUntypedPointerHandle;

// src: PDB 1.10.155 (the untyped handle: its bits and the copy constructor; a private stand-in)
template<> class BSUntypedPointerHandle<21, 5>
{
public:
    unsigned int iBits;
};

// src: PDB 1.10.155 (the pointer handle: its base and the copy constructor taken by value at the call; a private stand-in)
template<class THandleRef, class THandleBase> class BSPointerHandle : public THandleBase
{
public:
    BSPointerHandle(const BSPointerHandle<THandleRef, THandleBase>& arHandle) : THandleBase(arHandle) {}
};


// src: PDB 1.10.155 (the cached ray data: its members at their offsets, castRay and ExtractCastInfo)
class CachedRaycastData : public hkbSpatialQueryInterface
{
public:
    virtual hkBool castRay(const hkVector4f& arFromWS, const hkVector4f& arToWS, float& arHitFractionOut,
                           hkVector4f& arNormalWSOut);
    void ExtractCastInfo(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRefr);

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRefr;
    bhkWorld* pWorld;
    unsigned int uiGroup;
    bool bUseWorldRaycast;
    bool bFree;
    bool bGraphSynced;
    bool bGraphCastResults;
    bool bGraphFootIKEnable;
};

// src: PC_PDB_2019 0x140807f10
hkBool CachedRaycastData::castRay(const hkVector4f& arFromWS, const hkVector4f& arToWS, float& arHitFractionOut,
                                  hkVector4f& arNormalWSOut)
{
    ExtractCastInfo(hRefr);

    hkSimdFloat32 scale = hkSimdFloat32::fromFloat(fBS2HkScaleSC_BGSFootIkRaycastInterfaceDB);
    hkVector4f from;
    from.setMul(arFromWS, scale);
    hkVector4f to;
    to.setMul(arToWS, scale);

    bhkPickData pickData(CFilter(uiGroup << 16), from, to);
    pickData.CustomCollideLayers = 0x8002200e;
    if (pWorld)
    {
        hknpBSFootIKCollector castCollector(pWorld);
        pickData.pnpCollector = &castCollector;
        pickData.eCollectorType = bhkPickData::CLOSEST_HIT;
        pWorld->PickObject(pickData);
    }

    bool bHit = pickData.HasHit();
    if (bHit)
    {
        if (pickData.npResult.m_normal.dot<3>(hkVector4f(0.0f, 0.0f, 1.0f, 0.0f)).getReal() > 0.0f)
        {
            arHitFractionOut = pickData.GetHitFraction();
            arNormalWSOut = pickData.npResult.m_normal;
            arNormalWSOut.normalize<3>();
        }
        else
        {
            bHit = false;
        }
    }

    bGraphCastResults = bGraphCastResults || bHit;
    return bHit;
}
}   // namespace ns_CachedRaycastData_castRay_BGSFootIkRaycastInterfaceDB

// @f4 0x1408082d0  shared/animation/BGSFootIkRaycastInterfaceDB.cpp:378
namespace ns_CachedRaycastData_ExtractCastInfo {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : kHandle(arHandle.kHandle) {}
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        kHandle.uiBits = arHandle.kHandle.uiBits;
        return *this;
    }

    Handle kHandle;
};


// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};


// src: PC_PDB_2019 (CFilter: a collision filter; the system group in the high 16 bits)
class CFilter
{
public:
    CFilter(const CFilter& arFilter) : uiFilter(arFilter.uiFilter) {}
    unsigned short GetSystemGroup() const { return static_cast<unsigned short>(uiFilter >> 16); }

    unsigned int uiFilter;
};

// src: PC_PDB_2019 (bhkNPCollisionObject)
class bhkNPCollisionObject
{
public:
    CFilter GetCollisionFilterInfo() const;
};

void* bhkNPCollisionObject_GetWorld(const bhkNPCollisionObject* apObject);   // the physics system of a collision object

// src: PC_PDB_2019 (bhkCharacterController: its world from virtual slot 64)
class bhkCharacterController
{
public:
    virtual ~bhkCharacterController();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual void unresolved_vfunc_58();
    virtual void unresolved_vfunc_59();
    virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61();
    virtual void unresolved_vfunc_62();
    virtual void unresolved_vfunc_63();
    virtual void* GetWorld() const;   // slot 64 (+0x200)

    CFilter bhkNPCollisionObject_GetCollisionFilterInfo() const;   // GetCollisionFilterInfo (shared with bhkNPCollisionObject's)
};

namespace bhkUtilFunctions
{
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

// src: PC_PDB_2019 (TESObjectREFR: its form type at 0x1a, its BSHandleRefObject at 0x20; virtual functions up to Get3D)
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void unresolved_vfunc_10();
    virtual void unresolved_vfunc_11();
    virtual void unresolved_vfunc_12();
    virtual void unresolved_vfunc_13();
    virtual void unresolved_vfunc_14();
    virtual void unresolved_vfunc_15();
    virtual void unresolved_vfunc_16();
    virtual void unresolved_vfunc_17();
    virtual void unresolved_vfunc_18();
    virtual void unresolved_vfunc_19();
    virtual void unresolved_vfunc_20();
    virtual void unresolved_vfunc_21();
    virtual void unresolved_vfunc_22();
    virtual void unresolved_vfunc_23();
    virtual void unresolved_vfunc_24();
    virtual void unresolved_vfunc_25();
    virtual void unresolved_vfunc_26();
    virtual void unresolved_vfunc_27();
    virtual void unresolved_vfunc_28();
    virtual void unresolved_vfunc_29();
    virtual void unresolved_vfunc_30();
    virtual void unresolved_vfunc_31();
    virtual void unresolved_vfunc_32();
    virtual void unresolved_vfunc_33();
    virtual void unresolved_vfunc_34();
    virtual void unresolved_vfunc_35();
    virtual void unresolved_vfunc_36();
    virtual void unresolved_vfunc_37();
    virtual void unresolved_vfunc_38();
    virtual void unresolved_vfunc_39();
    virtual void unresolved_vfunc_40();
    virtual void unresolved_vfunc_41();
    virtual void unresolved_vfunc_42();
    virtual void unresolved_vfunc_43();
    virtual void unresolved_vfunc_44();
    virtual void unresolved_vfunc_45();
    virtual void unresolved_vfunc_46();
    virtual void unresolved_vfunc_47();
    virtual void unresolved_vfunc_48();
    virtual void unresolved_vfunc_49();
    virtual void unresolved_vfunc_50();
    virtual void unresolved_vfunc_51();
    virtual void unresolved_vfunc_52();
    virtual void unresolved_vfunc_53();
    virtual void unresolved_vfunc_54();
    virtual void unresolved_vfunc_55();
    virtual void unresolved_vfunc_56();
    virtual void unresolved_vfunc_57();
    virtual void unresolved_vfunc_58();
    virtual void unresolved_vfunc_59();
    virtual void unresolved_vfunc_60();
    virtual void unresolved_vfunc_61();
    virtual void unresolved_vfunc_62();
    virtual void unresolved_vfunc_63();
    virtual void unresolved_vfunc_64();
    virtual void unresolved_vfunc_65();
    virtual void unresolved_vfunc_66();
    virtual void unresolved_vfunc_67();
    virtual void unresolved_vfunc_68();
    virtual void unresolved_vfunc_69();
    virtual void unresolved_vfunc_70();
    virtual void unresolved_vfunc_71();
    virtual void unresolved_vfunc_72();
    virtual void unresolved_vfunc_73();
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual NiAVObject* Get3D(bool abFirstPerson) const;   // slot 139 (+0x458)

    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData08[0x12];
    unsigned char cFormType;             // 0x1a
    char cFormData1B[0x05];
    BSHandleRefObject kHandleRefObject;  // 0x20
};

enum
{
    FORM_TYPE_ACHR = 0x41,
};

// src: PC_PDB_2019 (TESRace: its flags at 0x1a0)
class TESRace
{
public:
    // Whether the race's collision ignores its own actor (flag 17; name assumed).
    bool GetIgnoreSelfCollision() const { return (uiFlags >> 17) & 1; }

    char cData000[0x1a0];
    unsigned int uiFlags;   // 0x1a0
};

// src: PC_PDB_2019 (Actor: its race at 0x418)
class Actor : public TESObjectREFR
{
public:
    bhkCharacterController* GetCharController() const;

    char cActorData030[0x3e8];
    TESRace* pRace;   // 0x418
};


// src: PC_PDB_2019 (BSPointerHandleManagerInterface)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arspObject) throw();
};

extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;   // the invalid reference handle

// src: PC_PDB_2019 (CachedRaycastData: the reference at 0x08, its physics world at 0x10, its collision group at 0x18)
class bhkWorld;
class CachedRaycastData
{
public:
    void ExtractCastInfo(BSPointerHandle<TESObjectREFR> ahRefr);

    char cData00[0x08];
    BSPointerHandle<TESObjectREFR> hRef;   // 0x08
    void* pWorld;                          // 0x10
    unsigned int uiCollisionGroup;         // 0x18
    bool bIgnoreRef;                       // 0x1c (name assumed)
};

// Takes the reference's physics world and collision group for the cast (from its character controller or its 3D).
// src: PC_PDB_2019 0x1408082d0
void CachedRaycastData::ExtractCastInfo(BSPointerHandle<TESObjectREFR> ahRefr)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRefr, spref);
    bIgnoreRef = true;
    hRef = BSUntypedPointerHandle_21_5_hNull;
    pWorld = 0;
    uiCollisionGroup = 0;
    if (spref)
    {
        Actor* pActor = spref->cFormType == FORM_TYPE_ACHR ? static_cast<Actor*>(spref.m_pObject) : 0;
        bhkCharacterController* pController;
        if (pActor && (pController = pActor->GetCharController()) != 0)
        {
            bIgnoreRef = pActor->pRace && pActor->pRace->GetIgnoreSelfCollision();
            uiCollisionGroup = pController->bhkNPCollisionObject_GetCollisionFilterInfo().GetSystemGroup();
            pWorld = pController->GetWorld();
        }
        else
        {
            bIgnoreRef = true;
            NiAVObject* p3D = spref->Get3D(false);
            if (p3D)
            {
                bhkNPCollisionObject* pCollisionObject = bhkUtilFunctions::FindFirstCollisionObject(p3D);
                if (pCollisionObject)
                {
                    void* pSystem = bhkNPCollisionObject_GetWorld(pCollisionObject);
                    pWorld = pSystem ? *reinterpret_cast<void**>(static_cast<char*>(pSystem) + 0x6d0) : 0;
                    uiCollisionGroup = pCollisionObject->GetCollisionFilterInfo().GetSystemGroup();
                }
            }
        }
    }
    hRef = ahRefr;
}
}   // namespace ns_CachedRaycastData_ExtractCastInfo

// @f4 0x140808dc0  bscore/BSTScatterTable.h:438
struct ValT { uint32_t a; int32_t b; ValT(const ValT& o) : a(o.a), b(o.b) {} ValT& operator=(const ValT& o) { if (&o != this) { a = o.a; b = o.b; } return *this; } };

struct ScatterEntry {
    uint64_t key;
    ValT value;
    ScatterEntry* next;
    ScatterEntry(const uint64_t& newKey, const ValT& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_hkbCharacter(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const ValT* value);
};

// src: PC_PDB_2019 0x140808dc0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const ValT* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_hkbCharacter(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
