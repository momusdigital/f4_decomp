// src/f4staging/f4blk_140fd0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSoundHandle.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <type_traits>
#include <intrin.h>

// @f4 0x140fd33e0
namespace f4m_140fd33e0 {
class BarrierProjectile;

// src: RTTI (slot 226 of BarrierProjectile's vtable, shared with 4 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140fd33e0(BarrierProjectile* object)
{
}
}   // namespace f4m_140fd33e0

// @f4 0x140fd33f0
namespace f4m_140fd33f0 {
// src: PC_PDB_2019
class BGSEquipIndex {
public:
    unsigned int uiIndex;
};

class TESObjectREFR;

// src: PC_PDB_2019 CreateHandle signature
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned int uiValue;
};

template <class T, class Storage>
class BSPointerHandle : public Storage {
public:
    BSPointerHandle() {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ReferenceHandle;

// src: PC_PDB_2019
class __declspec(align(16)) NiTransform {
public:
    void MakeIdentity();
    float rotation[3][4];
    NiPoint3 translation;
    float scale;
};

// src: RTTI
class EffectSetting;
// src: RTTI
class TESBoundObject;
// src: RTTI
class TESAmmo;
class ProjectileLaunchData;

// src: RTTI
class MagicItem {
public:
    EffectSetting* GetAVEffect();
};

// src: reasoned from the weapon projectile-count lookup
struct RangedWeaponData {
    std::aligned_storage<0x2c, 4>::type firingParameters;
    unsigned char cNumProjectiles;
};

// src: RTTI
class TESForm {
public:
    virtual void UnmappedVirtual000();

    enum { kActorReference = 0x41 }; // src: modding community
    void* sourceFiles;
    unsigned int formFlags;
    unsigned int formID;
    unsigned short inGameFlags;
    unsigned char cFormType;
};

// src: RTTI
class BSHandleRefObject : public NiRefObject {
public:
    unsigned int GetHandleRefCount() const { return GetRefCount() & 0x3ff; }
};

// src: RTTI
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void UnmappedVirtual001(); virtual void UnmappedVirtual002(); virtual void UnmappedVirtual003(); virtual void UnmappedVirtual004(); virtual void UnmappedVirtual005();
    virtual void UnmappedVirtual006(); virtual void UnmappedVirtual007(); virtual void UnmappedVirtual008(); virtual void UnmappedVirtual009(); virtual void UnmappedVirtual010();
    virtual void UnmappedVirtual011(); virtual void UnmappedVirtual012(); virtual void UnmappedVirtual013(); virtual void UnmappedVirtual014(); virtual void UnmappedVirtual015();
    virtual void UnmappedVirtual016(); virtual void UnmappedVirtual017(); virtual void UnmappedVirtual018(); virtual void UnmappedVirtual019(); virtual void UnmappedVirtual020();
    virtual void UnmappedVirtual021(); virtual void UnmappedVirtual022(); virtual void UnmappedVirtual023(); virtual void UnmappedVirtual024(); virtual void UnmappedVirtual025();
    virtual void UnmappedVirtual026(); virtual void UnmappedVirtual027(); virtual void UnmappedVirtual028(); virtual void UnmappedVirtual029(); virtual void UnmappedVirtual030();
    virtual void UnmappedVirtual031(); virtual void UnmappedVirtual032(); virtual void UnmappedVirtual033(); virtual void UnmappedVirtual034(); virtual void UnmappedVirtual035();
    virtual void UnmappedVirtual036(); virtual void UnmappedVirtual037(); virtual void UnmappedVirtual038(); virtual void UnmappedVirtual039(); virtual void UnmappedVirtual040();
    virtual void UnmappedVirtual041(); virtual void UnmappedVirtual042(); virtual void UnmappedVirtual043(); virtual void UnmappedVirtual044(); virtual void UnmappedVirtual045();
    virtual void UnmappedVirtual046(); virtual void UnmappedVirtual047(); virtual void UnmappedVirtual048(); virtual void UnmappedVirtual049(); virtual void UnmappedVirtual050();
    virtual void UnmappedVirtual051(); virtual void UnmappedVirtual052(); virtual void UnmappedVirtual053(); virtual void UnmappedVirtual054(); virtual void UnmappedVirtual055();
    virtual void UnmappedVirtual056(); virtual void UnmappedVirtual057(); virtual void UnmappedVirtual058(); virtual void UnmappedVirtual059(); virtual void UnmappedVirtual060();
    virtual void UnmappedVirtual061(); virtual void UnmappedVirtual062(); virtual void UnmappedVirtual063(); virtual void UnmappedVirtual064(); virtual void UnmappedVirtual065();
    virtual void UnmappedVirtual066(); virtual void UnmappedVirtual067(); virtual void UnmappedVirtual068(); virtual void UnmappedVirtual069(); virtual void UnmappedVirtual070();
    virtual void UnmappedVirtual071(); virtual void UnmappedVirtual072(); virtual void UnmappedVirtual073(); virtual void UnmappedVirtual074(); virtual void UnmappedVirtual075();
    virtual void UnmappedVirtual076(); virtual void UnmappedVirtual077(); virtual void UnmappedVirtual078(); virtual void UnmappedVirtual079(); virtual void UnmappedVirtual080();
    virtual void UnmappedVirtual081(); virtual void UnmappedVirtual082(); virtual void UnmappedVirtual083(); virtual void UnmappedVirtual084(); virtual void UnmappedVirtual085();
    virtual void UnmappedVirtual086(); virtual void UnmappedVirtual087(); virtual void UnmappedVirtual088(); virtual void UnmappedVirtual089(); virtual void UnmappedVirtual090();
    virtual void UnmappedVirtual091(); virtual void UnmappedVirtual092(); virtual void UnmappedVirtual093(); virtual void UnmappedVirtual094(); virtual void UnmappedVirtual095();
    virtual void UnmappedVirtual096(); virtual void UnmappedVirtual097(); virtual void UnmappedVirtual098(); virtual void UnmappedVirtual099(); virtual void UnmappedVirtual100();
    virtual void UnmappedVirtual101(); virtual void UnmappedVirtual102(); virtual void UnmappedVirtual103(); virtual void UnmappedVirtual104(); virtual void UnmappedVirtual105();
    virtual void UnmappedVirtual106(); virtual void UnmappedVirtual107(); virtual void UnmappedVirtual108(); virtual void UnmappedVirtual109(); virtual void UnmappedVirtual110();
    virtual void UnmappedVirtual111(); virtual void UnmappedVirtual112(); virtual void UnmappedVirtual113(); virtual void UnmappedVirtual114(); virtual void UnmappedVirtual115();
    virtual void UnmappedVirtual116(); virtual void UnmappedVirtual117(); virtual void UnmappedVirtual118(); virtual void UnmappedVirtual119(); virtual void UnmappedVirtual120();
    virtual void UnmappedVirtual121(); virtual void UnmappedVirtual122(); virtual void UnmappedVirtual123(); virtual void UnmappedVirtual124(); virtual void UnmappedVirtual125();
    virtual void UnmappedVirtual126(); virtual void UnmappedVirtual127(); virtual void UnmappedVirtual128(); virtual void UnmappedVirtual129(); virtual void UnmappedVirtual130();
    virtual void UnmappedVirtual131(); virtual void UnmappedVirtual132(); virtual void UnmappedVirtual133(); virtual void UnmappedVirtual134(); virtual void UnmappedVirtual135();
    virtual void UnmappedVirtual136(); virtual void UnmappedVirtual137(); virtual void UnmappedVirtual138(); virtual void UnmappedVirtual139(); virtual void UnmappedVirtual140();
    virtual void UnmappedVirtual141(); virtual void UnmappedVirtual142(); virtual void UnmappedVirtual143(); virtual void UnmappedVirtual144(); virtual void UnmappedVirtual145();
    virtual void UnmappedVirtual146(); virtual void UnmappedVirtual147(); virtual void UnmappedVirtual148(); virtual void UnmappedVirtual149(); virtual void UnmappedVirtual150();
    virtual void UnmappedVirtual151(); virtual void UnmappedVirtual152(); virtual void UnmappedVirtual153(); virtual void UnmappedVirtual154(); virtual void UnmappedVirtual155();
    virtual void UnmappedVirtual156(); virtual void UnmappedVirtual157(); virtual void UnmappedVirtual158(); virtual void UnmappedVirtual159(); virtual void UnmappedVirtual160();
    virtual void UnmappedVirtual161(); virtual void UnmappedVirtual162(); virtual void UnmappedVirtual163(); virtual void UnmappedVirtual164(); virtual void UnmappedVirtual165();
    virtual void UnmappedVirtual166(); virtual void UnmappedVirtual167(); virtual void UnmappedVirtual168(); virtual void UnmappedVirtual169();
    virtual void SetObjectReference(TESBoundObject* apObject); // src: PC_PDB_2019 0x14040bd40

    void SetLocationOnReference(const NiPoint3& arLocation);
    void SetAngleOnReferenceX(float afAngle);
    void SetAngleOnReferenceY(float afAngle);
    void SetAngleOnReferenceZ(float afAngle);

    std::aligned_storage<0xe0, 8>::type referenceFields;
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apReference);
};
extern ReferenceHandle DAT_1438cce04;

inline ReferenceHandle GetProjectileShooterHandle(TESObjectREFR* apReference)
{
    if (apReference && apReference->GetHandleRefCount() == 0) {
        return DAT_1438cce04;
    }
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apReference);
}

// src: RTTI
class Actor : public TESObjectREFR {
public:
    virtual void UnmappedVirtual171(); virtual void UnmappedVirtual172(); virtual void UnmappedVirtual173(); virtual void UnmappedVirtual174(); virtual void UnmappedVirtual175();
    virtual void UnmappedVirtual176(); virtual void UnmappedVirtual177(); virtual void UnmappedVirtual178(); virtual void UnmappedVirtual179(); virtual void UnmappedVirtual180();
    virtual void UnmappedVirtual181(); virtual void UnmappedVirtual182(); virtual void UnmappedVirtual183(); virtual void UnmappedVirtual184(); virtual void UnmappedVirtual185();
    virtual void UnmappedVirtual186(); virtual void UnmappedVirtual187(); virtual void UnmappedVirtual188(); virtual void UnmappedVirtual189(); virtual void UnmappedVirtual190();
    virtual void UnmappedVirtual191(); virtual void UnmappedVirtual192(); virtual void UnmappedVirtual193(); virtual void UnmappedVirtual194(); virtual void UnmappedVirtual195();
    virtual void UnmappedVirtual196(); virtual void UnmappedVirtual197(); virtual void UnmappedVirtual198(); virtual void UnmappedVirtual199(); virtual void UnmappedVirtual200();
    virtual void UnmappedVirtual201(); virtual void UnmappedVirtual202(); virtual void UnmappedVirtual203(); virtual void UnmappedVirtual204(); virtual void UnmappedVirtual205();
    virtual void UnmappedVirtual206(); virtual void UnmappedVirtual207(); virtual void UnmappedVirtual208(); virtual void UnmappedVirtual209(); virtual void UnmappedVirtual210();
    virtual void UnmappedVirtual211(); virtual void UnmappedVirtual212(); virtual void UnmappedVirtual213(); virtual void UnmappedVirtual214(); virtual void UnmappedVirtual215();
    virtual void UnmappedVirtual216(); virtual void UnmappedVirtual217(); virtual void UnmappedVirtual218(); virtual void UnmappedVirtual219(); virtual void UnmappedVirtual220();
    virtual void UnmappedVirtual221(); virtual void UnmappedVirtual222(); virtual void UnmappedVirtual223(); virtual void UnmappedVirtual224(); virtual void UnmappedVirtual225();
    virtual void UnmappedVirtual226(); virtual void UnmappedVirtual227(); virtual void UnmappedVirtual228(); virtual void UnmappedVirtual229(); virtual void UnmappedVirtual230();
    virtual void UnmappedVirtual231(); virtual void UnmappedVirtual232(); virtual void UnmappedVirtual233(); virtual void UnmappedVirtual234(); virtual void UnmappedVirtual235();
    virtual void UnmappedVirtual236(); virtual void UnmappedVirtual237(); virtual void UnmappedVirtual238(); virtual void UnmappedVirtual239(); virtual void UnmappedVirtual240();
    virtual void UnmappedVirtual241(); virtual void UnmappedVirtual242(); virtual void UnmappedVirtual243(); virtual void UnmappedVirtual244(); virtual void UnmappedVirtual245();
    virtual void UnmappedVirtual246(); virtual void UnmappedVirtual247(); virtual void UnmappedVirtual248(); virtual void UnmappedVirtual249(); virtual void UnmappedVirtual250();
    virtual void UnmappedVirtual251(); virtual void UnmappedVirtual252(); virtual void UnmappedVirtual253();
    virtual bool IsInCombat() const; // src: reasoned from the launch flag condition

    float GetCurrentWeaponHealthPct(BGSEquipIndex aEquipIndex) const;
};

// src: RTTI
class TESObjectWEAP {
public:
    struct InstanceData {
        std::aligned_storage<0x98, 8>::type instanceProperties;
        RangedWeaponData* pRangedData;
    };
    virtual void UnmappedVirtual000(); virtual void UnmappedVirtual001(); virtual void UnmappedVirtual002(); virtual void UnmappedVirtual003(); virtual void UnmappedVirtual004();
    virtual void UnmappedVirtual005(); virtual void UnmappedVirtual006(); virtual void UnmappedVirtual007(); virtual void UnmappedVirtual008(); virtual void UnmappedVirtual009();
    virtual void UnmappedVirtual010(); virtual void UnmappedVirtual011(); virtual void UnmappedVirtual012(); virtual void UnmappedVirtual013(); virtual void UnmappedVirtual014();
    virtual void UnmappedVirtual015(); virtual void UnmappedVirtual016(); virtual void UnmappedVirtual017(); virtual void UnmappedVirtual018(); virtual void UnmappedVirtual019();
    virtual void UnmappedVirtual020(); virtual void UnmappedVirtual021(); virtual void UnmappedVirtual022(); virtual void UnmappedVirtual023(); virtual void UnmappedVirtual024();
    virtual void UnmappedVirtual025(); virtual void UnmappedVirtual026(); virtual void UnmappedVirtual027(); virtual void UnmappedVirtual028(); virtual void UnmappedVirtual029();
    virtual void UnmappedVirtual030(); virtual void UnmappedVirtual031(); virtual void UnmappedVirtual032(); virtual void UnmappedVirtual033(); virtual void UnmappedVirtual034();
    virtual void UnmappedVirtual035(); virtual void UnmappedVirtual036(); virtual void UnmappedVirtual037(); virtual void UnmappedVirtual038(); virtual void UnmappedVirtual039();
    virtual void UnmappedVirtual040(); virtual void UnmappedVirtual041(); virtual void UnmappedVirtual042(); virtual void UnmappedVirtual043(); virtual void UnmappedVirtual044();
    virtual void UnmappedVirtual045(); virtual void UnmappedVirtual046(); virtual void UnmappedVirtual047(); virtual void UnmappedVirtual048(); virtual void UnmappedVirtual049();
    virtual void UnmappedVirtual050(); virtual void UnmappedVirtual051(); virtual void UnmappedVirtual052(); virtual void UnmappedVirtual053(); virtual void UnmappedVirtual054();
    virtual void UnmappedVirtual055(); virtual void UnmappedVirtual056(); virtual void UnmappedVirtual057(); virtual void UnmappedVirtual058(); virtual void UnmappedVirtual059();
    virtual void UnmappedVirtual060(); virtual void UnmappedVirtual061(); virtual void UnmappedVirtual062(); virtual void UnmappedVirtual063(); virtual void UnmappedVirtual064();
    virtual void UnmappedVirtual065(); virtual void UnmappedVirtual066(); virtual void UnmappedVirtual067(); virtual void UnmappedVirtual068(); virtual void UnmappedVirtual069();
    virtual void UnmappedVirtual070(); virtual void UnmappedVirtual071(); virtual void UnmappedVirtual072(); virtual void UnmappedVirtual073(); virtual void UnmappedVirtual074();
    virtual void UnmappedVirtual075(); virtual void UnmappedVirtual076(); virtual void UnmappedVirtual077(); virtual void UnmappedVirtual078(); virtual void UnmappedVirtual079();
    virtual void UnmappedVirtual080(); virtual void UnmappedVirtual081(); virtual void UnmappedVirtual082(); virtual void UnmappedVirtual083(); virtual void UnmappedVirtual084();
    virtual void UnmappedVirtual085(); virtual void UnmappedVirtual086();
    virtual InstanceData* GetBaseInstanceData(); // src: reasoned from the weapon instance fallback

    std::aligned_storage<0x228, 8>::type weaponProperties;
    RangedWeaponData* pRangedData;
};

// src: PC_PDB_2019
class BGSObjectInstance {
public:
    BGSObjectInstance& operator=(const BGSObjectInstance& arOther);
    TESObjectWEAP* pObject;
    TESObjectWEAP::InstanceData* pInstanceData;
};

// src: PC_PDB_2019
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {};

class CombatFormulas {
public:
    static float CalcWeaponDamage(const TESForm* apActor, const TESObjectWEAP::InstanceData* apData,
        const TESAmmo* apAmmo, float afCondition, float afMult);
};

// src: RTTI and range access during initialization
class BGSProjectile {
public:
    std::aligned_storage<0xcc, 4>::type projectileProperties;
    float fRange;
};

class CombatController;
class TESObjectCELL;
class AlchemyItem;

namespace MagicSystem {
enum CastingSource : int; // src: PC_PDB_2019
}

namespace BGSBodyPartDefs {
enum LIMB_ENUM : int; // src: PC_PDB_2019
}

// src: PC_PDB_2019
class ProjectileLaunchData {
public:
    NiPoint3 Origin;
    NiPoint3 ContactNormal;
    BGSProjectile* pProjectileBase;
    TESObjectREFR* pShooter;
    CombatController* pShooterCombatController;
    BGSObjectInstanceT<TESObjectWEAP> FromWeapon;
    TESAmmo* pFromAmmo;
    BGSEquipIndex EquipIndex;
    float fZAngle;
    float fXAngle;
    float fYAngle;
    TESObjectREFR* pHomingTarget;
    TESObjectCELL* pParentCell;
    MagicItem* pSpell;
    MagicSystem::CastingSource eCastingSource;
    AlchemyItem* pPoison;
    int iArea;
    float fPower;
    float fScale;
    float fConeOfFireRadiusMult;
    BGSBodyPartDefs::LIMB_ENUM eTargetLimb;
    bool bAlwaysHit;
    bool bNoDamageOutsideCombat;
    bool bAutoAim;
    bool bUseOrigin;
    bool bDeferInitialization;
    bool bTracer;
    bool bForceConeOfFire;
    bool bIntentionalMiss;
    bool bAllow3D;
    bool bPenetrates;
    bool bIgnoreNearCollisions;
};

extern const unsigned char DAT_142c7f04c;
extern Actor* DAT_1459d6fd0;
extern TESAmmo* DAT_1458e3258;

class bhkNPCollisionObject;
class NiLight;
class ActorCause;
class BGSExplosion;
class QueuedFile;
class NiNode;
class BSMagicShaderParticles;
class NiAVObject;

// src: PC_PDB_2019 layout
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

// src: PC_PDB_2019
class Projectile : public TESObjectREFR {
public:
    struct ImpactData;
    BSTArray<ImpactData, BSTArrayHeapAllocator> ImpactsA;
    NiTransform kFollowOffset;
    bhkNPCollisionObject* spCollisionObject;
    TESObjectREFR* spDroppedRefr;
    NiPoint3 MovementDirection;
    NiPoint3 Velocity;
    NiLight* spLight;
    ActorCause* spActorCause;
    ReferenceHandle hShooter;
    ReferenceHandle hDesiredTarget;
    BSSoundHandle hSndHandle;
    BSSoundHandle hSndCountdown;
    BGSExplosion* pExplosion;
    MagicItem* pSpell;
    MagicSystem::CastingSource eCastingSource;
    EffectSetting* pAVEffect;
    QueuedFile* spProjectileDBFiles;
    void* hMuzzleFlashDBHandle;
    NiNode* spMuzzleFlashArt;
    BSMagicShaderParticles* pParticles;
    BGSBodyPartDefs::LIMB_ENUM eTargetLimb;
    NiAVObject* spTargetLimbObj;
    NiAVObject* pClonePoolKey;
    float fPower;
    float fSpeedMult;
    float fRange;
    float fAge;
    float fDamage;
    float fAlpha;
    float fExplosionTimer;
    float fBlinkTimer;
    BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
    TESAmmo* pAmmoSource;
    BGSEquipIndex EquipIndex;
    float fDistanceMoved;
    float fMovementDelta;
    float fScale;
    // src: reasoned from the conditions that set these flags
    enum Flag : unsigned __int64 {
        kNonPlayerCombatShooter = 0x80000,
        kUseOrigin = 0x20000000
    };
    unsigned __int64 uiFlags;
    bool bArtRequested;
    bool bAnimationsLoaded;

protected:
    void InitializeFromLaunch(const ProjectileLaunchData& arData);
    TESBoundObject* HandleAmmoRefLaunch(const ProjectileLaunchData& arData);
};

// src: reasoned from the weapon and instance data used to select ranged data
struct WeaponDataView {
    WeaponDataView(const BGSObjectInstance& arWeapon)
        : pInstanceData(arWeapon.pInstanceData), pObject(arWeapon.pObject) {}
    const TESObjectWEAP::InstanceData* pInstanceData;
    const TESObjectWEAP* pObject;
};

// src: reasoned from the instance override and base-weapon fallback
inline unsigned char GetWeaponProjectileCount(const TESObjectWEAP::InstanceData* instance,
                                               const TESObjectWEAP* weapon)
{
    unsigned char count = DAT_142c7f04c;
    if (instance) {
        const RangedWeaponData* overrideData = instance->pRangedData;
        if (overrideData) {
            return overrideData->cNumProjectiles;
        }
    }
    const RangedWeaponData* baseData = weapon->pRangedData;
    if (baseData) {
        count = baseData->cNumProjectiles;
    }
    return count;
}

// src: PC_PDB_2019 0x140fd33f0
void Projectile::InitializeFromLaunch(const ProjectileLaunchData& arData)
{
    Actor* actor = 0;
    if (arData.pShooter && arData.pShooter->cFormType == TESForm::kActorReference) {
        actor = static_cast<Actor*>(arData.pShooter);
    }
    SetLocationOnReference(arData.Origin);
    SetAngleOnReferenceZ(arData.fZAngle);
    SetAngleOnReferenceX(arData.fXAngle);
    SetAngleOnReferenceY(arData.fYAngle);
    fRange = arData.pProjectileBase ? arData.pProjectileBase->fRange : 0.0f;
    fPower = arData.fPower;
    if (pSpell) {
        pAVEffect = pSpell->GetAVEffect();
    }
    hShooter = GetProjectileShooterHandle(arData.pShooter);
    SetObjectReference(reinterpret_cast<TESBoundObject*>(arData.pProjectileBase));
    if (arData.FromWeapon.pObject) {
        WeaponSource = arData.FromWeapon;
        pAmmoSource = arData.pFromAmmo;
        EquipIndex = arData.EquipIndex;
        float condition = actor ? actor->GetCurrentWeaponHealthPct(arData.EquipIndex) : 1.0f;
        TESObjectWEAP::InstanceData* instance = WeaponSource.pInstanceData ? WeaponSource.pInstanceData
            : WeaponSource.pObject ? WeaponSource.pObject->GetBaseInstanceData() : 0;
        float damage = CombatFormulas::CalcWeaponDamage(actor, instance, arData.pFromAmmo, condition, 1.0f);
        // Q14: Take the ranged-data view before storing the damage.
        WeaponDataView weapon(WeaponSource);
        fDamage = damage;
        unsigned char count = GetWeaponProjectileCount(weapon.pInstanceData, weapon.pObject);
        if (count > 1) {
            fPower /= count;
        }
    }
    kFollowOffset.MakeIdentity();
    if (actor && actor->IsInCombat() && actor != DAT_1459d6fd0) {
        uiFlags |= kNonPlayerCombatShooter;
    }
    if (arData.bUseOrigin) {
        uiFlags |= kUseOrigin;
    } else {
        uiFlags &= ~static_cast<unsigned __int64>(kUseOrigin);
    }
    eTargetLimb = arData.eTargetLimb;
    if (arData.pShooter && arData.pShooter == DAT_1459d6fd0 && arData.pFromAmmo && arData.pFromAmmo == DAT_1458e3258) {
        HandleAmmoRefLaunch(arData);
    }
}
}   // namespace f4m_140fd33f0

// @f4 0x140fd3a10
namespace f4m_140fd3a10 {
class ArrowProjectile;

// src: RTTI (slot 227 of ArrowProjectile's vtable, shared with 6 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140fd3a10(ArrowProjectile* object)
{
}
}   // namespace f4m_140fd3a10

// @f4 0x140fd3a20
namespace f4m_140fd3a20 {
struct Tag {};
struct Object_140fd3a20;
struct Object2_140fd3a20;
struct Object3_140fd3a20;
struct Object4_140fd3a20;
struct Object5_140fd3a20;

struct Object_140fd3a20
{
    uint8_t pad0[0xc0];
    unsigned char mc0; // +0xc0
    uint8_t padc1[0xf];
    unsigned char md0; // +0xd0
    uint8_t padd1[0xa7];
    Object2_140fd3a20* m178; // +0x178
    uint8_t pad180[0x28];
    unsigned char m1a8; // +0x1a8
};

struct Object2_140fd3a20
{
    uint8_t pad0[0x10];
    int m10; // +0x10
    uint8_t pad14[0xc];
    unsigned char m20; // +0x20
};

struct Object3_140fd3a20
{
    virtual void unk0();
    virtual void* unk8();
    int m8; // +0x8
};

struct Object4_140fd3a20
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object5_140fd3a20
{
    virtual void unk0();
    virtual void* unk8();
    int m8; // +0x8
};


void* FUN_14000ab60(void*, void*);
void* FUN_14040bd70(void*, void*);
void* FUN_14040c060(void*, void*);
void* FUN_14040da90(void*, unsigned char);
void* FUN_14047f0e0(void*, void*);

// src: PC_PDB_2019 0x140fd3a20
void FUN_140fd3a20(Object_140fd3a20* apArg1, Tag)
{
    void* tmp;
    if (apArg1->m178 != 0)
    {
        FUN_14040da90(apArg1->m178, 1);
        FUN_14040c060(apArg1->m178, &apArg1->md0);
        FUN_14040bd70(apArg1->m178, &apArg1->mc0);
        Object2_140fd3a20* value4 = apArg1->m178;
        apArg1->m178->m10 |= 0x8000000;
        tmp = 0;
        FUN_14000ab60(&apArg1->m1a8, &tmp);
        void* value8 = tmp;
        if (tmp != 0)
        {
            void* value6 = tmp;
            FUN_14047f0e0(apArg1->m178, tmp);
            value8 = value6;
        }
        Object4_140fd3a20* value12 = (Object4_140fd3a20*)value8;
        Object2_140fd3a20* value9 = apArg1->m178;
        if (value9 != 0)
        {
            apArg1->m178 = 0;
            Object3_140fd3a20* sub = (Object3_140fd3a20*)((char*)value9 + 0x20);
            long result6 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
            if (((result6 - 1) & 0x3ff) == 0)
            {
                sub->unk8();
            }
            value12 = (Object4_140fd3a20*)tmp;
        }
        int value16 = -1;
        if (value12 != 0)
        {
            Object5_140fd3a20* sub2 = (Object5_140fd3a20*)&value12->m20;
            long result8 = _InterlockedDecrement((long*)&sub2->m8);
            if (((result8) & 0x3ff) == 0)
            {
                sub2->unk8();
            }
            value16 = result8;
        }
    }
}
}   // namespace f4m_140fd3a20
