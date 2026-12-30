// src/f4staging/f4blk_140c60000_5_f4_mbsintrusiverefcounted-bsuntypedpointerhandle-hkdisablemathconstructors-nipoint3a-nipoint3copy-nipoint3math-nipoint3ops-nipoint3-nipoint4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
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

// @f4 0x140c650e0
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
namespace f4m_140c650e0 {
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

class MagicTarget;
class NiNode;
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
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PDB 1.10.155 (the handle manager interface, GetSmartPointer; the size, 0x1)
class HandleManager;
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
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[uiEntryIndex];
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

class NiNode : public NiAVObject
{
public:
    uint8_t unknown120[0x20];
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

    uint8_t unknown028[0x88];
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

extern NiPointer<PlayerCharacter> DAT_145aa4388;  // pPlayer (src: PDB 1.10.155)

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
    uint8_t unknown008[0x58];
    EffectArchetypes::ArchetypeID eArchetype;  // 60
    uint8_t unknown064[0x1c];
    MagicSystem::CastingType eCastingType;  // 80
    MagicSystem::Delivery eDelivery;  // 84
    uint8_t unknown088[0x30];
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

    uint8_t unknown020[0x50];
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

// src: PDB 1.10.155 (class hknpWorld: the modifier holder and the thread safety check at their offsets, queryAabb)
struct hknpWorldFilterHolder
{
    uint8_t unknown000[0x5e8];
    const void* m_collisionFilter;  // 5e8
};
class hknpWorld
{
public:
    void queryAabb(const hknpAabbQuery& query, hknpCollisionQueryCollector* collector) const;

    uint8_t unknown000[0x150];
    hknpWorldFilterHolder* m_filterHolder;  // 150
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
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual Actor* GetCasterAsActor() const;
    virtual TESObjectREFR* unknown070();
    virtual NiNode* GetMagicNode();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual MagicSystem::CastingSource GetCastingSource() const;
    virtual bool unknown0B8();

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

extern NiMatrix3 DAT_143848810;  // NiMatrix3::IDENTITY (src: PDB 1.10.155)
extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;  // BSUntypedPointerHandle<21, 5>::hNull (src: PDB 1.10.155)
extern float DAT_14372d328;  // the magic units-per-foot setting value (src: PDB 1.10.155)
extern const float DAT_145a6a510;  // fBS2HkScaleSC (src: PDB 1.10.155)

// Q14: our helper, the point conversion to Havok units (each component times the Havok scale, w zero)
inline void NI2HK(const NiPoint3& arNiP, hkVector4f& arhkV)
{
    arhkV.m_quad.m128_f32[0] = arNiP.x * DAT_145a6a510;
    arhkV.m_quad.m128_f32[1] = arNiP.y * DAT_145a6a510;
    arhkV.m_quad.m128_f32[2] = arNiP.z * DAT_145a6a510;
    arhkV.m_quad.m128_f32[3] = 0.0f;
}

// src: PC_PDB_2019 0x140c650e0
void MagicCaster::DoExplosion(const NiPoint3& arSourceLoc, TESObjectCELL* apCell, MagicItem* apSpell, EffectItem* apDominantEffect, BSScrapArray<NiPointer<TESObjectREFR> >& arTargetList)
{
    // Q14: the effect setting read into a local before the dual-casting query
    EffectSetting* pBaseEffect = apDominantEffect->pEffectSetting;
    BGSExplosion* pExplosion = pBaseEffect->GetExplosion(unknown0B8());
    if (pExplosion)
    {
        NiNode* pMagicNode = GetMagicNode();
        NiMatrix3 rotMatrix = pMagicNode ? pMagicNode->m_kWorld.m_Rotate : DAT_143848810;
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptarget(hDesiredTarget);
        float fScale = 1.0f;
        if (unknown0B8() && !apDominantEffect->pEffectSetting->IsExplosionScaleOverridden())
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
        if (pSpawned && EffectArchetypes::IsFlagSet(apDominantEffect->pEffectSetting->data.eArchetype, EffectArchetypes::APPLIES_TO_CREATED_REF) && !(pSpawned->hCreatedRef == DAT_1438cce04))
        {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spspellTarget(pSpawned->hCreatedRef);
            arTargetList.Add(spspellTarget);
        }
    }

    if (apDominantEffect->pEffectSetting->data.IsArea())
    {
        // Q14: the units-per-foot value read before the area call
        const float fUnitsPerFoot = DAT_14372d328;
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

            if (DAT_145aa4388 && DAT_145aa4388 != pCaster && DAT_145aa4388->Get3D() && !(DAT_145aa4388->GetDistanceFromPoint(arSourceLoc) > fArea * fArea) && !DAT_145aa4388->IsDead(false) && !DAT_145aa4388->GetGhost() && CheckWillKill(DAT_145aa4388, apSpell))
                ExplodeActor(DAT_145aa4388, arSourceLoc, apDominantEffect);
        }
    }
}















}   // namespace f4m_140c650e0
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
