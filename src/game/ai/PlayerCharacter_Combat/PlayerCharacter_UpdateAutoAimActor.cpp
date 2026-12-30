#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define HKVOLATILE_SPECIAL_MEMBERS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include "hknpCollisionTypes.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "OBJ_REFR.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "NiPointer.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include "Setting.h"
#include <math.h>
#include <new.h>
#include <intrin.h>
#include <DirectXMath.h>
#include "shared/HandleManager.h"
#include "shared/BGSEquipIndex.h"

class Actor;
class TESAmmo;
class TESObjectCELL;
class BGSProjectile;

// The engine's typed handle: a handle value with its own copy, so it is returned through memory.
template<class T> class BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > : public BSUntypedPointerHandle<21, 5>
{
public:
    BSPointerHandle() { iBits = 0; }
    BSPointerHandle(const BSPointerHandle& aHandle) { iBits = aHandle.iBits; }
    BSPointerHandle(const BSUntypedPointerHandle<21, 5>& aHandle) { iBits = aHandle.iBits; }
};

// the null handle
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

// src: PDB 1.10.155 (NiAVObject: the world transform and the flags at their offsets)
class NiAVObject : public NiRefObject
{
public:
    bool GetAppCulled() const { return ((m_uFlags >> 39) & 1) != 0; }   // Q14: the culled flag, bit 39 of the flags

    NiAVObject* m_pParent;          // 0x10
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t m_pkParent;
    NiTransform m_kLocal;           // 0x30
    NiTransform m_kWorld;           // 0x70
    NiTransform m_kPreviousWorld;   // 0xb0
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t m_spCollisionObject_m_pObject;
    uint64_t m_uFlags;              // 0x108
};

class NiBound
{
public:
    NiBound() : m_kCenter(NiPoint3::ZERO), m_iRadiusAsInt(0) {}

    NiPoint3 m_kCenter;
    union
    {
        float m_fRadius;
        int m_iRadiusAsInt;
    };
};

class NiCamera : public NiAVObject
{
public:
    void ScreenSpaceBoundBound(const NiBound& arBound, NiPoint3& arMin, NiPoint3& arMax, float afEpsilon) const;
};

class SceneGraph
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t m_kName_pData;
    uint64_t m_spControllers_m_pObject;
    uint64_t pExtra;
    uint64_t m_pkParent;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t m_spCollisionObject_m_pObject;
    uint64_t m_uFlags_Flags;
    uint64_t uiUserData;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t m_kChildren_m_pBase;
    uint64_t unk130;
    uint64_t unk138;
    NiCamera* pCamera;   // 0x140
};

// the scene graph that holds the main camera
extern SceneGraph* Main_spWorldRoot;

class CFilter
{
public:
    CFilter() : uiFilter(0) {}
    CFilter(unsigned int aeLayer, unsigned int aiGroup, unsigned int aePart) { uiFilter = aeLayer | (aiGroup << 16) | (aePart << 8); }
    unsigned int GetGroup() const { return (uiFilter >> 16) & 0xffff; }

    unsigned int uiFilter;
};

class hknpCollisionFilter;

class hknpWorld : public hkReferencedObject
{
};

class hknpBSWorld : public hknpWorld
{
public:
    void markForRead();
    void unmarkForWrite();
    void unmarkForRead();
};

class bhkWorld
{
public:
    static void SetPickCountOverride(bool abOverride);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t spTaskQueue_m_pntr;
    uint64_t StepListenerA_pBuffer;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t spBehaviorInterface_m_pntr;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    hkRefPtr<hknpBSWorld> spWorldNP;   // 0x60
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// Q14: stand-in for the scoped read mark on the Havok world (its type and member names are our own words)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    bhkWorldLock(bhkWorld* apWorld, LockType aeType) : eType(aeType)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            pWorld = apWorld ? static_cast<hknpBSWorld*>(apWorld->spWorldNP) : 0;
            if (pWorld)
                pWorld->markForRead();
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->unmarkForRead();
            else
                pWorld->unmarkForWrite();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

// the pick-count override flag of the Havok world
extern bool bhkWorld_bPickCountOverride;

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

// what the collision filter gets to see of a query
struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(hknpMaterialId::InvalidValue), m_collisionFilterInfo(0), m_userData(0) {}

    hknpMaterialId m_materialId;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery
{
    hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }

    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    uint8_t m_levelOfDetail;
};

// Sets the direction, with the fraction in w and exact zeros for the zero components, and its reciprocal, which keeps
// the signs of x, y and z as a mask in w
// Q14: value with the signs of sign
inline hkQuadFloat32 CopySign(const hkQuadFloat32& value, const hkQuadFloat32& sign)
{
  const __m128i mask = _mm_slli_epi32(_mm_srli_epi32(_mm_castps_si128(sign), 31), 31);
  return _mm_xor_ps(value, _mm_castsi128_ps(mask));
}

// Q14: the reciprocal of a, the largest float with the sign of the component where a component is zero
// (the estimate and its one refinement read a copy of a, as Havok's own setReciprocal does)
inline void SetInverse(hkVector4f& inv, hkVector4fParameter a, hkVector4fParameter zero)
{
  const hkVector4fComparison equalsZero = a.equal(zero);
  hkVector4f aNonZero = a;
  const hkQuadFloat32 e = hkMath::quadReciprocal(aNonZero.m_quad);
  const hkQuadFloat32 huge = CopySign(_mm_set_ps1(3.40282e+38f), a.m_quad);
  inv.m_quad = hkVector4_AdvancedInterface::quadSelect(equalsZero.m_mask, huge, e);
}

inline void hkcdRay_setDirection(const hkVector4f& direction, const hkSimdFloat32& fraction, hkcdRay* ray)
{
    hkVector4f dir;
    dir.setXYZ_W(direction, fraction);
    hkVector4f zero;
    zero.setZero();
    dir.zeroIfTrue(dir.equal(zero));

    hkVector4f invDir;
    SetInverse(invDir, dir, zero);
    invDir.setInt24W(dir.greaterEqual(zero).getMask<hkVector4ComparisonMask::MASK_XYZ>());

    ray->m_direction = dir;
    ray->m_invDirection = invDir;
}

inline void hkcdRay_setOriginDirection(const hkVector4f& origin, const hkVector4f& direction, const hkSimdFloat32& fraction, hkcdRay* ray)
{
    hkcdRay_setDirection(direction, fraction, ray);
    ray->m_origin = origin;
}

struct hknpRayCastQuery : public hknpCollisionQuery
{
    hknpRayCastQuery() : m_flags(0) {}

    hkcdRay m_ray;
    uint32_t m_flags;
};

// one hit of a query: where, how far along, and the two bodies
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<uint32_t> m_shapeKey;
        hkPadSpu<uint32_t> m_shapeCollisionFilterInfo;
        hkPadSpu<uint64_t> m_shapeUserData;
    };

    hknpCollisionResult() { reset(); }

    void reset()
    {
        m_queryType = 0;
        m_position.setZero();
        m_normal.setZero();
        m_hitResult = 0;
        m_fraction = 3.40282e+38f;
        m_queryBodyInfo.m_bodyId = hknpBodyId(hknpBodyId::InvalidValue);
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId(hknpMaterialId::InvalidValue);
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = hknpBodyId(hknpBodyId::InvalidValue);
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId(hknpMaterialId::InvalidValue);
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    uint32_t m_queryType;
    hkPadSpu<uint32_t> m_hitResult;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual ~hknpCollisionQueryCollector() {}

    hkUint32 uiHints;
    hkSimdReal earlyOutHitFraction;
};

class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    virtual ~hknpClosestHitCollector() {}

    hknpCollisionResult hit;
    bool hasHitFlag;
};

class SpecificItemCollector : public hknpClosestHitCollector
{
public:
    SpecificItemCollector(Actor* apActor);
    virtual ~SpecificItemCollector() {}

    CFilter filter;
    hkUint32 uiUnknown94;
};

class bhkPickData
{
public:
    enum COLLECTOR_TYPE
    {
        COLLECTOR_CLOSEST = 1, COLLECTOR_UNKNOWN3 = 3
    };

    bhkPickData() : CustomCollideLayers(0), pnpCollector(0), eCollectorType(COLLECTOR_UNKNOWN3),
        IncrementPickTime(true), AllowFailedPicks(true), bPickFailed(false) {}

    float GetHitFraction() const;
    const hknpBody* GetBody() const;

    hknpRayCastQuery npCastQuery;
    hknpCollisionResult npResult;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector* pnpCollector;
    COLLECTOR_TYPE eCollectorType;
    bool IncrementPickTime;
    bool AllowFailedPicks;
    bool bPickFailed;
};

// the engine's scale from Havok to game units (fHk2BSScaleSC)
extern const float fHk2BSScaleSC_PlayerCharacter;
// and from game to Havok units (fBS2HkScaleSC): a header constant, initialised at start-up in each source file that uses it
static const float fBS2HkScaleSC_PlayerCharacter_Combat = 1.0f / fHk2BSScaleSC_PlayerCharacter;

// a point in game units, in Havok units
inline void NiPointToHavok(const NiPoint3& arPoint, hkVector4f& arResult)
{
    arResult(0) = arPoint.x * fBS2HkScaleSC_PlayerCharacter_Combat;
    arResult(1) = arPoint.y * fBS2HkScaleSC_PlayerCharacter_Combat;
    arResult(2) = arPoint.z * fBS2HkScaleSC_PlayerCharacter_Combat;
    arResult(3) = 0.0f;
}

// Q14: the pick's start and end in Havok units and the ray between them, as the pick data's own inline setter makes them
inline void SetPickStartEnd(bhkPickData& arPickData, const NiPoint3& arStart, const NiPoint3& arEnd)
{
    hkVector4f end;
    NiPointToHavok(arEnd, end);
    hkVector4f start;
    NiPointToHavok(arStart, start);
    hkVector4f direction;
    direction.setSub(end, start);
    hkcdRay_setOriginDirection(start, direction, hkSimdFloat32::getConstant<HK_QUADREAL_1>(), &arPickData.npCastQuery.m_ray);
}

class TES
{
public:
    NiAVObject* Pick(bhkPickData& arPickData);
};

extern TES* tes;


// the default equip index
extern BGSEquipIndex BGSEquipIndex_DEFAULT;

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// Q14: stand-in for the instance-data smart pointer of an object instance (its inline release)
class InstanceDataReference
{
public:
    InstanceDataReference() : pPtr(0) {}
    ~InstanceDataReference()
    {
        TBO_InstanceData* pOld = pPtr;
        if (pOld && _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
            delete pOld;
    }

    TBO_InstanceData* pPtr;
};

class TESObjectWEAP : public TESForm
{
public:
    struct InstanceData : public TBO_InstanceData
    {
    };

    BGSProjectile* GetProjectile(const TESAmmo* apAmmo, const InstanceData* apInstanceData) const;

    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk068;
    uint64_t strFullName_StringData_pData;
    uint64_t unk078;
    uint64_t cModel_pData;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unk0a0;
    uint64_t pSwapForm;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t TextureName_pData;
    uint64_t unk0c8;
    uint64_t pFormEnchanting;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t pData;
    uint64_t unk0f0;
    uint64_t pEquipSlot;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t Icon_TextureName_pData;
    uint64_t unk120;
    uint64_t pPickupSound;
    uint64_t pPutdownSound;
    uint64_t unk138;
    uint64_t pBlockBashImpactDataSet;
    uint64_t pAltBlockMaterialType;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t pKeywordsA;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t pInstanceNamingRules;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t WeaponData_pAttackSound;
    uint64_t WeaponData_pAttackSound2D;
    uint64_t WeaponData_pAttackLoop;
    uint64_t WeaponData_pAttackFailSound;
    uint64_t WeaponData_pIdleSound;
    uint64_t WeaponData_pEquipSound;
    uint64_t WeaponData_pUnEquipSound;
    uint64_t WeaponData_pFastEquipSound;
    uint64_t WeaponData_pBlockBashData;
    uint64_t WeaponData_pImpactDataSet;
    uint64_t WeaponData_pNPCAddAmmoList;
    uint64_t WeaponData_pAmmo;
    uint64_t WeaponData_pEquipSlot;
    uint64_t WeaponData_pEffect;
    uint64_t WeaponData_pKeywords;
    uint64_t WeaponData_pAimModel;
    uint64_t WeaponData_pZoomData;
    uint64_t WeaponData_pRangedData;
    uint64_t WeaponData_pEnchantments;
    uint64_t WeaponData_pMaterialSwapA;
    uint64_t WeaponData_pDamageTypesA;
    uint64_t WeaponData_pActorValuesA;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t WeaponData_pSkill;
    uint64_t WeaponData_pResistance;
    uint32_t unk2c8;
    uint8_t unk2cc;
    uint8_t unk2cd;
    uint8_t WeaponData_cAccuracyBonus;
    signed char cWeaponType;   // 0x2cf
};

template<class T> class BGSObjectInstanceT
{
public:
    // Q14: the object's instance data in the object's own type, null when there is none
    const typename T::InstanceData* GetInstanceData() const { return spInstanceData.pPtr ? static_cast<const typename T::InstanceData*>(spInstanceData.pPtr) : 0; }

    T* pObject;
    InstanceDataReference spInstanceData;
};

class BGSProjectile
{
public:
    uint64_t unk000;
    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk068;
    uint64_t strFullName_StringData_pData;
    uint64_t unk078;
    uint64_t cModel_pData;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t pData;
    // Q14: the flag's inline accessor (its real name is not known)
    bool SeeksAimTarget() const { return bSeeksAimTarget; }

    unsigned int uiFlagsLow : 13;   // 0xc0
    unsigned int bSeeksAimTarget : 1;
    unsigned int uiFlagsHigh : 18;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void VirtualSlot74();   // +0x250
    virtual void VirtualSlot75();   // +0x258
    virtual void VirtualSlot76();   // +0x260
    virtual void VirtualSlot77();   // +0x268
    virtual void VirtualSlot78();   // +0x270
    virtual void VirtualSlot79();   // +0x278
    virtual void VirtualSlot80();   // +0x280
    virtual void VirtualSlot81();   // +0x288
    virtual void VirtualSlot82();   // +0x290
    virtual void VirtualSlot83();   // +0x298
    virtual void VirtualSlot84();   // +0x2a0
    virtual void VirtualSlot85();   // +0x2a8
    virtual void VirtualSlot86();   // +0x2b0
    virtual void VirtualSlot87();   // +0x2b8
    virtual void VirtualSlot88();   // +0x2c0
    virtual void VirtualSlot89();   // +0x2c8
    virtual void VirtualSlot90();   // +0x2d0
    virtual void VirtualSlot91();   // +0x2d8
    virtual void VirtualSlot92();   // +0x2e0
    virtual void VirtualSlot93();   // +0x2e8
    virtual void VirtualSlot94();   // +0x2f0
    virtual void VirtualSlot95();   // +0x2f8
    virtual void VirtualSlot96();   // +0x300
    virtual void VirtualSlot97();   // +0x308
    virtual void VirtualSlot98();   // +0x310
    virtual void VirtualSlot99();   // +0x318
    virtual void VirtualSlot100();   // +0x320
    virtual void VirtualSlot101();   // +0x328
    virtual void VirtualSlot102();   // +0x330
    virtual void VirtualSlot103();   // +0x338
    virtual void VirtualSlot104();   // +0x340
    virtual void VirtualSlot105();   // +0x348
    virtual void VirtualSlot106();   // +0x350
    virtual void VirtualSlot107();   // +0x358
    virtual void VirtualSlot108();   // +0x360
    virtual void VirtualSlot109();   // +0x368
    virtual void VirtualSlot110();   // +0x370
    virtual void VirtualSlot111();   // +0x378
    virtual void VirtualSlot112();   // +0x380
    virtual void VirtualSlot113();   // +0x388
    virtual void VirtualSlot114();   // +0x390
    virtual void VirtualSlot115();   // +0x398
    virtual void VirtualSlot116();   // +0x3a0
    virtual void VirtualSlot117();   // +0x3a8
    virtual void VirtualSlot118();   // +0x3b0
    virtual void VirtualSlot119();   // +0x3b8
    virtual void VirtualSlot120();   // +0x3c0
    virtual void VirtualSlot121();   // +0x3c8
    virtual void VirtualSlot122();   // +0x3d0
    virtual void VirtualSlot123();   // +0x3d8
    virtual void VirtualSlot124();   // +0x3e0
    virtual void VirtualSlot125();   // +0x3e8
    virtual void VirtualSlot126();   // +0x3f0
    virtual void VirtualSlot127();   // +0x3f8
    virtual void VirtualSlot128();   // +0x400
    virtual void VirtualSlot129();   // +0x408
    virtual void VirtualSlot130();   // +0x410
    virtual void VirtualSlot131();   // +0x418
    virtual void VirtualSlot132();   // +0x420
    virtual void VirtualSlot133();   // +0x428
    virtual void VirtualSlot134();   // +0x430
    virtual void VirtualSlot135();   // +0x438
    virtual void VirtualSlot136();   // +0x440
    virtual void VirtualSlot137();   // +0x448
    virtual void VirtualSlot138();   // +0x450
    // overloads: declared in reverse so that Get3D() takes slot 140
    virtual NiAVObject* Get3D() const;
    virtual NiAVObject* Get3D(bool abFirstPerson) const;
    virtual void VirtualSlot141();   // +0x468
    virtual void VirtualSlot142();   // +0x470
    virtual void VirtualSlot143();   // +0x478
    virtual void VirtualSlot144();   // +0x480
    virtual void VirtualSlot145();   // +0x488
    virtual void VirtualSlot146();   // +0x490
    virtual void VirtualSlot147();   // +0x498
    virtual NiPoint3 GetBoundMax() const;   // +0x4a0
    virtual void VirtualSlot149();   // +0x4a8
    virtual void VirtualSlot150();   // +0x4b0
    virtual void VirtualSlot151();   // +0x4b8
    virtual void VirtualSlot152();   // +0x4c0
    virtual void VirtualSlot153();   // +0x4c8
    virtual void VirtualSlot154();   // +0x4d0
    virtual void VirtualSlot155();   // +0x4d8
    virtual void VirtualSlot156();   // +0x4e0
    virtual void VirtualSlot157();   // +0x4e8
    virtual void VirtualSlot158();   // +0x4f0
    virtual void VirtualSlot159();   // +0x4f8
    virtual void VirtualSlot160();   // +0x500
    virtual void VirtualSlot161();   // +0x508
    virtual void VirtualSlot162();   // +0x510
    virtual void VirtualSlot163();   // +0x518
    virtual void VirtualSlot164();   // +0x520
    virtual void VirtualSlot165();   // +0x528
    virtual void VirtualSlot166();   // +0x530
    virtual void VirtualSlot167();   // +0x538
    virtual void VirtualSlot168();   // +0x540
    virtual void VirtualSlot169();   // +0x548
    virtual void VirtualSlot170();   // +0x550
    virtual void VirtualSlot171();   // +0x558
    virtual void VirtualSlot172();   // +0x560
    virtual void VirtualSlot173();   // +0x568
    virtual void VirtualSlot174();   // +0x570
    virtual void VirtualSlot175();   // +0x578
    virtual void VirtualSlot176();   // +0x580
    virtual void VirtualSlot177();   // +0x588
    virtual void VirtualSlot178();   // +0x590
    virtual void VirtualSlot179();   // +0x598
    virtual void VirtualSlot180();   // +0x5a0
    virtual void VirtualSlot181();   // +0x5a8
    virtual void VirtualSlot182();   // +0x5b0
    virtual void VirtualSlot183();   // +0x5b8
    virtual void VirtualSlot184();   // +0x5c0
    virtual void VirtualSlot185();   // +0x5c8
    virtual void VirtualSlot186();   // +0x5d0
    virtual void VirtualSlot187();   // +0x5d8
    virtual void VirtualSlot188();   // +0x5e0
    virtual void VirtualSlot189();   // +0x5e8
    virtual void VirtualSlot190();   // +0x5f0
    virtual void VirtualSlot191();   // +0x5f8
    virtual bool IsDead(bool abNotEssential) const;   // +0x600
    virtual void VirtualSlot193();   // +0x608
    virtual void VirtualSlot194();   // +0x610
    virtual void VirtualSlot195();   // +0x618
    virtual void VirtualSlot196();   // +0x620
    virtual void VirtualSlot197();   // +0x628
    virtual void VirtualSlot198();   // +0x630

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject);

    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t pSinksA_pBuffer;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;                // 0xc0
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t unk108;
};

enum PROCESS_TYPE { PROCESS_TYPE_HIGH = 0 };
enum DETECTION_PRIORITY { DETECTION_PRIORITY_VERY_HIGH = 5 };

class Actor : public TESObjectREFR
{
public:
    virtual float GetHeading() const;   // +0x638

    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
    // Q14: wrapper call matching the stack-slot temporary load in bWeaponReady
    BGSObjectInstanceT<TESObjectWEAP> QWeapon() const { return GetCurrentWeapon(BGSEquipIndex_DEFAULT); }
    TESAmmo* GetCurrentAmmo(BGSEquipIndex aEquipIndex) const;
    PROCESS_TYPE GetCurrentProcessType() const;
    float GetHeight() const;
    const NiPoint3& GetLocationOnActor() const;
    bool GetCanDoFavor(bool abCheck) const;
    bool RequestLOS(Actor* apTarget, DETECTION_PRIORITY aePriority);
    bool GetHostileToActor(Actor* apActor);
    bool IsOnMount() const;
    float GetAimHeading() const;
    float GetLooking() const;
    NiAVObject* GetFireNode(BGSEquipIndex aEquipIndex) const;
    CFilter GetCollisionFilter() const;

    uint64_t unk110;
    uint64_t pPostUpdateDispelList;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t pSinksA_pBuffer;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    // Q14: the flag's inline accessor (its real name is not known)
    bool QFlag26() const { return bFlag26; }

    unsigned int uiFlagsLow : 26;   // 0x2d0
    unsigned int bFlag26 : 1;
    unsigned int uiFlagsHigh : 5;
    uint32_t fUpdateTargetTimer;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t pEditorLocForm;
    uint64_t pEditorLocation;
    uint64_t pCurrentProcess;
    uint64_t pActorMover;
    uint64_t pSpeakingAnimArchType;
    uint64_t spMovementController_pPtr;
    uint64_t pInitialPackage;
    uint64_t pCombatController;
    uint64_t pVendorFaction;
    uint64_t AVStorage_BaseValuesA_pBuffer;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t AVStorage_ModifiersA_pBuffer;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t pExclusiveBranch;
    uint64_t unk378;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCurrentCombatTarget;   // 0x380
    uint32_t hMyKiller_iBits;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t pCastPowerItems;
    uint64_t pSelectedPower;
    uint64_t pRace;
    uint64_t pPerks;
    uint64_t spBiped_pPtr;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
};

template<class Handle> class BSPointerHandleManager;
template<>
class BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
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

template<class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    // The look-up through a const handle.
    // @f4-second-body 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21,5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }

    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);
};

// Q14: stand-in for the engine's inline handle creation from an actor (a released actor gives the null handle)
inline BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > CreateActorHandle(Actor* apObject)
{
    if (apObject && (apObject->m_uiRefCount & 0x3ff) == 0)
        return BSUntypedPointerHandle_21_5_hNull;
    return BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apObject);
}

class ProcessLists
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t MovementSyncSema_hSemaphore;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> highActorHandles;   // 0x40
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

class MenuTopicManager
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint32_t unk010;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSpeaker;   // 0x14
};

extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;

class PlayerCamera
{
public:
    bool QFreeRotationMode() const;
    bool GetCameraPosition(NiPoint3& arPosition, bool abArg);
};

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;

class Projectile
{
public:
    static NiAVObject* PickSceneGraph(NiAVObject* apRoot, const NiPoint3& arOrigin, const NiPoint3& arDirection, float& arfDistance, bool abArg);
};

class PlayerAutoAimActorEvent;

// An optional value: storage plus a flag, the value built by copy on demand
template<class T> class BSTOptional
{
public:
    bool HasValue() const { return bHasValue; }
    bool operator==(const T& arValue) const { return HasValue() && Value == arValue; }
    bool SetValueIfDifferent(const T& arValue)
    {
        const bool bDifferent = !(*this == arValue);
        if (bDifferent)
            SetValue(arValue);
        return bDifferent;
    }
    void SetValue(const T& arValue)
    {
        if (HasValue())
        {
            Value = arValue;
        }
        else
        {
            new (&Value) T(arValue);
            bHasValue = true;
        }
    }

    T Value;          // 0x0
    bool bHasValue;   // 0x4
};

template<class T> class BSTValueEventSource
{
public:
    virtual ~BSTValueEventSource();
    void BroadcastEvent();
    // broadcasts a value that differs from the one held (kept copy 0x140ef5ba0)
    bool SetValueIfDifferent(const unsigned int& arValue)
    {
        BSAutoLock<BSSpinLock> lock(DataLock);
        const bool bDifferent = Value.SetValueIfDifferent(arValue);
        if (bDifferent)
            BroadcastEvent();
        return bDifferent;
    }

    BSTOptional<unsigned int> Value;   // 0x8
    BSSpinLock DataLock;               // 0x10
};

class PlayerCharacter : public Actor
{
public:
    Actor* GetActorDoingPlayerCommand();
    bool CanActivateAtADistance(TESObjectREFR* apRef);
    void UpdateImageSpaceIronsights(float afDistance);
    void UpdateAutoAimActor(float afMaxDistanceOverride, bool abScreenPercentageOverride);

    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    uint64_t unk4a8;
    uint64_t unk4b0;
    uint64_t unk4b8;
    uint64_t unk4c0;
    uint64_t unk4c8;
    uint64_t unk4d0;
    uint64_t unk4d8;
    uint64_t unk4e0;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk4f0;
    uint64_t unk4f8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    uint64_t pSinksA_pBuffer;
    uint64_t unk588;
    uint64_t unk590;
    uint64_t unk598;
    uint64_t unk5a0;
    uint64_t unk5a8;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk5b8;
    uint64_t unk5c0;
    uint64_t unk5c8;
    uint64_t unk5d0;
    uint64_t unk5d8;
    uint64_t unk5e0;
    uint64_t unk5e8;
    uint64_t unk5f0;
    uint64_t unk5f8;
    uint64_t unk600;
    uint64_t unk608;
    uint64_t unk610;
    uint64_t unk618;
    uint64_t unk620;
    uint64_t unk628;
    uint64_t unk630;
    uint64_t unk638;
    uint64_t unk640;
    uint64_t unk648;
    uint64_t CrimeGoldMap_pTerminator;
    uint64_t unk658;
    uint64_t CrimeGoldMap_pTable;
    uint64_t unk668;
    uint64_t unk670;
    uint64_t unk678;
    uint64_t StolenItemValueMap_pTerminator;
    uint64_t unk688;
    uint64_t StolenItemValueMap_pTable;
    uint64_t unk698;
    uint64_t unk6a0;
    uint64_t unk6a8;
    uint64_t unk6b0;
    uint64_t unk6b8;
    uint64_t unk6c0;
    uint64_t unk6c8;
    uint64_t unk6d0;
    uint64_t unk6d8;
    uint64_t FactionOwnerFriendsMap_pTerminator;
    uint64_t unk6e8;
    uint64_t FactionOwnerFriendsMap_pTable;
    uint64_t unk6f8;
    uint64_t unk700;
    uint64_t unk708;
    uint64_t unk710;
    uint64_t unk718;
    NiPoint3 BulletAutoAim;   // 0x720
    uint32_t CachedVelocity_x;
    uint64_t unk730;
    uint64_t CurrentMapMarkers_pBuffer;
    uint64_t unk740;
    uint64_t unk748;
    uint64_t VelocityArray_pBuffer;
    uint64_t unk758;
    uint64_t unk760;
    uint64_t RunesCast_pBuffer;
    uint64_t unk770;
    uint64_t unk778;
    uint64_t pAnimationImageSpaceModifierA_pBuffer;
    uint64_t unk788;
    uint64_t unk790;
    uint64_t pAnimationImageSpaceInstanceA_pBuffer;
    uint64_t unk7a0;
    uint64_t unk7a8;
    uint64_t PlayerLights_pBuffer;
    uint64_t unk7b8;
    uint64_t unk7c0;
    uint64_t listQuestLog_m_item;
    uint64_t listQuestLog_m_pkNext;
    uint64_t listObjectives_pBuffer;
    uint64_t unk7e0;
    uint64_t unk7e8;
    uint64_t unk7f0;
    uint64_t unk7f8;
    uint64_t unk800;
    uint64_t QuestTargets_pTerminator;
    uint64_t unk810;
    uint64_t QuestTargets_pTable;
    uint64_t unk820;
    uint64_t unk828;
    uint64_t unk830;
    uint64_t CurrentSayOnceInfosMap_pTerminator;
    uint64_t unk840;
    uint64_t CurrentSayOnceInfosMap_pTable;
    uint64_t unk850;
    uint64_t unk858;
    uint64_t unk860;
    uint64_t CurrentSpeechRepeatMap_pTerminator;
    uint64_t unk870;
    uint64_t CurrentSpeechRepeatMap_pTable;
    uint64_t unk880;
    uint64_t DroppedRefList_m_pkNext;
    uint64_t unk890;
    uint64_t unk898;
    uint64_t RandomDoorSpaceMap_m_ppkHashTable;
    uint64_t unk8a8;
    uint64_t pCachedWorldspace;
    uint64_t unk8b8;
    uint64_t unk8c0;
    uint64_t unk8c8;
    uint64_t unk8d0;
    uint64_t unk8d8;
    uint64_t unk8e0;
    uint64_t kQueuedTargetLoc_pWorld;
    uint64_t kQueuedTargetLoc_pInterior;
    uint64_t kQueuedTargetLoc_pTransitionTel;
    uint64_t unk900;
    uint64_t unk908;
    uint64_t unk910;
    uint64_t kQueuedTargetLoc_pWalkThroughDoor;
    uint64_t kQueuedTargetLoc_pfnArrivalFunc;
    uint64_t kQueuedTargetLoc_iArrivalFuncData;
    uint64_t unk930;
    uint64_t unk938;
    uint64_t unk940;
    uint64_t QueuedFlightLoc_pWorld;
    uint64_t QueuedFlightLoc_pInterior;
    uint64_t QueuedFlightLoc_pTransitionTel;
    uint64_t unk960;
    uint64_t unk968;
    uint64_t unk970;
    uint64_t QueuedFlightLoc_pWalkThroughDoor;
    uint64_t QueuedFlightLoc_pfnArrivalFunc;
    uint64_t QueuedFlightLoc_iArrivalFuncData;
    uint64_t unk990;
    uint64_t unk998;
    uint64_t unk9a0;
    uint64_t unk9a8;
    uint64_t unk9b0;
    uint64_t unk9b8;
    uint64_t pFlightMountPathingSolution;
    uint64_t pFlightMountPreloadCell;
    uint64_t unk9d0;
    uint64_t RumorTopicInfoList_pBuffer;
    uint64_t unk9e0;
    uint64_t unk9e8;
    uint64_t unk9f0;
    uint64_t pClosestConversation;
    uint64_t pAIConversationRunning;
    uint64_t unka08;
    uint64_t unka10;
    uint64_t unka18;
    uint64_t spIronsightsDOFInstance_m_pObject;
    uint64_t pCurrentPrisonFaction;
    uint64_t unka30;
    uint64_t spAutoAimDebugSphere_m_pObject;
    uint64_t pCurrHolotape;
    uint64_t unka48;
    uint64_t unka50;
    uint64_t unka58;
    uint64_t unka60;
    uint64_t unka68;
    uint64_t unka70;
    uint64_t unka78;
    uint64_t unka80;
    uint64_t unka88;
    uint64_t unka90;
    uint64_t unka98;
    uint64_t unkaa0;
    uint64_t unkaa8;
    uint64_t unkab0;
    uint64_t unkab8;
    uint64_t unkac0;
    uint64_t unkac8;
    uint64_t unkad0;
    uint64_t unkad8;
    uint64_t unkae0;
    uint64_t unkae8;
    uint64_t unkaf0;
    uint64_t unkaf8;
    uint64_t unkb00;
    uint64_t unkb08;
    uint64_t unkb10;
    uint64_t unkb18;
    uint64_t unkb20;
    uint64_t unkb28;
    uint64_t unkb30;
    uint64_t GrabSpringA_pBuffer;
    uint64_t unkb40;
    uint64_t unkb48;
    uint64_t unkb50;
    uint64_t unkb58;
    uint64_t unkb60;
    uint64_t unkb68;
    uint64_t sp1stPersonBipedAnim_pPtr;
    uint64_t sp1stPerson3D_m_pObject;
    uint64_t p1stPersonTorso;
    uint64_t p1stPersonEye;
    float fEyeHeight;   // 0xb90
    uint32_t fGreetTimer;
    uint64_t unkb98;
    uint64_t unkba0;
    uint64_t unkba8;
    uint64_t unkbb0;
    uint64_t unkbb8;
    uint64_t unkbc0;
    uint64_t pPlayerMarkerPath;
    uint64_t unkbd0;
    uint64_t pDefaultClass;
    uint64_t unkbe0;
    uint64_t unkbe8;
    uint64_t unkbf0;
    uint64_t unkbf8;
    uint64_t pPendingPoison;
    uint64_t iLastPlayingTimeUpdate;
    uint64_t iTotalPlayingTime;
    uint64_t unkc18;
    uint64_t pLastKnownGoodLocation;
    uint64_t sp1stPersonLight_m_pObject;
    uint64_t sp3rdPersonLight_m_pObject;
    uint64_t spPipboyLight_m_pObject;
    uint64_t spNiPipboyLight_m_pObject;
    uint64_t unkc48;
    BSTValueEventSource<PlayerAutoAimActorEvent> hAutoAimActor;   // 0xc50
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hHomingTarget;   // 0xc68
    float fHomingTargetTimer;   // 0xc6c
    NiPointer<NiAVObject> spTargeted3D;   // 0xc70
    uint64_t pCombatGroup;
    uint64_t ActorsToDisplayOnTheHUDArray_pBuffer;
    uint64_t unkc88;
    uint64_t unkc90;
    uint64_t LastOneHandItemArray_pBuffer;
    uint64_t unkca0;
    uint64_t unkca8;
    uint64_t unkcb0;
    uint64_t unkcb8;
    uint64_t unkcc0;
    uint64_t pCurrentLocation;
    uint64_t unkcd0;
    uint64_t unkcd8;
    uint64_t unkce0;
    uint64_t unkce8;
    uint64_t unkcf0;
    uint64_t pResistArrestCrime;
    uint64_t pTintingData;
    uint64_t pComplexion;
    uint64_t pCharGenRace;
    uint64_t pCurrentAlchemyEffect;
    uint64_t pCurrentTemperingInventoryItem;
    uint64_t pCommandTarget;
    uint64_t pWalkThroughDoor;
    uint64_t unkd38;
    uint64_t pStimpakTarget;
    uint64_t unkd48;
    uint64_t unkd50;
    uint64_t unkd58;
    uint64_t unkd60;
    uint64_t unkd68;
    uint64_t pAllowDialogueCameraScene;
    uint64_t unkd78;
    uint64_t pWeaponAmmoRef;
    uint64_t unkd88;
    uint64_t unkd90;
    uint64_t pLastUsedPowerArmorMarkerPath;
    uint64_t pLastUsedThrownWeapon;
    uint64_t unkda8;
    uint64_t LockedTerminalsA_pBuffer;
    uint64_t unkdb8;
    uint64_t unkdc0;
    uint64_t BoneMapping1stTo3rdA_pBuffer;
    uint64_t unkdd0;
    uint64_t unkdd8;
    uint64_t unkde0;
    uint64_t unkde8;
    uint64_t unkdf0;
    uint32_t CharGenHUDMode;
    bool bFlagDFC0 : 1;   // 0xdfc
    bool bFlagDFC1 : 1;
    bool bFlagDFC2 : 1;
    bool bFlagDFC3 : 1;
    bool bAutoAimWeaponReady : 1;
    bool bFlagDFC5 : 1;
    bool bFlagDFC6 : 1;
    bool bFlagDFC7 : 1;
    unsigned char unkdfd;
    unsigned char unkdfe;
    bool bTargetBeyondPickRange : 1;   // 0xdff
    bool bFlagDFF1 : 1;
    bool bFlagDFF2 : 1;
    bool bFlagDFF3 : 1;
    bool bFlagDFF4 : 1;
    bool bFlagDFF5 : 1;
    bool bFlagDFF6 : 1;
    bool bFlagDFF7 : 1;
    unsigned char unke00;
    bool bAutoAimEnabled : 1;   // 0xe01
    bool bFlagE011 : 1;
    bool bAutoAimSighted : 1;
    bool bFlagE013 : 1;
    bool bFlagE014 : 1;
    bool bFlagE015 : 1;
    bool bFlagE016 : 1;
    bool bFlagE017 : 1;
    uint8_t unke02;
    uint8_t unke03;
    uint32_t unke04;
    uint64_t unke08;
};

extern NiPointer<PlayerCharacter> pPlayer;

extern SettingT<GameSettingCollection> fAutoAimMaxDistance;
extern SettingT<GameSettingCollection> fAutoAimSightedMaxDistance;
extern SettingT<GameSettingCollection> fAutoAimScreenPercentage;
extern SettingT<GameSettingCollection> fAutoAimScreenPercentageOverride;
extern SettingT<GameSettingCollection> bAutoAimBasedOnDistance;
extern SettingT<INISettingCollection> fTeammateAutoAimScreenMult;
extern SettingT<INISettingCollection> fPlayerBulletAutoAimControllerOffset;

// Q14: a matrix row read as one SIMD value
inline __m128 LoadRow(const NiPoint4& arRow)
{
    return _mm_load_ps(arRow.m_pt);
}

// Q14: the rotation of the negated angle about z, its third row the identity's
inline void NiMatrix3::MakeZRotation(float fAngle)
{
    DirectX::XMMATRIX kRotation;
    kRotation = DirectX::XMMatrixRotationZ(-fAngle);
    _mm_store_ps(m_pEntry[0].m_pt, kRotation.r[0]);
    _mm_store_ps(m_pEntry[1].m_pt, kRotation.r[1]);
    _mm_store_ps(m_pEntry[2].m_pt, DirectX::g_XMIdentityR2);
}

// Q14: the rotation of the negated angle about x, its first row the identity's
inline void NiMatrix3::MakeXRotation(float fAngle)
{
    DirectX::XMMATRIX kRotation;
    kRotation = DirectX::XMMatrixRotationX(-fAngle);
    _mm_store_ps(m_pEntry[0].m_pt, DirectX::g_XMIdentityR0);
    _mm_store_ps(m_pEntry[1].m_pt, kRotation.r[1]);
    _mm_store_ps(m_pEntry[2].m_pt, kRotation.r[2]);
}

// Q14: a matrix of zeros, its rows stored in SIMD
inline NiMatrix3 GetZeroMatrix()
{
    NiMatrix3 kResult;
    _mm_store_ps(kResult.m_pEntry[0].m_pt, _mm_setzero_ps());
    _mm_store_ps(kResult.m_pEntry[1].m_pt, _mm_setzero_ps());
    _mm_store_ps(kResult.m_pEntry[2].m_pt, _mm_setzero_ps());
    return kResult;
}

// Q14: an object's world rotation, copied row by row in SIMD
inline NiMatrix3 GetWorldRotate(const NiAVObject& arObject)
{
    NiMatrix3 kResult;
    _mm_store_ps(kResult.m_pEntry[0].m_pt, LoadRow(arObject.m_kWorld.m_Rotate.m_pEntry[0]));
    _mm_store_ps(kResult.m_pEntry[1].m_pt, LoadRow(arObject.m_kWorld.m_Rotate.m_pEntry[1]));
    _mm_store_ps(kResult.m_pEntry[2].m_pt, LoadRow(arObject.m_kWorld.m_Rotate.m_pEntry[2]));
    return kResult;
}

extern const __m128 DirectX_g_XMInfinity;   // the infinity of every lane

// Q14: a 16-byte aligned point for point temporaries; it stands in for the 16-byte alignment the shared NiPoint3A
// header does not declare (the game moves these values with aligned 16-byte loads and stores in aligned stack slots)
struct __declspec(align(16)) AlignedPoint3A : public NiPoint3A
{
    operator __m128() const { return _mm_load_ps(&x); }
    AlignedPoint3A() {}
    AlignedPoint3A(const NiPoint3& pt) : NiPoint3A(pt) {}
    AlignedPoint3A(const NiPoint3A& pt) { NiPoint3A::operator=(pt); }
    AlignedPoint3A(const AlignedPoint3A& pt) { NiPoint3A::operator=(pt); }
    AlignedPoint3A(const __m128& kV) { _mm_store_ps(&x, kV); }

    const AlignedPoint3A& operator=(const AlignedPoint3A& pt) { NiPoint3A::operator=(pt); return *this; }
    const AlignedPoint3A& operator=(const __m128& kV) { NiPoint3A::operator=(kV); return *this; }
    AlignedPoint3A operator+(const AlignedPoint3A& pt) const { return AlignedPoint3A(_mm_add_ps(*this, pt)); }
    AlignedPoint3A operator-(const AlignedPoint3A& pt) const { return AlignedPoint3A(_mm_sub_ps(*this, pt)); }
    AlignedPoint3A operator*(float fScalar) const { return AlignedPoint3A(_mm_mul_ps(*this, _mm_set_ps1(fScalar))); }
};

// Q14: the matrix product: each row of mat times the three rows of arL. The first row is summed in place in the result and
// the third reads its rows a second time; both only decide the operand order of the row sums
inline NiMatrix3 MultiplyMatrix(const NiMatrix3& arL, const NiMatrix3& mat)
{
    const __m128 m0 = LoadRow(arL.m_pEntry[0]);
    const __m128 m1 = LoadRow(arL.m_pEntry[1]);
    const __m128 m2 = LoadRow(arL.m_pEntry[2]);
    NiMatrix3 kResult;
    const __m128 a0 = LoadRow(mat.m_pEntry[0]);
    _mm_store_ps(kResult.m_pEntry[0].m_pt, _mm_mul_ps(_mm_shuffle_ps(a0, a0, _MM_SHUFFLE(0, 0, 0, 0)), m0));
    _mm_store_ps(kResult.m_pEntry[0].m_pt, _mm_add_ps(_mm_add_ps(LoadRow(kResult.m_pEntry[0]), _mm_mul_ps(_mm_shuffle_ps(a0, a0, _MM_SHUFFLE(1, 1, 1, 1)), m1)), _mm_mul_ps(_mm_shuffle_ps(a0, a0, _MM_SHUFFLE(2, 2, 2, 2)), m2)));
    const __m128 a1 = LoadRow(mat.m_pEntry[1]);
    _mm_store_ps(kResult.m_pEntry[1].m_pt, _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(a1, a1, _MM_SHUFFLE(0, 0, 0, 0)), m0), _mm_mul_ps(_mm_shuffle_ps(a1, a1, _MM_SHUFFLE(1, 1, 1, 1)), m1)), _mm_mul_ps(_mm_shuffle_ps(a1, a1, _MM_SHUFFLE(2, 2, 2, 2)), m2)));
    const __m128 a2 = LoadRow(mat.m_pEntry[2]);
    const __m128 b2 = LoadRow(mat.m_pEntry[2]);
    const __m128 y2 = _mm_mul_ps(_mm_shuffle_ps(b2, b2, _MM_SHUFFLE(1, 1, 1, 1)), m1);
    _mm_store_ps(kResult.m_pEntry[2].m_pt, _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(a2, a2, _MM_SHUFFLE(2, 2, 2, 2)), m2), _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(b2, b2, _MM_SHUFFLE(0, 0, 0, 0)), LoadRow(arL.m_pEntry[0])), y2)));
    return kResult;
}
// Q14: gives a point unit length (zero for a zero or infinite length) and returns the length (zero for an infinite one); the
// length is taken twice, once for the return value and once for the division, which only decides an operand order
inline float UnitizePoint(AlignedPoint3A& r)
{
    __m128 kPoint = r;
    __m128 kLengthSq = _mm_mul_ps(kPoint, kPoint);
    __m128 kTemp = _mm_shuffle_ps(kLengthSq, kLengthSq, 0x99);
    kLengthSq = _mm_add_ss(kLengthSq, kTemp);
    kLengthSq = _mm_add_ss(kLengthSq, _mm_shuffle_ps(kTemp, kTemp, 0x55));
    kLengthSq = _mm_shuffle_ps(kLengthSq, kLengthSq, 0x00);
    __m128 kDivisor = _mm_sqrt_ps(kLengthSq);
    __m128 kZeroMask = _mm_cmpneq_ps(kDivisor, _mm_setzero_ps());
    __m128 kInfMask = _mm_cmpneq_ps(_mm_load_ps((const float*)&DirectX_g_XMInfinity), kDivisor);
    __m128 kLength = _mm_sqrt_ps(kLengthSq);
    __m128 kUnit = _mm_and_ps(_mm_div_ps(kPoint, kDivisor), kZeroMask);
    __m128 kReturn = _mm_and_ps(kLength, kInfMask);
    r = _mm_and_ps(kInfMask, kUnit);
    return _mm_cvtss_f32(kReturn);
}

// Q14: a matrix times a point as an aligned point
inline AlignedPoint3A MultiplyPoint(const NiMatrix3& m, const NiPoint3& pt)
{
    AlignedPoint3A r;
    r.x = m.m_pEntry[0].v.x * pt.x + m.m_pEntry[1].v.x * pt.y + m.m_pEntry[2].v.x * pt.z;
    r.y = m.m_pEntry[0].v.y * pt.x + m.m_pEntry[1].v.y * pt.y + m.m_pEntry[2].v.y * pt.z;
    r.z = m.m_pEntry[0].v.z * pt.x + m.m_pEntry[1].v.z * pt.y + m.m_pEntry[2].v.z * pt.z;
    return r;
}
// Q14: the same with the last two terms of each sum the other way round, which decides two registers
inline AlignedPoint3A MultiplyPointXZY(const NiMatrix3& m, const NiPoint3& pt)
{
    AlignedPoint3A r;
    r.x = m.m_pEntry[0].v.x * pt.x + m.m_pEntry[2].v.x * pt.z + m.m_pEntry[1].v.x * pt.y;
    r.y = m.m_pEntry[0].v.y * pt.x + m.m_pEntry[2].v.y * pt.z + m.m_pEntry[1].v.y * pt.y;
    r.z = m.m_pEntry[0].v.z * pt.x + m.m_pEntry[2].v.z * pt.z + m.m_pEntry[1].v.z * pt.y;
    return r;
}

// src: PC_PDB_2019 0x140efd420
void PlayerCharacter::UpdateAutoAimActor(float afMaxDistanceOverride, bool abScreenPercentageOverride)
{
    if (!Get3D() || !bAutoAimEnabled)
        return;

    Actor* pBestActor = 0;
    if (bAutoAimSighted)
    {
        afMaxDistanceOverride = fAutoAimSightedMaxDistance.uValue.f;
        abScreenPercentageOverride = true;
    }
    float fpickDistance = afMaxDistanceOverride > 0.0f ? afMaxDistanceOverride : fAutoAimMaxDistance.uValue.f;
    float fBestDistanceSq = fpickDistance * fpickDistance;
    NiCamera* pCamera = Main_spWorldRoot->pCamera;
    float fScreenPercentage = abScreenPercentageOverride ? fAutoAimScreenPercentageOverride.uValue.f : fAutoAimScreenPercentage.uValue.f;
    float fBestX = 1.0f;
    float fBestY = 1.0f;
    float fScreenMin = fScreenPercentage * -0.005f;
    float fScreenMax = fScreenPercentage * 0.005f;

    BGSObjectInstanceT<TESObjectWEAP> weapon = GetCurrentWeapon(BGSEquipIndex_DEFAULT);
    BGSProjectile* pProjectile;
    bool bSpecialProjectile = weapon.pObject
        && (pProjectile = weapon.pObject->GetProjectile(GetCurrentAmmo(BGSEquipIndex_DEFAULT), weapon.GetInstanceData())) != 0
        && pProjectile->SeeksAimTarget();

    for (unsigned int i = 0; i < BSTSingletonSDMBase_pinstanceS_ProcessLists->highActorHandles.size; ++i)
    {
        NiPointer<Actor> sptestActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(static_cast<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*>(BSTSingletonSDMBase_pinstanceS_ProcessLists->highActorHandles.data)[i], sptestActor);
        if (sptestActor && !sptestActor->IsDead(false) && sptestActor->GetCurrentProcessType() == PROCESS_TYPE_HIGH && sptestActor->Get3D()
            && (afMaxDistanceOverride == 0.0f || !sptestActor->Get3D()->GetAppCulled()))
        {
            AlignedPoint3A kDiff = sptestActor->data.Location - data.Location;
            float fDistanceSq = kDiff.Dot(kDiff);
            if (fDistanceSq < fBestDistanceSq)
            {
                NiBound testBound;
                testBound.m_fRadius = sptestActor->GetHeight() * 0.5f;
                const NiPoint3& rLocation = sptestActor->GetLocationOnActor();
                testBound.m_kCenter.x = rLocation.x;
                testBound.m_kCenter.y = rLocation.y;
                testBound.m_kCenter.z = testBound.m_fRadius;
                testBound.m_kCenter.z += rLocation.z;
                NiPoint3 npcMinY;
                NiPoint3 npcMaxY;
                pCamera->ScreenSpaceBoundBound(testBound, npcMinY, npcMaxY, 1e-05f);
                testBound.m_fRadius = sptestActor->GetBoundMax().x;
                NiPoint3 npcMinX;
                NiPoint3 npcMaxX;
                pCamera->ScreenSpaceBoundBound(testBound, npcMinX, npcMaxX, 1e-05f);
                if (bAutoAimBasedOnDistance.uValue.b || fabsf(npcMaxX.x + npcMinX.x) < fBestX || fabsf(npcMaxY.y + npcMinY.y) < fBestY)
                {
                    if (sptestActor->GetCanDoFavor(true) && sptestActor != GetActorDoingPlayerCommand())
                    {
                        fScreenMin *= fTeammateAutoAimScreenMult.uValue.f;
                        fScreenMax *= fTeammateAutoAimScreenMult.uValue.f;
                    }
                    if (!(npcMinX.x == -1.0f && npcMaxX.x == 1.0f)
                        && !(npcMinX.x < fScreenMin && npcMaxX.x < fScreenMin)
                        && !(npcMinX.x > fScreenMax && npcMaxX.x > fScreenMax)
                        && !(npcMinY.y == -1.0f && npcMaxY.y == 1.0f)
                        && !(npcMinY.y < fScreenMin && npcMaxY.y < fScreenMin)
                        && !(npcMinY.y > fScreenMax && npcMaxY.y > fScreenMax)
                        && (pPlayer->RequestLOS(sptestActor, DETECTION_PRIORITY_VERY_HIGH) || afMaxDistanceOverride > 0.0f)
                        && (sptestActor->GetHostileToActor(pPlayer) || CanActivateAtADistance(sptestActor)
                            || BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >(BSTSingletonSDMBase_pinstanceS_MenuTopicManager->hSpeaker) == sptestActor->GetHandle()
                            || (bSpecialProjectile && !sptestActor->QFlag26())))
                    {
                        pBestActor = sptestActor;
                        if (bAutoAimBasedOnDistance.uValue.b)
                        {
                            fBestDistanceSq = fDistanceSq;
                        }
                        else
                        {
                            fBestX = fabsf(npcMaxX.x + npcMinX.x);
                            fBestY = fabsf(npcMaxY.y + npcMinY.y);
                        }
                    }
                }
            }
        }
    }

    hCurrentCombatTarget = CreateActorHandle(pBestActor);

    bhkPickData pickData;
    SpecificItemCollector collector(pBestActor);
    if (pBestActor)
    {
        pickData.eCollectorType = bhkPickData::COLLECTOR_CLOSEST;
        pickData.pnpCollector = &collector;
    }

    NiPoint3 origPoint;
    NiAVObject* pFireNode = GetFireNode(BGSEquipIndex_DEFAULT);
    if (pFireNode)
    {
        origPoint = pFireNode->m_kWorld.m_Translate;
    }
    else
    {
        origPoint = data.Location;
        origPoint.z += GetHeight();
    }

    NiPoint3 pickEnd;
    if (BSTSingletonSDMBase_pinstanceS_PlayerCamera->QFreeRotationMode())
    {
        origPoint.z += fEyeHeight;
        NiMatrix3 playerRot;
        playerRot.MakeZRotation(IsOnMount() ? GetAimHeading() : GetHeading());
        NiMatrix3 rotMod;
        rotMod.MakeXRotation(GetLooking());
        pickEnd = AlignedPoint3A(MultiplyPoint(MultiplyMatrix(playerRot, rotMod), NiPoint3(0.0f, fpickDistance, 0.0f))) + AlignedPoint3A(origPoint);
    }
    else
    {
        const NiMatrix3 worldRot = GetWorldRotate(*pCamera);
        NiMatrix3 cameraRot = GetZeroMatrix();
        cameraRot = worldRot;
        BSTSingletonSDMBase_pinstanceS_PlayerCamera->GetCameraPosition(origPoint, true);
        pickEnd = AlignedPoint3A(MultiplyPointXZY(cameraRot, NiPoint3(fpickDistance, 0.0f, 0.0f))) + AlignedPoint3A(origPoint);
    }

    SetPickStartEnd(pickData, origPoint, pickEnd);
    TESObjectCELL* pCell = pParentCell;
    bhkWorld* pWorld = pCell ? pCell->GetHavokWorld() : 0;
    NiAVObject* pPicked;
    {
        bhkWorldLock worldLock(pWorld, bhkWorldLock::kRead);
        pickData.npCastQuery.m_filterData.m_collisionFilterInfo = CFilter(41, GetCollisionFilter().GetGroup(), 0).uiFilter;
        bool bOldOverride = bhkWorld_bPickCountOverride;
        bhkWorld::SetPickCountOverride(true);
        pPicked = tes->Pick(pickData);
        bhkWorld::SetPickCountOverride(bOldOverride);
    }

    NiPointer<TESObjectREFR> spPickedRef = TESObjectREFR::FindReferenceFor3D(pPicked);
    spTargeted3D = pPicked;
    NiPoint3 pickDir = pickEnd - origPoint;
    if (pPicked && pickData.GetHitFraction() < 1.0f)
        pickDir *= pickData.GetHitFraction();
    BulletAutoAim = origPoint + pickDir;

    if (spPickedRef)
    {
        const hknpBody* pBody = pickData.GetBody();
        TESObjectCELL* pBodyCell = pParentCell;
        bhkWorld* pBodyWorld = pBodyCell ? pBodyCell->GetHavokWorld() : 0;
        if (pBody && pBodyWorld && (pBody->m_collisionFilterInfo & 0x7f) == 30)
        {
            AlignedPoint3A kDirection = pickEnd - origPoint;
            float fDistance = UnitizePoint(kDirection);
            if (Projectile::PickSceneGraph(pPicked, origPoint, kDirection, fDistance, false))
            {
                // Q14: the x sum has the step first, for its operand order
                const AlignedPoint3A kStep = kDirection * fDistance;
                BulletAutoAim = NiPoint3(kStep.x + origPoint.x, origPoint.y + kStep.y, origPoint.z + kStep.z);
            }
            else
            {
                BulletAutoAim += kDirection * fPlayerBulletAutoAimControllerOffset.uValue.f;
            }
        }
    }
    bool bWeaponReady = spPickedRef && spPickedRef == pBestActor && QWeapon().pObject
        && static_cast<unsigned int>(QWeapon().pObject->cWeaponType + 1) > 7;
    if (bWeaponReady)
        bAutoAimWeaponReady = true;
    else
        bAutoAimWeaponReady = false;

    const BSUntypedPointerHandle<21, 5> hAutoAim = pBestActor ? pBestActor->GetHandle() : BSUntypedPointerHandle_21_5_hNull;
    hAutoAimActor.SetValueIfDifferent(hAutoAim.iBits);

    if (spPickedRef)
    {
        AlignedPoint3A kToPicked = spPickedRef->data.Location - AlignedPoint3A(origPoint);
        bTargetBeyondPickRange = (kToPicked.x * kToPicked.x + kToPicked.y * kToPicked.y + kToPicked.z * kToPicked.z) > 1000000.0f;
    }
    UpdateImageSpaceIronsights(sqrtf(pickDir.Dot(pickDir)));
}
