// Functions of game/ai/combat/ConeProjectile in the original source (src: PDB 1.10.155).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiAVObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include "TESForm.h"
#include "OBJ_REFR.h"
#include "BSHandleRefObject.h"
#include "hknpCollisionTypes.h"
#include "types/NiUpdateData.h"
#include "types/bhkNPCollisionObject.h"
#include "types/TESObjectCELL.h"
#include "Actor.h"

// @f4 0x140fa7a20  game/ai/combat/ConeProjectile.cpp:135
namespace ns_ConeProjectile_UpdateImpl {
class Actor;
class Explosion;

// src: modding community (form header and non-player actor form type)
enum class FormType : uint8_t {
    Actor = 0x41
};

class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    enum {
        DeletedShift = 5,
        InitiallyDisabledShift = 11
    };
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};


// src: RTTI (primary form and handle bases), PC_PDB_2019 (Get3D)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    // The other virtuals in this partial declaration are identified by slot.
    virtual void ReferenceVirtual001();
    virtual void ReferenceVirtual002();
    virtual void ReferenceVirtual003();
    virtual void ReferenceVirtual004();
    virtual void ReferenceVirtual005();
    virtual void ReferenceVirtual006();
    virtual void ReferenceVirtual007();
    virtual void ReferenceVirtual008();
    virtual void ReferenceVirtual009();
    virtual void ReferenceVirtual010();
    virtual void ReferenceVirtual011();
    virtual void ReferenceVirtual012();
    virtual void ReferenceVirtual013();
    virtual void ReferenceVirtual014();
    virtual void ReferenceVirtual015();
    virtual void ReferenceVirtual016();
    virtual void ReferenceVirtual017();
    virtual void ReferenceVirtual018();
    virtual void ReferenceVirtual019();
    virtual void ReferenceVirtual020();
    virtual void ReferenceVirtual021();
    virtual void ReferenceVirtual022();
    virtual void ReferenceVirtual023();
    virtual void ReferenceVirtual024();
    virtual void ReferenceVirtual025();
    virtual void ReferenceVirtual026();
    virtual void ReferenceVirtual027();
    virtual void ReferenceVirtual028();
    virtual void ReferenceVirtual029();
    virtual void ReferenceVirtual030();
    virtual void ReferenceVirtual031();
    virtual void ReferenceVirtual032();
    virtual void ReferenceVirtual033();
    virtual void ReferenceVirtual034();
    virtual void ReferenceVirtual035();
    virtual void ReferenceVirtual036();
    virtual void ReferenceVirtual037();
    virtual void ReferenceVirtual038();
    virtual void ReferenceVirtual039();
    virtual void ReferenceVirtual040();
    virtual void ReferenceVirtual041();
    virtual void ReferenceVirtual042();
    virtual void ReferenceVirtual043();
    virtual void ReferenceVirtual044();
    virtual void ReferenceVirtual045();
    virtual void ReferenceVirtual046();
    virtual void ReferenceVirtual047();
    virtual void ReferenceVirtual048();
    virtual void ReferenceVirtual049();
    virtual void ReferenceVirtual050();
    virtual void ReferenceVirtual051();
    virtual void ReferenceVirtual052();
    virtual void ReferenceVirtual053();
    virtual void ReferenceVirtual054();
    virtual void ReferenceVirtual055();
    virtual void ReferenceVirtual056();
    virtual void ReferenceVirtual057();
    virtual void ReferenceVirtual058();
    virtual void ReferenceVirtual059();
    virtual void ReferenceVirtual060();
    virtual void ReferenceVirtual061();
    virtual void ReferenceVirtual062();
    virtual void ReferenceVirtual063();
    virtual void ReferenceVirtual064();
    virtual void ReferenceVirtual065();
    virtual void ReferenceVirtual066();
    virtual void ReferenceVirtual067();
    virtual void ReferenceVirtual068();
    virtual void ReferenceVirtual069();
    virtual void ReferenceVirtual070();
    virtual void ReferenceVirtual071();
    virtual void ReferenceVirtual072();
    virtual void ReferenceVirtual073();
    virtual void ReferenceVirtual074();
    virtual void ReferenceVirtual075();
    virtual void ReferenceVirtual076();
    virtual void ReferenceVirtual077();
    virtual void ReferenceVirtual078();
    virtual void ReferenceVirtual079();
    virtual void ReferenceVirtual080();
    virtual void ReferenceVirtual081();
    virtual void ReferenceVirtual082();
    virtual void ReferenceVirtual083();
    virtual void ReferenceVirtual084();
    virtual void ReferenceVirtual085();
    virtual void ReferenceVirtual086();
    virtual void ReferenceVirtual087();
    virtual void ReferenceVirtual088();
    virtual void ReferenceVirtual089();
    virtual void ReferenceVirtual090();
    virtual void ReferenceVirtual091();
    virtual void ReferenceVirtual092();
    virtual void ReferenceVirtual093();
    virtual void ReferenceVirtual094();
    virtual void ReferenceVirtual095();
    virtual void ReferenceVirtual096();
    virtual void ReferenceVirtual097();
    virtual void ReferenceVirtual098();
    virtual void ReferenceVirtual099();
    virtual void ReferenceVirtual100();
    virtual void ReferenceVirtual101();
    virtual void ReferenceVirtual102();
    virtual void ReferenceVirtual103();
    virtual void ReferenceVirtual104();
    virtual void ReferenceVirtual105();
    virtual void ReferenceVirtual106();
    virtual void ReferenceVirtual107();
    virtual void ReferenceVirtual108();
    virtual void ReferenceVirtual109();
    virtual void ReferenceVirtual110();
    virtual void ReferenceVirtual111();
    virtual void ReferenceVirtual112();
    virtual void ReferenceVirtual113();
    virtual void ReferenceVirtual114();
    virtual void ReferenceVirtual115();
    virtual void ReferenceVirtual116();
    virtual void ReferenceVirtual117();
    virtual void ReferenceVirtual118();
    virtual void ReferenceVirtual119();
    virtual void ReferenceVirtual120();
    virtual void ReferenceVirtual121();
    virtual void ReferenceVirtual122();
    virtual void ReferenceVirtual123();
    virtual void ReferenceVirtual124();
    virtual void ReferenceVirtual125();
    virtual void ReferenceVirtual126();
    virtual void ReferenceVirtual127();
    virtual void ReferenceVirtual128();
    virtual void ReferenceVirtual129();
    virtual void ReferenceVirtual130();
    virtual void ReferenceVirtual131();
    virtual void ReferenceVirtual132();
    virtual void ReferenceVirtual133();
    virtual void ReferenceVirtual134();
    virtual void ReferenceVirtual135();
    virtual void ReferenceVirtual136();
    virtual void ReferenceVirtual137();
    virtual void ReferenceVirtual138();
    virtual void ReferenceVirtual139();
    virtual NiAVObject* Get3D() const;

protected:
    // The unresolved members are identified by their offsets.
    uint64_t unknown030;
    uint64_t unknown038;
    uint64_t unknown040;
    uint64_t unknown048;
    uint64_t unknown050;
    uint64_t unknown058;
    uint64_t unknown060;
    uint64_t pSinksA_pBuffer;
    uint64_t unknown070;
    uint64_t unknown078;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unknown088;
    uint64_t unknown090;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unknown0A0;
    uint64_t unknown0A8;
    uint64_t unknown0B0;
    uint64_t pParentCell;
    uint64_t unknown0C0;
    uint64_t unknown0C8;
    uint64_t unknown0D0;
    uint64_t unknown0D8;
    uint64_t data_pObjectReference;
    uint64_t unknown0E8;
    uint64_t pLoadedData;
    uint64_t pInventoryList;
    uint64_t spExtraList_pPtr;
    uint64_t unknown108;
};

// src: RTTI
class Actor : public TESObjectREFR {};

// src: reasoned name (handle resolver's owning output)
struct SmartPtr {
    SmartPtr() : object(nullptr) {}

    TESObjectREFR* object;
};

// src: reasoned name (handle resolver)
bool ResolveHandle(const unsigned int* handle, SmartPtr& result);

// src: reasoned name (typed reference handle)
struct ObjectRefHandle {
    uint32_t value;

    bool Resolve(SmartPtr& result) const
    {
        return ResolveHandle(&value, result);
    }

    bool HasValue() const
    {
        return value != 0;
    }
};

// src: reasoned name (owns the reference acquired by handle resolution)
class ShooterReference {
public:
    explicit ShooterReference(ObjectRefHandle handle)
    {
        SmartPtr resolved;
        handle.Resolve(resolved);
        object = resolved.object;
    }

    ~ShooterReference()
    {
        if (object)
            object->DecRefCount();
    }

    TESObjectREFR* Get() const { return object; }

private:
    ShooterReference(const ShooterReference&);
    ShooterReference& operator=(const ShooterReference&);

    TESObjectREFR* object;
};


// src: RTTI
class hknpSphereShape : public hknpShape {};

// src: PC_PDB_2019 (methods), reasoned names (projectile state)
class Projectile : public TESObjectREFR {
public:
    void Kill();
    void GetDesiredTargetWorldLoc(Actor* shooter, NiPoint3& loc);
    void AimAtPoint(const NiPoint3& loc);
    void Move(float delta);

protected:
    void Sync3DWithReference(bool force, bool moved, NiAVObject* object);
    Explosion* CheckExplosion(float delta);

    uint64_t ImpactsA_pBuffer;
    uint64_t unknown118;
    uint64_t unknown120;
    uint64_t unknown128;
    uint64_t unknown130;
    uint64_t unknown138;
    uint64_t unknown140;
    uint64_t unknown148;
    uint64_t unknown150;
    uint64_t unknown158;
    uint64_t unknown160;
    uint64_t unknown168;
    bhkNPCollisionObject* collisionObject;
    uint64_t spDroppedRefr_m_pObject;
    uint64_t unknown180;
    uint64_t unknown188;
    uint64_t unknown190;
    uint64_t spLight_m_pObject;
    uint64_t spActorCause_m_pObject;
    ObjectRefHandle shooter;
    ObjectRefHandle desiredTarget;

    ObjectRefHandle GetShooter() const
    {
        return shooter;
    }

    uint64_t unknown1B0;
    uint64_t unknown1B8;
    uint64_t pExplosion;
    uint64_t pSpell;
    uint64_t unknown1D0;
    uint64_t pAVEffect;
    uint64_t spProjectileDBFiles_m_pObject;
    uint64_t hMuzzleFlashDBHandle_pEntry;
    uint64_t spMuzzleFlashArt_m_pObject;
    uint64_t pParticles;
    uint64_t unknown200;
    uint64_t spTargetLimbObj_m_pObject;
    uint64_t pClonePoolKey;
    uint64_t unknown218;
    float range;
    float speedMult;
    uint32_t fDamage;
    uint32_t fAlpha;
    uint32_t fExplosionTimer;
    uint32_t fBlinkTimer;
    uint32_t unknown238;
    uint32_t unknown23C;
    uint32_t unknown240;
    uint32_t unknown244;
    uint32_t unknown248;
    uint32_t unknown24C;
    uint32_t EquipIndex_uiIndex;
    float distanceMoved;
    uint64_t unknown258;
    uint64_t uiFlags;
    uint64_t unknown268;
};

// src: PC_PDB_2019 0x140fa7a20
class ConeProjectile : public Projectile {
public:
    virtual void UpdateImpl(float afDelta);

private:
    void CheckEnvironment(float afDelta);

    enum class ImpactResult : uint32_t;
    ImpactResult eImpactResult;
    float fEnvironmentTimer;
    float fConeAngleTangent;
    float fInitialCollisionSphereRadius;
    NiPoint3 Origin;
    hkRefPtr<hknpSphereShape> spCollisionShape;
};

// src: PC_PDB_2019 (fBS2HkScaleSC)
extern const float fBS2HkScaleSC_ConeProjectile;

// src: PC_PDB_2019 0x140fa7a20
void ConeProjectile::UpdateImpl(float afDelta)
{
    if (!(range >= distanceMoved))
        Kill();

    const uint32_t flags = formFlags;
    // Q14: Read each flag as the low bit of its shifted byte.
    if ((static_cast<uint8_t>(flags >> DeletedShift) & 1) ||
        (static_cast<uint8_t>(flags >> InitiallyDisabledShift) & 1))
        return;

    bool stopped = speedMult <= 0.0f;
    Actor* shooterActor = nullptr;
    const ShooterReference spshooter(GetShooter());

    TESObjectREFR* shooterRef = spshooter.Get();
    if (shooterRef && shooterRef->formType == FormType::Actor)
        shooterActor = static_cast<Actor*>(shooterRef);

    NiPoint3 loc;
    if (desiredTarget.HasValue() && shooterActor) {
        GetDesiredTargetWorldLoc(shooterActor, loc);
        AimAtPoint(loc);
    }

    if (!stopped) {
        Move(afDelta);
        if (collisionObject && distanceMoved > 0.0f) {
            const float radius = distanceMoved * fConeAngleTangent + fInitialCollisionSphereRadius;
            spCollisionShape->m_convexRadius = radius * fBS2HkScaleSC_ConeProjectile;
        }
    }

    NiAVObject* scene = Get3D();
    Sync3DWithReference(false, !stopped, nullptr);
    if (scene)
        scene->UpdateWorldData(nullptr);

    CheckExplosion(afDelta);
    CheckEnvironment(afDelta);

    if (!(range >= distanceMoved)) {
        if (scene)
            scene->SetAppCulled(true);
        Kill();
    }
}
}   // namespace ns_ConeProjectile_UpdateImpl

// @f4 0x140fa8b20  game/ai/combat/ConeProjectile.cpp:276
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_ConeProjectile_CheckLOS {
#define NIPOINT3OPS_SPECIAL_MEMBERS

class bhkWorld;
class bhkCharacterController;
class hknpBSWorld;

extern const float fBS2HkScaleSC_ConeProjectile;

class CFilter
{
public:
    CFilter() {}
    CFilter(unsigned int aFilter) : uiFilter(aFilter) {}
    union
    {
        unsigned int uiFilter;
        struct
        {
            unsigned short usLayer;
            unsigned short usGroup;
        };
    };
};

class bhkNPCollisionObject
{
public:
    CFilter GetCollisionFilterInfo() const;
};

class hknpBSWorld : public hkReferencedObject
{
};

class bhkPickData
{
public:
    bhkPickData(CFilter aFilter, const NiPoint3& aStart, const NiPoint3& aEnd);
    void SetStartEnd(const hkVector4f& aStart, const hkVector4f& aEnd)
    {
        hkVector4f direction;
        direction.setSub(aEnd, aStart);
        direction.setXYZ_W(direction, hkVector4f::getConstant<HK_QUADREAL_1>());
        direction.zeroIfTrue(direction.equalZero());
        hkVector4f invDirection;
        invDirection.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(direction);
        invDirection.setInt24W(int(direction.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
        ray.m_direction = direction;
        ray.m_invDirection = invDirection;
        ray.m_origin = aStart;
    }

    unsigned char unknown000[0x20];
    hkcdRay ray;
    unsigned char unknown050[0xc0 - 0x50];
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    unsigned char unknown0d0[0xe0 - 0xd0];
};

class TESObjectREFR : public TESForm
{
public:
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void unknown260();
    virtual void unknown268();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void unknown380();
    virtual void unknown388();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void unknown458();
    virtual void unknown460();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual NiPoint3 GetBoundMin() const;
    virtual NiPoint3 GetBoundMax() const;

    unsigned char unknown020[0xb8 - 0x20];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    unsigned char unknown0f0[0x110 - 0xf0];
};


class ConeProjectile
{
private:
    bool DoPick(TESObjectREFR* apCollidee, bhkWorld* apWorld, bhkPickData& aPickData);
    bool CheckLOS(TESObjectREFR* apCollidee, bhkWorld* apWorld, const NiPoint3& aCollisionLocation);

    unsigned char unknown000[0x280];

public:
    NiPoint3 Origin;
};

// Q14: loads a scaled point into a Havok vector with a zero w
static inline void ToHkVector(const NiPoint3& arPoint, hkVector4f& arVector)
{
    arVector.m_quad.m128_f32[0] = arPoint.x;
    arVector.m_quad.m128_f32[1] = arPoint.y;
    arVector.m_quad.m128_f32[2] = arPoint.z;
    arVector.m_quad.m128_f32[3] = 0.0f;
}

// Q14: scales a game-unit point into a Havok vector with a zero w
static inline void ToHkScaled(const NiPoint3& arPoint, hkVector4f& arVector)
{
    arVector.m_quad.m128_f32[0] = arPoint.x * fBS2HkScaleSC_ConeProjectile;
    arVector.m_quad.m128_f32[1] = arPoint.y * fBS2HkScaleSC_ConeProjectile;
    arVector.m_quad.m128_f32[2] = arPoint.z * fBS2HkScaleSC_ConeProjectile;
    arVector.m_quad.m128_f32[3] = 0.0f;
}

// src: PC_PDB_2019 0x140fa8b20
bool ConeProjectile::CheckLOS(TESObjectREFR* apCollidee, bhkWorld* apWorld, const NiPoint3& aCollisionLocation)
{
    CFilter aFilter(0x60000);
    Actor* apActor = 0;
    if (apCollidee)
        apActor = apCollidee->cFormType == 0x41 ? (Actor*)apCollidee : 0;
    if (apActor && apActor->GetCharController())
    {
        aFilter.uiFilter = ((bhkNPCollisionObject*)apActor->GetCharController())->GetCollisionFilterInfo().usGroup << 16;
    }
    bhkPickData pd(aFilter, Origin, aCollisionLocation);
    pd.CustomCollideLayers = 0x22606;
    bool bResult = DoPick(apCollidee, apWorld, pd);
    if (apActor && !bResult)
    {
        NiPoint3 kLocation = apCollidee->data.Location;
        float fHalfHeight = (apCollidee->GetBoundMax().z - apCollidee->GetBoundMin().z) * 0.5f;
        kLocation.z += fHalfHeight;
        hkVector4f kEnd;
        ToHkScaled(kLocation, kEnd);
        hkVector4f kStart;
        ToHkScaled(Origin, kStart);
        pd.SetStartEnd(kStart, kEnd);
        bResult = DoPick(apCollidee, apWorld, pd);
        if (!bResult)
        {
            kLocation.z += fHalfHeight;
            // Q14: the second retry scales through NiPoint3's operator* before the load; the first scales inside the load
            hkVector4f kEnd2;
            ToHkVector(kLocation * fBS2HkScaleSC_ConeProjectile, kEnd2);
            hkVector4f kStart2;
            ToHkVector(Origin * fBS2HkScaleSC_ConeProjectile, kStart2);
            pd.SetStartEnd(kStart2, kEnd2);
            bResult = DoPick(apCollidee, apWorld, pd);
        }
    }
    return bResult;
}
}   // namespace ns_ConeProjectile_CheckLOS
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
