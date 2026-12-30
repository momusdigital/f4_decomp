// Functions of game/ai/combat/VATS in the original source (src: PDB 1.10.155).
#define NIPOINT3A_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <float.h>
#include <intrin.h>
#include "Actor.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiPoint3A.h"
#include "NiPointer.h"
#include "Setting.h"
#include <emmintrin.h>
#include <DirectXMath.h>
#include <math.h>
#include <new>
#include "NiAVObject.h"
#include "hkPlanarPrelude.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include <xmmintrin.h>
#include "TESForm.h"
#include "BSIntrusiveRefCounted.h"
#include "BSFixedString.h"
#include "shared/BGSEquipIndex.h"
#include "shared/FixedString.h"
#include "shared/HandleManager.h"
#include "shared/CombatTarget.h"
#include "types/BGSAction.h"
#include "types/BGSCameraPathManager.h"
#include "types/BGSSoundDescriptorForm.h"
#include "types/BGSSoundCategorySnapshot.h"
#include "types/BSInputEnableManager.h"
#include "types/BSTimer.h"
#include "types/UI.h"
#include "types/UIMessageQueue.h"
#include "types/PlayerCamera.h"
#include "types/TaskQueueInterface.h"
#include "types/BSLight.h"
#include "types/NiNode.h"
#include "types/CombatController.h"
#include "types/TESObjectCELL.h"
#include "types/Projectile.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSCameraPath.h"
#include "types/VATS.h"
#include "types/ImageSpaceModifierInstanceForm.h"
#include "types/ImageSpaceModifierInstanceRB.h"
#include "enums/UI_MESSAGE_TYPE.h"
#include "types/ActionInput.h"
#include "types/ActionPoints.h"
#include "types/BGSCameraShot.h"
#include "types/BGSEntryPoint.h"

// @f4 0x140fe0090  game/ai/combat/VATS.cpp:4407
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_VATS_AimActorAtObject {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class TESAmmo;
class TESObjectWEAP;
class BGSProjectile;

template<class T> class NiPointer
{
public:
    T* m_pObject;   // 0x0
};


// Instance data shared by object instances; intrusively reference counted (count at 0x08).
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long uiRefCount;    // 0x08
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>::Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apPtr)
    {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>, the destructor)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* pPtr;   // 0x0
};

struct BGSObjectInstance
{
    TESObjectWEAP* pObject;   // 0x0
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;   // 0x8
};

template<class T> struct BGSObjectInstanceT : BGSObjectInstance
{
};


class TESObjectWEAP
{
public:
    // src: PC_PDB_2019 (TESObjectWEAP::InstanceData; only the ammo is used here)
    struct InstanceData : public TBO_InstanceData
    {
        char pad_010[0x58];
        TESAmmo* pAmmo;     // 0x68
    };

    BGSProjectile* GetProjectile(const TESAmmo* apAmmo, const InstanceData* apInstanceData) const;   // 0x14034c870

    char pad_000[0x198];
    InstanceData WeaponData;    // 0x198, so its pAmmo is at 0x200
};

class BGSProjectile
{
public:
    struct ProjectileData
    {
        unsigned int iFlags;    // 0xc0
        float fGravity;         // 0xc4
        float fSpeed;           // 0xc8
    };
    // src: reasoned name (flag 0x20000 of the projectile data: grenade-style arc, computed with gravity 1)
    bool IsGrenadeArc() const { return ((Data.iFlags >> 17) & 1) != 0; }
    // src: reasoned name (the gravity an arc is computed with)
    float GetArcGravity() const { return IsGrenadeArc() ? 1.0f : Data.fGravity; }

    char pad_000[0xc0];
    ProjectileData Data;    // 0xc0
};

extern unsigned int BGSEquipIndex_DEFAULT;   // the equip index of the player's current weapon
class PlayerCharacter : public Actor
{
};

extern TESObjectREFR* TESObjectREFR_pPlayerRefr;              // TESObjectREFR::pPlayerRefr
extern NiPointer<PlayerCharacter> pPlayer_2;   // pPlayer

NiAVObject* AIProcess_GetHeadNode(AIProcess* process);   // src: PC_PDB_2019 (AIProcess::GetTorsoNode)
// The constructor and the Actor members below are called by address: the shared Actor.h does not declare them, so
// each takes its object (and its by-value result) as explicit parameters.
void BGSObjectInstance_ctor_TESForm(BGSObjectInstance* instance, void* object, TBO_InstanceData* instanceData);   // src: PC_PDB_2019 (BGSObjectInstance::BGSObjectInstance)
BGSEquipIndex* Actor_GetWeaponEquipIndex(Actor* actor, BGSEquipIndex* equipIndex, BGSObjectInstance* instance);   // src: PC_PDB_2019 (Actor::GetWeaponEquipIndex)
const NiPoint3* Actor_GetWeaponPosition(Actor* actor, NiPoint3* position, unsigned int equipIndex);   // src: PC_PDB_2019 (Actor::GetWeaponPosition)
void Actor_GetCurrentWeapon(Actor* actor, BGSObjectInstanceT<TESObjectWEAP>* weapon, unsigned int equipIndex);   // src: PC_PDB_2019 (Actor::GetCurrentWeapon)
class CombatUtilities
{
public:
    static float FindAngleOfProjectile(NiPoint3 akToTarget, float afSpeed, float afGravity, bool abArc);   // 0x1410afb10
};

namespace MovementUtils
{
    float ComputeHeadingFromVector(const NiPoint3& arVector);   // 0x1424e9fa0
    float ComputePitchFromVector(const NiPoint3& arVector);     // 0x1424e9fc0
}
void Actor_SetHeading_float(Actor* actor, float heading);   // src: PC_PDB_2019 (Actor::SetHeading)
void Actor_SetLooking(Actor* actor, float pitch);     // src: PC_PDB_2019 (Actor::SetLooking)

class VATS
{
public:
    static void AimActorAtObject(Actor& arActor, NiPointer<NiAVObject>& aspObject, bool abMelee);
};

// src: PC_PDB_2019 0x140fe0090
void VATS::AimActorAtObject(Actor& arActor, NiPointer<NiAVObject>& aspObject, bool abMelee)
{
    if (aspObject.m_pObject != nullptr)
    {
        float x = arActor.data.Location.x;   // src: PDB 1.10.155
        float y = arActor.data.Location.y;   // src: PDB 1.10.155
        float z;
        if (abMelee)
        {
            AIProcess* pCurrentProcess = arActor.pCurrentProcess;   // src: PDB 1.10.155
            NiAVObject* pTorso = pCurrentProcess != nullptr ? AIProcess_GetHeadNode(pCurrentProcess) : nullptr;
            if (pTorso != nullptr)
                z = pTorso->m_kWorld.m_Translate.z;
            else
                z = aspObject.m_pObject->m_kWorld.m_Translate.z;   // src: PDB 1.10.155
        }
        else
        {
            BGSObjectInstance instance;
            BGSObjectInstance_ctor_TESForm(&instance, nullptr, nullptr);
            BGSEquipIndex equipIndex;
            BGSEquipIndex* weaponEquipIndex = Actor_GetWeaponEquipIndex(&arActor, &equipIndex, &instance);
            NiPoint3 result;
            const NiPoint3* weaponPosition = Actor_GetWeaponPosition(&arActor, &result, weaponEquipIndex->uiIndex);
            z = weaponPosition->z;
        }
        NiPoint3 aimVec;
        float dz = aspObject.m_pObject->m_kWorld.m_Translate.z - z;
        float dy = aspObject.m_pObject->m_kWorld.m_Translate.y - y;
        float dx = aspObject.m_pObject->m_kWorld.m_Translate.x - x;
        aimVec.x = dx;
        aimVec.y = dy;
        aimVec.z = dz;
        float pitch = FLT_MAX;
        if (&arActor == TESObjectREFR_pPlayerRefr)
        {
            BGSObjectInstanceT<TESObjectWEAP> weap;
            Actor_GetCurrentWeapon(pPlayer_2.m_pObject, &weap, BGSEquipIndex_DEFAULT);
            if (weap.pObject != nullptr)
            {
                const TESObjectWEAP::InstanceData* pWeaponData = static_cast<const TESObjectWEAP::InstanceData*>(weap.spInstanceData.pPtr);
                TESAmmo* ammo = pWeaponData != nullptr ? pWeaponData->pAmmo : weap.pObject->WeaponData.pAmmo;
                BGSProjectile* projectile = weap.pObject->GetProjectile(ammo, pWeaponData);
                if (projectile != nullptr)
                {
                    // Q14: the game tests the flag once into a register (and cl,1), re-tests it for the gravity choice
                    // and compares the chosen gravity (comiss reg, 0); the two inline accessors give that form, a
                    // field test plus a raw gravity compare does not.
                    if (projectile->IsGrenadeArc() || projectile->GetArcGravity() > 0.0f)
                    {
                        float gravity = projectile->GetArcGravity();
                        float speed = projectile->Data.fSpeed;
                        pitch = -CombatUtilities::FindAngleOfProjectile(aimVec, speed, gravity, false);
                    }
                }
            }
        }
        float heading = MovementUtils::ComputeHeadingFromVector(aimVec);
        Actor_SetHeading_float(&arActor, heading);
        float lookingPitch = pitch;
        if (pitch == FLT_MAX)
            lookingPitch = -MovementUtils::ComputePitchFromVector(aimVec);
        Actor_SetLooking(&arActor, lookingPitch);
    }
}
}   // namespace ns_VATS_AimActorAtObject
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140fe23e0  game/ai/combat/VATS.cpp:1840
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace ns_VATS_Update {
#define NIPOINT3A_SPECIAL_MEMBERS

struct VATS;
struct TESObjectREFR;
struct Actor;
struct Projectile;
struct VATSCommand;
struct BGSCameraPath;
struct BGSCameraShot;
struct VATSCameraContext;
struct NiAVObject;
struct TESActionData;
struct WeaponInstance;
struct ProjectileImpact;
struct TESAmmo;
struct ImageSpaceModifierInstance;

struct RefHandle {
    unsigned value;
    RefHandle() : value(0) {}
    RefHandle& operator=(const RefHandle& o) { value = o.value; return *this; }
};

struct ActionInputData {
    union {
        float fData;
        int iData;
        unsigned int uiData;
    };
    ActionInputData(float f = 0.0f) : fData(f) {}
    ActionInputData(unsigned int u) : uiData(u) {}
    ActionInputData(int i) : iData(i) {}
    ActionInputData(bool b) : iData(b) {}
};

// src: PDB 1.10.155
class SpellItem;
struct __declspec(align(16)) VATSCommand {
    enum Action {
        AttackSighted = 4,
        Reload = 5,
        ToggleWeaponDrawn = 7,
        Action9 = 9,
        SightedEnter = 11,
        ActionCount = 12
    };

    long refs;
    Action action;
    RefHandle target;
    unsigned limb;
    NiAVObject* aimAt;
    unsigned char hitData[0xe8];
    SpellItem* meleeImpactEffect;
    float actionPointCost;
    float minActionTime;
    float actionExecuteDelay;
    float fakeShotFrequency;
    float damageMult;
    unsigned loadedAmmoCount;
    unsigned char fireShots;
    bool bStranger : 1;
    bool bParalyzingPalm : 1;
    bool bLeftHandCast : 1;
    bool bExecuteAction : 1;
    bool bActionExecuteSuccess : 1;
    bool bNextShotCausesCritical : 1;
    bool bSpendCriticalCharge : 1;
    bool bAttackChanceHit : 1;
    bool bShotFired : 1;
    bool bCriticalAttack : 1;
    bool bSyncedAnim : 1;
    bool bAttemptChain : 1;
    bool bAllowWarp : 1;
    bool bMeleeSneakAttack : 1;
};
static_assert(offsetof(VATSCommand, fireShots) == 0x120, "VATS command layout");

extern "C" void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(VATSCommand*);

// src: reasoned
struct CommandPtr {
    CommandPtr() : ptr(0) {}
    explicit CommandPtr(VATSCommand* command) : ptr(command) { if (ptr) _InterlockedIncrement(&ptr->refs); }
    CommandPtr(const CommandPtr& other) { VATSCommand* p = other.ptr; ptr = p; if (p) _InterlockedIncrement(&p->refs); }
    CommandPtr(CommandPtr&& other) : ptr(other.ptr) { other.ptr = 0; }
    ~CommandPtr() { BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(ptr); }

    const CommandPtr& operator=(const CommandPtr& other) {
        if (other.ptr != ptr) {
            VATSCommand* previous = ptr;
            CommandPtr tmp(other);
            ptr = tmp.ptr;
            tmp.ptr = previous;
        }
        return *this;
    }

    VATSCommand* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }

    VATSCommand* ptr;
};

struct CommandArray : BSTArrayHeapAllocator, BSTArrayBase {
    CommandPtr* Entries() const { return static_cast<CommandPtr*>(data); }
    unsigned Find(const CommandPtr& arValue) const {
        CommandPtr* entries = Entries();
        for (unsigned i = 0; i < size; ++i) {
            if (entries[i].ptr == arValue.ptr)
                return i;
        }
        return static_cast<unsigned>(-1);
    }
    void Add(const CommandPtr& command) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        unsigned index = AddUninitialized(allocator, capacity, sizeof(CommandPtr));
        if (index != static_cast<unsigned>(-1)) {
            CommandPtr* entry = Entries() + index;
            if (entry)
                new (entry) CommandPtr(command);
        }
    }
};

struct NiAVObject {
    struct Methods {
        void (*destroy)(NiAVObject*, unsigned);
        void (*deleteThis)(NiAVObject*);
    };
    const Methods* methods;
    volatile long refs;
    unsigned char avObjectPad[0x94];
    NiPoint3 worldTranslate;

    void IncRefCount() { _InterlockedIncrement(&refs); }
    void DecRefCount() {
        if (_InterlockedDecrement(&refs) == 0)
            methods->deleteThis(this);
    }
};
static_assert(offsetof(NiAVObject, worldTranslate) == 0xa0, "NiAVObject layout");

struct ImageSpaceModifierInstance {
    const void* methods;
    volatile long refs;
    unsigned refPad;
    float strength;
    NiPointer<NiAVObject> target;
    float age;
    unsigned flags;
};
static_assert(offsetof(ImageSpaceModifierInstance, target) == 0x18, "ImageSpaceModifierInstance layout");

// src: PDB 1.10.155
struct SceneFlags {
    unsigned char avObjectBase[0x108];
    uint64_t flags;
    bool QFlag(uint64_t f) const { return (flags & f) != 0; }
    float fade;
    float lastUpdatedFade;
    float alpha;
};

struct ReferenceMethods {
    void (*beforeGet3DFirst[0x458 / 8])();
    NiAVObject* (*get3DFirst)(TESObjectREFR*, bool);
    SceneFlags* (*get3D)(TESObjectREFR*);
    void (*beforeIsDead[(0x600 - 0x468) / 8])();
    bool (*isDead)(TESObjectREFR*, bool);
    void (*beforeIsBeam[(0x648 - 0x608) / 8])();
    bool (*isBeamProjectile)(Projectile*);
    void (*beforeUpdateImpl[(0x678 - 0x650) / 8])();
    void (*updateImpl)(Projectile*, float);
};

struct HandleRefObject {
    struct Methods {
        void (*destroy)(HandleRefObject*, unsigned);
        void (*deleteThis)(HandleRefObject*);
    };
    Methods* methods;
    volatile long refsAndHandle;

    void IncRefCount() {
        _InterlockedIncrement(&refsAndHandle);
    }

    void DecRefCount() {
        if ((_InterlockedDecrement(&refsAndHandle) & 0x3ff) == 0)
            methods->deleteThis(this);
    }
};

struct __declspec(align(16)) Point3A : NiPoint3A {
    Point3A() {}
    Point3A(const __m128& v) { _mm_store_ps(&x, v); }
    Point3A(const Point3A& o) { _mm_store_ps(&x, _mm_load_ps(&o.x)); }
    operator __m128() const { return _mm_load_ps(&x); }
    Point3A operator-(const Point3A& pt) const { return Point3A(_mm_sub_ps(*this, pt)); }
    float SqrLength() const {
        return DirectX::XMVectorGetX(DirectX::XMVector3LengthSq(*this));
    }
};

struct TESObjectREFR {
    enum { ActorForm = 65 };
    const ReferenceMethods* methods;
    unsigned char formBase[0x12];
    unsigned char formType;
    HandleRefObject handleRef;
    unsigned char referenceData[0xa0];
    Point3A location;

    void IncRefCount() { handleRef.IncRefCount(); }
    void DecRefCount() { handleRef.DecRefCount(); }
    RefHandle GetHandle();
};
static_assert(offsetof(TESObjectREFR, location) == 0xd0, "reference layout");

struct Actor : TESObjectREFR {
    struct Methods {
        void (*beforeSetWeaponDrawn[0x648 / 8])();
        void (*setWeaponDrawn)(Actor*, bool);
        void (*beforeUpdateVisibility[(0x7d8 - 0x650) / 8])();
        void (*updateVisibility)(Actor*);
    };
    unsigned char actorBase[0x50];
    struct {
        unsigned movement : 25;
        unsigned meleeAttackState : 3;
        unsigned behavior : 4;
        unsigned reanimating : 1;
        unsigned weaponState : 3;
        unsigned animationFlags : 10;
        unsigned gunState : 4;
        unsigned interaction : 3;
        unsigned inSyncAnimation : 1;
    } state;

    bool IsInSyncAnim() const { return state.inSyncAnimation != 0; }
    const Methods& ActorMethods() const { return *reinterpret_cast<const Methods*>(methods); }
};

struct ProjectileImpact {
    float location[3];
    float normal[3];
    uint64_t decalQuery;
    unsigned collidee;
    void* collisionObject;
    void* material;
    int limb;
    int collisionLayer;
    void* closestBone;
    int resultOverride;
    float decalSize;
    unsigned collisionShapeKey;
    short worldObjectCount;
    short worldObjectIndex;
    bool processed;
    bool spellCast;
    bool effectSpawned;
    bool backface;
};
static_assert(sizeof(ProjectileImpact) == 0x60, "impact layout");

struct ImpactIterator {
    const ProjectileImpact* entry;
    explicit ImpactIterator(const ProjectileImpact* impact) : entry(impact) {}
    bool operator!=(const ImpactIterator& other) const { return entry != other.entry; }
    void operator++() { ++entry; }
};

struct Projectile : TESObjectREFR {
    unsigned char projectileBase[0x30];
    struct Impacts : BSTArrayHeapAllocator, BSTArrayBase {
        ImpactIterator Begin() const {
            return ImpactIterator(size == 0 ? 0 : static_cast<const ProjectileImpact*>(data));
        }
        ImpactIterator End() const {
            return ImpactIterator(size == 0 ? 0 : static_cast<const ProjectileImpact*>(data) + size);
        }
    } impacts;
    unsigned char projectileData[0x138];
    uint64_t flags;
    bool QFlag(uint64_t f) const { return (flags & f) != 0; }
};

struct BGSCameraShot {
    enum Action { Shoot = 0, Fly = 1, Hit = 2 };
    unsigned char formComponents[0x60];
    Action cameraAction;
    unsigned location;
    unsigned target;
    unsigned flags;
    float playerTimeMult;
    float targetTimeMult;
    float globalTimeMult;
    float maxTime;
    float minTime;
    float targetPercentBetweenActors;
    float nearTargetDistance;
};

struct BGSCameraPath {
    unsigned char formAndCond[0x28];
    BSSimpleList<BGSCameraShot*> shotList;
    unsigned char pathData;
};
static_assert(offsetof(BGSCameraPath, shotList) == 0x28, "BGSCameraPath layout");

struct VATSCameraContext {
    BGSCameraPath* forceCameraPath;
    BGSCameraPath* cameraPath;
    BSSimpleList<BGSCameraShot*>* cameraList;
    BGSCameraShot* camera;
    ImageSpaceModifierInstance* imagespaceMod;
    ImageSpaceModifierInstance* transitionImagespaceMod;
    BGSCameraShot::Action cameraAction;
    CommandPtr cameraCommand;
    CommandPtr previousCommand;
    float cameraTimer;
    float cameraMinTimer;
    float dynamicCamCutTime;
    float dynamicCamShotTimer;
    float dynamicCamActionTime;
    float dynamicCamIntroTime;
    float dynamicCamOutroTime;
    float nextHitFrameSec;
    bool advanceCameraShot;
    bool hasFollowCamera;
    bool hasHitCamera;
    bool dynamicCameraTimes;
    bool calculateHitFrame;
    bool forceFirstPerson;
    bool cameraPathFinished;
    NiPoint3 dollyStartingPos;
    float dollyStartTime;
    float dollyPercentage;
    float dollyTime;
    bool dollyToNewPos;
    bool playCameraZoomSounds;
};
static_assert(offsetof(VATSCameraContext, dollyStartingPos) == 0x70, "VATSCameraContext layout");

class TESIdleForm;
struct VATS {
    enum Mode { None, Playback };
    void Update();
    void* weaponFiredSink;
    void* projectileBeginUpdateSink;
    void* hitSink;
    void* deathSink;
    void* singletonStorage;
    CommandArray commands;
    Mode mode;
    VATSCameraContext* cameraContext;
    float castingAfterKillDelay;
    NiPointer<Projectile> firstProjectile;
    NiPointer<Projectile> lastProjectile;
    float fakeShotCounter;
    TESIdleForm* meleeAttack;
    BSLight* light;
    int killCount;
    float magicTimeSlowdown;
    float playerMagicTimeSlowdown;
    NiPointer<TESObjectREFR> target;
    NiPointer<Actor> attacker;
    NiPointer<Actor> stranger;
    Projectile* predictionProjectile;
    CommandPtr reloadCommand;
    CommandPtr sightedCommand;
    float playbackTimer;
    float commandTimer;
    bool projectileNearTarget;
    bool applyCritical;
    bool firstAttackExecuted;
    bool firstAttackFired;
    bool readyForShutdown;
    bool wantsStranger;
    BSSpinLock spinLock;
};

static_assert(sizeof(VATS) == 0xd8, "VATS layout");

struct ImpactVisitor {
    VATS* owner;
};

struct TESAmmo {
    unsigned char ammoBase[0x16c];
    unsigned char flags;
};

struct WeaponData {
    virtual ~WeaponData();
    volatile long refs;
    unsigned char instancePad[0x104];
    unsigned uiFlags;

    void DecRef() {
        if (_InterlockedDecrement(&refs) == 0)
            delete this;
    }
};
static_assert(offsetof(WeaponData, uiFlags) == 0x110, "WeaponData layout");

struct Weapon {
    unsigned char formAndWeaponData[0x2a8];
    unsigned uiFlags;
    unsigned char weaponDataTail[0x23];
    signed char weaponType;
};
static_assert(offsetof(Weapon, weaponType) == 0x2cf, "Weapon layout");

struct WeaponInstance {
    Weapon* object;
    WeaponData* data;

    ~WeaponInstance() {
        WeaponData* p = data;
        if (p && _InterlockedDecrement(&p->refs) == 0)
            delete p;
    }
};

extern "C" {
    extern bool bhkWorld_bVatsReplay, VATSUtils_bWaitingForPath;
    extern int iVATSStrangerMaxHP_uValue_str;
    extern unsigned BGSEquipIndex_INVALID, BGSEquipIndex_DEFAULT;
    extern float fVATSCameraMissDist_uValue_str, fVATSSafetyMaxAttackTime_uValue_str, fVATSSafetyMaxSyncAttackTime_uValue_str, fVATSSafetyMaxReloadTime_uValue_str, fVATSCommandIntroTime_uValue_str,
        fVATSCamTransRBStrengthCap_uValue_str, fVATSCameraDollyMin_uValue_str, fVATSCameraCutAwayDistance_uValue_str, fVATSStrangerMaxHPPerc_uValue_str, appTimer_fRealTimeDelta;
    extern const unsigned char BGSActionData_vftable[], TESActionData_vftable[];
    extern const float real_3f800000, real_40000000, real_3a83126f, real_3f000000, real_40400000;
    extern const float NiPoint3_INFINITY_POINT3, NiPoint3_INFINITY_POINT3_y, NiPoint3_INFINITY_POINT3_z;
    extern const char str_UIVATSCameraIn[], str_MUSMysteriousStrangerA[], str_UIPerkMenuMysteriousStranger[], str_Components_VaultBoys_Perks_PerkClip_4c92[];
    extern Actor* pPlayer_2;
    extern BSTimer appTimer;
    extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
    extern BGSCameraPathManager* pCameraPathManager;
    extern BGSSoundCategorySnapshot* VATSMysteriousStrangerSoundCategorySnapshot_pForm;
    extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
    extern TaskQueueInterface* TaskQueueInterface_pInstance;
    extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_UIMessageQueue;

    void* operator_new(size_t);
    void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const RefHandle*, NiPointer<TESObjectREFR>*);
    void ActionInput_dtor(void*);
    void ActionInput_ctor(void*, int, Actor*, BGSAction*, TESObjectREFR*, ActionInputData);
    void BGSObjectInstance_operator_assign(WeaponInstance*, const WeaponInstance*);
    unsigned TESAmmo_GetInventoryAmmoTotal(TESObjectREFR*, TESAmmo*);
    void NiPointer_Actor_operator_assign_TESFurniture(NiPointer<Actor>*, const NiPointer<Actor>*);
    float TESObjectREFR_GetHealth(TESObjectREFR*);
    void TESObjectREFR_SetLinkedRef(TESObjectREFR*, TESObjectREFR*, void*);
    BGSCameraPath* BGSCameraPathManager_GetCameraPathToPlay(BGSCameraPathManager*, Actor*, TESObjectREFR*, float*);
    bool BGSCameraShot_IsInitialized(const BGSCameraShot*);
    void BGSCameraShot_FreeCamera(BGSCameraShot*);
    void BGSCameraShot_SetCameraLocation(BGSCameraShot*, NiAVObject*);
    void BGSCameraShot_SetCameraTarget(BGSCameraShot*, NiAVObject*);
    void BGSCameraShot_Update(BGSCameraShot*, float, const NiPoint3*);
    NiAVObject* BGSCameraShot_GetTargetNode(BGSCameraShot*);
    void BGSCameraShot_ResetPath();
    void BGSCameraShot_SetEnableFOVChange(bool);
    void BGSEntryPoint_HandleEntryPoint(int, Actor*, ...);
    VATSCommand::Action ActionPoints_GetAttackAction(int);
    bool ActionPoints_IsAttackAction(VATSCommand::Action);
    bool ActionPoints_IsMeleeAttackAction(VATSCommand::Action);
    BGSAction* AnimationSystemUtils_GetDefaultObjectForActionInstantAttackReset();
    const BGSSoundDescriptorForm* BGSAudio_GetSoundDescriptor_char(const char*);
    void SendHUDMessage_ShowPerkVaultBoyOnHUD(const FixedString*, const BGSSoundDescriptorForm*);
    void TESAudio_PushCategorySnapshot(const BGSSoundCategorySnapshot*, float);
    void TaskQueueInterface_QueueCullPlayerGeometry(TaskQueueInterface*, bool, bool);
    float Actor_GetHealthPercentage(Actor*);
    unsigned Actor_GetCurrentAmmoCount(Actor*, unsigned);
    TESAmmo* Actor_GetCurrentAmmo(Actor*, unsigned);
    void Actor_GetCurrentWeapon(Actor*, WeaponInstance*, unsigned);
    WeaponInstance* Actor_GetUnarmedWeapon(Actor*, WeaponInstance*);
    int Actor_GetAttackState(Actor*, unsigned);
    bool Actor_IsAttacking(Actor*, unsigned);
    void Actor_PerformAction_uint(Actor*, int, void*);
    void Actor_PerformAction_BGSAction(Actor*, BGSAction*, void*);
    float Actor_GetAlphaMult(Actor*);
    void Actor_SetAlphaMult(Actor*, float);
    bool BeamProjectile_GetCastResultValid(const Projectile*);
    VATSCommand* VATSCommand_ctor(void*);
    VATSCommand* VATSCommand_ctor_2(void*, const VATSCommand*);
    void VATS_AimActorAtObject(Actor*, NiAVObject* const*, bool);
    void VATS_SetupSightedCommand(const CommandPtr*, const RefHandle*, NiAVObject* const*);
    void VATS_SetupReloadCommand(const CommandPtr*, const RefHandle*, NiAVObject* const*);
    void VATS_SetMode(VATS*, VATS::Mode);
    bool VATS_GetCurrentAction(VATS*, CommandPtr*);
    void VATS_GetConditionFunctionAction(VATS*, CommandPtr*);
    void VATS_SetFirstProjectile(VATS*, const NiPointer<Projectile>*);
    void VATS_ClearCommandList(VATS*);
    void VATS_UpdateVATSLight(VATS*, const Point3A*, const NiPointer<TESObjectREFR>*);
    void VATS_FreeHeadAction(VATS*);
    void VATS_PrepareCommandQueue(VATS*, CommandPtr*);
    void VATS_EvaluateCommand(VATS*, CommandPtr*);
    void VATS_SetupAttackerWarp(VATS*, VATSCommand*);
    void VATS_KillPredictionProjectile(VATS*);
    void VATS_SetNextAttackAsCritical(VATS*);
    void VATS_QueryCommandAction(VATS*, Actor*, VATSCommand*, TESActionData*);
    void VATS_ExecuteCommandAction(VATS*, Actor*, VATSCommand*, TESActionData*);
    bool GetTimeUntilImpactFrameSec(const NiPointer<Actor>*, const NiPointer<TESObjectREFR>*, float*, bool, bool);
    void IncreaseCriticalCharge_float(float, bool);
    bool VATSUtils_HandleDeferredPath(float);
    void VATSUtils_MoveToPathPosition(const NiPointer<Actor>*, const NiPointer<TESObjectREFR>*);
    void VATSUtils_StopCommandAction(VATSCommand*, Actor*);
    unsigned VATS_lambda_bea43af5_operator_call(const ImpactVisitor*, const ProjectileImpact*);
    void VATSCameraContext_ClearContext(VATSCameraContext*);
    void VATSCameraContext_InitializeCamera(VATSCameraContext*, const VATSCommand*, const NiPointer<Actor>*, const NiPointer<TESObjectREFR>*,
        const NiPointer<Projectile>*, const NiPointer<Projectile>*);
    bool BSTArray_Insert_VATSCommand(CommandArray*, unsigned, const CommandPtr*);
    void BSTArray_Remove_VATSCommand(CommandArray*, unsigned, unsigned);
    void VATSCameraContext_SetCameraTimes(VATSCameraContext*, const NiPointer<Actor>*, const NiPointer<TESObjectREFR>*,
        const NiPointer<Projectile>*, CommandPtr*);
    void VATSCameraContext_UpdateCamera(VATSCameraContext*, const CommandPtr*, const NiPointer<Actor>*, const NiPointer<TESObjectREFR>*,
        float, float, const NiPointer<Projectile>*, const NiPointer<Projectile>*, BGSCameraPath*);
    void VATSCameraContext_UpdateCurrentCameraAction(VATSCameraContext*, VATSCommand*, unsigned, const NiPointer<Projectile>*, const NiPointer<Projectile>*);
    bool PlayerCamera_GetCameraPosition(PlayerCamera*, NiPoint3*, bool);
    void PlayerCamera_Force1stPerson(PlayerCamera*);
    void PlayerCamera_ForceVATSMode(PlayerCamera*);
    void PlayerCamera_SetSpecialCameraPosition(PlayerCamera*, const NiPoint3*);
    void UIUtils_PlayMenuSound_char(const char*);
    void BSTimer_SetGlobalTimeMultiplier(BSTimer*, float, bool);
    bool BSInputEnableManager_UserEventEnabled(BSInputEnableManager*, unsigned);
    bool BSInputEnableManager_OtherEventEnabled(BSInputEnableManager*, unsigned);
    void BSFixedString_ctor(FixedString*);
    FixedString* BSFixedString_ctor_char(FixedString*, const char*);
    void BSFixedString_dtor(FixedString*);
    bool UI_GetMenuOpen_BSFixedString(UI*, const FixedString*);
    const FixedString* InterfaceStrings_QScopeMenu();
    const FixedString* InterfaceStrings_QVATSMenu();
    void UIMessageQueue_AddMessage(UIMessageQueue*, const FixedString*, int);
    void BSUIMessageData_SendUIMessage(const FixedString*, int, unsigned);
}


struct ActionInput {
    const void* methods;
    TESObjectREFR* source;
    TESObjectREFR* target;
    BGSAction* action;
    int priority;
    unsigned data;

    ActionInput(Actor* actor, TESObjectREFR* target, ActionInputData data) {
        ActionInput_ctor(this, ::ActionInput::AP_TRY, actor, 0, target, data);
    }

    ~ActionInput() { ActionInput_dtor(this); }
};

struct ActionOutput {
    FixedString animEvent;
    FixedString targetAnimEvent;
    int result;
    const TESIdleForm* sequence;
    const TESIdleForm* animIdle;
    unsigned sequenceIndex;

    ActionOutput() {
        BSFixedString_ctor(&animEvent);
        BSFixedString_ctor(&targetAnimEvent);
        result = 0;
        sequence = 0;
        animIdle = 0;
        sequenceIndex = 0;
    }

    ~ActionOutput() {
        BSFixedString_dtor(&targetAnimEvent);
        BSFixedString_dtor(&animEvent);
    }
};

struct __declspec(align(16)) TESActionData {
    ActionInput input;
    ActionOutput output;
    unsigned flags;

    TESActionData(Actor* actor, TESObjectREFR* target, ActionInputData data = 0.0f) : input(actor, target, data), flags(0) {
        input.methods = TESActionData_vftable;
    }

    ~TESActionData() {
        input.methods = BGSActionData_vftable;
    }
};
static_assert(sizeof(TESActionData) == 0x60, "action data layout");

inline int GetIntSetting(const int& v) { return v; }
inline float GetFloatSetting(const float& v) { return v; }

// src: PC_PDB_2019 0x140fe23e0
void VATS::Update() {
    VATS* vats = this;
    BSAutoLock<BSSpinLock> lock(vats->spinLock);
    bhkWorld_bVatsReplay = vats->mode == VATS::Playback;

    Projectile* prediction = vats->predictionProjectile;
    if (prediction && prediction->methods->isBeamProjectile(prediction)) {
        Projectile* beam = vats->predictionProjectile;
        beam->methods->updateImpl(beam, 0.0f);
        if (!BeamProjectile_GetCastResultValid(beam)) {
            const ImpactVisitor visitor = { vats };
            ImpactIterator first = beam->impacts.Begin();
            const ImpactIterator last = beam->impacts.End();
            for (; first != last; ++first) {
                if (VATS_lambda_bea43af5_operator_call(&visitor, first.entry) != 1)
                    break;
            }
            VATS_KillPredictionProjectile(vats);
        }
    }

    if (vats->mode != VATS::Playback)
        return;
    NiPointer<Actor>& attacker = vats->attacker;
    if (!attacker)
        return;
    CommandPtr spcurrentCommand;
    bool closeMenu = false;
    const bool playbackInput = BSInputEnableManager_UserEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, 0x800);
    const float normalTime = real_3f800000;
    if (!playbackInput || !BSInputEnableManager_OtherEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, 0x10)) {
        {
            BSAutoLock<BSSpinLock> queueLock(vats->spinLock);
            if (vats->mode != VATS::None) {
                CommandPtr active;
                if (pPlayer_2->IsInSyncAnim() ||
                    (VATS_GetCurrentAction(vats, &active) && active->bStranger)) {
                    CommandPtr head;
                    bool hasHead;
                    {
                        BSAutoLock<BSSpinLock> headLock(vats->spinLock);
                        if (vats->commands.size)
                            head = vats->commands.Entries()[0];
                        hasHead = head.ptr != 0;
                    }
                    if (hasHead && head->fireShots > 1) {
                        head->fireShots = 0;
                        head->fakeShotFrequency = 0.0f;
                    }
                    if (vats->commands.size > 1)
                        BSTArray_Remove_VATSCommand(&vats->commands, 1, vats->commands.size - 1);
                } else {
                    VATS_ClearCommandList(vats);
                    BSTimer_SetGlobalTimeMultiplier(&appTimer, normalTime, false);
                }
            }
        }
        VATS_ClearCommandList(vats);
        BSTimer_SetGlobalTimeMultiplier(&appTimer, normalTime, false);
        closeMenu = true;
        vats->readyForShutdown = true;
    }

    if (!vats->commands.size) {
        if (vats->readyForShutdown) {
            VATS_SetMode(vats, VATS::None);
        } else {
            closeMenu = true;
            if (vats->wantsStranger) {
                TESObjectREFR* target = vats->target;
                Actor* strangerTarget = 0;
                if (target && target->formType == TESObjectREFR::ActorForm)
                    strangerTarget = static_cast<Actor*>(target);
                vats->wantsStranger = vats->stranger && vats->firstAttackFired && strangerTarget &&
                    !strangerTarget->methods->isDead(strangerTarget, false) &&
                    (TESObjectREFR_GetHealth(strangerTarget) <= static_cast<float>(GetIntSetting(iVATSStrangerMaxHP_uValue_str)) ||
                     Actor_GetHealthPercentage(strangerTarget) <= GetFloatSetting(fVATSStrangerMaxHPPerc_uValue_str));
                if (vats->wantsStranger) {
                    NiPointer_Actor_operator_assign_TESFurniture(&attacker, &vats->stranger);
                    TESObjectREFR_SetLinkedRef(vats->stranger, vats->target, 0);
                    void* storage = operator_new(sizeof(VATSCommand));
                    CommandPtr command(storage ? VATSCommand_ctor(storage) : 0);
                    command->bStranger = true;
                    command->bExecuteAction = false;
                    command->bActionExecuteSuccess = true;
                    command->target = vats->target->GetHandle();
                    command->fireShots = 1;
                    Actor* stranger = vats->stranger;
                    WeaponInstance weap;
                    Actor_GetCurrentWeapon(stranger, &weap, BGSEquipIndex_DEFAULT);
                    if (!weap.object) {
                        WeaponInstance unarmed;
                        BGSObjectInstance_operator_assign(&weap, Actor_GetUnarmedWeapon(stranger, &unarmed));
                    }
                    command->action = ActionPoints_GetAttackAction(weap.object ? weap.object->weaponType : 12);
                    command->bAllowWarp = true;
                    vats->commands.Add(command);
                    if (VATSMysteriousStrangerSoundCategorySnapshot_pForm)
                        TESAudio_PushCategorySnapshot(VATSMysteriousStrangerSoundCategorySnapshot_pForm, real_40000000);
                    UIUtils_PlayMenuSound_char(str_MUSMysteriousStrangerA);
                    const BGSSoundDescriptorForm* sound = BGSAudio_GetSoundDescriptor_char(str_UIPerkMenuMysteriousStranger);
                    FixedString perkMovie;
                    SendHUDMessage_ShowPerkVaultBoyOnHUD(BSFixedString_ctor_char(&perkMovie, str_Components_VaultBoys_Perks_PerkClip_4c92), sound);
                    BSFixedString_dtor(&perkMovie);
                    float ffillCriticalCharge = 0.0f;
                    BGSEntryPoint_HandleEntryPoint(BGSEntryPoint::SET_VATS_CRIT_FILL_ON_STRANGER, pPlayer_2, &ffillCriticalCharge);
                    if (ffillCriticalCharge > 0.0f)
                        IncreaseCriticalCharge_float(0.0f, true);
                }
            }
        }
    }

    if (vats->commands.size) {
        spcurrentCommand = vats->commands.Entries()[0];
        if (spcurrentCommand && spcurrentCommand->bStranger)
            closeMenu = true;

        if (vats->applyCritical) {
            VATS_SetNextAttackAsCritical(vats);
            if (spcurrentCommand->bCriticalAttack && ActionPoints_IsMeleeAttackAction(spcurrentCommand->action)) {
                vats->cameraContext->calculateHitFrame = true;
                spcurrentCommand->bExecuteAction = true;
                spcurrentCommand->bActionExecuteSuccess = false;
                spcurrentCommand->bShotFired = false;
                Actor* source = attacker;
                Actor_PerformAction_BGSAction(source, AnimationSystemUtils_GetDefaultObjectForActionInstantAttackReset(), 0);
            }
        }

        bool retire = false;
        vats->playbackTimer += appTimer_fRealTimeDelta;
        vats->commandTimer += appTimer_fRealTimeDelta;
        NiPointer<TESObjectREFR>& target = vats->target;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&spcurrentCommand->target, &target);
        if (spcurrentCommand->aimAt && !spcurrentCommand->bStranger && !spcurrentCommand->bSyncedAnim) {
            Actor* source = attacker;
            VATS_AimActorAtObject(source, &spcurrentCommand->aimAt, ActionPoints_IsMeleeAttackAction(spcurrentCommand->action));
        }

        if (spcurrentCommand->bActionExecuteSuccess && ActionPoints_IsAttackAction(spcurrentCommand->action) && spcurrentCommand->fireShots) {
            float funused = spcurrentCommand->bSyncedAnim ? fVATSSafetyMaxSyncAttackTime_uValue_str : fVATSSafetyMaxAttackTime_uValue_str;
            if (vats->commandTimer > funused) {
                if (!spcurrentCommand->bShotFired) {
                    retire = true;
                    VATSUtils_StopCommandAction(spcurrentCommand.ptr, attacker);
                } else if (!Actor_IsAttacking(attacker, BGSEquipIndex_INVALID)) {
                    Actor_PerformAction_uint(attacker, 39, 0);
                    retire = true;
                }
            }
        }

        BGSCameraShot* camera = vats->cameraContext->camera;
        if (camera && BGSCameraShot_IsInitialized(camera)) {
            const NiPointer<Projectile>& projRef = vats->firstProjectile ? vats->firstProjectile : vats->lastProjectile;
            Projectile* projectile = projRef;
            VATSCameraContext* context = vats->cameraContext;
            if (context->camera->nearTargetDistance > 0.0f &&
                (vats->projectileNearTarget || (projectile && projectile->QFlag(1ULL << 31)))) {
                context->advanceCameraShot = true;
            }
            if (projectile && !projectile->QFlag(1ULL << 25) && target &&
                vats->cameraContext->camera->cameraAction == BGSCameraShot::Fly) {
                if ((projectile->location - attacker->location).SqrLength() -
                    (target->location - attacker->location).SqrLength() > fVATSCameraMissDist_uValue_str * fVATSCameraMissDist_uValue_str) {
                    if (projectile == vats->firstProjectile) {
                        NiPointer<Projectile> empty;
                        VATS_SetFirstProjectile(vats, &empty);
                    } else {
                        NiPointer<Projectile> empty;
                        vats->lastProjectile = empty;
                    }
                    vats->cameraContext->advanceCameraShot = true;
                }
            }
        }

        if (spcurrentCommand.ptr != vats->cameraContext->cameraCommand.ptr) {
            VATS_PrepareCommandQueue(vats, &spcurrentCommand);
        }

        bool chained = false;
        BGSCameraPath* newPath = 0;
        if (!VATSUtils_bWaitingForPath) {
            CommandPtr spnextCommand(vats->commands.size > 1 ? CommandPtr(vats->commands.Entries()[1]) : CommandPtr());
            bool chain = spnextCommand && spnextCommand->bAttemptChain &&
                Actor_GetAttackState(pPlayer_2, BGSEquipIndex_DEFAULT) == 4 &&
                target && !target->methods->isDead(target, false) &&
                ActionPoints_IsMeleeAttackAction(spcurrentCommand->action) && spnextCommand->bExecuteAction &&
                ActionPoints_IsMeleeAttackAction(spnextCommand->action) && !spcurrentCommand->bCriticalAttack &&
                !spnextCommand->bCriticalAttack;

            if (vats->cameraContext->cameraPathFinished || chain) {
                if (chain) {
                    spnextCommand->bAttemptChain = false;
                    TESActionData chainActionData(attacker, target);
                    VATS_EvaluateCommand(vats, &spnextCommand);
                    VATS_QueryCommandAction(vats, attacker, spnextCommand.ptr, &chainActionData);
                    VATS_ExecuteCommandAction(vats, attacker, spnextCommand.ptr, &chainActionData);
                    chained = spnextCommand->bActionExecuteSuccess;
                    if (chained) {
                        vats->cameraContext->calculateHitFrame = true;
                        VATS_FreeHeadAction(vats);
                        newPath = vats->cameraContext->forceCameraPath;
                        if (!newPath) {
                            float funused;
                            newPath = BGSCameraPathManager_GetCameraPathToPlay(pCameraPathManager, attacker, target, &funused);
                        }
                        spcurrentCommand = vats->commands.Entries()[0];
                        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&spcurrentCommand->target, &target);
                    } else {
                        spnextCommand->bExecuteAction = true;
                    }
                }

                if (vats->cameraContext->cameraPathFinished || chained) {
                    if (!chain) {
                        CommandPtr spevaluateCommand;
                        VATS_GetConditionFunctionAction(vats, &spevaluateCommand);
                        VATS_EvaluateCommand(vats, &spevaluateCommand);
                    }
                    VATS_SetupAttackerWarp(vats, spcurrentCommand.ptr);
                }
            }
        }

        if (attacker->methods->get3D(attacker) && VATSUtils_HandleDeferredPath(appTimer_fRealTimeDelta)) {
            if (spcurrentCommand->bAllowWarp &&
                (vats->wantsStranger || (ActionPoints_IsMeleeAttackAction(spcurrentCommand->action) &&
                    !spcurrentCommand->bSyncedAnim &&
                    (vats->cameraContext->cameraPathFinished ||
                        (!spcurrentCommand->bAttemptChain && spcurrentCommand->bActionExecuteSuccess))))) {
                spcurrentCommand->bAllowWarp = false;
                VATSUtils_MoveToPathPosition(&attacker, &target);
                if (vats->wantsStranger && vats->stranger && Actor_GetAlphaMult(vats->stranger) != normalTime) {
                    Actor_SetAlphaMult(vats->stranger, real_40400000);
                    SceneFlags* scene = vats->stranger->methods->get3D(vats->stranger);
                    if (scene) {
                        scene->flags |= 0x8000;
                        scene->alpha = 1.0f;
                    }
                    vats->stranger->ActorMethods().updateVisibility(vats->stranger);
                }
            }

            VATSCameraContext* context = vats->cameraContext;
            if (context->cameraPathFinished && !spcurrentCommand->bCriticalAttack &&
                spcurrentCommand->bExecuteAction &&
                (!context->cameraCommand || ActionPoints_IsMeleeAttackAction(context->cameraCommand->action))) {
                Actor* source = attacker;
                Actor_PerformAction_BGSAction(source, AnimationSystemUtils_GetDefaultObjectForActionInstantAttackReset(), 0);
            }

            TESActionData actionData(attacker, target);
            if (!chained && spcurrentCommand->bExecuteAction)
                VATS_QueryCommandAction(vats, attacker, spcurrentCommand.ptr, &actionData);

            VATSCameraContext_UpdateCamera(vats->cameraContext, &spcurrentCommand, &attacker, &target,
                vats->commandTimer, vats->playbackTimer, &vats->firstProjectile, &vats->lastProjectile, newPath);

            if (!vats->cameraContext->cameraPathFinished && spcurrentCommand->bExecuteAction &&
                vats->commandTimer >= spcurrentCommand->actionExecuteDelay) {
                VATS_ExecuteCommandAction(vats, attacker, spcurrentCommand.ptr, &actionData);
                if (spcurrentCommand->bActionExecuteSuccess && ActionPoints_IsMeleeAttackAction(spcurrentCommand->action))
                    vats->cameraContext->calculateHitFrame = true;
                if (!spcurrentCommand->bExecuteAction && !spcurrentCommand->bActionExecuteSuccess &&
                    spcurrentCommand->action != VATSCommand::SightedEnter) {
                    VATS_FreeHeadAction(vats);
                }
            }

            if (ActionPoints_IsAttackAction(spcurrentCommand->action)) {
                if (vats->cameraContext->cameraPathFinished) {
                    retire = true;
                } else if (!vats->cameraContext->dynamicCameraTimes && !spcurrentCommand->fireShots &&
                    vats->cameraContext->cameraMinTimer <= 0.0f) {
                    if (ActionPoints_IsMeleeAttackAction(spcurrentCommand->action)) {
                        VATSCameraContext_UpdateCurrentCameraAction(vats->cameraContext, spcurrentCommand.ptr, attacker->state.meleeAttackState,
                            &vats->firstProjectile, &vats->lastProjectile);
                        retire = true;
                    } else if (vats->cameraContext->cameraPathFinished ||
                        (vats->cameraContext->camera && vats->cameraContext->camera->cameraAction != BGSCameraShot::Fly)) {
                        retire = true;
                    }
                }

                CommandPtr spnextCommand(vats->commands.size > 1 ? CommandPtr(vats->commands.Entries()[1]) : CommandPtr());
                if (!spcurrentCommand->fireShots && spnextCommand && spnextCommand->action != VATSCommand::Reload) {
                    VATS_PrepareCommandQueue(vats, &spnextCommand);
                    if (spnextCommand->action == VATSCommand::Reload) {
                        TESActionData reloadActionData(attacker, target);
                        VATS_QueryCommandAction(vats, attacker, spnextCommand.ptr, &reloadActionData);
                        VATS_ExecuteCommandAction(vats, attacker, spnextCommand.ptr, &reloadActionData);
                    }
                }
            } else {
                switch (spcurrentCommand->action) {
                case VATSCommand::Reload:
                    retire = (attacker->state.gunState != 4 &&
                                  Actor_GetCurrentAmmoCount(attacker, BGSEquipIndex_DEFAULT) != 0) ||
                        fVATSSafetyMaxReloadTime_uValue_str <= vats->commandTimer;
                    break;
                case VATSCommand::ToggleWeaponDrawn:
                    if (!Actor_IsAttacking(attacker, BGSEquipIndex_INVALID)) {
                        attacker->ActorMethods().setWeaponDrawn(attacker, static_cast<int>(attacker->state.weaponState) < 3);
                        retire = true;
                    }
                    break;
                case VATSCommand::SightedEnter:
                    retire = spcurrentCommand->minActionTime <= vats->commandTimer;
                    break;
                case VATSCommand::ActionCount:
                    retire = true;
                    break;
                }
            }
        }

        if (retire)
            VATS_FreeHeadAction(vats);
    }

    if (!vats->commands.size && closeMenu) {
        UI* ui = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
        if (UI_GetMenuOpen_BSFixedString(ui, InterfaceStrings_QVATSMenu())) {
            UIMessageQueue* queue = BSTSingletonSDMBase_pinstanceS_UIMessageQueue;
            UIMessageQueue_AddMessage(queue, InterfaceStrings_QVATSMenu(), UIMT_HIDE);
        } else {
            BSTimer_SetGlobalTimeMultiplier(&appTimer, normalTime, false);
        }
        vats->readyForShutdown = true;
    }

    if (vats->target && vats->mode != VATS::None)
        VATS_UpdateVATSLight(vats, &attacker->location, &vats->target);
}

// src: PC_PDB_2019 0x140fe3760 (VATS::SetFirstProjectile)
// @f4-second-body 0x140fe3760
extern "C" void VATS_SetFirstProjectile(VATS* vats, const NiPointer<Projectile>* spProjectile) {
    Projectile* proj = *spProjectile;
    if (proj && proj->QFlag(1ULL << 0))
        return;

    Projectile* currentFirst = vats->firstProjectile;
    if (currentFirst && currentFirst->QFlag(1ULL << 31)) {
        BGSCameraShot* cam = vats->cameraContext->camera;
        if (cam && cam->nearTargetDistance > 0.0f)
            vats->projectileNearTarget = true;
    }

    vats->firstProjectile = *spProjectile;

    BGSCameraShot* cam = vats->cameraContext->camera;
    if (!cam)
        return;

    if (cam->location == 1) {
        Projectile* next = *spProjectile;
        NiAVObject* loc3d = next ? reinterpret_cast<NiAVObject*>(next->methods->get3D(next)) : 0;
        BGSCameraShot_SetCameraLocation(vats->cameraContext->camera, loc3d);
    }
    if (vats->cameraContext->camera->target == 1) {
        Projectile* next = *spProjectile;
        NiAVObject* tgt3d = next ? reinterpret_cast<NiAVObject*>(next->methods->get3D(next)) : 0;
        BGSCameraShot_SetCameraTarget(vats->cameraContext->camera, tgt3d);
    }
    if (vats->commands.size && vats->attacker) {
        VATSCameraContext_UpdateCurrentCameraAction(vats->cameraContext, vats->commands.Entries()[0].ptr,
            vats->attacker->state.meleeAttackState, &vats->firstProjectile, &vats->lastProjectile);
    }
    if (*spProjectile) {
        VATSCameraContext* ctx = vats->cameraContext;
        if (ctx->cameraAction > ctx->camera->cameraAction &&
            (ctx->cameraMinTimer <= 0.0f || ctx->dynamicCameraTimes)) {
            ctx->advanceCameraShot = true;
        }
    }
}

// src: PC_PDB_2019 0x140fe5f50 (VATS::PrepareCommandQueue)
// @f4-second-body 0x140fe5f50
extern "C" void VATS_PrepareCommandQueue(VATS* vats, CommandPtr* spCommand) {
    if (!*spCommand || !ActionPoints_IsAttackAction((*spCommand)->action) ||
        ActionPoints_IsMeleeAttackAction((*spCommand)->action) || (*spCommand)->bStranger) {
        return;
    }

    BSAutoLock<BSSpinLock> lock(vats->spinLock);
    unsigned idx = vats->commands.Find(*spCommand);
    if (idx == static_cast<unsigned>(-1))
        return;

    unsigned loadedAmmo = Actor_GetCurrentAmmoCount(pPlayer_2, BGSEquipIndex_DEFAULT);
    if (loadedAmmo == 0) {
        RefHandle tgt = (*spCommand)->target;
        VATS_SetupReloadCommand(&vats->reloadCommand, &tgt, &(*spCommand)->aimAt);
        BSTArray_Insert_VATSCommand(&vats->commands, idx, &vats->reloadCommand);
        if ((*spCommand)->action == VATSCommand::AttackSighted) {
            RefHandle sightedTgt = (*spCommand)->target;
            VATS_SetupSightedCommand(&vats->sightedCommand, &sightedTgt, &(*spCommand)->aimAt);
            BSTArray_Insert_VATSCommand(&vats->commands, idx + 1, &vats->sightedCommand);
        }
        *spCommand = vats->reloadCommand;
        return;
    }

    TESAmmo* ammo = Actor_GetCurrentAmmo(pPlayer_2, BGSEquipIndex_DEFAULT);
    unsigned totalAmmo = static_cast<unsigned>(-1);
    if (!ammo || !(ammo->flags & 2))
        totalAmmo = TESAmmo_GetInventoryAmmoTotal(pPlayer_2, ammo);

    unsigned shotsAvailable = ammo ? (totalAmmo < (*spCommand)->fireShots ? totalAmmo : (*spCommand)->fireShots) : 1;
    unsigned char origShots = (*spCommand)->fireShots;
    unsigned char fireNow = static_cast<unsigned char>(loadedAmmo) < origShots
        ? static_cast<unsigned char>(loadedAmmo) : origShots;
    float costPerShot = (*spCommand)->actionPointCost / static_cast<float>(origShots);
    (*spCommand)->fireShots = fireNow;
    (*spCommand)->actionPointCost = static_cast<float>((*spCommand)->fireShots) * costPerShot;

    if (loadedAmmo < shotsAvailable) {
        unsigned char remaining = static_cast<unsigned char>(shotsAvailable - loadedAmmo);
        void* mem = operator_new(sizeof(VATSCommand));
        CommandPtr splitCmd(mem ? VATSCommand_ctor_2(mem, spCommand->ptr) : 0);
        splitCmd->fireShots = remaining;
        splitCmd->actionPointCost = static_cast<float>(remaining) * costPerShot;
        BSTArray_Insert_VATSCommand(&vats->commands, idx + 1, &splitCmd);
    }
}

// src: PC_PDB_2019 0x140fedea0 (VATSCameraContext::UpdateCamera)
// @f4-second-body 0x140fedea0
extern "C" void VATSCameraContext_UpdateCamera(VATSCameraContext* ctx, const CommandPtr* spCommand,
    const NiPointer<Actor>* spAttacker, const NiPointer<TESObjectREFR>* spTarget,
    float commandTimer, float playbackTimer,
    const NiPointer<Projectile>* spFirstProjectile, const NiPointer<Projectile>* spLastProjectile,
    BGSCameraPath* forcePath) {
    if (ctx->cameraCommand.ptr != spCommand->ptr) {
        ctx->previousCommand = ctx->cameraCommand;
        ctx->cameraCommand = *spCommand;
        if (ctx->previousCommand &&
            (ctx->previousCommand->action == VATSCommand::SightedEnter ||
             ctx->previousCommand->action == VATSCommand::Reload)) {
            CommandPtr cmdCopy(*spCommand);
            VATSCameraContext_SetCameraTimes(ctx, spAttacker, spTarget, spFirstProjectile, &cmdCopy);
        } else {
            VATSCameraContext_ClearContext(ctx);
        }
    }

    if (ctx->camera && BGSCameraShot_IsInitialized(ctx->camera) &&
        commandTimer > fVATSCommandIntroTime_uValue_str &&
        (*spCommand)->action != VATSCommand::SightedEnter &&
        (*spCommand)->action != VATSCommand::Reload) {
        ctx->cameraMinTimer -= appTimer_fRealTimeDelta;
        if (ctx->cameraMinTimer < 0.0f)
            ctx->cameraMinTimer = 0.0f;
        ctx->cameraTimer -= appTimer_fRealTimeDelta;
        if (ctx->cameraTimer < 0.0f)
            ctx->cameraTimer = 0.0f;
        ctx->dynamicCamShotTimer += appTimer_fRealTimeDelta;
    }

    if (!ctx->cameraList || forcePath) {
        BGSCameraPath* path = forcePath;
        if (!path) {
            float unusedMaxTime = 0.0f;
            path = ctx->forceCameraPath;
            if (!path)
                path = BGSCameraPathManager_GetCameraPathToPlay(pCameraPathManager, *spAttacker, *spTarget, &unusedMaxTime);
        }
        ctx->cameraPath = path;
        BGSCameraShot_ResetPath();
        ctx->cameraList = ctx->cameraPath ? &ctx->cameraPath->shotList : 0;
        ctx->cameraPathFinished = false;
        if (ctx->cameraPath)
            ctx->dynamicCameraTimes = ((ctx->cameraPath->pathData >> 2) & 1) != 0;
        for (BSSimpleList<BGSCameraShot*>* node = ctx->cameraList; node && node->m_item; node = node->m_pkNext) {
            ctx->hasFollowCamera = ctx->hasFollowCamera || node->m_item->cameraAction == BGSCameraShot::Fly;
            ctx->hasHitCamera = ctx->hasHitCamera || node->m_item->cameraAction == BGSCameraShot::Hit;
        }
        ctx->advanceCameraShot = true;
    }

    VATSCameraContext_UpdateCurrentCameraAction(ctx, spCommand->ptr, (*spAttacker)->state.meleeAttackState, spFirstProjectile, spLastProjectile);

    WeaponInstance playerWeapon;
    Actor_GetCurrentWeapon(pPlayer_2, &playerWeapon, BGSEquipIndex_DEFAULT);

    if (ctx->camera && ActionPoints_IsMeleeAttackAction(ctx->cameraCommand->action)) {
        if (ctx->camera->cameraAction == BGSCameraShot::Shoot &&
            ctx->cameraCommand->bExecuteAction &&
            ctx->dynamicCamCutTime >= 0.0f) {
            ctx->dynamicCamCutTime = -1.0f;
        }
        if (ctx->calculateHitFrame) {
            ctx->calculateHitFrame = false;
            bool isFlag15 = false;
            if (playerWeapon.object) {
                unsigned flags = playerWeapon.data ? playerWeapon.data->uiFlags : playerWeapon.object->uiFlags;
                isFlag15 = ((flags >> 15) & 1) != 0;
            }
            GetTimeUntilImpactFrameSec(spAttacker, spTarget, &ctx->nextHitFrameSec,
                ctx->cameraCommand->bSyncedAnim, isFlag15);
            CommandPtr cmdCopy(ctx->cameraCommand);
            VATSCameraContext_SetCameraTimes(ctx, spAttacker, spTarget, spFirstProjectile, &cmdCopy);
        }
    }

    if (ctx->camera) {
        if (ctx->dynamicCameraTimes) {
            ctx->advanceCameraShot = ctx->advanceCameraShot ||
                (ctx->dynamicCamCutTime >= 0.0f && ctx->dynamicCamCutTime < ctx->dynamicCamShotTimer);
        } else {
            ctx->advanceCameraShot = ctx->advanceCameraShot ||
                (ctx->cameraMinTimer <= 0.0f &&
                 (ctx->cameraAction > ctx->camera->cameraAction || ctx->cameraTimer <= 0.0f));
        }
    }

    bool hasScope = false;
    if (playerWeapon.object) {
        unsigned flags = playerWeapon.data ? playerWeapon.data->uiFlags : playerWeapon.object->uiFlags;
        hasScope = ((flags >> 21) & 1) != 0;
    }

    while (ctx->advanceCameraShot) {
        ctx->advanceCameraShot = false;
        BGSCameraShot* prevCam = ctx->camera;
        BSSimpleList<BGSCameraShot*>* node = ctx->cameraList;
        if (prevCam) {
            while (node) {
                BGSCameraShot* item = node->m_item;
                node = node->m_pkNext;
                if (item == prevCam)
                    break;
            }
        }
        BGSCameraShot* nextCam = node ? node->m_item : 0;
        if (nextCam) {
            if (prevCam)
                BGSCameraShot_FreeCamera(prevCam);
            ctx->camera = nextCam;
            ctx->cameraTimer = 0.0f;
            ctx->cameraMinTimer = 0.0f;
            ctx->dynamicCamCutTime = -1.0f;
            ctx->dynamicCamShotTimer = 0.0f;
            ctx->dynamicCamActionTime = 0.0f;
            ctx->dynamicCamIntroTime = 0.0f;
            ctx->dynamicCamOutroTime = 0.0f;
        }
        ctx->cameraPathFinished = (nextCam == 0);
        if (!ctx->cameraPathFinished) {
            CommandPtr cmdCopy(*spCommand);
            VATSCameraContext_SetCameraTimes(ctx, spAttacker, spTarget, spFirstProjectile, &cmdCopy);
            if (ctx->camera && ((ctx->camera->flags & 8) || ctx->forceFirstPerson)) {
                PlayerCamera_Force1stPerson(BSTSingletonSDMBase_pinstanceS_PlayerCamera);
                if (hasScope) {
                    BSUIMessageData_SendUIMessage(InterfaceStrings_QScopeMenu(), UIMT_SHOW, 2);
                    TaskQueueInterface_QueueCullPlayerGeometry(TaskQueueInterface_pInstance, true, true);
                }
            } else {
                PlayerCamera_ForceVATSMode(BSTSingletonSDMBase_pinstanceS_PlayerCamera);
                if (hasScope)
                    BSUIMessageData_SendUIMessage(InterfaceStrings_QScopeMenu(), UIMT_HIDE, 3);
            }
            if (ctx->camera && !BGSCameraShot_IsInitialized(ctx->camera)) {
                VATSCameraContext_InitializeCamera(ctx, spCommand->ptr, spAttacker, spTarget, spFirstProjectile, spLastProjectile);
                if (!BGSCameraShot_IsInitialized(ctx->camera))
                    ctx->advanceCameraShot = true;
            }
        }
    }

    if (ctx->camera) {
        if (BGSCameraShot_IsInitialized(ctx->camera)) {
            if (ctx->dollyToNewPos && ctx->dollyStartTime < 0.0f) {
                ctx->dollyStartTime = playbackTimer;
                PlayerCamera_GetCameraPosition(BSTSingletonSDMBase_pinstanceS_PlayerCamera, &ctx->dollyStartingPos, true);
            }
            NiPoint3 camPos;
            PlayerCamera_GetCameraPosition(BSTSingletonSDMBase_pinstanceS_PlayerCamera, &camPos, true);
            NiPointer<NiAVObject> camTarget(BGSCameraShot_GetTargetNode(ctx->camera));
            if (camTarget) {
                float dx = camTarget->worldTranslate.x - camPos.x;
                float dy = camTarget->worldTranslate.y - camPos.y;
                float dz = camTarget->worldTranslate.z - camPos.z;
                if (sqrtf(dy * dy + dx * dx + dz * dz) <= fVATSCameraCutAwayDistance_uValue_str &&
                    (*spCommand)->action != VATSCommand::Action9 &&
                    ctx->camera->cameraAction != BGSCameraShot::Fly) {
                    BGSCameraShot_SetEnableFOVChange(false);
                    PlayerCamera_Force1stPerson(BSTSingletonSDMBase_pinstanceS_PlayerCamera);
                    NiPointer<TESObjectREFR> cmdTarget;
                    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&ctx->cameraCommand->target, &cmdTarget);
                    if (ctx->imagespaceMod && cmdTarget)
                        ctx->imagespaceMod->target = cmdTarget->methods->get3DFirst(cmdTarget, false);
                    if (hasScope) {
                        unsigned gs = pPlayer_2->state.gunState;
                        if (gs == 6 || gs == 8) {
                            BSUIMessageData_SendUIMessage(InterfaceStrings_QScopeMenu(), UIMT_SHOW, 2);
                            TaskQueueInterface_QueueCullPlayerGeometry(TaskQueueInterface_pInstance, true, true);
                        }
                    }
                }
            }
            NiPoint3 invalidPt;
            invalidPt.x = NiPoint3_INFINITY_POINT3;
            invalidPt.y = NiPoint3_INFINITY_POINT3_y;
            invalidPt.z = NiPoint3_INFINITY_POINT3_z;
            BGSCameraShot_Update(ctx->camera, playbackTimer, &invalidPt);
            if (ctx->dollyToNewPos && ctx->dollyTime > 0.0f) {
                float dx = camPos.x - ctx->dollyStartingPos.x;
                float dy = camPos.y - ctx->dollyStartingPos.y;
                float dz = camPos.z - ctx->dollyStartingPos.z;
                if (sqrtf(dy * dy + dx * dx + dz * dz) > fVATSCameraDollyMin_uValue_str &&
                    ctx->cameraAction != BGSCameraShot::Shoot) {
                    if (ctx->dollyPercentage == 0.0f && !ctx->playCameraZoomSounds)
                        UIUtils_PlayMenuSound_char(str_UIVATSCameraIn);
                    ctx->dollyPercentage = (playbackTimer - ctx->dollyStartTime) / ctx->dollyTime;
                    if (ctx->dollyPercentage < real_3f800000) {
                        NiPoint3 interp;
                        interp.x = dx * ctx->dollyPercentage + ctx->dollyStartingPos.x;
                        interp.y = dy * ctx->dollyPercentage + ctx->dollyStartingPos.y;
                        interp.z = dz * ctx->dollyPercentage + ctx->dollyStartingPos.z;
                        PlayerCamera_SetSpecialCameraPosition(BSTSingletonSDMBase_pinstanceS_PlayerCamera, &interp);
                    } else {
                        ctx->dollyToNewPos = false;
                    }
                } else {
                    ctx->dollyToNewPos = false;
                }
            }
            float timeMult = ctx->dollyToNewPos ? real_3a83126f : ctx->camera->globalTimeMult;
            BSTimer_SetGlobalTimeMultiplier(&appTimer, timeMult, false);
            if (ctx->transitionImagespaceMod) {
                float pct = ctx->dollyPercentage;
                if (pct > real_3f000000)
                    pct = real_3f800000 - pct;
                ctx->transitionImagespaceMod->strength = fVATSCamTransRBStrengthCap_uValue_str * pct;
            }
        } else {
            BSTimer_SetGlobalTimeMultiplier(&appTimer, real_3f800000, false);
        }
    }

    if (!ctx->camera && !(*spCommand)->bActionExecuteSuccess)
        (*spCommand)->fireShots = 0;
}
}   // namespace ns_VATS_Update
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")

// @f4 0x140fe4140  game/ai/combat/VATS.cpp:4182
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_VATS_SetProjectileLaunchData {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS

// Partial engine declarations. Field names and inline operations outside
// the PDB layouts are inferred from the access patterns in the launch path.
class TESObjectWEAP;
struct RangedData
{
    unsigned char pad000[0x2c];
    unsigned char ucNumProjectiles;    // 0x2c
};

// Instance data viewed through its weapon-specific fields.
class TBO_InstanceData
{
public:
    virtual void Release(uint32_t auiFlags);
    uint32_t uiRefCount;    // 0x8
    unsigned char pad00c[0x8c];
    RangedData* pFiringData;   // 0x98
    unsigned char pad0a0[0x70];
    uint32_t uiWeaponFlags;    // 0x110
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& a);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* p = pInstanceData;
        if (p && !_InterlockedDecrement((long*)&p->uiRefCount))
            p->Release(1);
    }
    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};

template <class ReferencedFormType>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

template <class CountedObjectType>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(CountedObjectType* pObject);
};

template <class SmartPointerObjectType, template <class CountedObjectType> class RefCountPolicyType>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer() { RefCountPolicyType<SmartPointerObjectType>::Release(pPtr); }
    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        SmartPointerObjectType* pNew = arOther.pPtr;
        if (pNew != pPtr)
        {
            SmartPointerObjectType* pOld = pPtr;
            pPtr = pNew;
            if (pNew)
                pNew->IncRefCount();
            RefCountPolicyType<SmartPointerObjectType>::Release(pOld);
        }
        return *this;
    }
    void reset()
    {
        if (pPtr)
        {
            SmartPointerObjectType* pOld = pPtr;
            pPtr = 0;
            RefCountPolicyType<SmartPointerObjectType>::Release(pOld);
        }
    }
    SmartPointerObjectType* operator->() const { return pPtr; }
    SmartPointerObjectType* pPtr;
};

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

template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arspSmartPointerOut)
    {
        if (arHandle.iBits)
        {
            const unsigned int uiEntryIndex = arHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = arHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            arspSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (arspSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                arHandle.iBits = 0;
                arspSmartPointerOut = 0;
            }
        }
        else
        {
            arspSmartPointerOut = 0;
        }
        return arspSmartPointerOut != 0;
    }
};

struct hknpBodyId
{
    uint32_t iBodyId;
};

class hknpBody
{
public:
    unsigned char pad000[0x40];
    unsigned char ucFlags;  // 0x40
};

class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObject);
    hknpBodyId GetBodyId() const;
    const hknpBody* GetBody() const;
    bool GetCenterOfMassInWorld(hkVector4f& arkCenterOfMass) const;
    bool GetLinearVelocity(hkVector4f& arkVelocity) const;
    bool GetAabb(hkAabb& arkAabb) const;
};

// The shared AIProcess layout omits this query.
class AIProcess
{
public:
    bhkNPCollisionObject* GetPoseBound() const;
};


class Actor;

class Actor : public TESObjectREFR
{
public:
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
    float GetLooking() const;
    // Slots following TESForm up to the virtual query for the actor's heading.
    virtual void Slot250();
    virtual void Slot258();
    virtual void Slot260();
    virtual void Slot268();
    virtual void Slot270();
    virtual void Slot278();
    virtual void Slot280();
    virtual void Slot288();
    virtual void Slot290();
    virtual void Slot298();
    virtual void Slot2a0();
    virtual void Slot2a8();
    virtual void Slot2b0();
    virtual void Slot2b8();
    virtual void Slot2c0();
    virtual void Slot2c8();
    virtual void Slot2d0();
    virtual void Slot2d8();
    virtual void Slot2e0();
    virtual void Slot2e8();
    virtual void Slot2f0();
    virtual void Slot2f8();
    virtual void Slot300();
    virtual void Slot308();
    virtual void Slot310();
    virtual void Slot318();
    virtual void Slot320();
    virtual void Slot328();
    virtual void Slot330();
    virtual void Slot338();
    virtual void Slot340();
    virtual void Slot348();
    virtual void Slot350();
    virtual void Slot358();
    virtual void Slot360();
    virtual void Slot368();
    virtual void Slot370();
    virtual void Slot378();
    virtual void Slot380();
    virtual void Slot388();
    virtual void Slot390();
    virtual void Slot398();
    virtual void Slot3a0();
    virtual void Slot3a8();
    virtual void Slot3b0();
    virtual void Slot3b8();
    virtual void Slot3c0();
    virtual void Slot3c8();
    virtual void Slot3d0();
    virtual void Slot3d8();
    virtual void Slot3e0();
    virtual void Slot3e8();
    virtual void Slot3f0();
    virtual void Slot3f8();
    virtual void Slot400();
    virtual void Slot408();
    virtual void Slot410();
    virtual void Slot418();
    virtual void Slot420();
    virtual void Slot428();
    virtual void Slot430();
    virtual void Slot438();
    virtual void Slot440();
    virtual void Slot448();
    virtual void Slot450();
    virtual void Slot458();
    virtual void Slot460();
    virtual void Slot468();
    virtual void Slot470();
    virtual void Slot478();
    virtual void Slot480();
    virtual void Slot488();
    virtual void Slot490();
    virtual void Slot498();
    virtual void Slot4a0();
    virtual void Slot4a8();
    virtual void Slot4b0();
    virtual void Slot4b8();
    virtual void Slot4c0();
    virtual void Slot4c8();
    virtual void Slot4d0();
    virtual void Slot4d8();
    virtual void Slot4e0();
    virtual void Slot4e8();
    virtual void Slot4f0();
    virtual void Slot4f8();
    virtual void Slot500();
    virtual void Slot508();
    virtual void Slot510();
    virtual void Slot518();
    virtual void Slot520();
    virtual void Slot528();
    virtual void Slot530();
    virtual void Slot538();
    virtual void Slot540();
    virtual void Slot548();
    virtual void Slot550();
    virtual void Slot558();
    virtual void Slot560();
    virtual void Slot568();
    virtual void Slot570();
    virtual void Slot578();
    virtual void Slot580();
    virtual void Slot588();
    virtual void Slot590();
    virtual void Slot598();
    virtual void Slot5a0();
    virtual void Slot5a8();
    virtual void Slot5b0();
    virtual void Slot5b8();
    virtual void Slot5c0();
    virtual void Slot5c8();
    virtual void Slot5d0();
    virtual void Slot5d8();
    virtual void Slot5e0();
    virtual void Slot5e8();
    virtual void Slot5f0();
    virtual void Slot5f8();
    virtual void Slot600();
    virtual void Slot608();
    virtual void Slot610();
    virtual void Slot618();
    virtual void Slot620();
    virtual void Slot628();
    virtual void Slot630();
    virtual float GetHeading() const; // slot 199 (+0x638) reads data.Angle.z
    unsigned char pad110[0x1f0];
    AIProcess* pCurrentProcess; // 0x300
};

extern const unsigned char TESObjectWEAP_ucDefaultNumProjectiles;
class TESObjectWEAP : public TESForm
{
public:
    unsigned char pad020[0x210];
    RangedData* pFiringData;  // 0x230
    unsigned char pad238[0x70];
    uint32_t uiWeaponFlags;    // 0x2a8
    unsigned char GetNumProjectiles(const TBO_InstanceData* info) const
    {
        const RangedData* data;
        unsigned char count = TESObjectWEAP_ucDefaultNumProjectiles;
        if (info && (data = info->pFiringData) != 0)
            count = data->ucNumProjectiles;
        else if ((data = pFiringData) != 0)
            count = data->ucNumProjectiles;
        return count;
    }
    bool QBit(uint32_t v, unsigned bit) const { return ((v >> bit) & 1u) != 0; }
    bool QForceConeOfFire(const TBO_InstanceData* info) const
    {
        if (info)
            return QBit(info->uiWeaponFlags, 15);
        return QBit(uiWeaponFlags, 15);
    }
};

class BGSProjectile
{
public:
    float GetGravity() const { return QFlag(17) ? 1.0f : fGravity; }
    float GetSpeed() const { return fSpeed; }
    unsigned char pad000[0xc0];
    bool QFlag(uint32_t auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }
    uint32_t uiFlags;   // 0xc0
    float fGravity; // 0xc4
    float fSpeed; // 0xc8
    unsigned char pad0cc[0x74];
    BGSProjectile* pAltProjectile;  // 0x140
    unsigned char ucField148;   // 0x148
};

class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
        kEntryPointPenetration = 105
    };
    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apActor, ...);
};

class CombatUtilities
{
public:
    static void GetAimAnglesFromVector(const NiPoint3& arkAimVec, float& afZAngle, float& afXAngle);
    static float FindAngleOfProjectile(NiPoint3 akAimVec, float afSpeed, float afGravity, bool abFlag);
};

class VATSCommand
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    uint32_t uiRefCount;    // 0x0
    uint32_t eType; // 0x4
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget; // 0x8
    uint32_t eLimb; // 0xc
    NiPointer<NiAVObject> spAimAtObj;   // 0x10
    unsigned char pad018[0x108];
    unsigned char ucFireShots;  // 0x120
    bool bStranger : 1;
    bool bParalyzingPalm : 1;
    bool bLeftHandCast : 1;
    bool bExecuteAction : 1;
    bool bSpendCriticalCharge : 1;
    bool bNextShotCausesCritical : 1;
    bool bShotFired : 1;
    bool bAttackChanceHit : 1;  // 0x121 bit 7
};

class VATSCameraContext
{
public:
    struct CameraField
    {
        unsigned char pad000[0x6c];
        bool QFlag(uint32_t auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }
        uint32_t uiFlags;   // 0x6c
    };
    unsigned char pad000[0x18];
    CameraField* pField18;  // 0x18
};

class TESAmmo;
class MagicItem;
class AlchemyItem;
class TESIdleForm;
class ProjectileLaunchData
{
public:
    NiPoint3 Origin;    // 0x0
    NiPoint3 ContactNormal; // 0xc
    BGSProjectile* pProjectileBase; // 0x18
    TESObjectREFR* pShooter;    // 0x20
    CombatController* pShooterCombatController; // 0x28
    BGSObjectInstanceT<TESObjectWEAP> FromWeapon;   // 0x30
    TESAmmo* pFromAmmo; // 0x40
    BGSEquipIndex EquipIndex;   // 0x48
    float fZAngle;  // 0x4c
    float fXAngle;  // 0x50
    float fYAngle;  // 0x54
    TESObjectREFR* pHomingTarget;   // 0x58
    TESObjectCELL* pParentCell; // 0x60
    MagicItem* pSpell;  // 0x68
    uint32_t eCastingSource;    // 0x70: MagicSystem::CastingSource
    AlchemyItem* pPoison;   // 0x78
    int iArea;  // 0x80
    float fPower;   // 0x84
    float fScale;   // 0x88
    float fConeOfFireRadiusMult;    // 0x8c
    uint32_t eTargetLimb;   // 0x90: BGSBodyPartDefs::LIMB_ENUM
    bool bAlwaysHit;    // 0x94
    bool bNoDamageOutsideCombat;    // 0x95
    bool bAutoAim;  // 0x96
    bool bUseOrigin;    // 0x97
    bool bDeferInitialization;  // 0x98
    bool bTracer;   // 0x99
    bool bForceConeOfFire;  // 0x9a
    bool bIntentionalMiss;  // 0x9b
    bool bAllow3D;  // 0x9c
    bool bPenetrates;   // 0x9d
    bool bIgnoreNearCollisions; // 0x9e
};

class VATS
{
public:
    void SetProjectileLaunchData(ProjectileLaunchData& arLaunchData, NiAVObject* apFireObject);
    typedef BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> CommandPtr;
    // The current action is the head of the queue while the VATS lock is held.
    bool GetCurrentAction(CommandPtr& arCommand) const
    {
        BSAutoLock<BSSpinLock> kAutoLock(kSpinLock);
        arCommand.reset();
        if (CommandsA.size != 0)
            arCommand = static_cast<const CommandPtr*>(CommandsA.data)[0];
        return arCommand.pPtr != 0;
    }
    unsigned char pad000[0x28];
    BSTArray<CommandPtr, BSTArrayHeapAllocator> CommandsA; // 0x28
    uint32_t eMode; // 0x40: VATS::VATS_MODE_ENUM
    VATSCameraContext& rCameraContext;  // 0x48
    float fCastingAfterKillDelay;   // 0x50
    NiPointer<Projectile> spFirstProjectile;    // 0x58
    NiPointer<Projectile> spLastProjectile; // 0x60
    float fFakeShotCounter; // 0x68
    TESIdleForm* pMeleeAttack;  // 0x70
    NiPointer<BSLight> spVATSLight; // 0x78
    int iKillCount; // 0x80
    float fMagicTimeSlowdown;   // 0x84
    float fPlayerMagicTimeSlowdown; // 0x88
    NiPointer<TESObjectREFR> spVATSTarget;  // 0x90
    NiPointer<Actor> spVATSAttacker;    // 0x98
    NiPointer<Actor> spStranger;    // 0xa0
    NiPointer<Projectile> spPredictionProjectile;   // 0xa8
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spReloadCommand; // 0xb0
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spSightedCommand;    // 0xb8
    float fVATSPlaybackTimer;   // 0xc0
    float fVATSCommandTimer;    // 0xc4
    bool bProjectileNearTarget; // 0xc8
    bool bApplyCritical;    // 0xc9
    bool bFirstAttackExecuted;  // 0xca
    bool bFirstAttackFired; // 0xcb
    bool bReadyForShutdown; // 0xcc
    bool bWantsStranger;    // 0xcd
    mutable BSSpinLock kSpinLock;   // 0xd0
};

static_assert(sizeof(VATS) == 0xd8, "VATS layout");
static_assert(sizeof(ProjectileLaunchData) == 0xa0, "Projectile launch data layout");
static_assert(sizeof(NiAVObject) == 0x120, "Scene object layout");

extern Actor* TESObjectREFR_pPlayerRefr; // TESObjectREFR::pPlayerRefr (shared map name)
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern BGSEquipIndex BGSEquipIndex_DEFAULT;
extern float DEG_TO_RAD_VATS; // degrees to radians
extern float fVATSProjectileHide3DAngleDeg_uValue_str;
extern float fVATSProjectileMissLimitDeg_uValue_str;
extern float fVATSConeOfFireMultShotgun_uValue_str; // fVATSConeOfFireMultShotgun
extern float fVATSConeOfFireMult_uValue_str; // fVATSConeOfFireMult
extern float appTimer_fDelta;
extern __m128 vHk2BSScaleSC_VATS; // Havok to world units
extern __m128 g_vectorfConstants_18_m128_f32_0;
extern NiPoint3 NiPoint3_UNIT_X;
extern const __m128 DirectX_g_XMInfinity;           // positive infinity
extern const __m128 DirectX_g_XMMask3;           // mask to clear lane W

class __declspec(align(16)) AlignedPoint : public NiPoint3A
{
public:
    AlignedPoint() {}
    AlignedPoint(const NiPoint3& pt) : NiPoint3A(pt) {}
    AlignedPoint(const __m128& vec) : NiPoint3A(vec) {}
    using NiPoint3A::operator=;
};

inline __m128 Dot3(const __m128& a, const __m128& b)
{
    __m128 prod = _mm_mul_ps(a, b);
    __m128 yz = _mm_shuffle_ps(prod, prod, _MM_SHUFFLE(2,1,2,1));
    prod = _mm_add_ss(prod, yz);
    yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1,1,1,1));
    prod = _mm_add_ss(prod, yz);
    return _mm_shuffle_ps(prod, prod, 0);
}

inline __m128 Cross3(const __m128& a, const __m128& b)
{
    __m128 ayzx = _mm_shuffle_ps(a, a, _MM_SHUFFLE(3,0,2,1));
    __m128 bzxy = _mm_shuffle_ps(b, b, _MM_SHUFFLE(3,1,0,2));
    __m128 p = _mm_mul_ps(ayzx, bzxy);
    __m128 azxy = _mm_shuffle_ps(ayzx, ayzx, _MM_SHUFFLE(3,0,2,1));
    __m128 byzx = _mm_shuffle_ps(bzxy, bzxy, _MM_SHUFFLE(3,1,0,2));
    return _mm_and_ps(_mm_sub_ps(p, _mm_mul_ps(azxy, byzx)), DirectX_g_XMMask3);
}

// Length of the three spatial components. Infinite distances contribute zero.
inline float AimDistance(const __m128& v)
{
    __m128 squared = _mm_mul_ps(v, v);
    __m128 zy = _mm_shuffle_ps(squared, squared, _MM_SHUFFLE(1,2,1,2));
    squared = _mm_add_ss(squared, zy);
    squared = _mm_add_ss(squared, _mm_shuffle_ps(zy, zy, _MM_SHUFFLE(1,1,1,1)));
    __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(squared, squared, 0));
    return _mm_cvtss_f32(_mm_and_ps(length, _mm_cmpneq_ps(length, DirectX_g_XMInfinity)));
}

inline __m128 SafeNormalize3(const __m128& akVector)
{
    __m128 kLength = _mm_sqrt_ps(Dot3(akVector, akVector));
    __m128 kResult = _mm_div_ps(akVector, kLength);
    kResult = _mm_and_ps(kResult, _mm_cmpneq_ps(kLength, _mm_setzero_ps()));
    return _mm_and_ps(kResult, _mm_cmpneq_ps(kLength, DirectX_g_XMInfinity));
}

// src: PC_PDB_2019 0x140fe4140
void VATS::SetProjectileLaunchData(ProjectileLaunchData& arLaunchData, NiAVObject* apFireObject)
{
    if (!spVATSAttacker)
        return;
    arLaunchData.fZAngle = FLT_MAX;
    arLaunchData.fXAngle = FLT_MAX;
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spCommand;
    if (GetCurrentAction(spCommand) && spCommand->spAimAtObj && arLaunchData.pProjectileBase)
    {
        if (rCameraContext.pField18 && rCameraContext.pField18->QFlag(4) &&
            arLaunchData.pProjectileBase->pAltProjectile)
        {
            arLaunchData.pProjectileBase = arLaunchData.pProjectileBase->pAltProjectile;
        }
        else if (arLaunchData.pProjectileBase->ucField148 > 0 && spCommand->bAttackChanceHit)
        {
            arLaunchData.bTracer = true;
        }
        const bool bFirstPersonAim = arLaunchData.pProjectileBase->QFlag(18);
        if (bFirstPersonAim && spVATSAttacker == TESObjectREFR_pPlayerRefr)
        {
            BSTSingletonSDMBase_pinstanceS_PlayerCamera->Get1stPersonCameraPosition(arLaunchData.Origin);
            const NiPoint3& position = spVATSAttacker->data.Location;
            arLaunchData.Origin.x = position.x + arLaunchData.Origin.x;
            arLaunchData.Origin.y = position.y + arLaunchData.Origin.y;
            arLaunchData.Origin.z = position.z + arLaunchData.Origin.z;
        }
        if (spCommand->bAttackChanceHit)
        {
            const uint32_t uiProjectileFlags = arLaunchData.pProjectileBase->uiFlags;
            if (((uiProjectileFlags >> 16) & 1) || ((uiProjectileFlags >> 22) & 1))
                arLaunchData.bIgnoreNearCollisions = true;
        }
        if (arLaunchData.pProjectileBase->QFlag(11))
        {
            float fenablePenetration = 0.0f;
            BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kEntryPointPenetration, spVATSAttacker, &arLaunchData.FromWeapon, &fenablePenetration);
            if (fenablePenetration > 0.0f)
                arLaunchData.bPenetrates = true;
        }

        // Lead moving bodies and aim at the center of stationary bounds.
        AlignedPoint aimAtPos(spCommand->spAimAtObj->m_kWorld.m_Translate);
        bhkNPCollisionObject* pCollisionObject = bhkNPCollisionObject::GetbhkNPCollisionObject(spCommand->spAimAtObj);
        const hknpBody* pBody = 0;
        if (pCollisionObject && pCollisionObject->GetBodyId().iBodyId != 0x7fffffff &&
            (pBody = pCollisionObject->GetBody()) != 0)
        {
            if (pBody->ucFlags & 2)
            {
                hkVector4f hkcenterOfMass;
                pCollisionObject->GetCenterOfMassInWorld(hkcenterOfMass);
                AlignedPoint kCenterOfMass(_mm_mul_ps(hkcenterOfMass.getQuad(), vHk2BSScaleSC_VATS));
                hkVector4f hkvelocity;
                pCollisionObject->GetLinearVelocity(hkvelocity);
                AlignedPoint velocity;
                _mm_store_ps(&velocity.x,
                    _mm_mul_ps(hkvelocity.getQuad(), vHk2BSScaleSC_VATS));
                AlignedPoint kLead;
                _mm_store_ps(&kLead.x,
                    _mm_mul_ps(_mm_load_ps(&velocity.x), _mm_set1_ps(appTimer_fDelta)));
                _mm_store_ps(&aimAtPos.x, _mm_add_ps(_mm_load_ps(&kLead.x), kCenterOfMass));
            }
            else
            {
                hkAabb hkbound;
                pCollisionObject->GetAabb(hkbound);
                _mm_store_ps(&aimAtPos.x,
                    _mm_mul_ps(_mm_mul_ps(_mm_add_ps(hkbound.m_max.getQuad(), hkbound.m_min.getQuad()), g_vectorfConstants_18_m128_f32_0), vHk2BSScaleSC_VATS));
            }
        }
        else if (spCommand->spAimAtObj->m_kWorldBound.m_fRadius > 0.0f)
        {
            aimAtPos = spCommand->spAimAtObj->m_kWorldBound.m_kCenter;
        }

        __declspec(align(16)) NiPoint3A kOrigin(arLaunchData.Origin);
        AlignedPoint aimVec;
        _mm_store_ps(&aimVec.x, _mm_sub_ps(_mm_load_ps(&aimAtPos.x), _mm_load_ps(&kOrigin.x)));
        const float fAimLength = AimDistance(aimVec);
        if (apFireObject && bFirstPersonAim)
        {
            const NiPoint4& forward = apFireObject->m_kWorld.m_Rotate.m_pEntry[1];
            AlignedPoint kFireDir(NiPoint3(forward.v.x, forward.v.y, forward.v.z));
            const float fCos = _mm_cvtss_f32(Dot3(_mm_load_ps(&kFireDir.x), _mm_load_ps(&aimVec.x))) / fAimLength;
            float fAngle;
            if (fCos > -1.0f)
            {
                if (fCos < 1.0f)
                    fAngle = acosf(fCos);
                else
                    fAngle = 0.0f;
            }
            else
            {
                fAngle = 3.14159274f;
            }
            if (fAngle > DEG_TO_RAD_VATS * fVATSProjectileHide3DAngleDeg_uValue_str)
            {
                arLaunchData.bAllow3D = false;
                arLaunchData.bTracer = false;
            }
        }

        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(spCommand->hTarget, sptarget);
        arLaunchData.pHomingTarget = sptarget;
        if (spCommand->bAttackChanceHit)
        {
            CombatUtilities::GetAimAnglesFromVector(aimVec, arLaunchData.fZAngle, arLaunchData.fXAngle);
            arLaunchData.eTargetLimb = spCommand->eLimb;
            BGSObjectInstanceT<TESObjectWEAP> weapon = spVATSAttacker->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
            if (weapon.pObject)
            {
                const bool bMultiShot =
                    static_cast<TESObjectWEAP*>(weapon.pObject)->GetNumProjectiles(weapon.pInstanceData) > 1;
                arLaunchData.bForceConeOfFire =
                    static_cast<TESObjectWEAP*>(weapon.pObject)->QForceConeOfFire(weapon.pInstanceData) || bMultiShot;
                arLaunchData.fConeOfFireRadiusMult = bMultiShot ? fVATSConeOfFireMultShotgun_uValue_str : fVATSConeOfFireMult_uValue_str;
            }
        }
        else
        {
            arLaunchData.bIntentionalMiss = true;
            Actor* pTargetActor = 0;
            if (sptarget)
                pTargetActor = sptarget->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(sptarget)) : 0;
            bhkNPCollisionObject* pPoseBound;
            hkAabb aabbHK;
            if (pTargetActor && pTargetActor->pCurrentProcess &&
                (pPoseBound = pTargetActor->pCurrentProcess->GetPoseBound()) != 0 &&
                pPoseBound->GetAabb(aabbHK))
            {
                AlignedPoint aabbExtents;
                _mm_store_ps(&aabbExtents.x,
                    _mm_mul_ps(_mm_sub_ps(aabbHK.m_max.getQuad(), aabbHK.m_min.getQuad()), vHk2BSScaleSC_VATS));
                AlignedPoint aabbMin;
                _mm_store_ps(&aabbMin.x,
                    _mm_mul_ps(aabbHK.m_min.getQuad(), vHk2BSScaleSC_VATS));
                AlignedPoint aimPlaneBasisVecs[2];
                __declspec(align(16)) NiPoint3A kUnitZ(NiPoint3::UNIT_Z);
                AlignedPoint axis0;
                _mm_store_ps(&axis0.x, SafeNormalize3(Cross3(aimVec, _mm_load_ps(&kUnitZ.x))));
                _mm_store_ps(&aimPlaneBasisVecs[0].x, _mm_load_ps(&axis0.x));
                if (aimPlaneBasisVecs[0] == NiPoint3::ZERO)
                    aimPlaneBasisVecs[0] = NiPoint3_UNIT_X;
                AlignedPoint axis1;
                _mm_store_ps(&axis1.x, SafeNormalize3(Cross3(aimPlaneBasisVecs[0], aimVec)));
                _mm_store_ps(&aimPlaneBasisVecs[1].x, _mm_load_ps(&axis1.x));

                // Project all eight corners onto the two axes perpendicular to the shot.
                float xprojBounds[2];
                float yprojBounds[2];
                yprojBounds[0] = xprojBounds[0] = FLT_MAX;
                yprojBounds[1] = xprojBounds[1] = -FLT_MAX;
                for (uint32_t i = 0; i < 8; ++i)
                {
                    AlignedPoint aabbPoint;
                    _mm_store_ps(&aabbPoint.x, _mm_load_ps(&aabbMin.x));
                    if (i & 1)
                        aabbPoint.x += aabbExtents.x;
                    if (i & 2)
                        aabbPoint.y += aabbExtents.y;
                    if (i & 4)
                        aabbPoint.z += aabbExtents.z;
                    const float fProjY = _mm_cvtss_f32(Dot3(aabbPoint, _mm_load_ps(&aimPlaneBasisVecs[1].x)));
                    const float fProjX = _mm_cvtss_f32(Dot3(aabbPoint, _mm_load_ps(&aimPlaneBasisVecs[0].x)));
                    xprojBounds[0] = xprojBounds[0] < fProjX ? xprojBounds[0] : fProjX;
                    xprojBounds[1] = xprojBounds[1] > fProjX ? xprojBounds[1] : fProjX;
                    yprojBounds[0] = yprojBounds[0] < fProjY ? yprojBounds[0] : fProjY;
                    yprojBounds[1] = yprojBounds[1] > fProjY ? yprojBounds[1] : fProjY;
                }

                // Offset the shot toward the nearer edge of the projected pose.
                float centerToAimObjProj[2];
                float aimObjToExtentProj[2];
                const float halfExtent0 = (xprojBounds[1] - xprojBounds[0]) * 0.5f;
                const float halfExtent1 = (yprojBounds[1] - yprojBounds[0]) * 0.5f;
                AlignedPoint poseCenter;
                _mm_store_ps(&poseCenter.x,
                    _mm_mul_ps(_mm_mul_ps(_mm_add_ps(aabbHK.m_max.getQuad(), aabbHK.m_min.getQuad()), g_vectorfConstants_18_m128_f32_0), vHk2BSScaleSC_VATS));
                NiPoint3 kCenterToAimObj = spCommand->spAimAtObj->m_kWorld.m_Translate - poseCenter;
                for (int i = 0; i < 2; ++i)
                    centerToAimObjProj[i] = kCenterToAimObj.Dot(aimPlaneBasisVecs[i]);
                aimObjToExtentProj[0] = halfExtent0 - fabsf(centerToAimObjProj[0]);
                aimObjToExtentProj[1] = halfExtent1 - fabsf(centerToAimObjProj[1]);
                const int uiAxis = aimObjToExtentProj[0] < aimObjToExtentProj[1] ? 0 : 1;
                const float fSign = centerToAimObjProj[uiAxis] < 0.0f ? -1.0f : 1.0f;
                AlignedPoint kOffset;
                _mm_store_ps(&kOffset.x,
                    _mm_mul_ps(_mm_load_ps(&aimPlaneBasisVecs[static_cast<uint32_t>(uiAxis)].x),
                        _mm_set1_ps(fSign * aimObjToExtentProj[uiAxis])));
                NiPoint3 aimVecMiss;
                aimVecMiss.x = kOffset.x;
                aimVecMiss.y = kOffset.y;
                aimVecMiss.z = kOffset.z;

                // Limit the angular deviation while preserving the miss direction.
                const float fMissLength = aimVecMiss.Length();
                const float fMaxMissAngle = fVATSProjectileMissLimitDeg_uValue_str * DEG_TO_RAD_VATS;
                if (fAimLength > 0.0f && fMissLength > 0.0f && atanf(fMissLength / fAimLength) > fMaxMissAngle)
                {
                    const float fScale = tanf(fMaxMissAngle) * fAimLength / fMissLength;
                    aimVecMiss *= fScale;
                }
                __declspec(align(16)) NiPoint3A kMiss(aimVecMiss);
                AlignedPoint kMissAimVec;
                _mm_store_ps(&kMissAimVec.x,
                    _mm_add_ps(_mm_load_ps(&kMiss.x), aimVec));
                CombatUtilities::GetAimAnglesFromVector(kMissAimVec, arLaunchData.fZAngle, arLaunchData.fXAngle);
            }
        }

        if (arLaunchData.pProjectileBase->GetGravity() > 0.0f)
        {
            arLaunchData.fXAngle = -CombatUtilities::FindAngleOfProjectile(
                aimVec, arLaunchData.pProjectileBase->GetSpeed(),
                arLaunchData.pProjectileBase->GetGravity(), false);
        }
    }

    if (arLaunchData.fXAngle == FLT_MAX && arLaunchData.fZAngle == FLT_MAX)
    {
        arLaunchData.fZAngle = spVATSAttacker->GetHeading();
        arLaunchData.fXAngle = spVATSAttacker->GetLooking();
    }
}
}   // namespace ns_VATS_SetProjectileLaunchData
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140feb500  game/ai/combat/VATS.cpp:3725
namespace ns_WouldKillAllCombatantsIdentifyNearestTargetFunctor_operator_call {
class MagicItem;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};


// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
};

// src: RTTI (Actor: its TESObjectREFR base is at 0; its own members are not used here)
class Actor : public TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140e140f0
    // Asks whether the spell from apCaster would kill this actor; the damage and the delay of the hit are handed
    // back through the two float references (the parameter names are reasoned).
    bool WouldSpellKill(Actor* apCaster, MagicItem* apSpell, bool abSpellFlag, float& arfDamage, float& arfDelay,
        bool abLastFlag);
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// It has no destructor: the reference a lookup adds is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    // src: reasoned name (the counted assignment: the new object gains a reference before the old one is let go)
    // Q14: a member function of the pointer; written out at the two places that assign the target, the old
    // pointer is read ahead of the stores that come before it.
    NiPointer& Assign(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
};

// src: PC_PDB_2019 (CombatMember, the element of CombatGroup::MemberArray)
// src: reasoned layout (0x18 bytes by the stride of the array, the member's actor handle first)
class CombatMember
{
public:
    // src: reasoned name (the handle of the member actor, handed out as a copy)
    BSPointerHandle<Actor> GetActorHandle() const { return hActor; }

    BSPointerHandle<Actor> hActor;              // 00
    uint32_t fWeightedDPS;                             // 04
    uint64_t unk08;                             // 08
    uint64_t spCluster_m_pObject;                             // 10
};

// src: PC_PDB_2019 (CombatGroup; the members before and after MemberArray are not used here)
class CombatGroup
{
public:
    uint32_t uiGroupID;                         // 00
    uint32_t uiGroupNum;                        // 04
    BSTArray<CombatTarget> TargetArray;         // 08
    BSTArray<CombatMember> MemberArray;         // 20
};

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: modding-community layout (the two values)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: reasoned name (the player character)
extern "C" Actor* pPlayer_2;

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
// Q14: keeps the NiPointer as a member; derived from NiPointer, the looked-up pointer is kept in a register after
// the reference counts change instead of being read back from its slot.
template <class T>
class BSScopedHandleRef
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : spPointer(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (spPointer.m_pObject)
            spPointer.m_pObject->DecRefCount();
    }

    operator T*() const { return spPointer.m_pObject; }
    T* operator->() const { return spPointer.m_pObject; }

    NiPointer<T> spPointer;

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: reasoned name (looks an actor up by its handle; the pointer comes back holding one reference)
inline NiPointer<Actor> LookupActorByHandle(const BSPointerHandle<Actor>& handle)
{
    NiPointer<Actor> spref;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::WouldKillAllCombatantsIdentifyNearestTargetFunctor, a for-each
    // callback over combat groups in Game/AI/Combat/VATS.cpp)
    // src: reasoned layout (the spell, the nearest member found so far, held counted, its squared distance to the
    // player, a flag passed on to the kill test, and whether the spell would kill every member seen so far)
    struct WouldKillAllCombatantsIdentifyNearestTargetFunctor
    {
        BSContainer::ForEachResult operator()(CombatGroup* apGroup);

        MagicItem* pSpell;                      // 00
        NiPointer<Actor> spNearestTarget;       // 08
        float fNearestDistanceSq;               // 10
        bool bSpellFlag;                        // 14
        bool bWouldKillAll;                     // 15
    };

    // src: PC_PDB_2019 0x140feb500
    BSContainer::ForEachResult WouldKillAllCombatantsIdentifyNearestTargetFunctor::operator()(CombatGroup* apGroup)
    {
        // Go on with the next group unless a member survives the spell.
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (uint32_t i = 0; i < apGroup->MemberArray.GetSize(); ++i)
        {
            // Look up the member's actor; members that no longer resolve are skipped.
            // Q14: the member is bound to a reference first; looking the handle up straight from the indexed
            // element compiles to different code (the pointer is zeroed after the handle is read, not before).
            const CombatMember& member = apGroup->MemberArray[i];
            // Q14: the handle is handed over as a copy from the getter; passing the member's handle itself
            // compiles to different code (a pointer to the element is passed instead of a copy on the stack).
            BSScopedHandleRef<Actor> spactor(LookupActorByHandle(member.GetActorHandle()));
            if (spactor)
            {
                float fdamage = 0.0f;
                float fdelay = 0.0f;
                if (!spactor->WouldSpellKill(pPlayer_2, pSpell, bSpellFlag, fdamage, fdelay, true))
                {
                    // This member would survive: not all of them would die, so there is no target to pick.
                    // End the loop and stop the walk over the groups.
                    // Q14: the loop is ended by moving the index to the end, before the target is cleared; a break,
                    // returning kStop here, or clearing the target first compiles to different code.
                    bWouldKillAll = false;
                    i = apGroup->MemberArray.GetSize();
                    eResult = BSContainer::kStop;
                    spNearestTarget.Assign(0);
                }
                else
                {
                    // Squared distance from the player to this member.
                    __m128 vDelta = _mm_sub_ps(_mm_load_ps(&pPlayer_2->location.x),
                                               _mm_load_ps(&spactor->location.x));
                    // Q14: the difference is also kept as four floats; without that copy the frame is 16 bytes
                    // smaller and the locals move to other stack slots.
                    __declspec(align(16)) float afDelta[4];
                    _mm_store_ps(afDelta, vDelta);
                    __m128 vDistanceSq = _mm_mul_ss(vDelta, vDelta);
                    __m128 vY = _mm_shuffle_ps(vDelta, vDelta, 0x55);
                    vDelta = _mm_shuffle_ps(vDelta, vDelta, 0xaa);
                    vY = _mm_mul_ss(vY, vY);
                    vDelta = _mm_mul_ss(vDelta, vDelta);
                    vDistanceSq = _mm_add_ss(vDistanceSq, vY);
                    vDistanceSq = _mm_add_ss(vDistanceSq, vDelta);

                    // Keep the nearest member that would die.
                    float fDistanceSq = _mm_cvtss_f32(vDistanceSq);
                    if (fDistanceSq < fNearestDistanceSq)
                    {
                        fNearestDistanceSq = fDistanceSq;
                        spNearestTarget.Assign(spactor);
                    }
                }
            }
        }
        return eResult;
    }
}
}   // namespace ns_WouldKillAllCombatantsIdentifyNearestTargetFunctor_operator_call

// @f4 0x140febdd0  game/ai/combat/VATS.cpp:660
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace ns_VATSCameraContext_GetDynamicCameraTimes {
#define NIPOINT3A_SPECIAL_MEMBERS

extern const __m128 DirectX_g_XMInfinity;  // Infinity mask for the vector length.
extern BSFixedString FixedStrings_strReloadEnd; // Clip event name.

extern BGSEquipIndex BGSEquipIndex_DEFAULT;

// VATS camera timing settings.
extern float fVATSCameraIntroBoltModMaxSec_uValue_str;
extern float fVATSCameraIntroMeleeSec_uValue_str;
extern float fVATSCameraIntroShootHitSec_uValue_str;
extern float fVATSCameraIntroShootMissSec_uValue_str;
extern float fVATSCameraHitSec_uValue_str;
extern float fVATSAttackTimeSecMin_uValue_str;

// Action codes travel as 32-bit enum values. The two predicates have separate entry points.
extern bool ActionPoints_IsAttackAction(int aeAction);
extern bool ActionPoints_IsMeleeAttackAction(int aeAction);

static inline __m128 Length(__m128 V) {
    __m128 vLengthSq = _mm_mul_ps(V, V);
    __m128 vTemp = _mm_shuffle_ps(vLengthSq, vLengthSq, 0x66);
    vLengthSq = _mm_add_ss(vLengthSq, vTemp);
    vTemp = _mm_shuffle_ps(vTemp, vTemp, 0x55);
    vLengthSq = _mm_add_ss(vLengthSq, vTemp);
    vLengthSq = _mm_shuffle_ps(vLengthSq, vLengthSq, 0);
    __m128 vResult = _mm_sqrt_ps(vLengthSq);
    vResult = _mm_and_ps(vResult, _mm_cmpneq_ps(vResult, DirectX_g_XMInfinity));
    return vResult;
}


class BGSProjectile;

class TESObjectWEAP {
  public:
    struct RangedData {
        BGSProjectile* pOverrideProjectile;
        float fFireSeconds;
        float fFiringRumbleLeftMotorStrength;
        float fFiringRumbleRightMotorStrength;
        float fFiringRumbleDuration;
        float fReloadSeconds;
        float fBoltChargeSeconds;
    };
    struct InstanceData : public TBO_InstanceData {
        unsigned char pad_0010[0x98 - 0x10];
        RangedData* pRangedData;
        unsigned char pad_00a0[0xc8 - 0xa0];
        float fSpeed;
        unsigned char pad_00cc[0x110 - 0xcc];
        unsigned int uiFlags;
        bool IsBoltAction() const { return (uiFlags >> 22) & 1; }
    };
    float GetShotsPerSecond(const InstanceData* apInstanceData) const;

    unsigned char pad_0000[0x198];
    InstanceData WeaponData;
};

template <class T> class NiPointer {
  public:
    T* m_pObject;
};
template <class T, template <class> class Mgr> class BSTSmartPointer {
  public:
    T* pPtr;
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
};



template <class T> class BGSObjectInstanceT {
  public:
    T* pObject;
    BSTSmartPointer<typename T::InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;
    ~BGSObjectInstanceT() {
        typename T::InstanceData* p = spInstanceData.pPtr;
        if (p && _InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)) == 0)
            delete p;
    }
};

typedef BGSObjectInstanceT<TESObjectWEAP> CurrentWeapon;
// GetCurrentWeapon passes the actor first and its return storage second.
extern CurrentWeapon* Actor_GetCurrentWeapon(const Actor* self, CurrentWeapon* result, BGSEquipIndex aEquipIndex);

class VATSCommand : public BSIntrusiveRefCounted {
  public:
    int eAction;
    unsigned char pad_0008[8];
    NiPointer<NiAVObject> spAimAtObj;
    unsigned char pad_0018[0x10c - 0x18];
    float fMinActionTime;
    unsigned char pad_0110[0x120 - 0x110];
    unsigned char ucFireShots;
    bool bStranger : 1;
    bool bParalyzingPalm : 1;
    bool bLeftHandCast : 1;
    bool bExecuteAction : 1;
    bool bActionExecuteSuccess : 1;
    bool bNextShotCausesCritical : 1;
    bool bSpendCriticalCharge : 1;
    bool bAttackChanceHit : 1;
    bool bShotFired : 1;
    bool bCriticalAttack : 1;
    bool bSyncedAnim : 1;
};

class BGSCameraShot {
  public:
    enum CAM_ACTION : unsigned int;
    enum CAM_OBJECT : unsigned int;
    struct CAMERA_SHOT_DATA {
        CAM_ACTION eCameraAction;
        CAM_OBJECT eLocation;
        CAM_OBJECT eTarget;
        unsigned int iFlags;
        float fPlayerTimeMult;
        float fTargetTimeMult;
        float fGlobalTimeMult;
        float fMaxTime;
        float fMinTime;
    };
    unsigned char pad_0000[0x60];
    CAMERA_SHOT_DATA Data;
};

class VATSCameraContext {
  public:
    void GetDynamicCameraTimes(float* apfIntroTime, float* apfDynamicTime, float* apfOutroTime,
                               const NiPointer<Actor>& aspVATSAttacker,
                               const NiPointer<TESObjectREFR>& aspVATSTarget,
                               const NiPointer<Projectile>& aspFirstProjectile,
                               const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& aspCommand);
    static float ScaleByPlayerMult(float afTime, const BGSCameraShot& arCameraShot, bool abUseCurrentPlayerMult);

    BGSCameraPath* pForceCameraPath;
    BGSCameraPath* pCameraPath;
    BSSimpleList<BGSCameraShot*>* pCameraList;
    BGSCameraShot* pCamera;
    class ImageSpaceModifierInstanceForm* pImagespaceMod;
    class ImageSpaceModifierInstanceRB* pTransitionImagespaceMod;
    BGSCameraShot::CAM_ACTION eCameraAction;
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spCameraCommand;
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spPreviousCommand;
    float fCameraTimer, fCameraMinTimer;
    float fDynamicCamCutTime, fDynamicCamShotTimer, fDynamicCamActionTime;
    float fDynamicCamIntroTime, fDynamicCamOutroTime;
    float fNextHitFrameSec;
};

// The clip lookup takes the actor handle by reference and writes two times.
extern bool GetTimesForClipFromEventOnActor_NiPointer_Actor(const NiPointer<Actor>& arActor, const BSFixedString& arEventName, float& arEventTimeSec,
                          float& arCurrentClipTimeSec);

// GetBoltChargeTime receives the object first and instance data second.
// @f4-second-body 0x140359760
float TESObjectWEAP_GetBoltChargeTime(const TESObjectWEAP* self, const TESObjectWEAP::InstanceData* apData) {
    float seconds;
    if (apData && apData->pRangedData)
        seconds = apData->pRangedData->fBoltChargeSeconds;
    else if (self->WeaponData.pRangedData)
        seconds = self->WeaponData.pRangedData->fBoltChargeSeconds;
    else
        seconds = 0.0f;
    return seconds / (apData ? apData->fSpeed : self->WeaponData.fSpeed);
}

extern const float TESObjectWEAP_fDefaultFireSeconds;
// GetFireTime receives the object first and instance data second.
// @f4-second-body 0x140663400
float TESObjectWEAP_GetFireTime(const TESObjectWEAP* self, const TESObjectWEAP::InstanceData* apData) {
    float seconds = TESObjectWEAP_fDefaultFireSeconds;
    const TESObjectWEAP::RangedData* ranged = apData ? apData->pRangedData : 0;
    if (!ranged)
        ranged = self->WeaponData.pRangedData;
    if (ranged)
        seconds = ranged->fFireSeconds;
    return seconds / (apData ? apData->fSpeed : self->WeaponData.fSpeed);
}

extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;

// ScaleByInversePlayerMult uses the current multiplier only for synchronized animation.
// @f4-second-body 0x140fed800
float VATSCameraContext_ScaleByInversePlayerMult(float afTime, const BGSCameraShot& arCameraShot, bool abUseCurrentPlayerMult) {
    float playerMult =
        abUseCurrentPlayerMult ? BSTSingletonSDMBase_pinstanceS_VATS->GetPlayerUpdateMult() : arCameraShot.Data.fPlayerTimeMult;
    float scale = playerMult * arCameraShot.Data.fGlobalTimeMult;
    if (scale > 0.0f)
        afTime /= scale;
    return afTime;
}

// src: PC_PDB_2019 0x140febdd0
void VATSCameraContext::GetDynamicCameraTimes(
    float* apfIntroTime, float* apfDynamicTime, float* apfOutroTime, const NiPointer<Actor>& aspVATSAttacker,
    const NiPointer<TESObjectREFR>& aspVATSTarget, const NiPointer<Projectile>& aspFirstProjectile,
    const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& aspCommand) {
    float introTime = 0.0f;
    float dynamicTime = 0.0f;
    float outroTime = 0.0f;
    if (pCamera && spCameraCommand && ActionPoints_IsAttackAction(spCameraCommand->eAction) && aspVATSAttacker.m_pObject &&
        aspCommand.pPtr) {
        if (pCamera->Data.eCameraAction == ::BGSCameraShot::CA_SHOOT) {
            if (ActionPoints_IsMeleeAttackAction(spCameraCommand->eAction))
                introTime = fVATSCameraIntroMeleeSec_uValue_str;
            else if (spCameraCommand->bAttackChanceHit)
                introTime = fVATSCameraIntroShootHitSec_uValue_str;
            else
                introTime = fVATSCameraIntroShootMissSec_uValue_str;
            introTime += pCamera->Data.fMaxTime;
            if (introTime < 0.0f)
                introTime = 0.0f;
            if (spPreviousCommand && spPreviousCommand->eAction == 0xb) {
                introTime -= spPreviousCommand->fMinActionTime;
                if (introTime < 0.0f)
                    introTime = 0.0f;
            }
            CurrentWeapon weapon;
            Actor_GetCurrentWeapon(aspVATSAttacker.m_pObject, &weapon, BGSEquipIndex_DEFAULT);
            if (fNextHitFrameSec != FLT_MAX) {
                BSSimpleList<BGSCameraShot*>* pNode = pCameraList;
                if (pCamera) {
                    while (pNode) {
                        if (pNode->m_item == pCamera) {
                            pNode = pNode->m_pkNext;
                            break;
                        }
                        pNode = pNode->m_pkNext;
                    }
                }
                if (pNode && pNode->m_item) {
                    BGSCameraShot* pNext = pNode->m_item;
                    float shotTime = ScaleByPlayerMult(pNext->Data.fMaxTime, *pNext, aspCommand->bSyncedAnim);
                    shotTime = VATSCameraContext_ScaleByInversePlayerMult(shotTime + fNextHitFrameSec, *pCamera, aspCommand->bSyncedAnim);
                    if (shotTime < 0.0f)
                        shotTime = 0.0f;
                    introTime = shotTime - pNext->Data.fMaxTime;
                }
                fNextHitFrameSec = FLT_MAX;
            } else if (weapon.pObject) {
                TESObjectWEAP* pWeap = weapon.pObject;
                TESObjectWEAP::InstanceData* pInst = weapon.spInstanceData.pPtr;
                if (pInst ? pInst->IsBoltAction() : pWeap->WeaponData.IsBoltAction()) {
                    if (spPreviousCommand && ActionPoints_IsAttackAction(spPreviousCommand->eAction)) {
                        float fcurrentFromClipData = -1.0f;
                        float funused;
                        if (GetTimesForClipFromEventOnActor_NiPointer_Actor(aspVATSAttacker, FixedStrings_strReloadEnd, funused, fcurrentFromClipData)) {
                            float shotTime =
                                TESObjectWEAP_GetBoltChargeTime(weapon.pObject, weapon.spInstanceData.pPtr) - fcurrentFromClipData;
                            float maxTime = fVATSCameraIntroBoltModMaxSec_uValue_str + introTime;
                            if (shotTime > maxTime)
                                shotTime = maxTime;
                            else if (shotTime < 0.0f)
                                shotTime = 0.0f;
                            shotTime = VATSCameraContext_ScaleByInversePlayerMult(shotTime, *pCamera, false);
                            if (!(introTime > shotTime))
                                introTime = shotTime;
                        }
                    }
                }
                dynamicTime = TESObjectWEAP_GetFireTime(weapon.pObject, weapon.spInstanceData.pPtr);
                if (spCameraCommand->ucFireShots > 1) {
                    float shotsPerSecond = weapon.pObject->GetShotsPerSecond(weapon.spInstanceData.pPtr);
                    float shotInterval = shotsPerSecond > 0.0f ? 1.0f / shotsPerSecond : 0.0f;
                    dynamicTime = (float)(spCameraCommand->ucFireShots - 1) * shotInterval + dynamicTime;
                    dynamicTime += 0.1f;
                }
                dynamicTime = VATSCameraContext_ScaleByInversePlayerMult(dynamicTime, *pCamera, false);
                if (!(dynamicTime > fVATSAttackTimeSecMin_uValue_str))
                    dynamicTime = fVATSAttackTimeSecMin_uValue_str;
            }
        } else if (pCamera->Data.eCameraAction == ::BGSCameraShot::CA_FLY) {
            if (aspFirstProjectile.m_pObject && aspVATSTarget.m_pObject && aspCommand->spAimAtObj.m_pObject) {
                float speed = aspFirstProjectile.m_pObject->GetSpeed();
                float timeScale = pCamera->Data.fGlobalTimeMult * pCamera->Data.fPlayerTimeMult;
                if (speed > 0.0f && timeScale > 0.0f) {
                    timeScale *= speed;
                    __declspec(align(16)) NiPoint3A targetPos(
                        aspCommand->spAimAtObj.m_pObject->m_kWorld.m_Translate);
                    __m128 vDelta =
                        _mm_sub_ps(aspFirstProjectile.m_pObject->data.Location, _mm_load_ps(&targetPos.x));
                    introTime = _mm_cvtss_f32(Length(vDelta)) / timeScale;
                }
                float maxTime = pCamera->Data.fMaxTime;
                if (maxTime > 0.0f && !(introTime < maxTime))
                    introTime = maxTime;
            }
        } else if (pCamera->Data.eCameraAction == ::BGSCameraShot::CA_HIT) {
            introTime = fVATSCameraHitSec_uValue_str;
        }
        float remainingTime = pCamera->Data.fMinTime - introTime - dynamicTime;
        if (remainingTime >= 0.0f)
            outroTime = remainingTime;
    }
    if (apfIntroTime)
        *apfIntroTime = introTime;
    if (apfDynamicTime)
        *apfDynamicTime = dynamicTime;
    if (apfOutroTime)
        *apfOutroTime = outroTime;
}
}   // namespace ns_VATSCameraContext_GetDynamicCameraTimes
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")

// @f4 0x140fed8a0  game/ai/combat/VATS.cpp:786
namespace ns_VATSCameraContext_SetCameraTimes {

// Shortest time a VATS camera shot stays up (0.1 in the image; a writable global).
extern float fVATSCameraMinTime_uValue_str;


template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr);
    static void Release(T* apPtr);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { RefManager<T>::Acquire(pPtr); }
    ~BSTSmartPointer() { RefManager<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

class SpellItem;


// src: PC_PDB_2019 (class VATSCommand, 304 bytes; fields up to +0x110 declared)
class VATSCommand : public BSIntrusiveRefCounted
{
public:
    uint32_t eAction;                  // +04 ActionPoints::Action
    uint32_t hTarget;                  // +08 BSPointerHandle<TESObjectREFR>
    uint32_t eLimb;                    // +0C BGSBodyPartDefs::LIMB_ENUM
    NiPointer<NiAVObject> spAimAtObj;  // +10
    uint64_t uiUnknown018;             // meaning unknown
    uint64_t uiUnknown020;             // HitData hitData occupies +20 to +100 (type not declared)
    uint64_t uiUnknown028;
    uint64_t uiUnknown030;
    uint64_t uiUnknown038;
    uint64_t uiUnknown040;
    uint64_t uiUnknown048;
    uint64_t uiUnknown050;
    uint64_t uiUnknown058;
    uint64_t uiUnknown060;
    uint64_t uiUnknown068;
    uint64_t uiUnknown070;
    uint64_t uiUnknown078;
    uint64_t uiUnknown080;
    uint64_t uiUnknown088;
    uint64_t uiUnknown090;
    uint64_t uiUnknown098;
    uint64_t uiUnknown0A0;
    uint64_t uiUnknown0A8;
    uint64_t uiUnknown0B0;
    uint64_t uiUnknown0B8;
    uint64_t uiUnknown0C0;
    uint64_t uiUnknown0C8;
    uint64_t uiUnknown0D0;
    uint64_t uiUnknown0D8;
    uint64_t uiUnknown0E0;
    uint64_t uiUnknown0E8;
    uint64_t uiUnknown0F0;
    uint64_t uiUnknown0F8;
    SpellItem* pMeleeImpactEffect;     // +100
    float fActionPointCost;            // +108
    float fMinActionTime;              // +10C
    float fActionExecuteDelay;         // +110
};

// The VATSCommand release is defined out of line in another unit.
template <>
void BSTSmartPointerIntrusiveRefCount<VATSCommand>::Release(VATSCommand* apPtr);

class BGSCameraShot
{
public:
    enum CAM_ACTION
    {
        kActionUnknown1 = 1   // value seen here; name unknown
    };

    uint64_t uiUnknown00;    // meaning unknown (form and model data up to +0x60)
    uint64_t uiUnknown08;    // meaning unknown
    uint64_t uiUnknown10;    // meaning unknown
    uint64_t uiUnknown18;    // meaning unknown
    uint64_t uiUnknown20;    // meaning unknown
    uint64_t uiUnknown28;    // meaning unknown
    uint64_t uiUnknown30;    // meaning unknown
    uint64_t uiUnknown38;    // meaning unknown
    uint64_t uiUnknown40;    // meaning unknown
    uint64_t uiUnknown48;    // meaning unknown
    uint64_t uiUnknown50;    // meaning unknown
    uint64_t uiUnknown58;    // meaning unknown
    CAM_ACTION eAction;      // +60 (name a guess)
    uint32_t uiUnknown64;    // meaning unknown
    uint32_t uiUnknown68;    // meaning unknown
    uint32_t uiUnknown6C;    // meaning unknown
    float fUnknown70;        // meaning unknown
    float fUnknown74;        // meaning unknown
    float fUnknown78;        // meaning unknown
    float fMaxTime;          // +7C (name a guess)
    float fMinTime;          // +80 (name a guess)
};

class VATSCameraContext
{
public:
    void SetCameraTimes(const NiPointer<Actor>& aspVATSAttacker, const NiPointer<TESObjectREFR>& aspVATSTarget,
                        const NiPointer<Projectile>& aspFirstProjectile,
                        BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> aspCommand);
    void GetDynamicCameraTimes(float* apIntroTime, float* apActionTime, float* apOutroTime,
                               const NiPointer<Actor>& aspVATSAttacker, const NiPointer<TESObjectREFR>& aspVATSTarget,
                               const NiPointer<Projectile>& aspFirstProjectile,
                               const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& aspCommand);

    BGSCameraPath* pForceCameraPath;                                                   // +00
    BGSCameraPath* pCameraPath;                                                        // +08
    BSSimpleList<BGSCameraShot*>* pCameraList;                                         // +10
    BGSCameraShot* pCamera;                                                            // +18
    ImageSpaceModifierInstanceForm* pImagespaceMod;                                    // +20
    ImageSpaceModifierInstanceRB* pTransitionImagespaceMod;                            // +28
    BGSCameraShot::CAM_ACTION eCameraAction;                                           // +30
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spCameraCommand;    // +38
    BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> spPreviousCommand;  // +40
    float fCameraTimer;                                                                // +48
    float fCameraMinTimer;                                                             // +4C
    float fDynamicCamCutTime;                                                          // +50
    float fDynamicCamShotTimer;                                                        // +54
    float fDynamicCamActionTime;                                                       // +58
    float fDynamicCamIntroTime;                                                        // +5C
    float fDynamicCamOutroTime;                                                        // +60
    float fNextHitFrameSec;                                                            // +64
    bool bAdvanceCameraShot;                                                           // +68
    bool bHasFollowCamera;                                                             // +69
    bool bHasHitCamera;                                                                // +6A
    bool bDynamicCameraTimes;                                                          // +6B
};

// src: PC_PDB_2019 0x140fed8a0
void VATSCameraContext::SetCameraTimes(const NiPointer<Actor>& aspVATSAttacker,
                                       const NiPointer<TESObjectREFR>& aspVATSTarget,
                                       const NiPointer<Projectile>& aspFirstProjectile,
                                       BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> aspCommand)
{
    if (pCamera && spCameraCommand)
    {
        fCameraTimer = pCamera->fMaxTime;
        float fMinTime = pCamera->fMinTime;
        if (fMinTime <= fVATSCameraMinTime_uValue_str)
            fMinTime = fVATSCameraMinTime_uValue_str;
        fCameraMinTimer = fMinTime;
        fDynamicCamShotTimer = 0.0f;
        fDynamicCamCutTime = -1.0f;

        if (bDynamicCameraTimes)
        {
            GetDynamicCameraTimes(&fDynamicCamIntroTime, &fDynamicCamActionTime, &fDynamicCamOutroTime,
                                  aspVATSAttacker, aspVATSTarget, aspFirstProjectile, aspCommand);

            // The shot after the current one (the first shot when there is no current one).
            BSSimpleList<BGSCameraShot*>* pNextNode = pCameraList;
            if (pCamera)
            {
                while (pNextNode && pNextNode->m_item != pCamera)
                    pNextNode = pNextNode->m_pkNext;
                if (pNextNode)
                    pNextNode = pNextNode->m_pkNext;
            }

            BGSCameraShot* pNextShot = pNextNode ? pNextNode->m_item : 0;
            if (pNextShot && pNextShot->fMaxTime != 0.0f && pNextShot->eAction != BGSCameraShot::kActionUnknown1)
            {
                float fCutTime = fDynamicCamIntroTime + pNextShot->fMaxTime;
                fDynamicCamCutTime = fCutTime < 0.0f ? 0.0f : fCutTime;
            }
            else
            {
                fDynamicCamCutTime = fDynamicCamIntroTime + fDynamicCamActionTime + fDynamicCamOutroTime;
            }

            if (pCameraList && pCamera == pCameraList->m_item)
                spCameraCommand->fActionExecuteDelay = fDynamicCamIntroTime;
        }
    }
}
}   // namespace ns_VATSCameraContext_SetCameraTimes

// @f4 0x140fedea0  game/ai/combat/VATS.cpp:1004
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_VATSCameraContext_UpdateCamera {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

class BGSCameraPath;

class VATSCameraContext;

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct HandleEntry {
  unsigned int iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// @f4-second-body 0x14000ab60
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(RefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<TESObjectREFR *>(static_cast<BSHandleRefObject *>(rEntry.spPointer));
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut->m_uiRefCount) >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

class VATSCommand;

extern void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(VATSCommand *apPtr); // BSTSmartPointerIntrusiveRefCount<VATSCommand>::Release
template <class T, template <class> class Policy> class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer(const BSTSmartPointer &o) : pPtr(o.pPtr) {
    if (pPtr)
      _InterlockedIncrement(reinterpret_cast<long *>(&pPtr->uiRefCount));
  }
  ~BSTSmartPointer() { BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(pPtr); }
  BSTSmartPointer &operator=(const BSTSmartPointer &o) {
    T *pNew = o.pPtr;
    if (pNew != pPtr) {
      T *pOld = pPtr;
      if (pNew)
        _InterlockedIncrement(reinterpret_cast<long *>(&pNew->uiRefCount));
      pPtr = pNew;
      BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(pOld);
    }
    return *this;
  }
};

class VATSCommand : public BSIntrusiveRefCounted {
public:
  int eAction; // 0x4
  RefHandle hTarget;
  char commandData[0x120 - 0xc];
  unsigned char ucFlags0;
  unsigned char ucFlags1; // 0x121: bit 3 = the hit-frame flag, bit 4 = keeps the calculate flag
  unsigned char ucFlags2; // 0x122: bit 2 = synced animation
};
class NiAVObject : public NiRefObject {
public:
  char sceneData[0x90];
  NiPoint3 worldTranslate; // 0xa0
};

// The indirect call takes the reference and a first-person flag through slot 0x458.
struct RefSlots {
  char pad0[0x458];
  NiAVObject *(*Get3D)(TESObjectREFR *self, bool abFirstPerson);
};

class ImageSpaceModifierInstanceForm {
public:
  char pad[0x18];
  NiPointer<NiAVObject> spTarget; // 0x18
  void SetTarget(NiAVObject *apTarget) { spTarget = apTarget; }
};


class BGSCameraShot {
public:
  bool IsFirstPerson() const {
    unsigned int uiFlags = flags;
    return (uiFlags >> 3) & 1;
  }
  char shotHeader[0x60];
  int eCamAction; // 0x60
  char shotData[8];
  unsigned int flags; // 0x6c
  char timingData[8];
  float fTimeMultiplier; // 0x78
};

extern BGSEquipIndex BGSEquipIndex_DEFAULT;

class TESObjectWEAP {
public:
  struct InstanceData {
    virtual ~InstanceData();
    volatile long refCount;
    char pad[0x110 - 0xc];
    unsigned int flags;
  };
  char pad[0x2a8];
  unsigned int flags;
};
template <class T> class BGSObjectInstanceT {
public:
  T *pObject;
  typename T::InstanceData *pInstance;
  bool TestFlag(unsigned int auiBit) const {
    if (pInstance)
      return (pInstance->flags >> auiBit) & 1;
    return (pObject->flags >> auiBit) & 1;
  }
  ~BGSObjectInstanceT() {
    typename T::InstanceData *p = pInstance;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
};
// The call takes the player in rcx and the returned instance in rdx.
class PlayerCharacter : public Actor {
public:
  BGSObjectInstanceT<TESObjectWEAP> Actor_GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
};

typedef BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> VATSCommandPtr;

class BGSCameraPath : public TESForm {
public:
  char pathData[8];
  BSSimpleList<BGSCameraShot *> cameraShots;
  unsigned char flags;
};

extern void VATSCameraContext_SetCameraTimes(VATSCameraContext *self, const NiPointer<Actor> &aspVATSAttacker,
                          const NiPointer<TESObjectREFR> &aspVATSTarget,
                          const NiPointer<Projectile> &aspFirstProjectile,
                          VATSCommandPtr aspCommand); // SetCameraTimes
extern void VATSCameraContext_ClearContext(VATSCameraContext *self);   // ClearContext
extern bool BGSCameraShot_IsInitialized(const BGSCameraShot *self); // BGSCameraShot::IsInitialized
extern BGSCameraPath *BGSCameraPathManager_GetCameraPathToPlay(BGSCameraPathManager *self, TESObjectREFR *apActionRef,
                                    TESObjectREFR *apTargetRef, float &afMaxTime);
extern void BGSCameraShot_ResetPath(); // BGSCameraShot::ResetPath
// The attack state and action enums each occupy a 32-bit argument register.
extern void VATSCameraContext_UpdateCurrentCameraAction(VATSCameraContext *self, const VATSCommand &arCommand, int aeAttackerState,
                          const NiPointer<Projectile> &aspFirstProjectile,
                          const NiPointer<Projectile> &aspLastProjectile); // UpdateCurrentCameraAction
extern bool ActionPoints_IsMeleeAttackAction(int aeAction);                                   // ActionPoints::IsMeleeAttackAction
extern bool GetTimeUntilImpactFrameSec(const NiPointer<Actor> &arVATSAttacker, const NiPointer<TESObjectREFR> &arVATSTarget,
                          float &arHitFrameSec, bool abSyncedAnim,
                          bool abAutomaticMelee); // GetTimeUntilImpactFrameSec
extern void PlayerCamera_Force1stPerson(PlayerCamera *self);    // PlayerCamera::Force1stPerson
extern const BSFixedString &InterfaceStrings_QScopeMenu();      // InterfaceStrings::QScopeMenu
// The message type is passed as a 32-bit enum in edx.
extern void BSUIMessageData_SendUIMessage(const BSFixedString &arMenuName, int aeType, unsigned int auiData); // SendUIMessage
extern void TaskQueueInterface_QueueCullPlayerGeometry(TaskQueueInterface *self, bool abFirstPerson, bool abCull); // QueueCullPlayerGeometry
extern void BGSCameraShot_FreeCamera(BGSCameraShot *self);                                       // BGSCameraShot::FreeCamera
extern void PlayerCamera_ForceVATSMode(PlayerCamera *self); // PlayerCamera::ForceVATSMode
extern void VATSCameraContext_InitializeCamera(VATSCameraContext *self, const VATSCommand &arCommand,
                          const NiPointer<Actor> &aspVATSAttacker, const NiPointer<TESObjectREFR> &aspVATSTarget,
                          const NiPointer<Projectile> &aspFirstProjectile,
                          const NiPointer<Projectile> &aspLastProjectile);                // InitializeCamera
extern bool PlayerCamera_GetCameraPosition(PlayerCamera *self, NiPoint3 &arPosition, bool abAddPlayerPos); // GetCameraPosition
extern NiAVObject *BGSCameraShot_GetTargetNode(const BGSCameraShot *self); // BGSCameraShot::GetTargetNode
extern void BGSCameraShot_SetEnableFOVChange(bool abEnable);                    // SetEnableFOVChange
extern void BGSCameraShot_Update(BGSCameraShot *self, float afTime, NiPoint3 amidGroundPoint); // BGSCameraShot::Update
extern void UIUtils_PlayMenuSound_char(const char *apSoundNameA);                                    // UIUtils::PlayMenuSound
// The camera receives a pointer to a three-component point in rdx instead of three scalar angles.
extern void PlayerCamera_SetSpecialCameraPosition(PlayerCamera *self, const NiPoint3 &arRotation);
extern void BSTimer_SetGlobalTimeMultiplier(BSTimer *self, float afMult, bool abNow); // BSTimer::SetGlobalTimeMultiplier

extern SettingT<GameSettingCollection> fVATSCommandIntroTime;
extern SettingT<GameSettingCollection> fVATSCameraCutAwayDistance;
extern SettingT<GameSettingCollection> fVATSCameraDollyMin;
extern SettingT<GameSettingCollection> fVATSCamTransRBStrengthCap;

extern float appTimer_fRealTimeDelta;
extern NiPoint3 NiPoint3_INFINITY_POINT3;
extern BGSCameraPathManager *pCameraPathManager;
extern PlayerCharacter *pPlayer_2;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern TaskQueueInterface *TaskQueueInterface_pInstance;
extern BSTimer appTimer;

class VATSCameraContext {
public:
  void UpdateCamera(const VATSCommandPtr &aspCurrentCommand, const NiPointer<Actor> &aspVATSAttacker,
                    const NiPointer<TESObjectREFR> &aspVATSTarget, float afCurrentCommandTime,
                    float afPlaybackTime, const NiPointer<Projectile> &aspFirstProjectile,
                    const NiPointer<Projectile> &aspLastProjectile, BGSCameraPath *apNewPath);

  BGSCameraPath *pForceCameraPath;                        // 0x0
  BGSCameraPath *pCameraPath;                             // 0x8
  BSSimpleList<BGSCameraShot *> *pCameraList;             // 0x10
  BGSCameraShot *pCamera;                                 // 0x18
  ImageSpaceModifierInstanceForm *pImagespaceMod;         // 0x20
  ImageSpaceModifierInstanceRB *pTransitionImagespaceMod; // 0x28
  int eCameraAction;                                      // 0x30
  char alignment[4];
  VATSCommandPtr spCameraCommand;   // 0x38
  VATSCommandPtr spPreviousCommand; // 0x40
  float fCameraTimer;               // 0x48
  float fCameraMinTimer;            // 0x4c
  float fDynamicCamCutTime;         // 0x50
  float fDynamicCamShotTimer;       // 0x54
  float fDynamicCamActionTime;      // 0x58
  float fDynamicCamIntroTime;       // 0x5c
  float fDynamicCamOutroTime;       // 0x60
  float fNextHitFrameSec;           // 0x64
  bool bAdvanceCameraShot;          // 0x68
  bool bHasFollowCamera;            // 0x69
  bool bHasHitCamera;               // 0x6a
  bool bDynamicCameraTimes;         // 0x6b
  bool bCalculateHitFrame;          // 0x6c
  bool bForce1stPerson;             // 0x6d
  bool bCameraPathFinished;         // 0x6e
  char pad6f;
  NiPoint3 DollyStartingPos;  // 0x70
  float fDollyStartTime;      // 0x7c
  float fDollyPercentage;     // 0x80
  float fDollyTime;           // 0x84
  bool bDollyToNewPos;        // 0x88
  bool bPlayCameraZoomSounds; // 0x89
};

// src: PC_PDB_2019 0x140fedea0
void VATSCameraContext::UpdateCamera(const VATSCommandPtr &aspCurrentCommand,
                                     const NiPointer<Actor> &aspVATSAttacker,
                                     const NiPointer<TESObjectREFR> &aspVATSTarget, float afCurrentCommandTime,
                                     float afPlaybackTime, const NiPointer<Projectile> &aspFirstProjectile,
                                     const NiPointer<Projectile> &aspLastProjectile, BGSCameraPath *apNewPath) {
  if (spCameraCommand.pPtr != aspCurrentCommand.pPtr) {
    spPreviousCommand = spCameraCommand;
    spCameraCommand = aspCurrentCommand;
    if (spPreviousCommand.pPtr && (spPreviousCommand.pPtr->eAction == 0xb || spPreviousCommand.pPtr->eAction == 5))
      VATSCameraContext_SetCameraTimes(this, aspVATSAttacker, aspVATSTarget, aspFirstProjectile, aspCurrentCommand);
    else
      VATSCameraContext_ClearContext(this);
  }

  if (pCamera && BGSCameraShot_IsInitialized(pCamera) && afCurrentCommandTime > fVATSCommandIntroTime.Float() &&
      aspCurrentCommand.pPtr->eAction != ActionPoints::ACTION_SIGHTED_ENTER && aspCurrentCommand.pPtr->eAction != ActionPoints::ACTION_RELOAD) {
    float fMin = fCameraMinTimer - appTimer_fRealTimeDelta;
    if (fMin < 0.0f)
      fMin = 0.0f;
    fCameraMinTimer = fMin;
    float fTimer = fCameraTimer - appTimer_fRealTimeDelta;
    if (fTimer < 0.0f)
      fTimer = 0.0f;
    fCameraTimer = fTimer;
    fDynamicCamShotTimer = appTimer_fRealTimeDelta + fDynamicCamShotTimer;
  }

  if (!pCameraList || apNewPath) {
    if (apNewPath)
      pCameraPath = apNewPath;
    else {
      float fcameraPathMaxTime = 0.0f;
      pCameraPath = pForceCameraPath ? pForceCameraPath
                                     : BGSCameraPathManager_GetCameraPathToPlay(pCameraPathManager, aspVATSAttacker,
                                                     aspVATSTarget, fcameraPathMaxTime);
    }
    BGSCameraShot_ResetPath();
    pCameraList = pCameraPath ? &pCameraPath->cameraShots : 0;
    bCameraPathFinished = false;
    if (pCameraPath)
      bDynamicCameraTimes = (pCameraPath->flags >> 2) & 1;
    for (BSSimpleList<BGSCameraShot *> *pNode = pCameraList; pNode && pNode->m_item; pNode = pNode->m_pkNext) {
      bHasFollowCamera = bHasFollowCamera || pNode->m_item->eCamAction == 1;
      bHasHitCamera = bHasHitCamera || pNode->m_item->eCamAction == 2;
    }
    bAdvanceCameraShot = true;
  }

  VATSCameraContext_UpdateCurrentCameraAction(this, *aspCurrentCommand.pPtr, aspVATSAttacker->nMeleeAttackState, aspFirstProjectile,
                aspLastProjectile);

  BGSObjectInstanceT<TESObjectWEAP> weapon = pPlayer_2->Actor_GetCurrentWeapon(BGSEquipIndex_DEFAULT);

  if (pCamera && ActionPoints_IsMeleeAttackAction(spCameraCommand.pPtr->eAction)) {
    if (pCamera->eCamAction == 0 && (spCameraCommand.pPtr->ucFlags1 & 8) && !(fDynamicCamCutTime < 0.0f))
      fDynamicCamCutTime = -1.0f;
    if (bCalculateHitFrame) {
      bCalculateHitFrame = false;
      bool bAutomaticMelee = weapon.pObject && weapon.TestFlag(15);
      GetTimeUntilImpactFrameSec(aspVATSAttacker, aspVATSTarget, fNextHitFrameSec, (spCameraCommand.pPtr->ucFlags2 >> 2) & 1,
                    bAutomaticMelee);
      VATSCameraContext_SetCameraTimes(this, aspVATSAttacker, aspVATSTarget, aspFirstProjectile, spCameraCommand);
    }
  }

  if (pCamera) {
    if (bDynamicCameraTimes)
      bAdvanceCameraShot =
          bAdvanceCameraShot || (fDynamicCamCutTime >= 0.0f && fDynamicCamCutTime < fDynamicCamShotTimer);
    else
      bAdvanceCameraShot = bAdvanceCameraShot ||
                           (fCameraMinTimer <= 0.0f && eCameraAction > pCamera->eCamAction) ||
                           fCameraTimer <= 0.0f;
  }

  bool bScope = weapon.pObject && weapon.TestFlag(21);

  while (bAdvanceCameraShot) {
    BGSCameraShot *pOld = pCamera;
    BSSimpleList<BGSCameraShot *> *pNode = pCameraList;
    bAdvanceCameraShot = false;
    if (pOld) {
      while (pNode) {
        if (pNode->m_item == pOld) {
          pNode = pNode->m_pkNext;
          break;
        }
        pNode = pNode->m_pkNext;
      }
    }
    BGSCameraShot *pNext = pNode ? pNode->m_item : 0;
    if (pNext) {
      if (pOld)
        BGSCameraShot_FreeCamera(pOld);
      fDynamicCamCutTime = -1.0f;
      pCamera = pNext;
      fCameraTimer = 0.0f;
      fCameraMinTimer = 0.0f;
      fDynamicCamShotTimer = 0.0f;
      fDynamicCamActionTime = 0.0f;
      fDynamicCamIntroTime = 0.0f;
      fDynamicCamOutroTime = 0.0f;
    }
    bCameraPathFinished = pNext == 0;
    if (!bCameraPathFinished) {
      VATSCameraContext_SetCameraTimes(this, aspVATSAttacker, aspVATSTarget, aspFirstProjectile, aspCurrentCommand);
      if (pCamera && (pCamera->IsFirstPerson() || bForce1stPerson)) {
        PlayerCamera_Force1stPerson(BSTSingletonSDMBase_pinstanceS_PlayerCamera);
        if (bScope) {
          BSUIMessageData_SendUIMessage(InterfaceStrings_QScopeMenu(), UIMT_SHOW, 2);
          TaskQueueInterface_QueueCullPlayerGeometry(TaskQueueInterface_pInstance, true, true);
        }
      } else {
        PlayerCamera_ForceVATSMode(BSTSingletonSDMBase_pinstanceS_PlayerCamera);
        if (bScope)
          BSUIMessageData_SendUIMessage(InterfaceStrings_QScopeMenu(), UIMT_HIDE, 3);
      }
      if (pCamera && !BGSCameraShot_IsInitialized(pCamera)) {
        VATSCameraContext_InitializeCamera(this, *aspCurrentCommand.pPtr, aspVATSAttacker, aspVATSTarget, aspFirstProjectile,
                      aspLastProjectile);
        if (!BGSCameraShot_IsInitialized(pCamera))
          bAdvanceCameraShot = true;
      }
    }
  }

  if (pCamera) {
    if (BGSCameraShot_IsInitialized(pCamera)) {
      if (bDollyToNewPos && fDollyStartTime < 0.0f) {
        fDollyStartTime = afPlaybackTime;
        PlayerCamera_GetCameraPosition(BSTSingletonSDMBase_pinstanceS_PlayerCamera, DollyStartingPos, true);
      }
      NiPoint3 cameraPos;
      PlayerCamera_GetCameraPosition(BSTSingletonSDMBase_pinstanceS_PlayerCamera, cameraPos, true);
      NiPointer<NiAVObject> spTarget(BGSCameraShot_GetTargetNode(pCamera));
      if (spTarget) {
        if (!((spTarget->worldTranslate - cameraPos).Length() > fVATSCameraCutAwayDistance.Float()) &&
            aspCurrentCommand.pPtr->eAction != ActionPoints::ACTION_PLAYER_VATS_DEATH && pCamera->eCamAction != 1) {
          BGSCameraShot_SetEnableFOVChange(false);
          PlayerCamera_Force1stPerson(BSTSingletonSDMBase_pinstanceS_PlayerCamera);
          NiPointer<TESObjectREFR> spcommandTarget;
          BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(spCameraCommand.pPtr->hTarget, spcommandTarget);
          TESObjectREFR *pTarget = spcommandTarget;
          if (pImagespaceMod && pTarget) {
            NiAVObject *p3D = (*reinterpret_cast<RefSlots **>(pTarget))->Get3D(pTarget, false);
            pImagespaceMod->SetTarget(p3D);
          }
          if (bScope) {
            unsigned int uiGunState = pPlayer_2->nGunState;
            // Only states 6 and 8 display the scope.
            if (((uiGunState - 6u) & ~2u) == 0) {
              BSUIMessageData_SendUIMessage(InterfaceStrings_QScopeMenu(), UIMT_SHOW, 2);
              TaskQueueInterface_QueueCullPlayerGeometry(TaskQueueInterface_pInstance, true, true);
            }
          }
        }
      }
      BGSCameraShot_Update(pCamera, afPlaybackTime, NiPoint3_INFINITY_POINT3);
      if (bDollyToNewPos && fDollyTime > 0.0f) {
        NiPoint3 diff = cameraPos - DollyStartingPos;
        if (diff.Length() > fVATSCameraDollyMin.Float() && eCameraAction != 0) {
          if (fDollyPercentage == 0.0f && !bPlayCameraZoomSounds)
            UIUtils_PlayMenuSound_char("UIVATSCameraIn");
          fDollyPercentage = (afPlaybackTime - fDollyStartTime) / fDollyTime;
          if (fDollyPercentage < 1.0f) {
            NiPoint3 newPos = diff * fDollyPercentage + DollyStartingPos;
            PlayerCamera_SetSpecialCameraPosition(BSTSingletonSDMBase_pinstanceS_PlayerCamera, newPos);
          } else
            bDollyToNewPos = false;
        } else
          bDollyToNewPos = false;
      }
      if (bDollyToNewPos)
        BSTimer_SetGlobalTimeMultiplier(&appTimer, 0.001f, false);
      else
        BSTimer_SetGlobalTimeMultiplier(&appTimer, pCamera->fTimeMultiplier, false);
      if (pTransitionImagespaceMod) {
        // Mirror the normalized playback time about the midpoint of the transition.
        afPlaybackTime = fDollyPercentage;
        if (afPlaybackTime > 0.5f)
          afPlaybackTime = 1.0f - afPlaybackTime;
        pTransitionImagespaceMod->fStrength = fVATSCamTransRBStrengthCap.Float() * afPlaybackTime;
      }
    } else
      BSTimer_SetGlobalTimeMultiplier(&appTimer, 1.0f, false);
  }

  if (!pCamera && !(aspCurrentCommand.pPtr->ucFlags1 & 0x10))
    aspCurrentCommand.pPtr->ucFlags0 = 0;
}
}   // namespace ns_VATSCameraContext_UpdateCamera
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
