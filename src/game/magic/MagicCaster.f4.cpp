// Functions of game/magic/MagicCaster in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define HK_DISABLE_MATH_CONSTRUCTORS
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiPoint4.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "BSPointerHandle.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "OBJ_REFR.h"
#include <new>
#include "BSSpinLock.h"
#include <stdint.h>
#include "Setting.h"
#include "MagicTarget.h"
#include "shared/HandleManager.h"
#include "TESObjectREFR.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "types/NiNode.h"
#include "types/ProjectileLaunchData.h"
#include "hknpCollisionTypes.h"

// @f4 0x140c650e0  game/magic/MagicCaster.cpp:1380
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT4_SPECIAL_MEMBERS")
namespace ns_MagicCaster_DoExplosion {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT4_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x140c650e0 (function name, parameters and locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; bytes with no member names are gaps named by their offset)

class TESObjectCELL;
class TESWorldSpace;
class BGSExplosion;
class bhkWorld;
class Actor;
class PlayerCharacter;
class EffectItem;
class MagicItem;
class MagicCaster;
template <class T> class BSScrapArray;

// src: PDB 1.10.155 (enumeration ENUM_FORM_ID, the actor reference enumerator)
enum { ACHR_ID = 0x41 };

// src: PDB 1.10.155 (BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry, size 0x10; members iHandleEntryBits,
// spPointer; IsValid / QAge / IsInUse)
template <class HandleType> class BSPointerHandleManager;
template <> class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (the handle manager interface, GetSmartPointer; the size, 0x1)
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (the class template over TESObjectREFR: the constructors, the size, 0x8)
class TESObjectREFR;
template <class TInterface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer() {}
    BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahHandle)
    {
        TInterface::GetSmartPointer(ahHandle, *this);
    }
};


// src: PDB 1.10.155 (bases, the destructor, virtual slots named where the PDB names them, the members at their
// offsets, the size, 0x110; a private copy of the flag-only kit header, counted debt)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual ~TESObjectREFR();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual void unknown2E0();
    virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual MagicTarget* GetMagicTarget();
    virtual void unknown3F0();
    virtual void unknown3F8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4A0();
    virtual void unknown4A8();
    virtual void unknown4B0();
    virtual void unknown4B8();
    virtual void unknown4C0();
    virtual void unknown4C8();
    virtual void unknown4D0();
    virtual void unknown4D8();
    virtual void unknown4E0();
    virtual void unknown4E8();
    virtual void unknown4F0();
    virtual void unknown4F8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5A0();
    virtual void unknown5A8();
    virtual void unknown5B0();
    virtual void unknown5B8();
    virtual void unknown5C0();
    virtual void unknown5C8();
    virtual void unknown5D0();
    virtual void unknown5D8();
    virtual void unknown5E0();
    virtual void unknown5E8();
    virtual void unknown5F0();
    virtual void unknown5F8();
    virtual bool IsDead(bool abIgnore) const;
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();

    float GetDistanceFromPoint(const NiPoint3& arPoint) const;
    float GetDistanceSqFromPoint(const NiPoint3& arPoint) const;

    uint8_t StartChargeImpl[0x88];
    TESObjectCELL* pParentCell;  // b8
    OBJ_REFR data;  // c0
    uint8_t unknown0f0[0x20];
};

// src: PDB 1.10.155 (base, the non-virtual members this function calls, the size, 0x490; a private copy of the
// flag-only kit header, counted debt)
class Actor : public TESObjectREFR
{
public:
    bool GetGhost() const;

    uint8_t unknown110[0x380];
};

class PlayerCharacter : public Actor
{
};

extern NiPointer<PlayerCharacter> pPlayer_2;  // pPlayer (src: PDB 1.10.155)

// src: PDB 1.10.155 (the array template: the allocator and the count as bases, the size; Add by value)
template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    // the array's Add over a by-value argument; its body is visible in the unit, the call is not inlined
    template <class TItem>
    uint32_t Add(TItem aItem)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
        if (uiIndex != 0xffffffff)
            new (&static_cast<T*>(this->QBuffer())[uiIndex]) T(aItem);
        return uiIndex;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PDB 1.10.155 (namespace MagicSystem: the casting type and delivery enumerations)
namespace MagicSystem
{
    enum CastingType
    {
        CONSTANT_EFFECT = 0,
        FIRE_AND_FORGET = 1,
        CONCENTRATION = 2,
        SCROLL = 3
    };
    enum Delivery
    {
        SELF = 0,
        TOUCH = 1,
        AIMED = 2,
        TARGET_ACTOR = 3,
        TARGET_LOCATION = 4,
        DELIVERY_COUNT = 5
    };
    enum CastingSource
    {
        SOURCE_NONE = 0
    };
}

// src: PDB 1.10.155 (namespace EffectArchetypes: the archetype enumerations, the flag test)
namespace EffectArchetypes
{
    enum ArchetypeID
    {
        ARCHETYPE_NONE = -1
    };
    enum ArchetypeFlag
    {
        APPLIES_TO_CREATED_REF = 0x40
    };
    bool IsFlagSet(ArchetypeID aeArchetype, unsigned int auiFlag);
}

// src: PDB 1.10.155 (struct EffectSettingData: the members at their offsets, the size, 0x100)
struct EffectSettingData
{
    unsigned int iFlags;  // 00
    float fBaseCost;  // 04
    uint8_t Update[0x58];
    EffectArchetypes::ArchetypeID eArchetype;  // 60
    uint8_t unknown064[0x1c];
    MagicSystem::CastingType eCastingType;  // 80
    MagicSystem::Delivery eDelivery;  // 84
    uint8_t SetCurrentSpellImpl[0x30];
    float fDualCastScale;  // b8
    uint8_t unknown0bc[0x44];

    // Q14: the area flag (bit 29) read through an accessor
    bool IsArea() const { return ((iFlags >> 29) & 1) != 0; }
};

// src: PDB 1.10.155 (class EffectSetting: the data member at its offset, the size, 0x1b0)
class EffectSetting : public TESForm
{
public:
    BGSExplosion* GetExplosion(bool abDualCast);
    bool IsExplosionScaleOverridden() const;

    uint8_t RequestCastImpl[0x50];
    EffectSettingData data;  // 70
    uint8_t unknown170[0x40];
};

// src: PDB 1.10.155 (class EffectItem: the setting member at its offset, the size, 0x28)
class EffectItem
{
public:
    float GetMagnitude() const;
    int GetArea() const;
    MagicSystem::CastingType GetCastingType() const { return pEffectSetting ? pEffectSetting->data.eCastingType : MagicSystem::SCROLL; }
    MagicSystem::Delivery GetDelivery() const { return pEffectSetting ? pEffectSetting->data.eDelivery : MagicSystem::DELIVERY_COUNT; }
    int GetDuration() const;

    uint8_t unknown000[0x10];
    EffectSetting* pEffectSetting;  // 10
    float fRawCost;  // 18
    uint8_t unknown01c[0xc];
};

// src: PDB 1.10.155 (struct SpawnExplosionData: the members at their offsets, the size, 0x90)
struct SpawnExplosionData
{
    SpawnExplosionData()
        : pExplosionBase(0), pCell(0), pOwnerRef(0), pExplodedRef(0), pSpawnRef(0), pSpell(0), pEffect(0), pCaster(0), fScale(1.0f)
    {
    }

    BGSExplosion* pExplosionBase;  // 00
    TESObjectCELL* pCell;  // 08
    TESObjectREFR* pOwnerRef;  // 10
    TESObjectREFR* pExplodedRef;  // 18
    TESObjectREFR* pSpawnRef;  // 20
    MagicItem* pSpell;  // 28
    EffectItem* pEffect;  // 30
    MagicCaster* pCaster;  // 38
    NiPoint3 Origin;  // 40
    NiMatrix3 Rotation;  // 50
    float fScale;  // 80
};

// src: PDB 1.10.155 (class Explosion: the created-reference handle at its offset, SpawnExplosion)
class Explosion : public TESObjectREFR
{
public:
    static Explosion* SpawnExplosion(SpawnExplosionData& arData);

    uint8_t unknown110[0x488];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCreatedRef;  // 598
};

// src: PDB 1.10.155 (class MagicFormulas, GetMagicEffectCost)
class MagicFormulas
{
public:
    static float GetMagicEffectCost(float afBaseCost, int aiArea, int aiDuration, float afMagnitude, bool abAimed, bool abConcentration);
};

// src: PDB 1.10.155 (struct hknpCollisionResult: the members, the size, 0x60)
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hkUint32 m_bodyId;
        hkUint16 m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    hknpCollisionResult() { clear(); }

    void clear()
    {
        m_queryType = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e+38f;
        m_queryBodyInfo.m_bodyId = 0x7fffffff;
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = 0x7fffffff;
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_hitResult = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkUint32 m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

// src: PDB 1.10.155 (the collector base and the all-hits collector: the members, the size, 0x3f0)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    hknpCollisionQueryCollector() : m_hints(0)
    {
        m_earlyOutHitFraction = hkSimdReal::getConstant<HK_QUADREAL_HIGH>();
    }
    virtual ~hknpCollisionQueryCollector() {}

    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector
{
public:
    // Q14: forced inline as the Havok SDK declares its collector constructor and destructor (HK_FORCE_INLINE)
    __forceinline hknpAllHitsCollector() { reset(); }
    virtual __forceinline ~hknpAllHitsCollector() { reset(); }

    virtual void reset()
    {
        m_earlyOutHitFraction = hkSimdReal::getConstant<HK_QUADREAL_HIGH>();
        m_hits.clear();
    }
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const { return m_hits.begin(); }

    hkInplaceArray<hknpCollisionResult, 10> m_hits;
};

// src: PDB 1.10.155 (struct hknpCollisionQuery and hknpAabbQuery: the members, the sizes, 0x20 and 0x40)
struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}

    hkUint16 m_materialId;  // 00
    hkUint32 m_collisionFilterInfo;  // 04
    hkUint64 m_userData;  // 08
};
class hknpCollisionFilter;
struct hknpCollisionQuery
{
    hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }

    const void* m_filter;  // 00
    hknpQueryFilterData m_filterData;  // 08
    hkUint8 m_levelOfDetail;  // 18
};
struct hknpAabbQuery : public hknpCollisionQuery
{
    hknpAabbQuery(const hkAabb& aabb) : m_aabb(aabb) {}

    hkAabb m_aabb;  // 20
};

// src: PDB 1.10.155 (class hknpThreadSafetyCheck: the read access members)
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// Q14: a scope object that holds the world's read access
class ReadAccess
{
public:
    ReadAccess(hknpThreadSafetyCheck& arCheck) : pCheck(&arCheck) { pCheck->acquireReadAccess(); }
    ~ReadAccess() { pCheck->releaseReadAccess(); }

    hknpThreadSafetyCheck* pCheck;
};

class hknpWorld
{
public:
    void queryAabb(const hknpAabbQuery& query, hknpCollisionQueryCollector* collector) const;

    uint8_t unknown000[0x150];
    hknpModifierManager* m_filterHolder;  // 150
    uint8_t unknown158[0x538];
    hknpThreadSafetyCheck m_threadSafetyCheck;  // 690

    // Q14: the filter read under the world's read access, as an inline accessor
    const void* getCollisionFilter()
    {
        ReadAccess kAccess(m_threadSafetyCheck);
        return m_filterHolder->m_collisionFilter;
    }
};

// src: PDB 1.10.155 (class bhkWorld: the Havok world pointer at its offset)
class bhkWorld
{
public:
    uint8_t unknown000[0x60];
    hknpWorld* spWorldNP;  // 60
};

// src: PDB 1.10.155 (class TESObjectCELL, GetHavokWorld)
class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

// src: PDB 1.10.155 (class MagicCaster: bases, virtual slots, the members at their offsets, the size, 0x48)
class MagicCaster
{
public:
    enum State
    {
        STATE_NONE = 0
    };

    virtual ~MagicCaster();
    virtual void Update();
    virtual void CastSpellImmediate();
    virtual void FindTouchTarget();
    virtual void RequestCastImpl();
    virtual void StartChargeImpl();
    virtual void StartReadyImpl();
    virtual void StartCastImpl();
    virtual void FinishCastImpl();
    virtual void InterruptCastImpl();
    virtual void SpellCast();
    virtual void CheckCast();
    virtual void GetCasterStatsObject();
    virtual Actor* GetCasterAsActor() const;
    virtual TESObjectREFR* GetCasterObjectReference();
    virtual NiNode* GetMagicNode();
    virtual void ClearMagicNode();
    virtual void SetCurrentSpellImpl();
    virtual void SelectSpellImpl();
    virtual void DeselectSpellImpl();
    virtual void SetSkipCheckCast();
    virtual void SetCastingTimerForCharge();
    virtual MagicSystem::CastingSource GetCastingSource() const;
    virtual bool GetIsDualCasting();

    void DoExplosion(const NiPoint3& arSourceLoc, TESObjectCELL* apCell, MagicItem* apSpell, EffectItem* apDominantEffect, BSScrapArray<NiPointer<TESObjectREFR> >& arTargetList);
    void ExplodeActor(Actor* apTargetActor, NiPoint3 aSourceLoc, EffectItem* apDominantEffect);
    void ExplodeHitBody(const hknpCollisionResult* apHit, bhkWorld* apWorld, NiPoint3 aSourceLoc, EffectItem* apDominantEffect, float afCost);
    bool CheckWillKill(TESObjectREFR* apTarget, MagicItem* apSpell);

    uint8_t gap008[0x18];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDesiredTarget;  // 20
    MagicItem* pCurrentSpell;  // 28
    State eState;  // 30
    float fCastingTimer;  // 34
    float fCurrentSpellCost;  // 38
    float fMagnitudeOverride;  // 3c
    float fNextTargetUpdate;  // 40
    float fProjectileTimer;  // 44
};

extern NiMatrix3 NiMatrix3_IDENTITY;  // NiMatrix3::IDENTITY (src: PDB 1.10.155)
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;  // BSUntypedPointerHandle<21, 5>::hNull (src: PDB 1.10.155)
extern float fMagicUnitsPerFoot_uValue_str;  // the magic units-per-foot setting value (src: PDB 1.10.155)
extern const float fBS2HkScaleSC_MagicCaster;  // fBS2HkScaleSC (src: PDB 1.10.155)

// Q14: our helper, the point conversion to Havok units (each component times the Havok scale, w zero)
inline void NI2HK(const NiPoint3& arNiP, hkVector4f& arhkV)
{
    arhkV.m_quad.m128_f32[0] = arNiP.x * fBS2HkScaleSC_MagicCaster;
    arhkV.m_quad.m128_f32[1] = arNiP.y * fBS2HkScaleSC_MagicCaster;
    arhkV.m_quad.m128_f32[2] = arNiP.z * fBS2HkScaleSC_MagicCaster;
    arhkV.m_quad.m128_f32[3] = 0.0f;
}

// src: PC_PDB_2019 0x140c650e0
void MagicCaster::DoExplosion(const NiPoint3& arSourceLoc, TESObjectCELL* apCell, MagicItem* apSpell, EffectItem* apDominantEffect, BSScrapArray<NiPointer<TESObjectREFR> >& arTargetList)
{
    // Q14: the effect setting read into a local before the dual-casting query
    EffectSetting* pBaseEffect = apDominantEffect->pEffectSetting;
    BGSExplosion* pExplosion = pBaseEffect->GetExplosion(GetIsDualCasting());
    if (pExplosion)
    {
        NiNode* pMagicNode = GetMagicNode();
        NiMatrix3 rotMatrix = pMagicNode ? pMagicNode->m_kWorld.m_Rotate : NiMatrix3_IDENTITY;
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptarget(hDesiredTarget);
        float fScale = 1.0f;
        if (GetIsDualCasting() && !apDominantEffect->pEffectSetting->IsExplosionScaleOverridden())
            fScale = apDominantEffect->pEffectSetting->data.fDualCastScale;
        SpawnExplosionData data;
        data.pExplosionBase = pExplosion;
        data.pOwnerRef = GetCasterAsActor();
        data.pCell = apCell;
        data.pExplodedRef = sptarget;
        data.pSpell = apSpell;
        data.pEffect = apDominantEffect;
        data.pCaster = this;
        data.Origin = arSourceLoc;
        data.Rotation = rotMatrix;
        data.fScale = fScale;
        Explosion* pSpawned = Explosion::SpawnExplosion(data);
        if (pSpawned && EffectArchetypes::IsFlagSet(apDominantEffect->pEffectSetting->data.eArchetype, EffectArchetypes::APPLIES_TO_CREATED_REF) && !(pSpawned->hCreatedRef == BSUntypedPointerHandle_21_5_hNull))
        {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spspellTarget(pSpawned->hCreatedRef);
            arTargetList.Add(spspellTarget);
        }
    }

    if (apDominantEffect->pEffectSetting->data.IsArea())
    {
        // Q14: the units-per-foot value read before the area call
        const float fUnitsPerFoot = fMagicUnitsPerFoot_uValue_str;
        float fArea = static_cast<float>(apDominantEffect->GetArea()) * fUnitsPerFoot;
        if (fArea > 0.0f)
        {
            float fHalf = fArea * 0.5f;
            NiPoint3 kExtent(fHalf, fHalf, fHalf);
            hkAabb aabb;
            // Q14: the lower corner as the negated extent plus the source location
            NI2HK(-kExtent + arSourceLoc, aabb.m_min);
            NI2HK(arSourceLoc + kExtent, aabb.m_max);
            hknpWorld* pWorld = apCell->GetHavokWorld()->spWorldNP;
            hknpAllHitsCollector collector;
            hknpAabbQuery query(aabb);
            query.m_filterData.m_collisionFilterInfo = 0x6002d;
            query.m_filter = pWorld->getCollisionFilter();
            pWorld->queryAabb(query, &collector);
            if (collector.m_hits.getSize() != 0)
            {
                MagicSystem::CastingType eCastingType = apDominantEffect->GetCastingType();
                MagicSystem::Delivery eDelivery = apDominantEffect->GetDelivery();
                float fBaseCost = apDominantEffect->pEffectSetting->data.fBaseCost;
                float fCost = MagicFormulas::GetMagicEffectCost(fBaseCost, apDominantEffect->GetArea(), apDominantEffect->GetDuration(), apDominantEffect->GetMagnitude(), eDelivery == MagicSystem::AIMED, eCastingType == MagicSystem::CONCENTRATION);
                for (int i = 0; i < collector.m_hits.getSize(); ++i)
                    ExplodeHitBody(&collector.getHits()[i], apCell->GetHavokWorld(), arSourceLoc, apDominantEffect, fCost);
            }

            Actor* pCaster = GetCasterAsActor();
            for (uint32_t i = 0; i < arTargetList.size; ++i)
            {
                TESObjectREFR* pRef = arTargetList[i];
                Actor* pActor = pRef->cFormType == ACHR_ID ? static_cast<Actor*>(pRef) : 0;
                if (pActor)
                {
                    NiPointer<Actor> spActor(pActor);
                    if (pActor != pCaster && pActor->Get3D() && !(pActor->GetDistanceSqFromPoint(arSourceLoc) > fArea * fArea) && !pActor->IsDead(false) && !pActor->GetGhost() && CheckWillKill(pActor, apSpell))
                        ExplodeActor(pActor, arSourceLoc, apDominantEffect);
                }
            }

            if (pPlayer_2 && pPlayer_2 != pCaster && pPlayer_2->Get3D() && !(pPlayer_2->GetDistanceFromPoint(arSourceLoc) > fArea * fArea) && !pPlayer_2->IsDead(false) && !pPlayer_2->GetGhost() && CheckWillKill(pPlayer_2, apSpell))
                ExplodeActor(pPlayer_2, arSourceLoc, apDominantEffect);
        }
    }
}

}   // namespace ns_MagicCaster_DoExplosion
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT4_SPECIAL_MEMBERS")

// @f4 0x140c66750  game/magic/MagicCaster.cpp:902
namespace ns_MagicCaster_FinishCast {


// An intrusively counted object (count at 0x08) deleted through its virtual destructor.
class BSIntrusiveRefCounted
{
public:
    virtual void DeleteThis(unsigned int auiFlags);   // slot 0 in place of the destructor below

    void DecRef()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) == 0)
            DeleteThis(1);
    }

    unsigned int uiRefCount;   // 0x08
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        if (pObject)
            pObject->DecRef();
    }

    T* pObject;
};

class BGSProjectile;

// src: PC_PDB_2019 (EffectSetting)
class EffectSetting
{
public:
    BGSProjectile* GetProjectile(bool abDualCast);
};

// src: PC_PDB_2019 (MagicItem: GetCastingType in slot 105, GetDelivery in slot 107)
class MagicItem : public TESForm
{
public:
    virtual void unresolved_vfunc_074();   // slot 74 (+0x250)
    virtual void unresolved_vfunc_075();   // slot 75 (+0x258)
    virtual void unresolved_vfunc_076();   // slot 76 (+0x260)
    virtual void unresolved_vfunc_077();   // slot 77 (+0x268)
    virtual void unresolved_vfunc_078();   // slot 78 (+0x270)
    virtual void unresolved_vfunc_079();   // slot 79 (+0x278)
    virtual void unresolved_vfunc_080();   // slot 80 (+0x280)
    virtual void unresolved_vfunc_081();   // slot 81 (+0x288)
    virtual void unresolved_vfunc_082();   // slot 82 (+0x290)
    virtual void unresolved_vfunc_083();   // slot 83 (+0x298)
    virtual void unresolved_vfunc_084();   // slot 84 (+0x2a0)
    virtual void unresolved_vfunc_085();   // slot 85 (+0x2a8)
    virtual void unresolved_vfunc_086();   // slot 86 (+0x2b0)
    virtual void unresolved_vfunc_087();   // slot 87 (+0x2b8)
    virtual void unresolved_vfunc_088();   // slot 88 (+0x2c0)
    virtual void unresolved_vfunc_089();   // slot 89 (+0x2c8)
    virtual void unresolved_vfunc_090();   // slot 90 (+0x2d0)
    virtual void unresolved_vfunc_091();   // slot 91 (+0x2d8)
    virtual void unresolved_vfunc_092();   // slot 92 (+0x2e0)
    virtual void unresolved_vfunc_093();   // slot 93 (+0x2e8)
    virtual void unresolved_vfunc_094();   // slot 94 (+0x2f0)
    virtual void unresolved_vfunc_095();   // slot 95 (+0x2f8)
    virtual void unresolved_vfunc_096();   // slot 96 (+0x300)
    virtual void unresolved_vfunc_097();   // slot 97 (+0x308)
    virtual void unresolved_vfunc_098();   // slot 98 (+0x310)
    virtual void unresolved_vfunc_099();   // slot 99 (+0x318)
    virtual void unresolved_vfunc_100();   // slot 100 (+0x320)
    virtual void unresolved_vfunc_101();   // slot 101 (+0x328)
    virtual void unresolved_vfunc_102();   // slot 102 (+0x330)
    virtual void unresolved_vfunc_103();   // slot 103 (+0x338)
    virtual void unresolved_vfunc_104();   // slot 104 (+0x340)
    virtual int GetCastingType() const;   // slot 105 (+0x348)
    virtual void unresolved_vfunc_106();   // slot 106 (+0x350)
    virtual int GetDelivery() const;   // slot 107 (+0x358)
    EffectSetting* GetAVEffect();
};

// src: PC_PDB_2019 (ProjectileLaunchData, 0xa0 bytes: the projectile at 0x18, the shooter at 0x20, a counted
// reference at 0x38, the casting source at 0x70)
class ProjectileLaunchData
{
public:
    ProjectileLaunchData();

    char cData00[0x18];
    BGSProjectile* pProjectileBase;                     // 0x18
    TESObjectREFR* pShooter;                            // 0x20
    char cData28[0x38 - 0x28];
    BSTSmartPointer<BSIntrusiveRefCounted> spData;      // 0x38
    char cData40[0x70 - 0x40];
    int eCastingSource;                                 // 0x70
    char cData74[0xa0 - 0x74];
};

class Projectile : public TESForm, public BSHandleRefObject
{
public:
    void Kill();

    // The functor that matches a launch data to a live projectile.
    class FindMatchingProjectileFunctor
    {
    };

    class Manager
    {
    public:
        template <class Functor>
        __declspec(noalias) NiPointer<Projectile> Find(const ProjectileLaunchData& arData, const Functor& arFunctor);
    };
};

extern Projectile::Manager* BSTSingletonSDMBase_pinstanceS_Projectile;   // Projectile::Manager singleton
extern unsigned int BSUntypedPointerHandle_21_5_hNull;           // the null handle

// src: PC_PDB_2019 (MagicCaster)
class MagicCaster
{
public:
    enum State
    {
        kState_None = 0
    };

    virtual ~MagicCaster();
    virtual void unresolved_vfunc_001();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_002();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_003();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_004();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_005();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_006();   // slot 6 (+0x30)
    virtual void unresolved_vfunc_007();   // slot 7 (+0x38)
    virtual void ClearSounds();   // slot 8 (+0x40)
    virtual void unresolved_vfunc_009();   // slot 9 (+0x48)
    virtual void unresolved_vfunc_010();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_011();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_012();   // slot 12 (+0x60)
    virtual void unresolved_vfunc_013();   // slot 13 (+0x68)
    virtual TESObjectREFR* GetCasterStatsObject(bool abAllowNone) const;   // slot 14 (+0x70)
    virtual void unresolved_vfunc_015();   // slot 15 (+0x78)
    virtual void unresolved_vfunc_016();   // slot 16 (+0x80)
    virtual void SetCurrentState(State aeState);   // slot 17 (+0x88)
    virtual void unresolved_vfunc_018();   // slot 18 (+0x90)
    virtual void unresolved_vfunc_019();   // slot 19 (+0x98)
    virtual void unresolved_vfunc_020();   // slot 20 (+0xa0)
    virtual void unresolved_vfunc_021();   // slot 21 (+0xa8)
    virtual int GetCastingSource() const;   // slot 22 (+0xb0)
    virtual bool GetIsDualCasting() const;   // slot 23 (+0xb8)
    virtual void SetDualCasting(bool abDualCasting);   // slot 24 (+0xc0)

    void FinishCast();

    char hSounds[0x20 - 0x08];      // 0x08 BSTArray<BSSoundHandle>
    unsigned int hDesiredTarget;    // 0x20
    char cData24[0x28 - 0x24];
    MagicItem* pCurrentSpell;       // 0x28
    State eState;                   // 0x30
    float fCastingTimer;            // 0x34
    float fCurrentSpellCost;        // 0x38
    float fMagnitudeOverride;       // 0x3c
    float fNextTargetUpdate;        // 0x40
    float fProjectileTimer;         // 0x44
};

// Ends the current cast: a concentration spell fired as a projectile stops the projectile it launched; then the
// caster's sounds, spell, timers, state, target and dual casting are reset.
// src: PC_PDB_2019 0x140c66750
void MagicCaster::FinishCast()
{
    MagicItem* pSpell = pCurrentSpell;
    if (BSTSingletonSDMBase_pinstanceS_Projectile && pSpell && pSpell->GetCastingType() == 2 && pSpell->GetDelivery() == 2)
    {
        ProjectileLaunchData data;
        data.pShooter = GetCasterStatsObject(false);
        const bool bDualCasting = GetIsDualCasting();
        data.pProjectileBase = pSpell->GetAVEffect()->GetProjectile(bDualCasting);
        data.eCastingSource = GetCastingSource();
        Projectile::FindMatchingProjectileFunctor functor;
        NiPointer<Projectile> spprojectile = BSTSingletonSDMBase_pinstanceS_Projectile->Find(data, functor);
        if (spprojectile)
            spprojectile->Kill();
    }
    ClearSounds();
    pCurrentSpell = 0;
    fNextTargetUpdate = 0.0f;
    fCastingTimer = 0.0f;
    fCurrentSpellCost = 1.0f;
    eState = kState_None;
    SetCurrentState(kState_None);
    hDesiredTarget = BSUntypedPointerHandle_21_5_hNull;
    eState = kState_None;
    SetDualCasting(false);
}
}   // namespace ns_MagicCaster_FinishCast

// @f4 0x140c69390  game/ai/combat/Projectile.h:331
namespace ns_Projectile_Manager_Find_Projectile_FindMatchingProjectileFunctor {
// src: PC_PDB_2019 0x140c69390

extern "C" long _InterlockedIncrement(long volatile*);
extern "C" long _InterlockedDecrement(long volatile*);


class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRef() {
        _InterlockedIncrement(&m_refCount);
    }

    void DecRef() {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    volatile long m_refCount;
};


template <class T>
class BSPointerHandleSmartPointer;

class Projectile {
public:
    struct FindMatchingProjectileFunctor {
        bool operator()(
            const BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> >& proj,
            const ProjectileLaunchData& data) const;
    };
    uint8_t m_unk00[0x20];
    NiRefObject m_refObj;
};

template <class T>
class BSPointerHandleSmartPointer {
public:
    BSPointerHandleSmartPointer() : m_ptr(0) {}
    BSPointerHandleSmartPointer(const BSPointerHandleSmartPointer& rhs) : m_ptr(rhs.m_ptr) {
        if (m_ptr) {
            m_ptr->m_refObj.IncRef();
        }
    }
    ~BSPointerHandleSmartPointer() {
        if (m_ptr) {
            m_ptr->m_refObj.DecRef();
        }
    }

    BSPointerHandleSmartPointer& operator=(const BSPointerHandleSmartPointer& rhs) {
        Projectile* old = m_ptr;
        Projectile* next = rhs.m_ptr;
        if (old != next) {
            if (next) {
                next->m_refObj.IncRef();
            }
            m_ptr = next;
            if (old) {
                old->m_refObj.DecRef();
            }
        }
        return *this;
    }

    Projectile* m_ptr;
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > ProjHandlePtr;

template <class T>
struct SimpleArray {
    __forceinline uint32_t FindMatch(const ProjectileLaunchData& data, const Projectile::FindMatchingProjectileFunctor& functor) const {
        uint32_t idx = 0xFFFFFFFFu;
        uint32_t count = m_size;
        for (uint32_t i = 0; i < count; ++i) {
            if (idx != 0xFFFFFFFFu) {
                break;
            }
            if (functor(m_data[i], data)) {
                idx = i;
            }
        }
        return idx;
    }

    T* m_data;
    uint32_t m_capacity;
    uint32_t m_pad0C;
    uint32_t m_size;
    uint32_t m_pad14;
};

class Manager {
public:
    ProjHandlePtr FindMatching(const ProjectileLaunchData& data, const Projectile::FindMatchingProjectileFunctor& functor);

    uint8_t m_unk00[0x08];
    SimpleArray<ProjHandlePtr> m_arr08;
    SimpleArray<ProjHandlePtr> m_arr20;
    uint8_t m_unk38[0x50 - 0x38];
    BSSpinLock m_lock;
};

ProjHandlePtr Manager::FindMatching(const ProjectileLaunchData& arData, const Projectile::FindMatchingProjectileFunctor& arFunctor) {
    BSAutoLock<BSSpinLock> guard(m_lock);
    ProjHandlePtr result;
    uint32_t idx = m_arr08.FindMatch(arData, arFunctor);
    if (idx < m_arr08.m_size) {
        result = m_arr08.m_data[idx];
    } else {
        idx = m_arr20.FindMatch(arData, arFunctor);
        if (idx < m_arr20.m_size) {
            result = m_arr20.m_data[idx];
        }
    }
    return result;
}
}   // namespace ns_Projectile_Manager_Find_Projectile_FindMatchingProjectileFunctor

// @f4 0x142a96aa0  game/magic/MagicCaster.cpp:1982
namespace ns_init_bMagicDebug {
// src: PC_PDB_2019 0x142a96aa0: bMagicDebug. One definition, two functions: its dynamic initializer 0x142a96aa0 and its atexit
// destructor 0x142bd5530.
SettingT<INISettingCollection> bMagicDebug("bMagicDebug:Combat", false);
}   // namespace ns_init_bMagicDebug

// @f4 0x142a96b90  game/magic/MagicCaster.cpp:597
// src: PC_PDB_2019 0x142a96b90: fMagicTargetLocationNormalActorRadius. One definition, two functions: its dynamic initializer 0x142a96b90 and its atexit
// destructor 0x142bd55b0.
SettingT<INISettingCollection> fMagicTargetLocationNormalActorRadius("fMagicTargetLocationNormalActorRadius:Gameplay", 32.0f);

// @f4 0x142bd5530
namespace ns_atexit_bMagicDebug {
// src: PC_PDB_2019 0x142a96aa0: bMagicDebug. One definition, two functions: its dynamic initializer 0x142a96aa0 and its atexit
// destructor 0x142bd5530.
SettingT<INISettingCollection> bMagicDebug("bMagicDebug:Combat", false);
}   // namespace ns_atexit_bMagicDebug

// @f4 0x142bd5570
// src: PC_PDB_2019 0x142a96b20: fMagicTargetLocationExtraLargeActorRadius. One definition, two functions: its dynamic initializer 0x142a96b20 and its atexit
// destructor 0x142bd5570.
SettingT<INISettingCollection> fMagicTargetLocationExtraLargeActorRadius("fMagicTargetLocationExtraLargeActorRadius:Gameplay", 256.0f);

// @f4 0x142bd55b0
namespace ns_atexit_fMagicTargetLocationNormalActorRadius {
// src: PC_PDB_2019 0x142a96b90: fMagicTargetLocationNormalActorRadius. One definition, two functions: its dynamic initializer 0x142a96b90 and its atexit
// destructor 0x142bd55b0.
SettingT<INISettingCollection> fMagicTargetLocationNormalActorRadius("fMagicTargetLocationNormalActorRadius:Gameplay", 32.0f);
}   // namespace ns_atexit_fMagicTargetLocationNormalActorRadius
