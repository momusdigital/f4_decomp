// Functions of game/ai/combat/VATS in the original source (src: PDB 1.10.155).
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <cstdint>
#include "Setting.h"
#include "BSPointerHandle.h"
#include "NiPoint3A.h"
#include "NiRefObject.h"
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include <stdint.h>
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <new>
#include <atomic>
#include "BSSimpleList.h"
#include <xmmintrin.h>
#include "shared/BSTArrayIterator.h"
#include "shared/Form.h"
#include "shared/HandleEntry.h"
#include "shared/HandleOwner.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/RefObj.h"
#include "NiPointer.h"
#include "shared/RefCounted.h"
#include "NiAVObject.h"
#include "IAnimationGraphManagerHolder.h"
#include "shared/FindTriangleForLocationFilter.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/ArrayEqualFunctor.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTEventSource.h"
#include "shared/BGSEquipIndex.h"
#include "shared/TESObjectWEAP.h"
#include "fields/VATS.h"
#include "types/BGSCameraPath.h"
#include "types/BGSCameraShot.h"
#include "types/ImageSpaceModifierInstanceForm.h"
#include "types/ImageSpaceModifierInstanceRB.h"
#include "types/VATSCameraContext.h"
#include "types/BSLight.h"
#include "types/Projectile.h"
#include "types/WeaponFiredEvent.h"
#include "types/ProjectileBeginUpdateEvent.h"
#include "types/TESHitEvent.h"
#include "types/TESDeathEvent.h"
#include "types/bhkNPCollisionObject.h"
#include "types/BGSAttackData.h"
#include "types/BSPathingCell.h"
#include "types/BSNavmesh.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "enums/BSContainer.h"
#include "enums/DETECTION_PRIORITY.h"
#include "types/ActionPoints.h"
#include "types/TBO_InstanceData.h"
#include "types/BSPathingRequest.h"

// @f4 0x140fdf760  bsmain/BSQueuedResourceCollection.h:216
namespace ns_VATS_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool VATS_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_VATS_lambda_3917b636_operator_call

// @f4 0x140fdf7b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VATS_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool VATS_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_VATS_lambda_4b841932_operator_call

// @f4 0x140fdf800  game/ai/combat/VATS.cpp:3085
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_VATSCommand_ctor {
// VATSCommand::VATSCommand() — the default constructor of the VATS command record.
// src: PC_PDB_2019 0x140fdf800 (function name, declaration, class layouts and member names)

#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

class bhkNPCollisionObject;
class SpellItem;
class TESAmmo;
template <class T> class NiPointer;

// src: PC_PDB_2019 enumeration ActionPoints::Action; ACTION_COUNT is the value the constructor stores
namespace ActionPoints
{
    enum Action
    {
        ACTION_ATTACK_UNARMED = 0,
        ACTION_ATTACK_ONE_HAND_MELEE = 1,
        ACTION_ATTACK_TWO_HAND_MELEE = 2,
        ACTION_ATTACK_MAGIC = 3,
        ACTION_ATTACK_RANGED = 4,
        ACTION_RELOAD = 5,
        ACTION_SWITCH_WEAPON = 6,
        ACTION_TOGGLE_WEAPON_DRAWN = 7,
        ACTION_HEAL = 8,
        ACTION_PLAYER_VATS_DEATH = 9,
        ACTION_PLAYER_DIALOGUE = 10,
        ACTION_SIGHTED_ENTER = 11,
        ACTION_COUNT = 12
    };
}

// src: PC_PDB_2019 enumeration BGSBodyPartDefs::LIMB_ENUM; LIMB_NONE is the value the constructor stores
namespace BGSBodyPartDefs
{
    enum LIMB_ENUM
    {
        LIMB_NONE = -1,
        LIMB_BEGIN = 0,
        LIMB_TORSO = 0,
        LIMB_HEAD_1 = 1,
        LIMB_EYE_1 = 2,
        LIMB_LOOKAT_1 = 3,
        LIMB_FLY_GRAB = 4,
        LIMB_HEAD_2 = 5,
        LIMB_LEFT_ARM_1 = 6,
        LIMB_LEFT_ARM_2 = 7,
        LIMB_RIGHT_ARM_1 = 8,
        LIMB_RIGHT_ARM_2 = 9,
        LIMB_LEFT_LEG_1 = 10,
        LIMB_LEFT_LEG_2 = 11,
        LIMB_LEFT_LEG_3 = 12,
        LIMB_RIGHT_LEG_1 = 13,
        LIMB_RIGHT_LEG_2 = 14,
        LIMB_RIGHT_LEG_3 = 15,
        LIMB_BRAIN = 0x10,
        LIMB_WEAPON = 0x11,
        LIMB_ROOT = 0x12,
        LIMB_COM = 0x13,
        LIMB_PELVIS = 0x14,
        LIMB_CAMERA = 0x15,
        LIMB_OFFSET_ROOT = 0x16,
        LIMB_LEFT_FOOT = 0x17,
        LIMB_RIGHT_FOOT = 0x18,
        LIMB_FACE_TARGET_SOURCE = 0x19,
        LIMB_COUNT = 0x1a
    };
}

// src: PC_PDB_2019 class layouts with the 1.10.155 names (the no-argument constructor zeroes the count; the
// other special members; the size, 0x4)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    ~BSIntrusiveRefCounted() {}
    BSIntrusiveRefCounted(const BSIntrusiveRefCounted&);
    BSIntrusiveRefCounted& operator=(const BSIntrusiveRefCounted&);

    unsigned int uiRefCount;   // 0x0
};

// src: PC_PDB_2019 class layouts with the 1.10.155 names (the no-argument constructor clears the pointer; the
// other special members; the size, 0x8)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {}
    NiPointer(const NiPointer<T>& arPtr);
    NiPointer<T>& operator=(const NiPointer<T>& arPtr);

    T* m_pObject;   // 0x0
};

// src: PC_PDB_2019 class layouts with the 1.10.155 names (the members at their offsets; the size, 0x40)
struct __declspec(align(16)) DamageImpactData
{
    NiPoint3A kLocation;   // 0x0
    NiPoint3A kNormal;   // 0x10
    NiPoint3A kVelocity;   // 0x20
    NiPointer<bhkNPCollisionObject> spColObj;   // 0x30
    void* unk38;   // 0x38
};

// src: PC_PDB_2019 class layouts with the 1.10.155 names (the special members; the members at their offsets,
// pointer-size members of a class type held as plain pointers; the size, 0xe0)
class TBO_InstanceData;
class __declspec(align(16)) HitData
{
public:
    HitData();
    HitData(const HitData& arThat);
    HitData& operator=(const HitData& arThat);
    ~HitData();

    static bool bPredictingBaseDamage;

    DamageImpactData ImpactData;   // 0x0
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hAggressor;   // 0x40
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hTarget;   // 0x44
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSourceRef;   // 0x48
    unsigned int unk4c;   // 0x4c
    BGSAttackData* spAttackData;   // 0x50
    TESForm* pObject;   // 0x58
    TBO_InstanceData* spInstanceData;   // 0x60
    SpellItem* pCriticalEffect;   // 0x68
    SpellItem* pHitEffect;   // 0x70
    VATSCommand* spVATSCommand;   // 0x78
    const TESAmmo* pAmmo;   // 0x80
    void* pDamageTypesA;   // 0x88
    float fHealthDamage;   // 0x90
    float fTotalDamage;   // 0x94
    float fPhysicalDamage;   // 0x98
    float fTargetedLimbDamage;   // 0x9c
    float fPercentBlocked;   // 0xa0
    float fResistedPhysicalDamage;   // 0xa4
    float fResistedTypedDamage;   // 0xa8
    int eStagger;   // 0xac
    float fSneakAttackBonus;   // 0xb0
    float fBonusHealthDamageMult;   // 0xb4
    float fPushBack;   // 0xb8
    float fReflectedDamage;   // 0xbc
    float fCriticalDamageMult;   // 0xc0
    unsigned int uiFlags;   // 0xc4
    unsigned int EquipIndex;   // 0xc8
    unsigned int uiMaterial;   // 0xcc
    int eDamageLimb;   // 0xd0
    unsigned int unkD4;   // 0xd4
    unsigned int unkD8;   // 0xd8
    unsigned int unkDC;   // 0xdc
};

// src: PC_PDB_2019 class layouts with the 1.10.155 names (base, the special members, the members at their offsets,
// the size, 0x130)
class VATSCommand : public BSIntrusiveRefCounted
{
public:
    VATSCommand();
    VATSCommand(const VATSCommand& arCommand);
    ~VATSCommand();

    ActionPoints::Action eAction;   // 0x4
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;   // 0x8
    BGSBodyPartDefs::LIMB_ENUM eLimb;   // 0xc
    NiPointer<NiAVObject> spAimAtObj;   // 0x10
    HitData hitData;   // 0x20
    SpellItem* pMeleeImpactEffect;   // 0x100
    float fActionPointCost;   // 0x108
    float fMinActionTime;   // 0x10c
    float fActionExecuteDelay;   // 0x110
    float fFakeShotFrequency;   // 0x114
    float fDamageMult;   // 0x118
    unsigned int uiLoadedAmmoCount;   // 0x11c
    unsigned char ucFireShots;   // 0x120
    bool bStranger : 1;   // 0x121
    bool bParalyzingPalm : 1;
    bool bLeftHandCast : 1;
    bool bExecuteAction : 1;
    bool bActionExecuteSuccess : 1;
    bool bNextShotCausesCritical : 1;
    bool bSpendCriticalCharge : 1;
    bool bAttackChanceHit : 1;
    bool bShotFired : 1;   // 0x122
    bool bCriticalAttack : 1;
    bool bSyncedAnim : 1;
    bool bAttemptChain : 1;
    bool bAllowWarp : 1;
    bool bMeleeSneakAttack : 1;
};

static_assert(sizeof(DamageImpactData) == 0x40, "DamageImpactData layout");
static_assert(sizeof(HitData) == 0xe0, "HitData layout");
static_assert(sizeof(VATSCommand) == 0x130, "VATSCommand layout");

// src: PC_PDB_2019 0x140fdf800
VATSCommand::VATSCommand()
{
    bStranger = false;
    bParalyzingPalm = false;
    bLeftHandCast = false;
    bExecuteAction = false;
    bActionExecuteSuccess = false;
    eAction = ActionPoints::ACTION_COUNT;
    // Q14: the target handle is cleared through memset so that the store stands on its own: written as a plain
    // member store the compiler would carry the flag assignments above over it and fold them with ucFireShots
    // into one word store
    memset(&hTarget, 0, sizeof(hTarget));
    bNextShotCausesCritical = false;
    bSpendCriticalCharge = false;
    bAttackChanceHit = true;
    fActionPointCost = 0.0f;
    fMinActionTime = 0.0f;
    bShotFired = false;
    bCriticalAttack = false;
    bSyncedAnim = false;
    bAttemptChain = true;
    bAllowWarp = false;
    bMeleeSneakAttack = false;
    fActionExecuteDelay = 0.0f;
    fFakeShotFrequency = 0.0f;
    fDamageMult = 1.0f;
    uiLoadedAmmoCount = 0;
    ucFireShots = 0;
    eLimb = BGSBodyPartDefs::LIMB_NONE;
    pMeleeImpactEffect = 0;
}
}   // namespace ns_VATSCommand_ctor
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")

// @f4 0x140fdf8a0  game/ai/combat/VATS.cpp:3119
namespace ns_VATSCommand_ctor_2 {
struct RefObj_fdf8a0 {
    void* vtbl;
    long refCount;
};

template <class T>
struct NiPointer {
    T* m_pObject;

    NiPointer(const NiPointer& rhs) : m_pObject(rhs.m_pObject) {
        T* p = rhs.m_pObject;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        m_pObject = p;
    }
};

extern "C" void HitData_ctor_2(void* dst, const void* src);

struct HitData {
    uint8_t uiRefCount[0xE0];
    HitData(const HitData& rhs) {
        HitData_ctor_2(this, &rhs);
    }
};

class VATSCommand {
public:
    uint32_t uiRefCount;
    uint32_t eAction;
    uint32_t hTarget_iBits;
    uint32_t eLimb;
    NiPointer<RefObj_fdf8a0> unk10;
    uint64_t unk18;
    HitData unk20;
    uint64_t pMeleeImpactEffect;
    uint32_t fActionPointCost;
    uint32_t fMinActionTime;
    uint32_t fActionExecuteDelay;
    uint32_t fFakeShotFrequency;
    uint32_t fDamageMult;
    uint32_t uiLoadedAmmoCount;
    uint8_t ucFireShots;
    uint8_t b0 : 1;
    uint8_t b1 : 1;
    uint8_t b2 : 1;
    uint8_t b3 : 1;
    uint8_t b4 : 1;
    uint8_t b5 : 1;
    uint8_t b6 : 1;
    uint8_t b7 : 1;
    uint8_t c0 : 1;
    uint8_t c1 : 1;
    uint8_t c2 : 1;
    uint8_t c3 : 1;
    uint8_t c4 : 1;
    uint8_t c5 : 1;

    VATSCommand(const VATSCommand& rhs);
};

VATSCommand::VATSCommand(const VATSCommand& arCommand)
    : uiRefCount(0)
    , eAction(arCommand.eAction)
    , hTarget_iBits(arCommand.hTarget_iBits)
    , eLimb(arCommand.eLimb)
    , unk10(arCommand.unk10)
    , unk20(arCommand.unk20)
    , pMeleeImpactEffect(arCommand.pMeleeImpactEffect)
    , fActionPointCost(arCommand.fActionPointCost)
    , fMinActionTime(arCommand.fMinActionTime)
    , fActionExecuteDelay(arCommand.fActionExecuteDelay)
    , fFakeShotFrequency(arCommand.fFakeShotFrequency)
    , fDamageMult(arCommand.fDamageMult)
    , uiLoadedAmmoCount(arCommand.uiLoadedAmmoCount)
    , ucFireShots(arCommand.ucFireShots)
    , b0(arCommand.b0)
    , b1(arCommand.b1)
    , b2(arCommand.b2)
    , b3(arCommand.b3)
    , b4(arCommand.b4)
    , b5(arCommand.b5)
    , b6(arCommand.b6)
    , b7(arCommand.b7)
    , c0(arCommand.c0)
    , c1(arCommand.c1)
    , c2(arCommand.c2)
    , c3(arCommand.c3)
    , c4(arCommand.c4)
    , c5(arCommand.c5) {
}
}   // namespace ns_VATSCommand_ctor_2

// @f4 0x140fdfa90  game/ai/combat/VATS.cpp:3124
namespace ns_VATSCommand_dtor {
extern "C" void HitData_dtor(void* self);


struct VATSCommand {
    uint64_t unk00;
    uint64_t unk08;
    RefCounted* spAimAtObj;
    uint64_t unk18;
    uint64_t unk20;
};

extern "C" void VATSCommand_dtor(VATSCommand* self)
{
    HitData_dtor(reinterpret_cast<uint8_t*>(self) + 0x20);
    RefCounted* ref = self->spAimAtObj;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            void** vtable = *reinterpret_cast<void***>(ref);
            reinterpret_cast<void(*)(RefCounted*)>(vtable[1])(ref);
        }
    }
}
}   // namespace ns_VATSCommand_dtor

// @f4 0x140fdfb40  game/ai/combat/VATS.cpp:1618
namespace ns_VATS_ctor {
class VATS;
extern VATS *BSTSingletonSDMBase_pinstanceS_VATS;
template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits {
  typedef T Value;
};
template <class Traits>
struct BSTSingletonSDMBase : Traits, BSTSingletonSDMOpStaticBuffer<typename Traits::Value> {};
template <class T, class Buffer>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Buffer> > {
  BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_VATS = static_cast<T *>(this); }
};
class WeaponFiredEvent;
class ProjectileBeginUpdateEvent;
class TESHitEvent;
struct TESDeathEvent;
class Projectile;
class TESIdleForm;
class TESObjectREFR;
class VATSCameraContext;
extern VATSCameraContext VATSUtils_CameraContext;

class MemoryManager {
public:
  void *Allocate(unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();
};
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class VATSCommand {
public:
  VATSCommand() throw();
  static void *operator new(unsigned __int64 aSize) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer)->Allocate(aSize, 0, false);
  }
  long uiRefCount;
  char commandData[0x130 - 4];
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  BSTSmartPointer(T *apPointer) throw() : pPointer(apPointer) {
    if (pPointer)
      _InterlockedIncrement(&pPointer->uiRefCount);
  }
  T *pPointer;
};
template <class T> class NiPointer {
public:
  NiPointer() throw() : pObject(0) {}
  T *pObject;
};

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *self) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *self) throw();
template <class T> class BSTArray {
public:
  BSTArray() throw() {
    BSTArrayHeapAllocator_ctor(&block);
    BSTArrayBase_ctor(&count);
  }
  BSTArrayHeapAllocator block;
  BSTArrayBase count;
};

struct SpinLockMember {
  volatile BSSpinLock lock;
  SpinLockMember() {
    lock.owningThread = 0;
    lock.lockCount = 0;
  }
};

namespace SettingHandlerMap {
void InstallSettingHandler(Setting *pSetting, void (*apFn)(const Setting &)) throw();
}
extern SettingT<INISettingCollection> bVATSCriticalDeathPlayback;
extern void VATSUtils_OnINIChange(const Setting &arSetting);

class VATS : public BSTSingletonSDM<VATS, BSTSingletonSDMOpStaticBuffer<VATS> >,
             public BSTEventSink<WeaponFiredEvent>,
             public BSTEventSink<ProjectileBeginUpdateEvent>,
             public BSTEventSink<TESHitEvent>,
             public BSTEventSink<TESDeathEvent> {
public:
  enum VATS_MODE_ENUM { VATS_MODE_NONE = 0 };
  VATS();
  virtual ~VATS();
  virtual unsigned ProcessEvent(const WeaponFiredEvent &aEvent, BSTEventSource<WeaponFiredEvent> *apSource);
  virtual unsigned ProcessEvent(const ProjectileBeginUpdateEvent &aEvent,
                                BSTEventSource<ProjectileBeginUpdateEvent> *apSource);
  virtual unsigned ProcessEvent(const TESHitEvent &aEvent, BSTEventSource<TESHitEvent> *apSource);
  virtual unsigned ProcessEvent(const TESDeathEvent &aEvent, BSTEventSource<TESDeathEvent> *apSource);

  BSTArray<BSTSmartPointer<VATSCommand> > CommandsA;
  VATS_MODE_ENUM eMode;
  VATSCameraContext &rCameraContext;
  float fCastingAfterKillDelay;
  NiPointer<Projectile> spFirstProjectile;
  NiPointer<Projectile> spLastProjectile;
  float fFakeShotCounter;
  TESIdleForm *pMeleeAttack;
  NiPointer<BSLight> spVATSLight;
  int iKillCount;
  float fMagicTimeSlowdown;
  float fPlayerMagicTimeSlowdown;
  NiPointer<TESObjectREFR> spVATSTarget;
  NiPointer<Actor> spVATSAttacker;
  NiPointer<Actor> spStranger;
  NiPointer<Projectile> spPredictionProjectile;
  BSTSmartPointer<VATSCommand> spReloadCommand;
  BSTSmartPointer<VATSCommand> spSightedCommand;
  float fVATSPlaybackTimer;
  float fVATSCommandTimer;
  bool bProjectileNearTarget;
  bool bApplyCritical;
  bool bFirstAttackExecuted;
  bool bFirstAttackFired;
  bool bReadyForShutdown;
  bool bWantsStranger;
  SpinLockMember kSpinLock;
};

// src: PC_PDB_2019 0x140fdfb40
VATS::VATS()
    : eMode(VATS_MODE_NONE), rCameraContext(VATSUtils_CameraContext), fCastingAfterKillDelay(0), fFakeShotCounter(0),
      pMeleeAttack(0), iKillCount(0), fMagicTimeSlowdown(0), fPlayerMagicTimeSlowdown(0),
      spReloadCommand(new VATSCommand), spSightedCommand(new VATSCommand), fVATSPlaybackTimer(0),
      fVATSCommandTimer(0), bProjectileNearTarget(false), bApplyCritical(false), bFirstAttackExecuted(false),
      bFirstAttackFired(false), bReadyForShutdown(false), bWantsStranger(false) {
  SettingHandlerMap::InstallSettingHandler(&bVATSCriticalDeathPlayback, VATSUtils_OnINIChange);
}
}   // namespace ns_VATS_ctor

// @f4 0x140fdfd00  game/ai/combat/VATS.cpp:1624
namespace ns_VATS_dtor {
extern "C" {
extern const unsigned char BSTEventSink_WeaponFiredEvent_vftable[];
extern const unsigned char BSTEventSink_TESHitEvent_vftable[];
extern const unsigned char BSTEventSink_ProjectileBeginUpdateEvent_vftable[];
extern const unsigned char BSTEventSink_TESDeathEvent_vftable[];
extern const unsigned char VATS_vftable_WeaponFiredEvent[];
extern const unsigned char VATS_vftable_ProjectileBeginUpdateEvent[];
extern const unsigned char VATS_vftable_TESHitEvent[];
extern const unsigned char VATS_vftable_TESDeathEvent[];
extern unsigned char bVATSCriticalDeathPlayback_2[];
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_VATS;

void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(void* p);
void VATS_ClearCommandList(void* self);
void VATSCameraContext_ClearContext(void* ctx);
void BSTArray_DestructItems_VATSCommand(void* array, unsigned int start, unsigned int count);
void BSTArrayBase_dtor(void* p);
void BSTArrayHeapAllocator_Deallocate(void* p);
void BSTArrayHeapAllocator_dtor(void* p);
void SettingHandlerMap_UninstallSettingHandler(void* setting, void* callback);
void VATSUtils_OnINIChange();
}

struct HandleSubObject {
    void* vtable;            // +0
    volatile long refCount;  // +8
};

struct RefCountedObject {
    void* vtable;            // +0
    volatile long refCount;  // +8
};

class VATSCommand;
struct VATS {
    void* weaponFiredVtable;          // 0x00
    void* projectileBeginVtable;      // 0x08
    void* hitVtable;                  // 0x10
    void* deathVtable;                // 0x18
    char pad20[8];                    // 0x20
    void* CommandsA_pBuffer;               // 0x28
    unsigned int CommandsA_iAllocSize;    // 0x30
    char pad34[4];                    // 0x34
    unsigned int CommandsA_iSize;        // 0x38
    char pad3c[0x0c];                 // 0x3c
    void* rCameraContext;              // 0x48
    char pad50[8];                    // 0x50
    Projectile* spFirstProjectile;            // 0x58
    Projectile* spLastProjectile;             // 0x60
    char pad68[0x10];                 // 0x68
    BSLight* spVATSLight;                  // 0x78
    char pad80[0x10];                 // 0x80
    TESObjectREFR* spVATSTarget;                 // 0x90
    Actor* spVATSAttacker;               // 0x98
    Actor* spStranger;                   // 0xa0
    Projectile* spPredictionProjectile;       // 0xa8
    VATSCommand* spReloadCommand;              // 0xb0
    VATSCommand* spSightedCommand;             // 0xb8
};

// src: PC_PDB_2019 0x140fdfd00 - real name VATS::~VATS
void VATS_dtor(VATS* self)
{
    // Install this class's event-sink vtables.
    self->weaponFiredVtable = (void*)&VATS_vftable_WeaponFiredEvent;
    self->projectileBeginVtable = (void*)&VATS_vftable_ProjectileBeginUpdateEvent;
    self->hitVtable = (void*)&VATS_vftable_TESHitEvent;
    self->deathVtable = (void*)&VATS_vftable_TESDeathEvent;

    SettingHandlerMap_UninstallSettingHandler((void*)&bVATSCriticalDeathPlayback_2, (void*)&VATSUtils_OnINIChange);
    VATS_ClearCommandList(self);
    VATSCameraContext_ClearContext(self->rCameraContext);

    BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(self->spSightedCommand);
    BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(self->spReloadCommand);

    // Release the prediction projectile.
    if (self->spPredictionProjectile != nullptr)
    {
        HandleSubObject* ref = (HandleSubObject*)((char*)self->spPredictionProjectile + 0x20);
        uint32_t newRefCount = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
        if ((newRefCount & 0x3ff) == 0)
            ((void (**)(HandleSubObject*))ref->vtable)[1](ref);
    }

    // Release the stranger.
    if (self->spStranger != nullptr)
    {
        HandleSubObject* ref = (HandleSubObject*)((char*)self->spStranger + 0x20);
        uint32_t newRefCount = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
        if ((newRefCount & 0x3ff) == 0)
            ((void (**)(HandleSubObject*))ref->vtable)[1](ref);
    }

    // Release the attacker.
    if (self->spVATSAttacker != nullptr)
    {
        HandleSubObject* ref = (HandleSubObject*)((char*)self->spVATSAttacker + 0x20);
        uint32_t newRefCount = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
        if ((newRefCount & 0x3ff) == 0)
            ((void (**)(HandleSubObject*))ref->vtable)[1](ref);
    }

    // Release the target.
    if (self->spVATSTarget != nullptr)
    {
        HandleSubObject* ref = (HandleSubObject*)((char*)self->spVATSTarget + 0x20);
        uint32_t newRefCount = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
        if ((newRefCount & 0x3ff) == 0)
            ((void (**)(HandleSubObject*))ref->vtable)[1](ref);
    }

    // Release the VATS light.
    if (self->spVATSLight != nullptr)
    {
        RefCountedObject* light = (RefCountedObject*)self->spVATSLight;
        uint32_t newRefCount = _InterlockedDecrement(&light->refCount);
        if (newRefCount == 0)
            ((void (**)(RefCountedObject*))light->vtable)[1](light);
    }

    // Release the last projectile.
    if (self->spLastProjectile != nullptr)
    {
        HandleSubObject* ref = (HandleSubObject*)((char*)self->spLastProjectile + 0x20);
        uint32_t newRefCount = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
        if ((newRefCount & 0x3ff) == 0)
            ((void (**)(HandleSubObject*))ref->vtable)[1](ref);
    }

    // Release the first projectile.
    if (self->spFirstProjectile != nullptr)
    {
        HandleSubObject* ref = (HandleSubObject*)((char*)self->spFirstProjectile + 0x20);
        uint32_t newRefCount = _InterlockedExchangeAdd(&ref->refCount, -1) - 1;
        if ((newRefCount & 0x3ff) == 0)
            ((void (**)(HandleSubObject*))ref->vtable)[1](ref);
    }

    // Destroy the command array.
    if (self->CommandsA_pBuffer != nullptr)
    {
        BSTArray_DestructItems_VATSCommand(&self->CommandsA_pBuffer, 0, self->CommandsA_iSize);
        BSTArrayHeapAllocator_Deallocate(&self->CommandsA_pBuffer);
        self->CommandsA_iSize = 0;
    }
    BSTArrayBase_dtor(&self->CommandsA_iSize);
    BSTArrayHeapAllocator_dtor(&self->CommandsA_pBuffer);

    // Restore the base event-sink vtables.
    self->deathVtable = (void*)&BSTEventSink_TESDeathEvent_vftable;
    self->hitVtable = (void*)&BSTEventSink_TESHitEvent_vftable;
    self->projectileBeginVtable = (void*)&BSTEventSink_ProjectileBeginUpdateEvent_vftable;
    self->weaponFiredVtable = (void*)&BSTEventSink_WeaponFiredEvent_vftable;

    BSTSingletonSDMBase_pinstanceS_VATS = 0;
}
}   // namespace ns_VATS_dtor

// @f4 0x140fdfef0  game/ai/combat/VATS.cpp:3540
namespace ns_VATS_InitializeCommand {
extern void* pPlayer_2;
extern uint32_t BGSEquipIndex_DEFAULT;

class TBO_InstanceData
{
public:
    virtual void* Delete(uint32_t flags);
    long uiRefCount;      // 0x08
};

struct Form
{
    char pad00[0x2cf];
    char category;      // 0x2cf
};

struct Lookup
{
    Form* form;
    TBO_InstanceData* ref;

    ~Lookup() throw()
    {
        TBO_InstanceData* r = ref;
        if (r && _InterlockedDecrement(&r->uiRefCount) == 0)
            r->Delete(1);
    }
};

void Actor_GetCurrentWeapon(void* table, Lookup* out, uint32_t key) throw();
int MapCategoryToGroup(int category) throw();

struct VATSCommand
{
    char pad00[4];
    int eAction;              // 0x04
    uint32_t hTarget;            // 0x08
    char pad0c[0x114];
    uint8_t ucFireShots;       // 0x120
    uint8_t flags121;       // 0x121

    void VATS_InitializeCommand(const uint32_t* id, int category);
};

void VATSCommand::VATS_InitializeCommand(const uint32_t* ahTarget, int aeAction)
{
    Form* form;
    {
        Lookup lookup;
        Actor_GetCurrentWeapon(pPlayer_2, &lookup, BGSEquipIndex_DEFAULT);
        form = lookup.form;
    }
    if (aeAction == ActionPoints::ACTION_COUNT)
        aeAction = MapCategoryToGroup(form ? form->category : 12);
    eAction = aeAction;
    hTarget = *ahTarget;
    uint8_t* f = &flags121;
    *f &= 0xef;
    ucFireShots = 1;
}
}   // namespace ns_VATS_InitializeCommand

// @f4 0x140fe0300  game/ai/combat/VATS.cpp:4442
namespace ns_VATS_IsValidForCritical {
struct VATSCommand;
struct TESObjectREFR;
struct Object3;
struct NiRefObject;

struct VATSCommand
{
    uint8_t pad0[0x4];
    int eAction; // +0x4
    unsigned char m8; // +0x8
    uint8_t pad9[0x119];
    unsigned char m122; // +0x122
};

struct TESObjectREFR
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf50();
    virtual void vf51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf76();
    virtual void vf77();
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
    virtual void vf112();
    virtual void vf113();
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
    virtual void vf139();
    virtual void vf140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void vf161();
    virtual void vf162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual unsigned char IsDead(int);
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount; // +0x8
};


void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void*, void*);
unsigned char ActionPoints_IsAttackAction(int);

unsigned char VATS_IsValidForCritical(VATSCommand* apArg1)
{
    TESObjectREFR* tmp;
    void* value2;
    void* value;
    NiRefObject* sub;
    long result;
    tmp = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&apArg1->m8, &tmp);
    Object3* value3;
    unsigned char value4;
    if (tmp != 0)
    {
        value = tmp;
        if (!((((tmp->IsDead(0) == 0 && ActionPoints_IsAttackAction(apArg1->eAction) != 0) && (apArg1->m122 & 2) == 0) && (apArg1->m122 & 1) == 0) && (apArg1->m122 & 4) == 0))
        {
            value2 = value;
            goto L_64;
        }
        value3 = (Object3*)value;
        value4 = 1;
    }
    else
    {
        value2 = tmp;
        L_64: ;
        value3 = (Object3*)value2;
        value4 = 0;
    }
    if (value3 != 0)
    {
        sub = (NiRefObject*)&value3->m20;
        result = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result - 1) & 0x3ff) == 0)
        {
            sub->DeleteThis();
        }
    }
    return value4;
}
}   // namespace ns_VATS_IsValidForCritical

// @f4 0x140fe04d0  game/ai/combat/VATS.cpp:4478
namespace ns_VATS_SetupSightedCommand {
// src: PC_PDB_2019 0x140fe04d0

struct NiAVObject
{
	virtual void vf00(unsigned int flags);
	virtual void DeleteThis();
	long m_uiRefCount;  // 08
};

struct BSUntypedPointerHandle
{
	unsigned int value;
};

struct BSPointerHandle
{
	BSUntypedPointerHandle handle;
	BSPointerHandle(const BSPointerHandle& o) : handle(o.handle) {}
};

struct NiPointer
{
	NiAVObject* object;

	NiPointer& operator=(const NiPointer& o)
	{
		NiAVObject* old = object;
		NiAVObject* n = o.object;
		if (old != n) {
			if (n)
				_InterlockedIncrement(&n->m_uiRefCount);
			object = n;
			if (old) {
				if (_InterlockedDecrement(&old->m_uiRefCount) == 0)
					old->DeleteThis();
			}
		}
		return *this;
	}
};

struct VATSCommand
{
	unsigned int uiRefCount;
	unsigned int type;  // 04
	unsigned int target;  // 08
	unsigned int eLimb;
	NiPointer aim;  // 10
	unsigned int unk18;
	unsigned int unk1c;
	unsigned int hitData_ImpactData_kLocation_x;
	unsigned int hitData_ImpactData_kLocation_y;
	unsigned int hitData_ImpactData_kLocation_z;
	unsigned int unk2c;
	unsigned int hitData_ImpactData_kNormal_x;
	unsigned int hitData_ImpactData_kNormal_y;
	unsigned int hitData_ImpactData_kNormal_z;
	unsigned int unk3c;
	unsigned int hitData_ImpactData_kVelocity_x;
	unsigned int hitData_ImpactData_kVelocity_y;
	unsigned int hitData_ImpactData_kVelocity_z;
	unsigned int unk4c;
	unsigned int unk50;
	unsigned int unk54;
	unsigned int unk58;
	unsigned int unk5c;
	unsigned int hitData_hAggressor_iBits;
	unsigned int hitData_hTarget_iBits;
	unsigned int hitData_hSourceRef_iBits;
	unsigned int unk6c;
	unsigned int unk70;
	unsigned int unk74;
	unsigned int unk78;
	unsigned int unk7c;
	unsigned int unk80;
	unsigned int unk84;
	unsigned int unk88;
	unsigned int unk8c;
	unsigned int unk90;
	unsigned int unk94;
	unsigned int unk98;
	unsigned int unk9c;
	unsigned int unka0;
	unsigned int unka4;
	unsigned int unka8;
	unsigned int unkac;
	unsigned int hitData_fHealthDamage;
	unsigned int hitData_fTotalDamage;
	unsigned int hitData_fPhysicalDamage;
	unsigned int hitData_fTargetedLimbDamage;
	unsigned int hitData_fPercentBlocked;
	unsigned int hitData_fResistedPhysicalDamage;
	unsigned int hitData_fResistedTypedDamage;
	unsigned int hitData_eStagger;
	unsigned int hitData_fSneakAttackBonus;
	unsigned int hitData_fBonusHealthDamageMult;
	unsigned int hitData_fPushBack;
	unsigned int hitData_fReflectedDamage;
	unsigned int hitData_fCriticalDamageMult;
	unsigned int hitData_uiFlags;
	unsigned int hitData_EquipIndex_uiIndex;
	unsigned int hitData_uiMaterial;
	unsigned int hitData_eDamageLimb;
	unsigned int unkf4;
	unsigned int unkf8;
	unsigned int unkfc;
	unsigned int unk100;
	unsigned int unk104;
	unsigned int fActionPointCost;
	float fMinActionTime;
	unsigned int fActionExecuteDelay;
	unsigned int fFakeShotFrequency;
	unsigned int fDamageMult;
	unsigned int uiLoadedAmmoCount;
	unsigned char ucFireShots;
	unsigned char unk121;

	void SetTarget(const BSPointerHandle& h) { target = h.handle.value; }
};

struct SmartPointerCommand
{
	VATSCommand* object;
};


template <class T>
class BGSObjectInstanceT
{
public:
	T* object;
	NiAVObject* instanceData;
};

class Actor
{
public:
	BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aIndex) const;
};

extern Actor* pPlayer_2;
extern unsigned int BGSEquipIndex_DEFAULT;
extern float fVATSSightedEnterSec_uValue_str;

struct VATS
{
	static void VATS_SetupSightedCommand(const SmartPointerCommand& aspSightCommand, BSPointerHandle ahTarget, const NiPointer& aspAimObj);
};

void VATS::VATS_SetupSightedCommand(const SmartPointerCommand& aspSightCommand, BSPointerHandle ahTarget, const NiPointer& aspAimObj)
{
	BSPointerHandle target(ahTarget);
	VATSCommand* cmd = aspSightCommand.object;
	BGSEquipIndex equip = { BGSEquipIndex_DEFAULT };
	BGSObjectInstanceT<TESObjectWEAP> weapon = pPlayer_2->GetCurrentWeapon(equip);
	NiAVObject* instance = weapon.instanceData;
	if (instance) {
		if (_InterlockedDecrement(&instance->m_uiRefCount) == 0)
			instance->vf00(1);
	}
	cmd->type = 0xb;
	cmd->SetTarget(target);
	unsigned char& flags = cmd->unk121;
	flags &= 0xef;
	cmd->ucFireShots = 1;
	aspSightCommand.object->unk121 |= 8;
	aspSightCommand.object->fMinActionTime = fVATSSightedEnterSec_uValue_str;
	aspSightCommand.object->aim = aspAimObj;
}
}   // namespace ns_VATS_SetupSightedCommand

// @f4 0x140fe05b0  game/ai/combat/VATS.cpp:4490
namespace ns_VATS_SetupReloadCommand {
template <int A, int B>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
	BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arOther) { iHandle = arOther.iHandle; return *this; }

	uint32_t iHandle;
};


template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
	BSPointerHandle& operator=(const BSPointerHandle& arOther) { H::operator=(arOther); return *this; }
};


class TBO_InstanceData
{
public:
	virtual void Release(uint32_t auiFlags);
	uint32_t uiRefCount;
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

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

template <class T, class R>
class BSTSmartPointer
{
public:
	T* operator->() const { return pPtr; }
	T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;


class Actor
{
public:
	BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
};

class PlayerCharacter;


extern Actor* pPlayer_2;
extern BGSEquipIndex BGSEquipIndex_DEFAULT;

class ActionPoints
{
public:
	enum Action
	{
		RELOAD = 5
	};
	static float GetActionPoints(Action aeAction, bool abA, bool abB);
};

class VATSCommand
{
public:
	uint32_t uiRefCount;
	uint32_t eType;
	BSPointerHandle<TESObjectREFR> hTarget;
	NiPointer<NiAVObject> spAimObj;
	char pad18[0x108 - 0x18];
	float fAPCost;
	char pad10c[0x120 - 0x10c];
	void SetupReload(BSPointerHandle<TESObjectREFR> ahTarget)
	{
		{
			BGSObjectInstanceT<TESObjectWEAP> kWeapon = pPlayer_2->GetCurrentWeapon(BGSEquipIndex_DEFAULT);
		}
		eType = ActionPoints::RELOAD;
		hTarget = ahTarget;
		ucFlags &= ~0x10;
		bReady = true;
	}
	bool bReady;
	uint8_t ucFlags;
};

class VATS
{
public:
	static void SetupReloadCommand(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& aspReloadCommand, BSPointerHandle<TESObjectREFR> ahTarget, const NiPointer<NiAVObject>& aspAimObj);
};

// src: PC_PDB_2019 0x140fe05b0
void VATS::SetupReloadCommand(const BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>& aspReloadCommand, BSPointerHandle<TESObjectREFR> ahTarget, const NiPointer<NiAVObject>& aspAimObj)
{
	aspReloadCommand->SetupReload(ahTarget);
	aspReloadCommand->fAPCost = ActionPoints::GetActionPoints(ActionPoints::RELOAD, true, false);
	aspReloadCommand->ucFlags |= 8;
	aspReloadCommand->spAimObj = aspAimObj;
}
}   // namespace ns_VATS_SetupReloadCommand

// @f4 0x140fe0690  game/ai/combat/VATS.cpp:4535
namespace ns_VATS_InitVATSActor {
class TESObjectREFR;

extern void* VATSMysteriousStranger_pForm;

struct ObjectRefPointer
{
    TESObjectREFR* object;

    ObjectRefPointer& NiPointer_Actor_operator_assign_BGSProcedureRange(TESObjectREFR* ref);
};

struct VATS
{
    uint8_t unk00[0xa0];
    ObjectRefPointer ref;

    void VATS_InitVATSActor(TESObjectREFR* candidate);
};

// Takes the candidate reference when none is held yet and its field at +0xe0 is the expected one.
void VATS::VATS_InitVATSActor(TESObjectREFR* apActor)
{
    if (!ref.object && apActor && *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(apActor) + 0xe0) == VATSMysteriousStranger_pForm)
        ref.NiPointer_Actor_operator_assign_BGSProcedureRange(apActor);
}
}   // namespace ns_VATS_InitVATSActor

// @f4 0x140fe06c0  game/ai/combat/VATS.cpp:4548
namespace ns_VATS_ClearVATSActors {


class VATS
{
public:
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t spLastProjectile_m_pObject; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    uint64_t unk80; uint64_t unk88;
    NiPointer<TESObjectREFR> spVATSTarget;   // 0x90
    NiPointer<Actor> spVATSAttacker;         // 0x98
    NiPointer<Actor> spStranger;             // 0xa0

    void ClearVATSActors();
};

// src: PC_PDB_2019 0x140fe06c0
void VATS::ClearVATSActors()
{
    spStranger = 0;
    spVATSAttacker = 0;
    spVATSTarget = 0;
}
}   // namespace ns_VATS_ClearVATSActors

// @f4 0x140fe0d30  game/ai/combat/VATS.cpp:4391
namespace ns_VATS_GetPlayerDamageTakenMult {
extern "C" void* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern "C" float fVATSPlayerDamageMult_uValue_str;
extern "C" float fVATSPlayerMenuDamageMult_uValue_str;
extern "C" float real_3f800000;
extern "C" void* InterfaceStrings_QVATSMenu();
extern "C" bool UI_GetMenuOpen_BSFixedString(void* a, void* b);

struct VATS {
    uint8_t unk00[0x40];
    uint32_t eMode;
};

extern "C" float VATS_GetPlayerDamageTakenMult(const VATS* self)
{
    if (self->eMode != 0) {
        return fVATSPlayerDamageMult_uValue_str;
    }
    void* rbx = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    void* rax = InterfaceStrings_QVATSMenu();
    if (UI_GetMenuOpen_BSFixedString(rbx, rax)) {
        return fVATSPlayerMenuDamageMult_uValue_str;
    }
    return real_3f800000;
}
}   // namespace ns_VATS_GetPlayerDamageTakenMult

// @f4 0x140fe0d90  game/ai/combat/VATS.cpp:4397
namespace ns_VATS_GetTargetLimb {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount) throw();

struct BSAutoLock {
    BSAutoLock(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct QueuedRequest {
    volatile long refCount; // 00
    uint32_t unk04;         // 04
    uint32_t unk08;         // 08
    uint32_t id;            // 0C
};

void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(QueuedRequest* request) throw(); // drops one reference

class QueuedRequestPtr {
public:
    QueuedRequestPtr() : ptr(0) {}
    ~QueuedRequestPtr() { BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(ptr); }
    QueuedRequestPtr& operator=(QueuedRequest* object)
    {
        QueuedRequest* old = ptr;
        if (object)
            _InterlockedIncrement(&object->refCount);
        ptr = object;
        BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(old);
        return *this;
    }

    QueuedRequest* ptr;
};

class RequestQueue {
public:
    uint32_t GetFrontRequestId();

    uint8_t unk00[0x28];
    QueuedRequest** requests; // 28
    uint8_t unk30[8];
    uint32_t requestCount;             // 38
    uint8_t unk3C[0xd0 - 0x3c];
    BSSpinLock lock;                   // D0
};

// src: reasoned name (id of the first queued request, or -1 when the queue is empty)
uint32_t RequestQueue::GetFrontRequestId()
{
    QueuedRequestPtr front;
    bool found;
    {
        BSAutoLock guard(&lock);
        if (requestCount != 0 && requests[0])
            front = requests[0];
        found = front.ptr != 0;
    }
    return found ? front.ptr->id : 0xffffffff;
}
}   // namespace ns_VATS_GetTargetLimb

// @f4 0x140fe10c0  game/ai/combat/VATS.cpp:4514
// VATS_SetForce1stPerson: set a byte on the sub-object pointed to by field 0x48.
// src: reasoned â€” chained pointer load then byte store (Q4).
void VATS_SetForce1stPerson(void* self, unsigned char v) {
    void* inner = *(void* *)&((fields::VATS *)self)->rCameraContext;
    *(unsigned char*)((char*)inner + 0x6d) = v;
}

// @f4 0x140fe2070  game/ai/combat/VATS.cpp:1807
namespace ns_VATS_QueueAction {
// addr: 0x140fe2070
// src: PC_PDB_2019 0x140fe2070
// src: reasoned from disassembly

struct VATSCommand {
    long uiRefCount;
};

struct ActionArray : public BSTArrayHeapAllocator {
    BSTArrayBase base;
};

class VATS {
public:
    void VATS_QueueAction(VATSCommand& arCommand);

    char pad0[0x28];
    ActionArray kActions;
};

void VATS::VATS_QueueAction(VATSCommand& arCommand)
{
    ActionArray* pArray = &kActions;
    uint32_t uiCapacity = pArray->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(pArray);
    uint32_t uiIndex = pArray->base.AddUninitialized(kFunctor, uiCapacity, 8);
    if (uiIndex != 0xFFFFFFFF) {
        VATSCommand** ppSlot = static_cast<VATSCommand**>(pArray->data) + uiIndex;
        if (ppSlot) {
            *ppSlot = &arCommand;
            if (&arCommand)
                _InterlockedIncrement(&arCommand.uiRefCount);
        }
    }
}
}   // namespace ns_VATS_QueueAction

// @f4 0x140fe2290  game/ai/combat/VATS.cpp:1815
namespace ns_VATS_GetCurrentAction {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Ref {
    volatile long refCount;
};

struct Inner {
    Ref* ptr0;
};

struct VATS {
    uint8_t unk00[0x28];
    Inner* CommandsA_pBuffer;
    uint8_t unk30[8];
    uint32_t CommandsA_iSize;
    uint8_t unk3c[0x94];
    BSSpinLock lock;
    bool GetCurrentAction(Ref** out);
};

extern "C" void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(Ref* p);

bool VATS::GetCurrentAction(Ref** aspCommand) {
    LockGuard guard(&lock);
    if (*aspCommand) {
        Ref* old = *aspCommand;
        *aspCommand = 0;
        BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(old);
    }
    if (CommandsA_iSize) {
        Ref* p = CommandsA_pBuffer->ptr0;
        Ref* cur = *aspCommand;
        if (p != cur) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            *aspCommand = p;
            BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(cur);
        }
    }
    return *aspCommand != 0;
}
}   // namespace ns_VATS_GetCurrentAction

// @f4 0x140fe3760  game/ai/combat/VATS.cpp:2510
namespace ns_VATS_SetFirstProjectile {
class VATSCommand;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

class TESObjectREFR {
public:
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf50();
    virtual void vf51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf76();
    virtual void vf77();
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
    virtual void vf112();
    virtual void vf113();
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
    virtual void vf139();
    virtual NiAVObject* Get3D();
    uint8_t pad08[0x18];
};

class Projectile : public TESObjectREFR, public NiRefObject {
public:
    uint8_t pad30[0x260 - 0x30];
    uint32_t uiFlags;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

class Actor {
public:
    uint8_t pad00[0x130];
    uint32_t uiFlags130;
};

class BGSCameraShot {
public:
    void SetCameraLocation(NiAVObject* apObject);
    void SetCameraTarget(NiAVObject* apObject);
    uint8_t pad00[0x60];
    int iField60;
    int iLocationMode;
    int iTargetMode;
    uint8_t pad6c[0x88 - 0x6c];
    float fField88;
};

enum ATTACK_STATE_ENUM { ATTACK_STATE_0 };

class VATSCameraContext {
public:
    void UpdateCurrentCameraAction(const VATSCommand& arCommand, ATTACK_STATE_ENUM aeState,
        const NiPointer<Projectile>& aspFirst, const NiPointer<Projectile>& aspLast);
    uint8_t pad00[0x18];
    BGSCameraShot* pShot;
    int iField20[4];
    int iField30;
    uint8_t pad34[0x4c - 0x34];
    float fField4c;
    uint8_t pad50[0x68 - 0x50];
    bool bField68;
    uint8_t pad69[2];
    bool bField6b;
};

struct VATSCommandArray : BSTArrayHeapAllocator, BSTArrayBase {};

class VATS {
public:
    void SetFirstProjectile(const NiPointer<Projectile>& aspProjectile);

    uint8_t pad00[0x28];
    VATSCommandArray CommandsA;
    uint8_t pad40[0x48 - 0x40];
    VATSCameraContext* rCameraContext;
    uint8_t pad50[0x58 - 0x50];
    NiPointer<Projectile> spFirstProjectile;
    NiPointer<Projectile> spLastProjectile;
    uint8_t pad68[0x98 - 0x68];
    NiPointer<Actor> spVATSAttacker;
    uint8_t pada0[0xc8 - 0xa0];
    bool bProjectileNearTarget;
};

// src: PC_PDB_2019 0x140fe3760
void VATS::SetFirstProjectile(const NiPointer<Projectile>& aspProjectile)
{
    if (aspProjectile.m_pObject && (aspProjectile.m_pObject->uiFlags & 1))
        return;

    Projectile* pOld = spFirstProjectile.m_pObject;
    uint64_t ullFlags = 0;
    if (pOld)
        ullFlags = pOld->uiFlags;
    if (pOld && ((uint8_t)(ullFlags >> 31) & 1)) {
        BGSCameraShot* pShot = rCameraContext->pShot;
        if (pShot && !(0.0f >= pShot->fField88))
            bProjectileNearTarget = true;
    }

    Projectile* pNew = aspProjectile.m_pObject;
    if (pOld != pNew) {
        if (pNew)
            _InterlockedIncrement(&pNew->m_uiRefCount);
        spFirstProjectile.m_pObject = pNew;
        if (pOld) {
            NiRefObject* pRef = pOld;
            if ((_InterlockedDecrement(&pRef->m_uiRefCount) & 0x3ff) == 0)
                pRef->DeleteThis();
        }
    }

    if (rCameraContext->pShot) {
        if (rCameraContext->pShot->iLocationMode == 1) {
            if (aspProjectile.m_pObject)
                rCameraContext->pShot->SetCameraLocation(aspProjectile.m_pObject->Get3D());
            else
                rCameraContext->pShot->SetCameraLocation(0);
        }
        BGSCameraShot* pShot = rCameraContext->pShot;
        if (pShot->iTargetMode == 1) {
            if (aspProjectile.m_pObject)
                rCameraContext->pShot->SetCameraTarget(aspProjectile.m_pObject->Get3D());
            else
                pShot->SetCameraTarget(0);
        }
    if (CommandsA.size && spVATSAttacker.m_pObject) {
        VATSCommand* const* pCommands = (VATSCommand* const*)CommandsA.data;
        rCameraContext->UpdateCurrentCameraAction(**pCommands,
            (ATTACK_STATE_ENUM)((spVATSAttacker.m_pObject->uiFlags130 >> 25) & 7),
            spFirstProjectile, spLastProjectile);
    }

    if (aspProjectile.m_pObject) {
        VATSCameraContext* pContext = rCameraContext;
        if (pContext->iField30 > pContext->pShot->iField60) {
            if (0.0f >= pContext->fField4c || pContext->bField6b)
                pContext->bField68 = true;
        }
    }
    }
}
}   // namespace ns_VATS_SetFirstProjectile

// @f4 0x140fe38f0  game/ai/combat/VATS.cpp:2550
namespace ns_VATS_SetLastProjectile {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct Projectile {
    uint8_t unk00[0x20];
    NiRefObject handleRef;  // 20
};

// src: reasoned name. An object holding a reference at +0x60.
struct VATS {
    char unk000[0x60];
    Projectile* spLastProjectile;  // 60
    void SetLastProjectile(Projectile* const* source);
};

// src: reasoned name (an NiPointer<TESObjectREFR> assignment, written out). Takes a reference to the new object,
// stores it and drops the old one's reference.
void VATS::SetLastProjectile(Projectile* const* aspProjectile)
{
    Projectile* object = *aspProjectile;
    Projectile* old = spLastProjectile;
    if (old != object) {
        if (object) {
            _InterlockedIncrement(&object->handleRef.handleRefCount);
        }
        spLastProjectile = object;
        if (old) {
            NiRefObject* ref = &old->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
}
}   // namespace ns_VATS_SetLastProjectile

// @f4 0x140fe3940  game/ai/combat/VATS.cpp:2557
namespace ns_VATS_UpdateFollowCameraLocation {
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& aPoint) : x(aPoint.x), y(aPoint.y), z(aPoint.z) {}

    float x;
    float y;
    float z;
};


class TESFileArray;
class TESImageSpaceModifier;
class BGSCameraShot {
public:
    void Update(float afTime, NiPoint3 aTargetLocation);

    void* pUnknown00;
    TESFileArray* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    TESImageSpaceModifier* pUnknown58;
    int iUnknown60;
    int iUnknown64;
    int iUnknown68;
    unsigned int uiUnknown6C;
};

class PlayerCamera {
public:
    void UpdateCamera();
};

class VATSCameraContext {
public:
    BGSCameraPath* pUnknown00;
    BGSCameraPath* pUnknown08;
    void* pUnknown10;
    BGSCameraShot* pShotUnknown18;
};

class Projectile;

// PlayerCamera singleton instance (pinstanceS).
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
// NiPoint3 global, initialized data: { FLT_MAX, FLT_MAX, FLT_MAX }.
extern NiPoint3 NiPoint3_INFINITY_POINT3;

class TESIdleForm;
class TESObjectREFR;
class VATSCommand;
class VATS {
public:
    virtual void VirtualSlot00();

    void UpdateFollowCameraLocation(Projectile* apProjectile);

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    int eMode;
    VATSCameraContext& rCameraContext;
    float fCastingAfterKillDelay;
    NiPointer<Projectile> spFirstProjectile;
    NiPointer<Projectile> spLastProjectile;
    float fFakeShotCounter;
    TESIdleForm* pMeleeAttack;
    BSLight* spVATSLight;
    int iKillCount;
    float fMagicTimeSlowdown;
    float fPlayerMagicTimeSlowdown;
    TESObjectREFR* spVATSTarget;
    Actor* spVATSAttacker;
    Actor* spStranger;
    Projectile* spPredictionProjectile;
    VATSCommand* spReloadCommand;
    VATSCommand* spSightedCommand;
    float fVATSPlaybackTimer;
    float fVATSCommandTimer;
};

// src: PC_PDB_2019 0x140fe3940
void VATS::UpdateFollowCameraLocation(Projectile* apProjectile) {
    BGSCameraShot* pShot = rCameraContext.pShotUnknown18;
    if (pShot && pShot->iUnknown64 == 1 && (pShot->uiUnknown6C & 1)) {
        const NiPointer<Projectile>& spProjectile = spFirstProjectile ? spFirstProjectile : spLastProjectile;
        if (spProjectile && spProjectile == apProjectile) {
            pShot->Update(fVATSPlaybackTimer, NiPoint3_INFINITY_POINT3);
            BSTSingletonSDMBase_pinstanceS_PlayerCamera->UpdateCamera();
        }
    }
}
}   // namespace ns_VATS_UpdateFollowCameraLocation

// @f4 0x140fe39e0  game/ai/combat/VATS.cpp:1802
// VATS_SetForceCameraPath: set qword at the object pointed to by field 0x48.
// src: reasoned â€” chained pointer load then qword store (Q4).
void VATS_SetForceCameraPath(void* self, long long v) {
    void* inner = *(void* *)&((fields::VATS *)self)->rCameraContext;
    *(long long*)inner = v;
}

// @f4 0x140fe3da0  game/ai/combat/VATS.cpp:2683
namespace ns_VATS_GetUpdateMult {

extern Form* TESObjectREFR_pPlayerRefr; // the player

struct VATS;
void VATS_GetPlayerUpdateMult(VATS* object, Form* form);
void VATS_GetTargetUpdateMult(VATS* object, Form* form);

struct VATS
{
    void VATS_GetUpdateMult(Form* form);

    uint8_t         unk00[0xa0];
    Form* spStranger; // 0xa0
};

// Takes the first path for the player or this object's target actor, the second for everything else.
void VATS::VATS_GetUpdateMult(Form* apUpdatingRef)
{
    if (apUpdatingRef)
    {
        Form* actor = apUpdatingRef->formType == 0x41 ? apUpdatingRef : NULL;
        if (actor && (actor == TESObjectREFR_pPlayerRefr || (spStranger && actor == spStranger)))
        {
            VATS_GetPlayerUpdateMult(this, apUpdatingRef);
            return;
        }
    }
    VATS_GetTargetUpdateMult(this, apUpdatingRef);
}
}   // namespace ns_VATS_GetUpdateMult

// @f4 0x140fe3de0  game/ai/combat/VATS.cpp:2918
namespace ns_VATS_ClearCommandList {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Item
{
    volatile long refCount;     // 0x00
};

void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(Item* item) throw();      // releases a reference

struct ItemPtr
{
    ItemPtr() throw() : ptr(0) {}
    ~ItemPtr() throw() { BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(ptr); }

    void Set(Item* item) throw()
    {
        Item* old = ptr;
        ptr = item;
        if (item)
            _InterlockedIncrement(&item->refCount);
        BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(old);
    }

    Item* ptr;
};

class NiRefObject
{
public:
    virtual void v00();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
};

struct VATSCommand
{
    char pad00[0x10];
    NiRefObject* spAimAtObj;  // 0x10

    void Clear() throw()
    {
        NiRefObject* o = spAimAtObj;
        if (o)
        {
            spAimAtObj = 0;
            if (AtomicDecrement(&o->refCount) == 0)
                o->DeleteThis();
        }
    }
};

struct ItemArray
{
    Item** data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    void Clear() throw();
};

void VATSUtils_StopCommandAction(Item* item, void* target) throw();
void BSTArray_DestructItems_VATSCommand(ItemArray* array, uint32_t first, uint32_t count) throw();

inline void ItemArray::Clear() throw()
{
    if (data)
    {
        BSTArray_DestructItems_VATSCommand(this, 0, size);
        size = 0;
    }
}

class TESIdleForm;
struct VATS
{
    char pad00[0x28];
    ItemArray items;      // 0x28
    char pad40[0x30];
    TESIdleForm* pMeleeAttack;                  // 0x70
    char pad78[0x20];
    Actor* spVATSAttacker;                   // 0x98
    char pada0[0x10];
    VATSCommand* holderB;      // 0xb0
    VATSCommand* holderA;      // 0xb8
    char padc0[0x10];
    BSSpinLock lock;                // 0xd0

    void VATS_ClearCommandList();
};

void VATS::VATS_ClearCommandList()
{
    ItemPtr first;
    bool hasFirst;
    {
        BSAutoLock guard(&lock);
        if (items.size != 0)
        {
            Item* item = items.data[0];
            if (item)
                first.Set(item);
        }
        hasFirst = first.ptr != 0;
    }
    if (hasFirst && spVATSAttacker)
        VATSUtils_StopCommandAction(first.ptr, spVATSAttacker);
    if (pMeleeAttack)
        pMeleeAttack = 0;
    if (holderA)
        holderA->Clear();
    if (holderB)
        holderB->Clear();
    items.Clear();
}
}   // namespace ns_VATS_ClearCommandList

// @f4 0x140fe3f80  game/ai/combat/VATS.cpp:1797

struct VATS {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    void* CommandsA_pBuffer; void* f30; void* f38; void* f40;
    VATSCameraContext* rCameraContext;
    BGSCameraShot* GetCurrentCamera();
};

// src: reasoned — returns a pointer held by a sub-object
BGSCameraShot* VATS::GetCurrentCamera()
{
    return rCameraContext->pCamera;
}

// @f4 0x140fe3f90  game/ai/combat/VATS.cpp:1798
namespace ns_VATS_GetCurrentCameraTimer {
struct VATSCameraContext
{
    uint8_t unk00[0x48];
    float value; // 0x48
};

struct VATS
{
    float VATS_GetCurrentCameraTimer() const;

    uint8_t unk00[0x48];
    VATSCameraContext* rCameraContext; // 0x48
};

// Returns the inner object's value.
float VATS::VATS_GetCurrentCameraTimer() const
{
    return rCameraContext->value;
}
}   // namespace ns_VATS_GetCurrentCameraTimer

// @f4 0x140fe3fa0  game/ai/combat/VATS.cpp:1799
namespace ns_VATS_GetCurrentCameraMinTimer {
struct VATSCameraContext
{
    uint8_t unk00[0x4C];
    float value; // 0x4C
};

struct VATS
{
    float VATS_GetCurrentCameraMinTimer() const;

    uint8_t unk00[0x48];
    VATSCameraContext* rCameraContext; // 0x48
};

// Returns the inner object's value.
float VATS::VATS_GetCurrentCameraMinTimer() const
{
    return rCameraContext->value;
}
}   // namespace ns_VATS_GetCurrentCameraMinTimer

// @f4 0x140fe4080  game/ai/combat/VATS.cpp:4126
namespace ns_VATS_ApplyCritical {
// State carried by an entry in the pending queue; the flag byte records which
// reasons keep the entry from being consumed.
struct PendingEntry {
    uint64_t i_000; uint64_t i_008; uint64_t i_010; uint64_t i_018;
    uint64_t i_020; uint64_t i_028; uint64_t i_030; uint64_t i_038;
    uint64_t i_040; uint64_t i_048; uint64_t i_050; uint64_t i_058;
    uint64_t i_060; uint64_t i_068; uint64_t i_070; uint64_t i_078;
    uint64_t i_080; uint64_t i_088; uint64_t i_090; uint64_t i_098;
    uint64_t i_0a0; uint64_t i_0a8; uint64_t i_0b0; uint64_t i_0b8;
    uint64_t i_0c0; uint64_t i_0c8; uint64_t i_0d0; uint64_t i_0d8;
    uint64_t i_0e0; uint64_t i_0e8; uint64_t i_0f0; uint64_t i_0f8;
    uint64_t i_100; uint64_t i_108; uint64_t i_110; uint64_t i_118;
    uint8_t i_120;
    uint8_t i_121;
    uint8_t flags;
};

// Owner of the pending queue.  The queue is a run of entry pointers with a
// separate count; the trailing flag is set once an entry has been consumed.
struct VATS {
    PendingEntry** begin() const { return count == 0 ? nullptr : entries; }
    PendingEntry** end() const { return count == 0 ? nullptr : entries + count; }
    bool isConsumed() const { return consumed; }
    uint64_t q_000; uint64_t q_008; uint64_t q_010; uint64_t q_018; uint64_t q_020;
    PendingEntry** entries;
    uint64_t q_030;
    uint32_t count;
    uint32_t r_03c;
    uint64_t r_040; uint64_t r_048; uint64_t r_050; uint64_t r_058;
    uint64_t spLastProjectile; uint64_t r_068; uint64_t r_070; uint64_t r_078;
    uint64_t r_080; uint64_t r_088; uint64_t r_090; uint64_t r_098;
    uint64_t spStranger; uint64_t r_0a8; uint64_t r_0b0; uint64_t r_0b8;
    uint32_t fVATSPlaybackTimer;
    uint32_t fVATSCommandTimer;
    uint8_t bProjectileNearTarget;
    bool consumed;
    bool ApplyCritical();
};

bool VATS_IsValidForCritical(PendingEntry* entry);

// Tries to consume the next pending entry, updating the owner's consumed flag.
bool VATS::ApplyCritical()
{
    bool wasConsumed = isConsumed();
    if (!consumed) {
        PendingEntry** begin = this->begin();
        PendingEntry** end = this->end();
        for (PendingEntry** it = begin; it != end; ++it) {
            PendingEntry* entry = *it;
            const bool taken = VATS_IsValidForCritical(entry);
            consumed = taken;
            if (taken)
                break;
            const unsigned char reasons = (*it)->flags;
            if ((reasons & 2) != 0)
                break;
            if ((reasons & 4) != 0)
                break;
        }
    }
    return !wasConsumed && consumed != 0;
}
}   // namespace ns_VATS_ApplyCritical

// @f4 0x140fe4d90  game/ai/combat/VATS.cpp:2829
namespace ns_VATS_CreateVATSLight {
struct VATS;
struct Object2;
struct BSLight;
struct NiNode;

struct VATS
{
    uint8_t pad0[0x78];
    BSLight* spVATSLight; // +0x78
    void CreateVATSLight();
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct BSLight
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};

struct NiNode
{
    virtual void vf0();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void vf3();
    virtual void vf4();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void UpdateControllers();
    virtual void PerformOp();
    virtual void AttachProperty();
    virtual void SetMaterialNeedsUpdate();
    virtual void SetDefaultMaterialNeedsUpdateFlag();
    virtual void SetAppCulled();
    virtual void GetObjectByName();
    virtual void SetSelectiveUpdateFlags();
    virtual void UpdateDownwardPass();
    virtual void UpdateSelectedDownwardPass();
    virtual void UpdateRigidDownwardPass();
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData();
    virtual void UpdateTransformAndBounds();
    virtual void UpdateTransforms();
    virtual void PreAttachUpdate();
    virtual void PostAttachUpdate();
    virtual void OnVisible();
    virtual void* AttachChild(void*, unsigned char);
};


extern NiNode* BSShaderManager_St;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Allocate(void*, int, int, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* NiPointLight_ctor(void*);
Object2* ShadowSceneNode_AddLight_NiLight(void*, void*, unsigned char);

void VATS::CreateVATSLight()
{
    if (spVATSLight == 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* result2 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x190, 0x10, 1);
        void* value5;
        if (result2 != 0)
        {
            void* result3 = NiPointLight_ctor(result2);
            value5 = result3;
        }
        else
        {
            value5 = 0;
        }
        Object2* result4 = (Object2*)(ShadowSceneNode_AddLight_NiLight(BSShaderManager_St, value5, 1));
        if (spVATSLight != (void*)result4)
        {
            BSLight* value8 = spVATSLight;
            if (result4 != 0)
            {
                void* value7 = spVATSLight;
                _InterlockedIncrement((long*)&result4->m8);
                value8 = (BSLight*)value7;
            }
            spVATSLight = (BSLight*)result4;
            if (value8 != 0)
            {
                long count0 = _InterlockedDecrement((long*)&value8->m_uiRefCount);
                if (count0 == 0)
                {
                    value8->DeleteThis();
                }
            }
        }
        BSShaderManager_St->AttachChild(value5, 1);
    }
}
}   // namespace ns_VATS_CreateVATSLight

// @f4 0x140fe4e60  game/ai/combat/VATS.cpp:2840
namespace ns_VATS_DestroyVATSLight {
uint64_t ShadowSceneNode_RemoveLight_NiLight(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback_3a)(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

extern uint64_t BSShaderManager_St;

void VATS_DestroyVATSLight(uint64_t self)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(self + 0x78);
    if (!(value61 == 0)) {
        const uint64_t value181 = *reinterpret_cast<const uint64_t*>(value61 + 0xb8);
        const uint64_t value251 = BSShaderManager_St;
        ShadowSceneNode_RemoveLight_NiLight(value251, value181);
        const uint64_t value371 = BSShaderManager_St;
        const uint64_t value441 = *reinterpret_cast<const uint64_t*>(self + 0x78);
        const uint64_t value481 = *reinterpret_cast<const uint64_t*>(value371);
        const uint64_t value511 = *reinterpret_cast<const uint64_t*>(value441 + 0xb8);
        (*reinterpret_cast<const MemberCallback_3a*>(value481 + 0x1e8))(value371, value511);
        const uint64_t value641 = *reinterpret_cast<const uint64_t*>(self + 0x78);
        if (!(value641 == 0)) {
            *reinterpret_cast<uint64_t*>(self + 0x78) = 0;
            const uint32_t atomicValue811 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value641)->value));
            if (!(atomicValue811 != 0)) {
                const uint64_t value871 = *reinterpret_cast<const uint64_t*>(value641);
                reinterpret_cast<NiRefObject*>(value641)->DeleteThis();
            }
        }
    }
}
}   // namespace ns_VATS_DestroyVATSLight

// @f4 0x140fe5290  game/ai/combat/VATS.cpp:3924
namespace ns_VATS_ProcessEvent_WeaponFiredEvent {
class TESImageSpaceModifier;
class Projectile {
public:
  char body[0x260];
  unsigned __int64 flags;
  bool HasFlag(unsigned bit) const {
    return (static_cast<unsigned char>(flags >> bit) & 1) != 0;
  }
};
struct ProjectileList {
  void *allocator;
  Projectile **data;
  unsigned __int64 capacity;
  unsigned size;
};
class Weapon {
public:
  char weaponData[0x2a8];
  unsigned flags;
  bool Test(unsigned bit) const {
    return (static_cast<unsigned char>(flags >> bit) & 1) != 0;
  }
};
struct InstanceData {
  char parameters[0x110];
  unsigned flags;
  bool Test(unsigned bit) const {
    return (static_cast<unsigned char>(flags >> bit) & 1) != 0;
  }
};
struct WeaponInstance {
  Weapon *object;
  InstanceData *instance;
  bool Automatic() const {
    return instance ? instance->Test(15) : object->Test(15);
  }
};
class WeaponFiredEvent {
public:
  WeaponInstance *weapon;
  Actor *shooter;
  ProjectileList *projectiles;
};
class VATSCommand {
public:
  unsigned refCount;
  int action;
  char commandData[0x10c];
  float fakeShotFraction;
  char shotState[8];
  unsigned char shotsRemaining, flags, playbackFlags;
};
class ImageSpaceModifierInstanceForm {
public:
  char modifierData[0x24];
  unsigned flags;
};
enum BSEventNotifyControl { Continue };
class VATS {
public:
  virtual BSEventNotifyControl ProcessEvent(const WeaponFiredEvent &,
                                            BSTEventSource<WeaponFiredEvent> *);
  char cameraState[0x50];
  Projectile *spFirstProjectile, *spLastProjectile;
  float fFakeShotCounter;
  char actionState[0x2c];
  Actor *spVATSAttacker;
  char timerState[0x2b];
  bool bFirstAttackFired;
};
extern Actor *TESObjectREFR_pPlayerRefr;
extern TESImageSpaceModifier *VATSApplyCriticalImageSpaceModifier_pForm;
extern bool VATS_GetCurrentAction(VATS const *self, void *aspCommand);
extern bool ActionPoints_IsAttackAction(int aeAction);
extern void SpendCriticalCharge();
extern class ImageSpaceModifierInstanceForm *
ImageSpaceModifierInstanceForm_Trigger(class TESImageSpaceModifier *apMod, float afStrength,
              class NiAVObject *apTarget);
extern void VATS_SetFirstProjectile(VATS *self, void *aspProjectile);
extern void VATS_SetLastProjectile(VATS *self, void *aspProjectile);
extern void IncreaseCriticalCharge_VATS();
extern void VATSUtils_StopCommandAction(class VATSCommand const &arCommand,
                          class Actor &arActor);
extern void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(class VATSCommand *apPtr);
// src: PC_PDB_2019 0x140fe5290
BSEventNotifyControl VATS::ProcessEvent(const WeaponFiredEvent &arEvent,
                                        BSTEventSource<WeaponFiredEvent> *) {
  if (spVATSAttacker && arEvent.shooter == spVATSAttacker &&
      arEvent.projectiles->size) {
    VATSCommand *spvatsCommand = 0;
    bool current = VATS_GetCurrentAction(this, &spvatsCommand);
    VATSCommand *command = spvatsCommand;
    if (current && command->shotsRemaining && ActionPoints_IsAttackAction(command->action)) {
      ProjectileList &shots = *arEvent.projectiles;
      if (command->fakeShotFraction > 0 &&
          (fFakeShotCounter += command->fakeShotFraction) >= 1) {
        fFakeShotCounter -= 1;
        for (unsigned i = 0; i < shots.size; ++i)
          shots.data[i]->flags |= 0x120000;
      }
      if (command->flags & 1)
        shots.data[0]->flags |= 0x1000;
      if (command->flags & 32) {
        for (unsigned i = 0; i < shots.size; ++i)
          shots.data[i]->flags |= 0x1000000;
        command->flags &= ~32;
        shots.data[0]->flags |= 0x1000;
        if (arEvent.shooter == TESObjectREFR_pPlayerRefr) {
          if (command->flags & 64)
            SpendCriticalCharge();
          ImageSpaceModifierInstanceForm *im =
              ImageSpaceModifierInstanceForm_Trigger(VATSApplyCriticalImageSpaceModifier_pForm, 1.0f, 0);
          if (im)
            im->flags |= 8;
        }
      }
      if (!arEvent.weapon->Automatic() ||
          (!spFirstProjectile && !spLastProjectile))
        VATS_SetFirstProjectile(this, &shots.data[0]);
      VATS_SetLastProjectile(this, &shots.data[0]);
      if (spVATSAttacker == TESObjectREFR_pPlayerRefr && !(command->playbackFlags & 1) &&
          !(command->playbackFlags & 2) && (command->flags & 128) &&
          (command->flags & 16))
        IncreaseCriticalCharge_VATS();
      if (!shots.data[0]->HasFlag(17)) {
        if (command->shotsRemaining)
          --command->shotsRemaining;
        command->playbackFlags |= 1;
        bFirstAttackFired = true;
      }
      if (!command->shotsRemaining)
        VATSUtils_StopCommandAction(*command, *spVATSAttacker);
    }
    BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(command);
  }
  return Continue;
}
}   // namespace ns_VATS_ProcessEvent_WeaponFiredEvent

// @f4 0x140fe5510  game/ai/combat/VATS.cpp:3998
struct SceneNode;
struct Reference;

struct ReferenceDispatch
{
    void* precedingMethods[140];
    SceneNode* (*Get3D)(Reference* reference);
};

struct Reference
{
    const ReferenceDispatch* dispatch;

    SceneNode* Get3D()
    {
        return dispatch->Get3D(this);
    }
};

struct SceneSettings
{
    uint8_t settingsPrefix[0x64];
    uint32_t primaryMode;
    uint32_t secondaryMode;
};

struct SceneController
{
    void* dispatch;
    void* owner;
    void* scene;
    SceneSettings* settings;
};

struct SceneObserver
{
    uint8_t observerState[0x40];
    SceneController* controller;
    void* eventSource;
    Reference* primary;
    Reference* fallback;
};

SceneNode* BGSCameraShot_GetLocationNode(SceneSettings* settings);
SceneNode* BGSCameraShot_GetTargetNode(SceneSettings* settings);
void BGSCameraShot_SetCameraLocation(SceneSettings* settings, SceneNode* node);
void BGSCameraShot_SetCameraTarget(SceneSettings* settings, SceneNode* node);
void VATSCameraContext_StartCameraImagespaceMod(SceneController* controller);

uint32_t VATS_ProcessEvent(SceneObserver* observer, Reference* const& loadedReference)
{
    Reference* const* selected = &observer->primary;
    if (!observer->primary)
    {
        selected = &observer->fallback;
    }

    SceneSettings* settings = observer->controller->settings;
    Reference* reference = *selected;
    if (settings && reference && reference == loadedReference)
    {
        if (settings->primaryMode == 1 && !BGSCameraShot_GetLocationNode(settings))
        {
            SceneNode* node = reference->Get3D();
            BGSCameraShot_SetCameraLocation(observer->controller->settings, node);
        }
        SceneSettings* secondarySettings = observer->controller->settings;
        if (secondarySettings->secondaryMode == 1 && !BGSCameraShot_GetTargetNode(secondarySettings))
        {
            SceneNode* node = reference->Get3D();
            BGSCameraShot_SetCameraTarget(observer->controller->settings, node);
            VATSCameraContext_StartCameraImagespaceMod(observer->controller);
        }
    }
    return 0;
}

// @f4 0x140fe5c40  game/ai/combat/VATS.cpp:3066
namespace ns_VATS_SaveGame {
// addr: 0x140fe5c40
// src: reasoned name, PC_PDB_2019 0x140fe5c40

struct SaveBufferLayout
{
    void* m_pUnk00;
    unsigned char* m_pData;
    unsigned int m_uiCapacity;
    unsigned int m_uiPosition;
};

class BGSSaveGameBuffer : public SaveBufferLayout
{
public:
    template <class T>
    void Put(T aValue, unsigned int auiSize)
    {
        unsigned int uiNewPosition = m_uiPosition + auiSize;
        if (uiNewPosition > m_uiCapacity)
            ExpandBuffer(uiNewPosition);
        *(T*)(m_pData + m_uiPosition) = aValue;
        m_uiPosition = uiNewPosition;
    }

    void SaveData(const void* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta)
    {
        if (auiSize == 4)
            Put(*(const float*)apData, auiSize);
        else
            SaveDataEndian(apData, auiSize, auiType, auiMeta);
    }

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta);

protected:
    void ExpandBuffer(unsigned int auiSize);
};

struct VATS
{
    char pad[0x84];
    float fMult0;
    float fMult1;
    void VATS_SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);
};

void VATS::VATS_SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    float fmult = fMult0;
    apSaveGameBuffer->SaveData(&fmult, 4, 1, 0);
    fmult = fMult1;
    apSaveGameBuffer->SaveData(&fmult, 4, 1, 0);
}
}   // namespace ns_VATS_SaveGame

// @f4 0x140fe5ce0  game/ai/combat/VATS.cpp:3076
struct LoadStream;
struct Component;

void BGSLoadGameBuffer_LoadDataEndian(LoadStream* stream, void* destination, uint32_t size, uint32_t elementSize);
void VATS_SetMagicTimeSlowdown(Component* component, float value, float scale);

void VATS_LoadGame(Component* component, LoadStream* stream)
{
    float scale = 1.0f;
    float value;
    BGSLoadGameBuffer_LoadDataEndian(stream, &value, sizeof(value), sizeof(value));
    BGSLoadGameBuffer_LoadDataEndian(stream, &scale, sizeof(scale), sizeof(scale));
    VATS_SetMagicTimeSlowdown(component, value, scale);
}

// @f4 0x140fe5d50  game/ai/combat/VATS.cpp:2267
#pragma push_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")
namespace ns_VATS_FreeHeadAction {
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS

class TESIdleForm;
class VATSCommand;

// src: modding community, intrusive pointer policies
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static __forceinline void Release(T* object)
    {
        if (object)
            object->DecRefCount();
    }
};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const { return pointer; }
    T& operator*() const { return *pointer; }

    __forceinline ~BSTSmartPointer() { RefCountPolicy::Release(pointer); }

    T* pointer;
};

template <class T>
class NiPointer
{
public:
    ~NiPointer() throw() { if (pointer) pointer->DecRefCount(); }

    T* pointer;
};

typedef BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> VATSCommandPtr;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: PC_PDB_2019 ActionPoints::Action
namespace ActionPoints
{
    enum Action
    {
        kReload = 5,
        kReloadAlternate = 11
    };
}

// src: PC_PDB_2019 HitData methods and VATS command link
class TESAmmo;
class HitData
{
public:
    ~HitData() throw(); // Q14: Original has no unwind cleanup for the command release.
    void ClearVATSCommand();

    float hitPositionX;
    float hitPositionY;
    float hitPositionZ;
    float hitDirectionX;
    float hitDirectionY;
    float hitDirectionZ;
    uint32_t aggressor;
    uint32_t target;
    uint32_t source;
    const void* weapon;
    const bhkNPCollisionObject* weaponInstance;
    const void* criticalEffect;
    const void* damageTypes;
    const void* attackData;
    const BGSAttackData* hitMaterial;
    float healthDamage;
    float totalDamage;
    float physicalDamage;
    float stagger;
    float sneakAttackMultiplier;
    float bonusHealthDamageMultiplier;
    uint32_t flags;
    float reflectedDamage;
    VATSCommandPtr vatsCommand;
    const TESAmmo* pAmmo;
    const void* pDamageTypesA;
    const void* unk90;
    const void* unk98;
    const void* unkA0;
    const void* unkA8;
    const void* unkB0;
    const void* unkB8;
    const void* unkC0;
    const void* unkC8;
    const void* unkD0;
    const void* unkD8;
};

static_assert(offsetof(HitData, vatsCommand) == 0x78, "HitData::vatsCommand offset");
static_assert(sizeof(HitData) == 0xE0, "HitData size");

// src: PC_PDB_2019 VATSCommand; fields verified from VATSCommand::VATSCommand and SetupReloadCommand
class SpellItem;
class VATSCommand
{
public:
    ~VATSCommand() throw() {}
    __forceinline void DecRefCount()
    {
        if (refCount == 2 && hitData.vatsCommand.pointer == this)
            hitData.ClearVATSCommand();
        if (_InterlockedDecrement(&refCount) == 0) {
            this->~VATSCommand();
            MemoryManager::Instance().Deallocate(this, false);
        }
    }

    long refCount;
    ActionPoints::Action actionType;
    ObjectRefHandle targetHandle;
    int32_t bodyPartIndex;
    NiPointer<NiRefObject> targetNode;
    const void* unk18;
    HitData hitData;
    const SpellItem* pMeleeImpactEffect;
    float actionPointsCost;
    float fMinActionTime;
    const void* unk110;
    float damageMultiplier;
    float uiLoadedAmmoCount;
    uint8_t attackCount;
};

static_assert(offsetof(VATSCommand, actionType) == 0x04, "VATSCommand::actionType offset");
static_assert(offsetof(VATSCommand, targetHandle) == 0x08, "VATSCommand::targetHandle offset");
static_assert(offsetof(VATSCommand, targetNode) == 0x10, "VATSCommand::targetNode offset");
static_assert(offsetof(VATSCommand, hitData) == 0x20, "VATSCommand::hitData offset");
static_assert(offsetof(VATSCommand, attackCount) == 0x120, "VATSCommand::attackCount offset");

// src: PC_PDB_2019 ActionPoints::IsMeleeAttackAction (0x140699520)
extern "C" bool ActionPoints_IsAttackAction(ActionPoints::Action actionType);

namespace VATSUtils
{
    // src: PC_PDB_2019 0x140fe85b0
    void StopCommandAction(const VATSCommand& command, Actor& attacker);
}

// src: reasoned name for the stateless command removal predicate (lambda in VATS::FreeHeadAction)
struct InvalidCommandPredicate
{
    bool operator()(const VATSCommandPtr& command) const
    {
        return command.pointer == nullptr;
    }
};

// src: PC_PDB_2019 BSTArrayIterator
template <class T>
struct BSTArrayIterator
{
    T* pointer;

    T& operator*() const { return *pointer; }
    T* operator->() const { return pointer; }
    bool operator==(const BSTArrayIterator& other) const { return pointer == other.pointer; }
    bool operator!=(const BSTArrayIterator& other) const { return pointer != other.pointer; }
    BSTArrayIterator& operator--()
    {
        --pointer;
        return *this;
    }
};

// src: PC_PDB_2019 BSTArray members and layout
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> Iterator;

    bool empty() const { return size == 0; }
    T* GetData() const { return static_cast<T*>(this->data); }
    T& operator[](uint32_t index) { return GetData()[index]; }

    Iterator rbegin()
    {
        Iterator it;
        it.pointer = empty() ? nullptr : GetData() + (size - 1);
        return it;
    }

    Iterator rend()
    {
        Iterator it;
        it.pointer = empty() ? nullptr : GetData() - 1;
        return it;
    }

    void Remove(uint32_t index, uint32_t count);

    __forceinline void RemoveRange(uint32_t index, uint32_t count)
    {
        if (count == size) {
            if (GetData()) {
                DestructItems(0, size);
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i)
                GetData()[index + i].~T();
            MoveItems(GetData(), index, index + count, size - (index + count), sizeof(T));
            size -= count;
        }
    }

    __forceinline Iterator RRemoveAt(Iterator it)
    {
        uint32_t index = static_cast<uint32_t>(it.pointer - GetData());
        Remove(index, 1);
        Iterator result;
        result.pointer = empty() ? nullptr : GetData() + (index - 1);
        return result;
    }

    // Q14: Stand-in body for BSTArray::ConditionalRemove<lambda> (0x140fe9d40), a header
    // template defined in VATS.cpp whose body the compiler inspects to see the empty
    // predicate is untouched, keeping the second home slot free for saved registers.
    void ConditionalRemove(const InvalidCommandPredicate& predicate, bool fastRemove)
    {
        T* it = empty() ? nullptr : GetData();
        while (it != (empty() ? nullptr : GetData() + size)) {
            if (predicate(*it)) {
                uint32_t idx = static_cast<uint32_t>(it - GetData());
                if (fastRemove) {
                    Remove(idx, 1);
                    Remove(idx, 1);
                } else {
                    RemoveRange(idx, 1);
                }
                it = empty() ? nullptr : GetData() + idx;
            } else {
                ++it;
            }
        }
    }

private:
    friend class VATS;

    void DestructItems(uint32_t index, uint32_t count);
};

typedef BSTArray<VATSCommandPtr, BSTArrayHeapAllocator> VATSCommandArray;

// src: PC_PDB_2019 VATS layout
class VATS :
    public BSTEventSink<WeaponFiredEvent>,
    public BSTEventSink<ProjectileBeginUpdateEvent>,
    public BSTEventSink<TESHitEvent>,
    public BSTEventSink<TESDeathEvent>,
    public BSTSingletonSDM<VATS, BSTSingletonSDMOpStaticBuffer>
{
protected:
    void FreeHeadAction();

    enum VATS_MODE_ENUM : uint32_t;
    VATSCommandArray CommandsA;
    VATS_MODE_ENUM eMode;
    VATSCameraContext& rCameraContext;
    float fCastingAfterKillDelay;
    NiPointer<Projectile> spFirstProjectile;
    NiPointer<Projectile> spLastProjectile;
    float fFakeShotCounter;
    TESIdleForm* pMeleeAttack;
    NiPointer<BSLight> spVATSLight;
    int iKillCount;
    float fMagicTimeSlowdown;
    float fPlayerMagicTimeSlowdown;
    NiPointer<TESObjectREFR> spVATSTarget;
    NiPointer<Actor> spVATSAttacker;
    NiPointer<Actor> spStranger;
    NiPointer<Projectile> spPredictionProjectile;
    VATSCommandPtr spReloadCommand;
    VATSCommandPtr spSightedCommand;
    float fVATSPlaybackTimer;
    float fVATSCommandTimer;
    bool bProjectileNearTarget;
    bool bApplyCritical;
    bool bFirstAttackExecuted;
    bool bFirstAttackFired;
    bool bReadyForShutdown;
    bool bWantsStranger;
    BSSpinLock kSpinLock;
};

// src: PC_PDB_2019 0x140fe5d50
void VATS::FreeHeadAction()
{
    if (!CommandsA.empty()) {
        if (spVATSAttacker.pointer && ActionPoints_IsAttackAction(CommandsA[0]->actionType)) {
            const VATSCommand& command = *CommandsA[0];
            if (command.attackCount > 0)
                VATSUtils::StopCommandAction(command, *spVATSAttacker.pointer);
        }

        CommandsA.RemoveRange(0, 1);

        const InvalidCommandPredicate predicate;
        CommandsA.ConditionalRemove(predicate, false);

        ObjectRefHandle lastTargetHandle;
        VATSCommandArray::Iterator command = CommandsA.rbegin();
        while (command != CommandsA.rend()) {
            if ((*command)->actionType == ActionPoints::kReload ||
                (*command)->actionType == ActionPoints::kReloadAlternate) {
                if (command == CommandsA.rbegin()) {
                    command = CommandsA.RRemoveAt(command);
                    continue;
                }
                (*command)->targetHandle = lastTargetHandle;
            } else {
                lastTargetHandle = (*command)->targetHandle;
            }
            --command;
        }

        fVATSCommandTimer = 0.0f;
    }
}
}   // namespace ns_VATS_FreeHeadAction
#pragma pop_macro("BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS")

// @f4 0x140fe6220  game/ai/combat/VATS.cpp:2756
namespace ns_VATS_EvaluateCommand {
uint64_t ActionPoints_IsAttackAction(uint32_t);
uint64_t HitData_ClearData(uint64_t);
uint64_t ActionPoints_IsMeleeAttackAction(uint32_t);
uint64_t HitData_InitializeHitData_BSTSmartPointer(uint64_t, uint64_t);
uint64_t Actor_GetAttackDataMap(uint64_t);
uint64_t BGSAttackDataMap_GetBestAttackData(uint64_t, uint64_t);
uint64_t HitData_SetAttackData(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};

extern uint64_t pPlayer_2;

void VATS_EvaluateCommand(uint64_t self, uint64_t aspCommand)
{
    uint64_t spattackData;
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(aspCommand);
    if (!(value101 == 0)) {
        const uint32_t value281 = *reinterpret_cast<const uint32_t*>(value101 + 0x4);
        const uint64_t callResult311 = ActionPoints_IsAttackAction(value281);
        if (!(static_cast<uint8_t>(callResult311) == 0)) {
            const uint64_t value441 = *reinterpret_cast<const uint64_t*>(aspCommand);
            HitData_ClearData((value441 + 0x20));
            const uint64_t value561 = *reinterpret_cast<const uint64_t*>(aspCommand);
            const uint32_t value591 = *reinterpret_cast<const uint32_t*>(value561 + 0x4);
            const uint64_t callResult621 = ActionPoints_IsMeleeAttackAction(value591);
            if (!(static_cast<uint8_t>(callResult621) == 0)) {
                const uint64_t value711 = *reinterpret_cast<const uint64_t*>(aspCommand);
                const uint8_t value741 = *reinterpret_cast<const uint8_t*>(value711 + 0x122);
                if (!((value741 & 2) == 0)) {
                    const uint64_t value831 = pPlayer_2;
                    spattackData = 0;
                    const uint64_t callResult991 = Actor_GetAttackDataMap(value831);
                    const uint64_t value1091 = *reinterpret_cast<const uint64_t*>(callResult991);
                    BGSAttackDataMap_GetBestAttackData(value1091, reinterpret_cast<uintptr_t>(&spattackData));
                    const uint64_t value1171 = *reinterpret_cast<const uint64_t*>(aspCommand);
                    HitData_SetAttackData((value1171 + 0x20), reinterpret_cast<uintptr_t>(&spattackData));
                    const uint64_t value1341 = spattackData;
                    if (!(value1341 == 0)) {
                        const uint32_t atomicValue1441 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value1341)->value));
                        if (!(atomicValue1441 != 0)) {
                            const uint64_t value1501 = *reinterpret_cast<const uint64_t*>(value1341);
                            reinterpret_cast<NiRefObject*>(value1341)->DeleteThis();
                        }
                    }
                }
            }
            const uint64_t value1561 = *reinterpret_cast<const uint64_t*>(aspCommand);
            HitData_InitializeHitData_BSTSmartPointer((value1561 + 0x20), aspCommand);
            const uint64_t value1711 = *reinterpret_cast<const uint64_t*>(aspCommand);
            const uint8_t value1741 = *reinterpret_cast<const uint8_t*>(value1711 + 0x121);
            if (!((value1741 & 1) == 0)) {
                *reinterpret_cast<uint32_t*>(value1711 + 0xe4) = (*reinterpret_cast<const uint32_t*>(value1711 + 0xe4) | 0x20);
            }
            *reinterpret_cast<uint32_t*>(self + 0x68) = 0;
            *reinterpret_cast<uint8_t*>(self + 0xc8) = 0;
        }
    }
}
}   // namespace ns_VATS_EvaluateCommand

// @f4 0x140fe64a0  game/ai/combat/VATS.cpp:3518
namespace ns_VATS_CanPlayerStartVATS {
uint64_t Actor_IsOnMount(uint64_t);
uint64_t Actor_GetCharController(uint64_t);

extern uint8_t bVATSDisable_uValue_str;
extern uint64_t pPlayer_2;

bool VATS_CanPlayerStartVATS(uint64_t self)
{
    bool result;
    const uint32_t value61 = *reinterpret_cast<const uint32_t*>(self + 0x40);
    if (!(value61 != 0)) {
        const uint8_t value151 = bVATSDisable_uValue_str;
        if (!(value151 != 0)) {
            const uint64_t value241 = pPlayer_2;
            const uint64_t callResult311 = Actor_IsOnMount(value241);
            if (!(static_cast<uint8_t>(callResult311) != 0)) {
                const uint64_t value401 = pPlayer_2;
                const uint64_t callResult471 = Actor_GetCharController(value401);
                if (!(callResult471 == 0)) {
                    const uint32_t value571 = *reinterpret_cast<const uint32_t*>(callResult471 + 0x300);
                    if (!((static_cast<uint8_t>((value571 >> 8)) & 1) == 0)) {
                        const uint64_t value701 = *reinterpret_cast<const uint64_t*>(self + 0xa8);
                        result = value701 == 0;
                    } else {
                        result = static_cast<bool>(0);
                    }
                } else {
                    result = static_cast<bool>(0);
                }
            } else {
                result = static_cast<bool>(0);
            }
        } else {
            result = static_cast<bool>(0);
        }
    } else {
        result = static_cast<bool>(0);
    }
    return result;
}
}   // namespace ns_VATS_CanPlayerStartVATS

// @f4 0x140fe6690  game/ai/combat/VATS.cpp:3913
namespace ns_VATS_KillPredictionProjectile {
struct NiRefObject
{
    virtual void Destroy(uint32_t deleteFlags);
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct Projectile
{
    uint8_t formData[0x20];
    NiRefObject references;
};
struct VATS
{
    uint8_t ownerData[0xa8];
    Projectile* spPredictionProjectile;
    void KillPredictionProjectile();
};

void Projectile_Kill(Projectile* reference);
uint32_t* TESObjectREFR_GetHandle(Projectile* reference, uint32_t* handle);
void DeferredDeleter_Add_BSPointerHandle(const uint32_t* handle);

void VATS::KillPredictionProjectile()
{
    if (spPredictionProjectile)
    {
        Projectile_Kill(spPredictionProjectile);
        {
            uint32_t handle;
            DeferredDeleter_Add_BSPointerHandle(TESObjectREFR_GetHandle(spPredictionProjectile, &handle));
        }

        if (spPredictionProjectile)
        {
            NiRefObject* references = &spPredictionProjectile->references;
            spPredictionProjectile = 0;
            if (!(_InterlockedDecrement(&references->m_uiRefCount) & 0x3ff))
                return references->DeleteThis();
        }
    }
}
}   // namespace ns_VATS_KillPredictionProjectile

// @f4 0x140fe6710  game/ai/combat/VATS.cpp:2978
namespace ns_VATS_CalculateProbableKillShot {
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle {
public:
    uint32_t iHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& rhs) : handle(rhs.handle) {}
    bool operator==(const BSPointerHandle& rhs) const { return handle.iHandle == rhs.handle.iHandle; }
    Handle handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class Actor : public TESObjectREFR {
public:
    bool GetEssential(bool abCheckProtected) const;
    float DifficultyLevelAdjustHealthModifier(float afHealthDamage);
    bool WouldKill(float afDamage);
};

class VATSCommand {
public:
    void* vtable;
    BSPointerHandle<TESObjectREFR> hTarget;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pObject;
};

class HitData {
public:
    static float PredictVATSCommandHealthDamage(const BSTSmartPointer<VATSCommand>& aspCommand);
};


struct VATSCommandArray : BSTArrayHeapAllocator, BSTArrayBase {
    typedef BSTSmartPointer<VATSCommand> T;
    BSTArrayIterator<T> begin()
    {
        T* first = 0;
        if (size) {
            first = (T*)data;
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (!size) {
            last = 0;
        } else {
            last = (T*)data + size;
        }
        return BSTArrayIterator<T>(last);
    }
};

class VATS {
public:
    bool CalculateProbableKillShot(Actor* apTarget);

    void* weaponFiredSink;
    void* projectileSink;
    void* hitSink;
    void* deathSink;
    void* singleton;
    VATSCommandArray CommandsA;
};

struct KillShotCalculator {
    Actor* pTarget;
    BSPointerHandle<TESObjectREFR> hTarget;
    float fDamage;
};

// src: PC_PDB_2019 0x140fe6710
bool VATS::CalculateProbableKillShot(Actor* apTarget)
{
    bool bResult = false;
    if (apTarget && !apTarget->GetEssential(false)) {
        uint32_t uiLifeState = (*(const uint32_t*)(apTarget + 0x130) >> 17) & 0xf;
        if (uiLifeState == 0 || uiLifeState == 3 || uiLifeState == 8) {
            KillShotCalculator calculator = { apTarget, apTarget->GetHandle(), 0.0f };
            for (BSTSmartPointer<VATSCommand>& spCommand : CommandsA) {
                VATSCommand* pCommand = spCommand.pObject;
                if (pCommand && pCommand->hTarget == calculator.hTarget) {
                    calculator.fDamage += calculator.pTarget->DifficultyLevelAdjustHealthModifier(
                        HitData::PredictVATSCommandHealthDamage(spCommand));
                }
            }
            if (apTarget->WouldKill(calculator.fDamage)) {
                bResult = true;
            }
        }
    }
    return bResult;
}
}   // namespace ns_VATS_CalculateProbableKillShot

// @f4 0x140fe6aa0  game/ai/combat/VATS.cpp:2908
namespace ns_VATS_ClearCurrentCamera {


template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};


class TESIdleForm;
class VATSCommand;
class VATS
{
public:
    void ClearCurrentCamera();

    void* pEventSinks[4];
    void* pSingletonBuffer;
    BSTArray<void*> CommandsA;
    int eMode;
    VATSCameraContext* rCameraContext;
    float fCastingAfterKillDelay;
    NiPointer<Projectile> spFirstProjectile;
    NiPointer<Projectile> spLastProjectile;
    float fFakeShotCounter;
    TESIdleForm* pMeleeAttack;
    BSLight* spVATSLight;
    int iKillCount;
    float fMagicTimeSlowdown;
    float fPlayerMagicTimeSlowdown;
    TESObjectREFR* spVATSTarget;
    Actor* spVATSAttacker;
    Actor* spStranger;
    Projectile* spPredictionProjectile;
    VATSCommand* spReloadCommand;
    VATSCommand* spSightedCommand;
    float fVATSPlaybackTimer;
    float fVATSCommandTimer;
};

// src: PC_PDB_2019 0x140fe6aa0
void VATS::ClearCurrentCamera()
{
    rCameraContext->ClearContext();
    spFirstProjectile = 0;
    spLastProjectile = 0;
    fVATSCommandTimer = 0.0f;
}
}   // namespace ns_VATS_ClearCurrentCamera

// @f4 0x140fe6f70  game/ai/combat/VATS.cpp:2461
namespace ns_VATS_ExecuteCommandAction {
typedef unsigned char (*Callback)(__int64);
typedef void (*Callback2)(__int64, int, __int64, float);
unsigned char Actor_IsSneaking(__int64);
unsigned char ActionPoints_IsAttackAction(int);
unsigned char ActionPoints_IsMeleeAttackAction(int);
int Actor_RequestDetectionLevel(__int64, __int64, int);
__int64 Actor_GetActionCostActorValue(__int64);
__int64 QVATSCommandSource();
void BSTEventSource_VATSCommand_Notify(__int64, __int64);

void VATS_ExecuteCommandAction(__int64 obj, __int64 arActor, __int64 arCommand, __int64 arActionData)
{
    unsigned char flag;
    __int64 ptr;
    __int64 value;
    if (*(__int64*)(arActionData + 0x18) != 0) {
        *(int*)(arActionData + 0x58) = 2;
        *(unsigned char*)(arCommand + 0x121) &= (unsigned char)247;
        flag = ((Callback)*(__int64*)((char*)*(__int64*)arActionData + 0x28))(arActionData);
        *(unsigned char*)(arCommand + 0x121) &= (unsigned char)239;
        *(unsigned char*)(arCommand + 0x121) |= (unsigned char)((unsigned char)(flag & 1) << 4);
        if ((*(unsigned char*)(arCommand + 0x121) & 16) != 0) {
            if (*(unsigned char *)&((fields::VATS *)obj)->bFirstAttackExecuted == 0) {
                if (ActionPoints_IsAttackAction((unsigned int)*(int*)(arCommand + 4)) != 0) {
                    *(unsigned char *)&((fields::VATS *)obj)->bFirstAttackExecuted = 1;
                    if (*(__int64 *)&((fields::VATS *)obj)->spVATSTarget_m_pObject != 0) {
                        if (ActionPoints_IsMeleeAttackAction((unsigned int)*(int*)(arCommand + 4)) != 0) {
                            if (Actor_IsSneaking(arActor) != 0) {
                                ptr = *(__int64 *)&((fields::VATS *)obj)->spVATSTarget_m_pObject;
                                value = *(unsigned char*)(ptr + 0x1a) == 65 ? ptr : 0;
                                if (value != 0) {
                                    if ((int)(unsigned int)Actor_RequestDetectionLevel(value, arActor, DETECTION_PRIORITY_NORMAL) <= 0) {
                                        *(unsigned char*)(arCommand + 0x122) |= (unsigned char)32;
                                    }
                                }
                            }
                        }
                    }
                }
            }
            ((Callback2)*(__int64*)((char*)*(__int64*)(arActor + 0x58) + 0x30))(arActor + 88, 2, Actor_GetActionCostActorValue(arActor), -*(float*)(arCommand + 0x108));
            BSTEventSource_VATSCommand_Notify(QVATSCommandSource(), arCommand);
        }
    }
}
}   // namespace ns_VATS_ExecuteCommandAction

// @f4 0x140fe70a0  game/ai/combat/VATS.cpp:401
namespace ns_VATSEvents_RegisterForModeChange {
extern unsigned tls_index;                // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;  // thread-local mode change marker // src: PDB 1.10.155

extern void* QModeChangeSource(void);
extern void BSTEventSource_VATSEvents_ModeChange_RegisterSink(void* source, void* arSink);

// VATSEvents::RegisterForModeChange  // src: PDB 1.10.155
void VATSEvents_RegisterForModeChange(void* arSink)
{
    // Save old TLS marker value
    int saved = etMemContextS;
    // Set new marker value
    etMemContextS = 0x66;

    void* source = QModeChangeSource();
    BSTEventSource_VATSEvents_ModeChange_RegisterSink(source, arSink);

    // Restore old marker value
    etMemContextS = saved;
}
}   // namespace ns_VATSEvents_RegisterForModeChange

// @f4 0x140fe7230  game/ai/AIProcess.h:1380
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* target);

int32_t VATS_lambda_de806727_operator_call(void** owner)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*owner);
    return true;
}

// @f4 0x140fe7260  game/ai/AIProcess.h:1395
namespace ns_VATS_lambda_39b21644_operator_call {
struct VisitedItem;

struct ItemVisitor {
    VisitedItem* item;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);

// src: reasoned name (visitor callback: processes the held item and continues)
int VATS_lambda_39b21644_operator_call(ItemVisitor* visitor)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(visitor->item);
    return BSContainer::Continue;
}
}   // namespace ns_VATS_lambda_39b21644_operator_call

// @f4 0x140fe72b0  game/ai/combat/VATS.cpp:207
namespace ns_QModeChangeSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S20_VATS;
extern EventSource src_VATS;
void atexit_anonymous_namespace_QModeChangeSource_src();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* QModeChangeSource()
{
	if (!(S20_VATS & 1))
	{
		S20_VATS |= 1;
		src_VATS.kLock.owningThread = 0;
		src_VATS.kLock.lockCount = 0;
		(void)src_VATS.kLock;
		InitArray(&src_VATS.kSinks);
		InitArray(&src_VATS.kPendingRegister);
		InitArray(&src_VATS.kPendingUnregister);
		src_VATS.ucNotifying = 0;
		atexit_atonexit(atexit_anonymous_namespace_QModeChangeSource_src);
	}
	return &src_VATS;
}
}   // namespace ns_QModeChangeSource

// @f4 0x140fe7350  game/ai/combat/VATS.cpp:213
namespace ns_QVATSCommandSource {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};
struct EventSource
{
	volatile BSSpinLock kLock;
	Array kSinks;
	Array kPendingRegister;
	Array kPendingUnregister;
	uint8_t ucNotifying;
};
extern unsigned int S21_VATS;
extern EventSource src_VATS_2;
void atexit_anonymous_namespace_QVATSCommandSource_src();
int atexit_atonexit(void (*apFunc)());
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
void BSTArrayBase_ctor(BSTArrayBase* apThis);

inline void InitArray(Array* apArray)
{
	BSTArrayHeapAllocator_ctor(&apArray->kAlloc);
	BSTArrayBase_ctor(&apArray->kBase);
}

EventSource* QVATSCommandSource()
{
	if (!(S21_VATS & 1))
	{
		S21_VATS |= 1;
		src_VATS_2.kLock.owningThread = 0;
		src_VATS_2.kLock.lockCount = 0;
		(void)src_VATS_2.kLock;
		InitArray(&src_VATS_2.kSinks);
		InitArray(&src_VATS_2.kPendingRegister);
		InitArray(&src_VATS_2.kPendingUnregister);
		src_VATS_2.ucNotifying = 0;
		atexit_atonexit(atexit_anonymous_namespace_QVATSCommandSource_src);
	}
	return &src_VATS_2;
}
}   // namespace ns_QVATSCommandSource

// @f4 0x140fe73f0  game/ai/combat/VATS.cpp:219
namespace ns_NotifyModeChange {
// src: reasoned layout from this function: the pair passed on
struct ModeChange {
    int32_t eOldMode;    // 00
    int32_t eNewMode;   // 04
};

class PairHandler;
PairHandler* QModeChangeSource();                                          // the handler
void BSTEventSource_VATSEvents_ModeChange_Notify(PairHandler* handler, ModeChange* argument);   // takes the pair

// src: the function's name is not known. Passes the two arguments, as a pair, to the handler from QModeChangeSource.
void NotifyModeChange(int32_t aeOld, int32_t aeNew)
{
    ModeChange evt = { aeOld, aeNew };
    BSTEventSource_VATSEvents_ModeChange_Notify(QModeChangeSource(), &evt);
}
}   // namespace ns_NotifyModeChange

// @f4 0x140fe7420  game/ai/combat/VATS.cpp:225
namespace ns_NotifyVATSCommand {
struct Object;
struct Owner;
Owner* QVATSCommandSource(Object* object);
void BSTEventSource_VATSCommand_Notify(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void NotifyVATSCommand(Object* arCommand)
{
    BSTEventSource_VATSCommand_Notify(QVATSCommandSource(arCommand), arCommand);
}
}   // namespace ns_NotifyVATSCommand

// @f4 0x140fe7b40  game/ai/combat/VATS.cpp:389
namespace ns_GetVATSWeapon {
extern "C" void Actor_GetCurrentWeapon(void* self, void* a, uint32_t b);
extern "C" void* Actor_GetUnarmedWeapon(void* self, void* out);
extern "C" void BGSObjectInstance_operator_assign(void* self, void* a);
extern "C" uint32_t BGSEquipIndex_DEFAULT;

struct Cls {
    void* unk00;
};


struct Out {
    uint64_t unk00;
    void* ptr;
};

extern "C" void* GetVATSWeapon(Cls* self, void* arAttacker)
{
    Actor_GetCurrentWeapon(arAttacker, self, BGSEquipIndex_DEFAULT);
    if (self->unk00 == nullptr) {
        Out out;
        void* rax = Actor_GetUnarmedWeapon(arAttacker, &out);
        BGSObjectInstance_operator_assign(self, rax);
        RefCounted* rc = static_cast<RefCounted*>(out.ptr);
        if (rc != nullptr) {
            if (_InterlockedDecrement(&rc->refCount) == 0) {
                delete reinterpret_cast<TBO_InstanceData*>(rc);
            }
        }
    }
    return self;
}
}   // namespace ns_GetVATSWeapon

// @f4 0x140fe7bb0  game/ai/combat/VATS.cpp:1283
namespace ns_VATSUtils_SetupDeferredPath {
class Actor;
class TESObjectREFR;
class TESBoundObject;
class TESFile;
class TESObjectCELL;
class BSPathingAvoidNodeArray;
class BGSInventoryList;
class ExtraDataList;

// src: PC_PDB_2019 pointer layout for the two references.
template <class T>
class NiPointer
{
public:
    T* m_pObject;

    T* get() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T& operator*() const { return *m_pObject; }
};

// src: modding community form type and form header.
enum FormType : uint8_t
{
    kActorReference = 0x41
};

class TESForm
{
public:
    virtual ~TESForm();

    const TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};

struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }


// src: modding community reference position and reference interfaces.
class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase,
    public ActorValueOwner
{
public:
    BSSpinLock inventoryLock;
    BGSInventoryList* inventoryList;
    ExtraDataList* extraList;
    TESObjectCELL* parentCell;
    NiPointer<NiAVObject> loadedRoot;
    TESObjectCELL* editorCell;
    NiAVObject* current3D;
    void* loadedData;
    NiPoint3 editorPosition;
    NiPoint3 editorRotation;
    TESBoundObject* baseObject;
    float scale;
    NiPoint3 rotation;
    NiPoint3 position;
};

// src: PC_PDB_2019 pathing request type and intrusive ownership.
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest() throw();

    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : ptr(0) {}

    void reset(T* object) throw()
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
        if (ptr && _InterlockedDecrement(&ptr->refCount) == 0)
            delete ptr;
        ptr = object;
    }

    explicit BSTSmartPointer(T* object) throw() : ptr(object)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }

    BSTSmartPointer(const BSTSmartPointer& other) throw() : ptr(other.ptr)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }

    ~BSTSmartPointer() throw()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

private:
    T* ptr;
};


struct FindTriangleForLocationTraversableFilter : FindTriangleForLocationFilter
{
    FindTriangleForLocationTraversableFilter(uint8_t traversalFlags, float maxDeltaZ, float radius) throw();
    bool IsValidTri(const NiPoint3&, const BSNavmesh&, uint16_t, const NiPoint3&);

    uint8_t traversalFlags;
    float maxDeltaZ;
    float radius;
};

class BSPathingLocation
{
public:
    ~BSPathingLocation() throw();
    bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter& filter) throw();

    NiPoint3 location;
    BSPathingCell* cell;
    const BSNavmeshInfo* navMeshInfo;
    uint16_t triangleIndex;
    bool hasValidTriangle;
};

class Pathing
{
public:
    BSPathingLocation MakePathingLocation(const NiPoint3& location, TESObjectREFR* reference) throw();
};

class Actor : public TESObjectREFR
{
public:
    uint8_t GetTraversalFlags() const throw();
    void BuildRequest(const BSTSmartPointer<BSPathingRequest>& request, BSPathingLocation& goal,
                      float radius, BSPathingAvoidNodeArray* avoidNodes, bool flag) throw();
};

class VATS
{
public:
    static bool IsValidGoalLocation(const TESObjectREFR* target, float& navmeshZ) throw();
};

class BGSDeferredPathHelper
{
public:
    bool BuildDeferredPath(Actor& actor, BSTSmartPointer<BSPathingRequest>& request, float timeout, bool defer) throw();
};

namespace VATSUtils
{
    bool SetupDeferredPath(const NiPointer<Actor>& aspVATSAttacker,
                           const NiPointer<TESObjectREFR>& aspVATSTarget, float afRadius);
}

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern Pathing* BSTSingletonSDMBase_pinstanceS_Pathing;
extern BGSDeferredPathHelper VATSUtils_DeferredPathHelper;
extern bool VATSUtils_bWaitingForPath;
extern const float real_42800000;
extern const float real_43340000;
extern const float real_3f800000;
extern float VATSUtils_fDesiredWarpRadius;
extern float VATSUtils_fPathGenerationTimer;
extern NiPoint3 VATSUtils_DeferredPathLoc;

void MemoryManager_UpdateInitState(MemoryManager* manager, unsigned int* initFence) throw();
void* MemoryManager_Allocate(MemoryManager* manager, uint64_t size, uint32_t alignment, bool aligned) throw();
BSPathingRequest* PathingRequest_ctor(void* requestMemory) throw();

// src: PC_PDB_2019 0x140fe7bb0
bool VATSUtils::SetupDeferredPath(const NiPointer<Actor>& aspVATSAttacker,
                                 const NiPointer<TESObjectREFR>& aspVATSTarget, float afRadius)
{
    bool pathDeferred = false;
    float fnavmeshZ;
    if (VATS::IsValidGoalLocation(aspVATSTarget.get(), fnavmeshZ))
    {
        NiPoint3 targetPos;
        targetPos.x = aspVATSTarget->position.x;
        targetPos.y = aspVATSTarget->position.y;
        targetPos.z = fnavmeshZ;
        BSPathingLocation goalLocation = BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(targetPos, aspVATSTarget.get());

        TESObjectREFR* target = aspVATSTarget.get();
        Actor* targetActor = target->formType == kActorReference ? static_cast<Actor*>(target) : 0;
        if (targetActor)
        {
            FindTriangleForLocationTraversableFilter filter(
                targetActor->GetTraversalFlags(), real_43340000, real_42800000);
            goalLocation.ResolveToClosestNavmeshAndTriangle(filter);
        }

        VATSUtils_fDesiredWarpRadius = afRadius;
        const NiPoint3& attackerPosition = aspVATSAttacker->position;
        VATSUtils_DeferredPathLoc.x = attackerPosition.x;
        VATSUtils_DeferredPathLoc.y = attackerPosition.y;
        VATSUtils_DeferredPathLoc.z = attackerPosition.z;

        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        void* requestMemory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x140, 0, false);
        BSTSmartPointer<BSPathingRequest> bsspRequest(requestMemory ? PathingRequest_ctor(requestMemory) : 0);
        aspVATSAttacker->BuildRequest(BSTSmartPointer<BSPathingRequest>(bsspRequest),
                                     goalLocation, VATSUtils_fDesiredWarpRadius, 0, false);

        BSTSmartPointer<BSPathingRequest> deferredRequest(bsspRequest);
        if (VATSUtils_DeferredPathHelper.BuildDeferredPath(*aspVATSAttacker, deferredRequest, real_3f800000, true))
        {
            pathDeferred = true;
            VATSUtils_bWaitingForPath = pathDeferred;
            VATSUtils_fPathGenerationTimer = 0.0f;
        }
    }
    return pathDeferred;
}
}   // namespace ns_VATSUtils_SetupDeferredPath

// @f4 0x140fe83b0  game/ai/combat/VATS.cpp:1516
namespace ns_VATSUtils_WarpAttacker {
extern "C" void Actor_SetHeading_TESObjectREFR(void* a, void* b);
extern "C" void Actor_SettleActorAtLocation(void* self);

extern "C" void VATSUtils_WarpAttacker(void** aspVATSAttacker, void** aspTargetRef, void* arNewPos)
{
    void* obj = *aspVATSAttacker;
    if (obj != nullptr && *aspTargetRef != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void(*Fn)(void*, void*, uint8_t);
        Fn fn = reinterpret_cast<Fn>(vtable[0x650 / 8]);
        fn(obj, arNewPos, 1);
        Actor_SetHeading_TESObjectREFR(*aspVATSAttacker, *aspTargetRef);
        Actor_SettleActorAtLocation(*aspVATSAttacker);
    }
}
}   // namespace ns_VATSUtils_WarpAttacker

// @f4 0x140fe8410  game/ai/combat/VATS.cpp:1535
namespace ns_VATSUtils_ApplyPathStraightLine {
struct Arg1;
struct TESObjectREFR;
struct Object;
class Actor;
struct Localm18;

struct Arg1
{
	TESObjectREFR* p0;
};

struct TESObjectREFR
{
	char pad00[0xd0];
	float data_Location_x;
	float data_Location_y;
	float data_Location_z;
};

struct Object
{
	Actor* p0;
};

class Actor
{

public:
	virtual void V0();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void V5();
	virtual void V6();
	virtual void InitializeData();
	virtual void ClearData();
	virtual void Load();
	virtual void LoadPartial();
	virtual void LoadEdit();
	virtual void CreateDuplicateForm();
	virtual void AddChange();
	virtual void RemoveChange();
	virtual void FindInFileFast();
	virtual void CheckSaveGame();
	virtual void SaveGame();
	virtual void LoadGame();
	virtual void InitLoadGame();
	virtual void FinishLoadGame();
	virtual void Revert();
	virtual void InitItemImpl();
	virtual void GetRevertFile();
	virtual void GetDescriptionOwnerFile();
	virtual void GetSavedFormType();
	virtual void GetFormDetailedString();
	virtual void GetKnown();
	virtual void GetRandomAnim();
	virtual void GetPlayable();
	virtual void IsHeadingMarker();
	virtual void IsHeadtrackMarker();
	virtual void GetDangerous();
	virtual void QHasCurrents();
	virtual void GetObstacle();
	virtual void QIsLODLandObject();
	virtual void GetOnLocalMap();
	virtual void GetMustUpdate();
	virtual void SetOnLocalMap();
	virtual void GetIgnoredBySandbox();
	virtual void SetDelete();
	virtual void SetAltered();
	virtual void SaveObjectBound();
	virtual void LoadObjectBound();
	virtual void SavePreviewTransform();
	virtual void LoadPreviewTransform();
	virtual void IsBoundObject();
	virtual void IsObject();
	virtual void IsMagicItem();
	virtual void IsWater();
	virtual void V50();
	virtual void V51();
	virtual void GetRefCount();
	virtual void GetTextForParsedSubTag();
	virtual void Copy();
	virtual void BelongsInGroup();
	virtual void CreateGroupData();
	virtual void GetFormEditorIDLength();
	virtual void GetFormEditorID();
	virtual void SetFormEditorID();
	virtual void IsParentForm();
	virtual void IsParentFormTree();
	virtual void IsFormTypeChild();
	virtual void LoopingActivate();
	virtual void Activate();
	virtual void SetFormID();
	virtual void GetObjectTypeName();
	virtual void QAvailableInGame();
	virtual void GetObjectTemplate();
	virtual void GetPreviewTransform();
	virtual void GetSoundTagComponent();
	virtual void GetFilledSlots();
	virtual void GetFilledSlotsImpl();
	virtual void GetDesirability();
	virtual void Predestroy();
	virtual void PreModelLoaderQueueing();
	virtual void V76();
	virtual void V77();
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
	virtual void V112();
	virtual void V113();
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
	virtual void V139();
	virtual void V140();
	virtual void GetFullyLoaded3D();
	virtual void Is3rdPersonVisible();
	virtual void PopulateGraphProjectsToLoad();
	virtual void GetTESModel();
	virtual void GetVisualsRace();
	virtual void GetPhysicsTransform();
	virtual void GetBoundMin();
	virtual void GetBoundMax();
	virtual void GetBehaviorRootNameOverrides();
	virtual void GetBehaviorRootNameReplacement();
	virtual void GetBehaviorRootData();
	virtual void OnHeadInitialized();
	virtual void InitNonNPCAnimation();
	virtual void CheckAndFixSkinAndBoneOrder();
	virtual void ModifyAnimationUpdateData();
	virtual void ShouldSaveAnimationOnUnloading();
	virtual void ShouldSaveAnimationOnSaving();
	virtual void ShouldPerformRevert();
	virtual void UpdateAnimation();
	virtual void CollectPickNodes();
	virtual void V161();
	virtual void V162();
	virtual void GetCurrentBiped();
	virtual void SetBiped();
	virtual void AttachWeapon();
	virtual void RemoveWeapon();
	virtual void CreateInventoryList();
	virtual void DestroyInventoryList();
	virtual void SetRunsInLow();
	virtual void SetObjectReference();
	virtual void MoveHavok();
	virtual void GetLinearVelocity();
	virtual void ApplyMovementDelta();
	virtual void SetActionComplete();
	virtual void SetMovementComplete();
	virtual void Disable();
	virtual void ResetInventory();
	virtual void GetCurrent3D();
	virtual void V179();
	virtual void V180();
	virtual void V181();
	virtual void V182();
	virtual void OnAddCellPerformQueueReference();
	virtual void DoMoveToHigh();
	virtual void TryMoveToMiddleLow();
	virtual void TryChangeSkyCellActorsProcessLevel();
	virtual void SetDisplayGeometry();
	virtual void TryUpdateActorLastSeenTime();
	virtual void SaveGameTest();
	virtual void GetSaveParentCell();
	virtual void SetParentCell();
	virtual void IsDead();
	virtual void ProcessInWater();
	virtual void ApplyCurrent();
	virtual void GetDecalGroup();
	virtual void InitDefaultWornImpl();
	virtual void HasKeywordHelper();
	virtual void PlayPickUpSound();
	virtual void GetHeading();
	virtual void SetAvoidanceDisabled();
	virtual void DrawWeaponMagicHands();
	virtual void SetPosition(void*, unsigned char);
};

struct Localm18
{
	float f0;
	float f4;
	float f8;
	char pad0c[0x4];
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_Pathing;
unsigned char Pathing_FindSafeStraightLinePathPoint_TESObjectREFR(unsigned __int64, Actor*, TESObjectREFR*, float, void*);
void Actor_SetHeading_TESObjectREFR(Actor*, TESObjectREFR*);
void Actor_SettleActorAtLocation(Actor*);

void VATSUtils_ApplyPathStraightLine(Object* aspVATSAttacker, Arg1* aspTargetRef, float afRadius)
{
	Localm18 newPos;
	unsigned char tESObjectREFR = Pathing_FindSafeStraightLinePathPoint_TESObjectREFR(BSTSingletonSDMBase_pinstanceS_Pathing, aspVATSAttacker->p0, aspTargetRef->p0, afRadius, &newPos);
	if (!(unsigned char)tESObjectREFR)
	{
	TESObjectREFR* v0 = aspTargetRef->p0;
	newPos.f0 = aspTargetRef->p0->data_Location_x;
	float fd42 = v0->data_Location_y;
	newPos.f4 = fd42;
	float fd82 = v0->data_Location_z;
	newPos.f8 = fd82;
	}
	Actor* v3 = aspVATSAttacker->p0;
	if (v3)
	{
	if (aspTargetRef->p0)
	{
	v3->SetPosition(&newPos, 1);
	Actor_SetHeading_TESObjectREFR(aspVATSAttacker->p0, aspTargetRef->p0);
	Actor_SettleActorAtLocation(aspVATSAttacker->p0);
	}
	}
}
}   // namespace ns_VATSUtils_ApplyPathStraightLine

// @f4 0x140fe8680  game/ai/combat/VATS.cpp:1581
namespace ns_VATSUtils_OnINIChange {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Setting;
struct Object2;

struct Setting
{
    uint8_t pad0[0x8];
    int uValue_i; // +0x8
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern Object2* BSTSingletonSDMBase_pinstanceS_VATS;
extern int bVATSCriticalDeathPlayback_uValue_str;
void TESObjectREFR_Events_RegisterForHit(void*);
void TESObjectREFR_Events_UnregisterForHit(void*);

void VATSUtils_OnINIChange(const Setting& arSetting)
{
    if (arSetting.uValue_i == bVATSCriticalDeathPlayback_uValue_str)
    {
        if ((*(unsigned char*)&arSetting.uValue_i) != 0)
        {
            if (BSTSingletonSDMBase_pinstanceS_VATS != 0)
            {
                TESObjectREFR_Events_RegisterForHit(&BSTSingletonSDMBase_pinstanceS_VATS->m10);
                return;
            }
            TESObjectREFR_Events_RegisterForHit(BSTSingletonSDMBase_pinstanceS_VATS);
            return;
        }
        if (BSTSingletonSDMBase_pinstanceS_VATS != 0)
        {
            TESObjectREFR_Events_UnregisterForHit(&BSTSingletonSDMBase_pinstanceS_VATS->m10);
            return;
        }
        TESObjectREFR_Events_UnregisterForHit(BSTSingletonSDMBase_pinstanceS_VATS);
        return;
    }
}
}   // namespace ns_VATSUtils_OnINIChange

// @f4 0x140fe86e0  game/ai/combat/VATS.cpp:1830
namespace ns_VATS_lambda_bbf9dfaf_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    int m0; // +0x0
    int m4; // +0x4
    uint8_t pad8[0x11a];
    unsigned char m122; // +0x122
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    void* m0; // +0x0
};


void* BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(void*, void*);

bool VATS_lambda_bbf9dfaf_operator_call(Object3* apArg1, Object* aspQueueCommand)
{
    if (((aspQueueCommand->m0->m4 != 0xb && aspQueueCommand->m0->m4 != 5) && (aspQueueCommand->m0->m122 & 1) == 0) && aspQueueCommand->m0 != apArg1->m0->m0)
    {
        void* value4 = aspQueueCommand->m0;
        Object4* value5 = apArg1->m0;
        void* value6 = apArg1->m0->m0;
        if (aspQueueCommand->m0 != 0)
        {
            void* value = aspQueueCommand->m0;
            void* value2 = apArg1->m0;
            void* value3 = apArg1->m0->m0;
            _InterlockedIncrement((long*)&aspQueueCommand->m0->m0);
            value4 = value;
            value5 = (Object4*)value2;
            value6 = value3;
        }
        value5->m0 = value4;
        BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(value6, value5);
    }
    return (apArg1->m0->m0 == 0);
}
}   // namespace ns_VATS_lambda_bbf9dfaf_operator_call

// @f4 0x140fe8990  game/ai/combat/VATS.cpp:3164
namespace ns_VATSUtils_CreatePredictionProjectile {
struct PhysicsWorld;
struct PhysicsSystem;
struct bhkNPCollisionObject;
class ProjectileLaunchData;
struct hknpPhysicsSystemData;
class Projectile;
template <class T> class NiPointer;

extern __declspec(thread) int32_t etMemContextS;
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern unsigned char MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern unsigned char hkContainerHeapAllocator_s_alloc;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern void MemoryManager_UpdateInitState(void* manager, int32_t* state);
extern void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
extern void* TESObjectREFR_operator_new(size_t size);
extern Projectile* ArrowProjectile_ctor_ProjectileLaunchData(void* storage, const ProjectileLaunchData* setup);
extern Projectile* BeamProjectile_ctor(void* storage, const ProjectileLaunchData* setup);
extern Projectile* MissileProjectile_ctor_ProjectileLaunchData(void* storage, const ProjectileLaunchData* setup);
extern NiPointer<Projectile>* NiPointer_Projectile_operator_assign_TESObjectWEAP(NiPointer<Projectile>* pointer, Projectile* projectile);
extern hknpPhysicsSystemData* hknpPhysicsSystemData_ctor_CellHfCollision(void* storage);
extern PhysicsSystem* bhkPhysicsSystem_ctor_hknpPhysicsSystemData(void* storage, hknpPhysicsSystemData* data);
extern bhkNPCollisionObject* bhkNPCollisionObject_ctor(void* storage, uint32_t flags, PhysicsSystem* system);
extern uint32_t Projectile_GetCollisionLayer(Projectile* projectile);
extern void Projectile_SetCollisionController(Projectile* projectile, bhkNPCollisionObject* collision);
extern void Projectile_SetPosition(Projectile* projectile, void* launchPosition);
extern const void* Projectile_GetProjectileBase(Projectile* projectile);
extern PhysicsWorld* TESObjectCELL_GetbhkWorld(void* worldOwner);

struct AllocationContext {
    int32_t previous;
    void Enter(int32_t category) {
        previous = etMemContextS;
        etMemContextS = category;
    }
    void Leave() { etMemContextS = previous; }
};

static inline void* Allocate(size_t size, uint32_t alignment, bool aligned) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, alignment, aligned);
}

struct ReferenceHandle {
    const uintptr_t* dispatch;
    volatile long references;
    void Release() {
        if (((_InterlockedExchangeAdd(&references, -1) - 1) & 0x3ff) == 0) {
            typedef void (*Destroy)(ReferenceHandle*);
            reinterpret_cast<Destroy>(dispatch[1])(this);
        }
    }
};

struct HavokReference {
    const uintptr_t* dispatch;
    union {
        volatile long sizeAndCount;
        struct {
            uint16_t count;
            uint16_t allocationSize;
        } parts;
    };

    void Retain() {
        if (parts.allocationSize != 0) {
            long previous;
            long replacement;
            do {
                previous = sizeAndCount;
                replacement = (previous & ~0xffff) | ((static_cast<uint32_t>(previous) + 1u) & 0xffffu);
            } while (_InterlockedCompareExchange(&sizeAndCount, replacement, previous) != previous);
        }
    }

    void Release() {
        if (parts.allocationSize != 0) {
            long previous;
            long replacement;
            do {
                previous = sizeAndCount;
                replacement = (previous & ~0xffff) | ((static_cast<uint32_t>(previous) - 1u) & 0xffffu);
            } while (_InterlockedCompareExchange(&sizeAndCount, replacement, previous) != previous);
            if (static_cast<uint16_t>(replacement) == 0) {
                typedef void (*Destroy)(HavokReference*);
                reinterpret_cast<Destroy>(dispatch[3])(this);
            }
        }
    }
};

class Projectile {
public:
    const uintptr_t* dispatch;

    template<class T>
    T& Field(size_t offset) { return *reinterpret_cast<T*>(reinterpret_cast<char*>(this) + offset); }

    ReferenceHandle& Handle() { return Field<ReferenceHandle>(0x20); }
    void* LaunchPosition() { return &Field<float>(0xd0); }
    float& LaunchLimit() { return Field<float>(0x220); }
    uint32_t& SimulationState() { return Field<uint32_t>(0x228); }
    uint64_t& RuntimeFlags() { return Field<uint64_t>(0x260); }

    void AttachToWorld(void* worldOwner) {
        typedef void (*Attach)(Projectile*, void*);
        reinterpret_cast<Attach>(dispatch[0x5f8 / sizeof(uintptr_t)])(this, worldOwner);
    }

    uint32_t CollisionLayer() {
        typedef uint32_t (*Layer)(Projectile*);
        return reinterpret_cast<Layer>(dispatch[0x700 / sizeof(uintptr_t)])(this);
    }

    HavokReference* CollisionShape() {
        typedef HavokReference* (*Shape)(Projectile*);
        return reinterpret_cast<Shape>(dispatch[0x708 / sizeof(uintptr_t)])(this);
    }
};

template <class T>
class NiPointer {
public:
    T* object;

    void Clear() {
        T* previous = object;
        if (previous) {
            object = 0;
            previous->Handle().Release();
        }
    }
    void Reset(T* replacement) {
        if (object != replacement) {
            T* previous = object;
            if (replacement)
                _InterlockedIncrement(&replacement->Handle().references);
            object = replacement;
            if (previous)
                previous->Handle().Release();
        }
    }
};

struct HavokArrayStorage {
    void* entries;
    int32_t count;
    uint32_t capacityAndFlags;
};

extern void hkArrayUtil_reserveMore(void* allocator, HavokArrayStorage* array, uint32_t elementSize);
extern void hknpBodyCinfo_ctor(void* body);
extern void hknpMaterial_ctor(void* material);

template<class T>
struct HavokArray {
    HavokArrayStorage storage;

    T* EndSlot() {
        if (storage.count == static_cast<int32_t>(storage.capacityAndFlags & 0x3fffffff))
            hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, &storage, sizeof(T));
        return static_cast<T*>(storage.entries) + storage.count;
    }

    T& operator[](int32_t index) { return static_cast<T*>(storage.entries)[index]; }
};

struct __declspec(align(16)) PhysicsMaterial {
    unsigned char properties[0x50];
};

struct MotionId {
    uint32_t value;
    explicit MotionId(uint32_t v) { value = v; }
    MotionId& operator=(const MotionId& other) { value = other.value; return *this; }
    static const MotionId Invalid() { return MotionId(0x7fffffff); }
};

struct __declspec(align(16)) PhysicsBodyInfo {
    HavokReference* shape;
    uint32_t bodyId;
    MotionId motionId;
    uint8_t qualityId;
    uint8_t flags;
    uint16_t materialId;
    uint32_t collisionFilter;
    unsigned char settings[0x48];
};

struct hknpPhysicsSystemData : HavokReference {
    HavokArray<PhysicsMaterial> materials;
    HavokArrayStorage m_motionProperties;
    HavokArrayStorage m_motionCinfos;
    HavokArray<PhysicsBodyInfo> bodies;
    HavokArrayStorage m_constraintCinfos;
    HavokArray<HavokReference*> referencedObjects;
};

struct HavokHeap {
    const uintptr_t* dispatch;

    void* Allocate(uint32_t size) {
        typedef void* (*AllocateBlock)(HavokHeap*, uint32_t);
        return reinterpret_cast<AllocateBlock>(dispatch[1])(this, size);
    }
};

struct HavokMemoryRouter {
    HavokHeap& Heap() {
        return **reinterpret_cast<HavokHeap**>(reinterpret_cast<char*>(this) + 0x58);
    }
};

struct WorldState {
    void* CurrentWorldOwner() {
        return *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0xb8);
    }
};

extern WorldState* pPlayer_2;

struct bhkNPCollisionObject {
    const uintptr_t* dispatch;

    void Attach(void* worldOwner) {
        typedef void (*AttachToWorld)(bhkNPCollisionObject*, PhysicsWorld*);
        if (worldOwner && TESObjectCELL_GetbhkWorld(worldOwner)) {
            const uintptr_t* methods = dispatch;
            PhysicsWorld* world = TESObjectCELL_GetbhkWorld(worldOwner);
            reinterpret_cast<AttachToWorld>(methods[0x170 / sizeof(uintptr_t)])(this, world);
        }
    }
};

class BGSProjectile {
public:
    enum BGSProjectileFlags {
        kMissile = 0x10000,
        kBeam = 0x40000,
        kArrow = 0x400000
    };
};

namespace VATSUtils {
void CreatePredictionProjectile(BGSProjectile::BGSProjectileFlags aeMotionType, ProjectileLaunchData& arLaunchData,
                                NiPointer<Projectile>& aspProjectile);
}

// src: PC_PDB_2019 0x140fe8990
void VATSUtils::CreatePredictionProjectile(BGSProjectile::BGSProjectileFlags aeMotionType,
                                           ProjectileLaunchData& arLaunchData, NiPointer<Projectile>& aspProjectile) {

    AllocationContext projectileContext;
    projectileContext.Enter(0x6a);
    aspProjectile.Reset(0);

    void* worldOwner = pPlayer_2->CurrentWorldOwner();
    if (worldOwner) {
        switch (aeMotionType) {
        case BGSProjectile::kMissile: {
            void* storage = Allocate(0x2c0, 16, true);
            aspProjectile.Reset(storage ? MissileProjectile_ctor_ProjectileLaunchData(storage, &arLaunchData) : 0);
            break;
        }
        case BGSProjectile::kBeam: {
            void* storage = Allocate(0x380, 16, true);
            Projectile* projectile = storage ? BeamProjectile_ctor(storage, &arLaunchData) : 0;
            NiPointer_Projectile_operator_assign_TESObjectWEAP(&aspProjectile, projectile);
            aspProjectile.object->RuntimeFlags() |= 1;
            break;
        }
        case BGSProjectile::kArrow: {
            void* storage = TESObjectREFR_operator_new(0x2d0);
            NiPointer_Projectile_operator_assign_TESObjectWEAP(&aspProjectile, storage ? ArrowProjectile_ctor_ProjectileLaunchData(storage, &arLaunchData) : 0);
            break;
        }
        }
    }

    if (aspProjectile.object) {
        aspProjectile.object->AttachToWorld(worldOwner);
        aspProjectile.object->SimulationState() = 0;
        aspProjectile.object->RuntimeFlags() |= 0x20000;
        aspProjectile.object->RuntimeFlags() |= 0x100000;
        aspProjectile.object->RuntimeFlags() |= 0x200000;
        HavokReference* shape = aspProjectile.object->CollisionShape();

        HavokMemoryRouter* router = static_cast<HavokMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* dataStorage = router->Heap().Allocate(0x78);
        hknpPhysicsSystemData* data = dataStorage ? hknpPhysicsSystemData_ctor_CellHfCollision(dataStorage) : 0;
        PhysicsBodyInfo* bodySlot = data->bodies.EndSlot();
        if (bodySlot)
            hknpBodyCinfo_ctor(bodySlot);
        PhysicsBodyInfo& body = data->bodies[data->bodies.storage.count++];
        Projectile* projectile = aspProjectile.object;
        const uint32_t layer = projectile->CollisionLayer();
        body.collisionFilter = (layer << 16) | Projectile_GetCollisionLayer(projectile);
        body.motionId = MotionId::Invalid();
        body.shape = shape;
        body.materialId = static_cast<uint16_t>(data->materials.storage.count);

        PhysicsMaterial* materialSlot = data->materials.EndSlot();
        if (materialSlot)
            hknpMaterial_ctor(materialSlot);
        ++data->materials.storage.count;

        if (shape)
            shape->Retain();
        HavokReference** shapeSlot = data->referencedObjects.EndSlot();
        if (shapeSlot) {
            if (shape)
                shape->Retain();
            *shapeSlot = shape;
        }
        ++data->referencedObjects.storage.count;
        if (shape)
            shape->Release();

        void* systemStorage = Allocate(0x28, 0, false);
        PhysicsSystem* system = systemStorage ? bhkPhysicsSystem_ctor_hknpPhysicsSystemData(systemStorage, data) : 0;
        data->Release();

        AllocationContext collisionContext;
        collisionContext.Enter(0x41);
        void* collisionStorage = Allocate(0x30, 0, false);
        bhkNPCollisionObject* collision = collisionStorage ? bhkNPCollisionObject_ctor(collisionStorage, 0, system) : 0;
        Projectile_SetCollisionController(aspProjectile.object, collision);
        collision->Attach(worldOwner);
        collisionContext.Leave();

        Projectile_SetPosition(aspProjectile.object, aspProjectile.object->LaunchPosition());
        const void* projectileBase = Projectile_GetProjectileBase(aspProjectile.object);
        const float limit = *reinterpret_cast<const float*>(static_cast<const char*>(projectileBase) + 0xcc);
        float clamped = 10000.0f;
        if (!(limit > clamped))
            clamped = limit >= 0.0f ? limit : 0.0f;
        aspProjectile.object->LaunchLimit() = clamped;
    }

    projectileContext.Leave();
}
}   // namespace ns_VATSUtils_CreatePredictionProjectile

// @f4 0x140fe9710  game/ai/combat/VATS.cpp:4130
namespace ns_VATS_lambda_373211b8_operator_call {
bool VATS_IsValidForCritical(void* object);

struct FlagsOwner122
{
    uint8_t unk000[0x122];
    uint8_t flags122;
};

struct StateHolder
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    uint8_t unkC8;
    uint8_t stateFlag;
};

struct Wrapper
{
    StateHolder* holder;
};

int VATS_lambda_373211b8_operator_call(Wrapper* wrapper, FlagsOwner122** aspCommand)
{
    FlagsOwner122* owner = *aspCommand;
    wrapper->holder->stateFlag = VATS_IsValidForCritical(owner);
    if (wrapper->holder->stateFlag == 0)
    {
        uint8_t flags = (*aspCommand)->flags122;
        if ((flags & 2) == 0 && (flags & 4) == 0)
            return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_VATS_lambda_373211b8_operator_call

// @f4 0x140fe9790  bsmain/BSQueuedResourceCollection.h:216
namespace ns_VATS_lambda_47f40be4_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool VATS_lambda_47f40be4_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_VATS_lambda_47f40be4_operator_call

// @f4 0x140fe9810  bsmain/BSQueuedResourceCollection.h:216
namespace ns_VATS_lambda_7cb89c0d_operator_call {
// The shared reference store, reached opaquely: this unit only uses the entry
// table that starts 0x200 bytes into it, and passes that table on by address.
extern "C" char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t identity);

// Files the slot's entry in the store's table under the owner's identity word.
// Nothing was consumed either way, so the answer is always false.
bool VATS_lambda_7cb89c0d_operator_call(uint32_t* owner, void** aHandle)
{
    void* entry = *aHandle;

    if (entry)
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, *owner);
    return false;
}
}   // namespace ns_VATS_lambda_7cb89c0d_operator_call

// @f4 0x140fe9890  bsmain/BSQueuedResourceCollection.h:216
namespace ns_VATS_lambda_d6f8a9fa_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool VATS_lambda_d6f8a9fa_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_VATS_lambda_d6f8a9fa_operator_call

// @f4 0x140fe9940  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VATS_lambda_16a89e48_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool VATS_lambda_16a89e48_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_VATS_lambda_16a89e48_operator_call

// @f4 0x140fe9960  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VATS_lambda_16a89e48_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool VATS_lambda_16a89e48_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_VATS_lambda_16a89e48_helper_func_cdecl

// @f4 0x140fe99b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VATS_lambda_61195e75_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool VATS_lambda_61195e75_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_VATS_lambda_61195e75_operator_call

// @f4 0x140fe9a00  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool VATS_lambda_61195e75_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}

// @f4 0x140fe9a60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VATS_lambda_e4191778_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool VATS_lambda_e4191778_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_VATS_lambda_e4191778_operator_call

// @f4 0x140fe9ab0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_VATS_lambda_e4191778_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool VATS_lambda_e4191778_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_VATS_lambda_e4191778_helper_func_cdecl

// @f4 0x140fe9b70  game/ai/AIProcess.h:1441
namespace ns_VATS_lambda_4684ee5d_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int VATS_lambda_4684ee5d_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_VATS_lambda_4684ee5d_operator_call

// @f4 0x140fe9bb0  game/ai/AIProcess.h:1453
namespace ns_VATS_lambda_01e81396_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int VATS_lambda_01e81396_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_VATS_lambda_01e81396_operator_call

// @f4 0x140fe9bf0  game/ai/AIProcess.h:1441
namespace ns_VATS_lambda_4d7d0ad2_operator_call {
// src: PDB 1.10.155
struct TESForm {
    void* __vftable;              // +0x00
    char pad[0x12];
    unsigned char cFormType;      // +0x1a
};

// src: PDB 1.10.155
struct EquippedWeaponArrayHolder {
    void* pArray;                 // +0x00
};

// src: PDB 1.10.155
struct TBO_InstanceData {
    EquippedWeaponArrayHolder* dtr_TBO_InstanceData;  // +0x00
};

// src: PDB 1.10.155
struct BGSObjectInstance {
    TESForm* pObject;                 // +0x00
    TBO_InstanceData* spInstanceData; // +0x08
};

// src: PDB 1.10.155
struct EquippedItem {
    BGSObjectInstance Item;           // +0x00
};

extern "C" void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* array, const EquippedItem* item);

// <lambda_4d7d0ad265bbcd269abaa4feb1e52c4f>::operator()  // src: PDB 1.10.155
__int64 VATS_lambda_4d7d0ad2_operator_call(const EquippedItem* arEquippedItem, const EquippedItem* a2)
{
    const TESForm* itemForm = arEquippedItem->Item.pObject;
    const TESForm* weaponForm = a2->Item.pObject;
    unsigned char itemType = *(const unsigned char*)&itemForm->__vftable;
    if (weaponForm->cFormType == itemType)
    {
        TBO_InstanceData* instance = arEquippedItem->Item.spInstanceData;
        void* array = instance->dtr_TBO_InstanceData->pArray;
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(array, a2);
    }
    return BSContainer::Continue;
}
}   // namespace ns_VATS_lambda_4d7d0ad2_operator_call

// @f4 0x140fe9c80  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_VATS {
// A reference-counted object the array keeps pointers to.
struct VATSCommand {
    long uiRefCount;
};

// The array's element: keeps its object alive for as long as it is stored.
struct LocalObjectPointer {
    VATSCommand* object;

    explicit LocalObjectPointer(VATSCommand* value) : object(value)
    {
        if (value)
            _InterlockedIncrement(&value->uiRefCount);
    }
};

// A BSTArray of ObjectPointer on the heap allocator.
struct ObjectPointerArray : BSTArrayHeapAllocator {
    BSTArrayBase base;
};

// Appends an object pointer, growing the block when needed; returns its index, or -1.
uint32_t BSTArray_Add_VATSCommand(ObjectPointerArray* array, VATSCommand* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    uint32_t index = array->base.AddUninitialized(allocator, array->capacity, sizeof(LocalObjectPointer));
    if (index != uint32_t(-1))
        new (static_cast<LocalObjectPointer*>(array->data) + index) LocalObjectPointer(aP0);
    return index;
}
}   // namespace ns_BSTArray_Add_VATS

// @f4 0x140fe9cf0  bscore/bstarrayalg.h:364
namespace ns_AddUnique_BSTObjectArenaScrapAlloc_32 {

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
    Handle handle;
};



template <class T, class Allocator, unsigned PageSize>
class BSTObjectArena : public Allocator {
    struct Page {
        T items[PageSize];
        Page* next;
    };

    Page* head;
    Page** tailLink;
    Page* tail;
    Page* freePages;
    T* write;
    T* read;
    uint32_t count;

    void* Reserve();

public:
    uint32_t size() const { return count; }

    T* Allocate(const T& value)
    {
        return ::new (Reserve()) T(value);
    }
};


template <class T, class Equal, class Allocator, class U, unsigned PageSize>
unsigned Find(const BSTObjectArena<T, Allocator, PageSize>& arena, const U& value, const Equal& equal);

template <class T, class Allocator, unsigned PageSize>
unsigned AddUnique(BSTObjectArena<T, Allocator, PageSize>& arena, const T& value);

// src: PC_PDB_2019 0x140fe9cf0
template <>
unsigned AddUnique<BSPointerHandle<TESObjectREFR>, BSTObjectArenaScrapAlloc, 32>(
    BSTObjectArena<BSPointerHandle<TESObjectREFR>, BSTObjectArenaScrapAlloc, 32>& arena,
    const BSPointerHandle<TESObjectREFR>& value)
{
    typedef BSPointerHandle<TESObjectREFR> Handle;
    const ArrayEqualFunctor<Handle, Handle> equal;
    unsigned index = Find(arena, value, equal);
    if (index == unsigned(-1)) {
        index = arena.size();
        arena.Allocate(value);
    }
    return index;
}
}   // namespace ns_AddUnique_BSTObjectArenaScrapAlloc_32

// @f4 0x140fe9d40  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_VATSCommand {
struct NiAVObject {
  virtual ~NiAVObject();
  virtual void DeleteThis();
  long m_uiRefCount;
};
struct HitData {
  unsigned char data[0x78];
};
struct VATSCommand {
  long references;
  unsigned char state[12];
  NiAVObject *owner;
  void *context;
  HitData action;
  VATSCommand *linkedCommand;
};
struct CommandHeap;
extern CommandHeap MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void HitData_ClearVATSCommand(HitData *);
extern void HitData_dtor(HitData *);
extern void MemoryManager_UpdateInitState(CommandHeap *, int *);
extern void MemoryManager_Deallocate(CommandHeap *, void *, bool);

struct CommandList;
struct CommandIterator {
  VATSCommand **entry;
  CommandIterator(CommandList &list, unsigned index);
  CommandIterator(const CommandIterator &other) : entry(other.entry) {}
  ~CommandIterator() {}
  CommandIterator &operator=(const CommandIterator &rhs) {
    if (this != &rhs)
      entry = rhs.entry;
    return *this;
  }
  bool operator!=(const CommandIterator &rhs) const {
    return entry != rhs.entry;
  }
};
struct CommandList : BSTArrayHeapAllocator, BSTArrayBase {
  VATSCommand **entries() const { return static_cast<VATSCommand **>(data); }
};
inline CommandIterator::CommandIterator(CommandList &list, unsigned index) {
  entry = !list.size ? 0 : list.entries() + index;
}
struct CommandVisitor;
extern unsigned VATS_lambda_e0e0cb45_operator_call(CommandVisitor *, VATSCommand **, bool *);
extern void BSTArray_DestructItems_VATSCommand(CommandList *, unsigned, unsigned);

void BSTArray_ConditionalRemove_VATSCommand(CommandList *list, CommandVisitor *aFunctor, bool abRemoveFast) {
  CommandIterator curr(*list, 0u);
  unsigned action = 1;
  while (curr != CommandIterator(*list, list->size) && action == 1) {
    bool erase = false;
    action = VATS_lambda_e0e0cb45_operator_call(aFunctor, curr.entry, &erase);
    if (erase) {
      if (abRemoveFast) {
        unsigned index = static_cast<unsigned>(curr.entry - list->entries());

        unsigned remaining = list->size - index - 1;
        unsigned move = remaining < 1 ? remaining : 1;
        VATSCommand *command = list->entries()[index];
        if (command) {
          if (command->references == 2 && command->linkedCommand == command)
            HitData_ClearVATSCommand(&command->action);
          if (_InterlockedDecrement(&command->references) == 0) {
            HitData_dtor(&command->action);
            NiAVObject *owner = command->owner;
            if (owner && _InterlockedDecrement(&owner->m_uiRefCount) == 0)
              owner->DeleteThis();
            if (MemoryManager_Instance_uiinitFence != 2)
              MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, command, false);
          }
        }
        list->MoveItems(list->data, index, list->size - move, move,
                        sizeof(command));
        --list->size;
        curr = CommandIterator(*list, index);
      } else {
        VATSCommand **entries = list->entries();
        unsigned index = static_cast<unsigned>(curr.entry - entries);
        if (list->size == 1) {
          if (list->data) {
            BSTArray_DestructItems_VATSCommand(list, 0, 1);
            list->size = 0;
          }
        } else {
          VATSCommand **slot = list->entries() + index;
          for (unsigned n = 1; n; --n, ++slot) {
            VATSCommand *command = *slot;
            if (command) {
              if (command->references == 2 && command->linkedCommand == command)
                HitData_ClearVATSCommand(&command->action);
              if (_InterlockedDecrement(&command->references) == 0) {
                HitData_dtor(&command->action);
                NiAVObject *owner = command->owner;
                if (owner && _InterlockedDecrement(&owner->m_uiRefCount) == 0)
                  owner->DeleteThis();
                if (MemoryManager_Instance_uiinitFence != 2)
                  MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, command, false);
              }
            }
          }
          list->MoveItems(list->data, index, index + 1, list->size - index - 1,
                          sizeof(VATSCommand *));
          --list->size;
        }
        curr = CommandIterator(*list, index);
      }
    } else {
      ++curr.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_VATSCommand

// @f4 0x140fea130  bscore/bstarrayalg.h:197
namespace ns_Find_VATSEvents_ModeChange_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_VATSEvents_ModeChange_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_VATSEvents_ModeChange_ArrayEqualFunctor

// @f4 0x140fea180  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_VATSEvents_ModeChange {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_VATSEvents_ModeChange(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_VATSEvents_ModeChange

// @f4 0x140fea1d0  bscore/bstarrayalg.h:197
namespace ns_Find_VATSCommand_ArrayEqualFunctor {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int Find_VATSCommand_ArrayEqualFunctor(Arr* arArray, void* arValue, uint32_t aiStartIndex)
{
    int result = -1;
    uint32_t count = arArray->count;
    for (uint32_t i = aiStartIndex; i < count && result == -1; ++i) {
        if (((void**)arArray->data)[i] == *(void**)arValue)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_VATSCommand_ArrayEqualFunctor

// @f4 0x140fea220  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_VATSCommand {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_VATSCommand(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_VATSCommand

// @f4 0x140fea270  bscore/bstarrayalg.h:226
// Segmented dword array: blocks of 32 dwords, the next block's address stored right after the last slot.
// src: reasoned layout (block walk at +0x100, cursors at +0x28/+0x30)
struct DwordBlock {
    uint32_t items[32];
    DwordBlock* next;
};

struct SegmentIterator {
    uint32_t* current;
    DwordBlock* block;

    SegmentIterator(uint32_t* position, DwordBlock* owner) : current(position), block(owner) {}
    SegmentIterator(const SegmentIterator& other) : current(other.current), block(other.block) {}
};

struct SegmentedDwordArray {
    void* unk00;
    DwordBlock* readBlock;
    void* unk10;
    DwordBlock* lastBlock;
    void* unk20;
    uint32_t* writeCursor;
    uint32_t* readCursor;

    inline uint32_t* Normalize(uint32_t* position) const
    {
        DwordBlock* block = lastBlock;
        if (block && position >= block->items + 32) {
            if (block->next)
                position = (uint32_t*)block->next;
        }
        return position;
    }

    inline SegmentIterator Begin() const
    {
        return readCursor == writeCursor ? SegmentIterator(Normalize(writeCursor), 0)
                                         : SegmentIterator(readBlock ? readCursor : 0, readBlock);
    }
};

// src: reasoned name (index of the element equal to *value in read order, -1 when absent)
int SegmentedDwordArray_IndexOf(SegmentedDwordArray* array, const uint32_t* value)
{
    int index = 0;
    SegmentIterator it = array->Begin();
    uint32_t* end = array->Normalize(array->writeCursor);
    uint32_t* current = it.current;
    DwordBlock* block = it.block;
    while (current != end) {
        if (*current == *value)
            return index;
        ++current;
        ++index;
        if (current >= block->items + 32) {
            block = block->next;
            if (block)
                current = (uint32_t*)block;
        }
    }
    return -1;
}

// @f4 0x140fea350  bscore/bstarrayalg.h:197
namespace ns_Find_BSTSmartPointer_VATSCommand_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTSmartPointer_VATSCommand_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTSmartPointer_VATSCommand_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor

// @f4 0x140fea3a0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTSmartPointer_VATSCommand_BSTSmartPointerIntrusiveRefCount_BSTArray {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTSmartPointer_VATSCommand_BSTSmartPointerIntrusiveRefCount_BSTArray(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTSmartPointer_VATSCommand_BSTSmartPointerIntrusiveRefCount_BSTArray

// @f4 0x140fea3f0  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_373211b8 {
struct Object;
struct Object2;
struct Object3;
struct VATS;
struct Object5;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    Object5* m0; // +0x0
};

struct Object3
{
    VATS* m0; // +0x0
};

struct VATS
{
    uint8_t pad0[0xc9];
    unsigned char bApplyCritical; // +0xc9
};

struct Object5
{
    uint8_t pad0[0x122];
    unsigned char m122; // +0x122
    __forceinline Object5(const Object5& rhs_) : m122(rhs_.m122) { memcpy(pad0, rhs_.pad0, sizeof(pad0)); }
    Object5() {}
};

unsigned char VATS_IsValidForCritical(void*);

int BSTArray_ForEach_lambda_373211b8(Object* apArg1, Object3* functor)
{
    int ret_p2;
    int value3;
    Object2* value6;
    Object2* cur;
    void* value5;
    void* value;
    if (apArg1->m10 == 0) {
        value = 0;
    } else {
        value = apArg1->m0;
    }
    void* value2;
    if (apArg1->m10 == 0)
    {
        value2 = 0;
    }
    else
    {
        value2 = (uint8_t*)apArg1->m0 + ((unsigned __int64)(unsigned int)apArg1->m10) * 8;
    }
    value6 = (Object2*)value;
    if (value != value2)
    {
        value3 = apArg1->m10;
        cur = (Object2*)value;
        do
        {
            value5 = functor->m0;
            functor->m0->bApplyCritical = VATS_IsValidForCritical(cur->m0);
            if (!((functor->m0->bApplyCritical == 0 && (cur->m0->m122 & 2) == 0) && (cur->m0->m122 & 4) == 0))
            {
                goto L_89;
            }
            cur = (Object2*)((uint8_t*)cur + 0x8);
        } while (((void*)(cur)) != value2);
        value6 = cur;
    }
    { ret_p2 = 1; goto exit_p2; }
    L_89: ;
    ret_p2 = (int)(0);
    exit_p2:
    return ret_p2;
}
}   // namespace ns_BSTArray_ForEach_lambda_373211b8

// @f4 0x140fea490  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_bbf9dfaf {
// src: PC_PDB_2019 0x140fea490
// BSContainer::ForEachResult BSTArray<BSTSmartPointer<VATSCommand>>::ForEach<lambda>(const lambda&) (Game/AI/Combat/VATS.cpp)

namespace BSContainer
{
    // src: PC_PDB_2019
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (VATSCommand, reduced to the fields the lambda reads)
class VATSCommand
{
public:
    enum Type
    {
        kType5 = 5,
        kType11 = 11
    };

    volatile long uiRefCount;   // 000
    uint32_t eType;             // 004
    char unk008[0x122 - 0x008];
    uint8_t ucFlags;            // 122 (bit 0 checked by the lambda)
};

// src: PC_PDB_2019
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr) { _InterlockedIncrement(&apPtr->uiRefCount); }
    static void Release(T* apPtr);
};

// src: PC_PDB_2019
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(const BSTSmartPointer& arRHS)
    {
        T* pNew = arRHS.pPtr;
        T* pOld = pPtr;
        if (pNew != pOld) {
            if (pNew)
                RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            RefManager<T>::Release(pOld);
        }
        return *this;
    }

    T* get() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019 (BSTArray iterator: a wrapped element pointer)
    class iterator
    {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        T& operator*() const { return *pItem; }
        iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const iterator& arRHS) const { return pItem != arRHS.pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(!size ? 0 : (T*)this->data); }
    iterator end() { return iterator(!size ? 0 : (T*)this->data + size); }

    template <class Func>
    BSContainer::ForEachResult ForEach(const Func& functor)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (iterator it = begin(), last = end(); it != last; ++it) {
            const iterator& rIter = it;   // the game keeps the iterator in memory (reloaded after the interlocked add)
            result = functor(*rIter);
            if (result != BSContainer::kContinue)
                break;
        }
        return result;
    }
};

// The lambda of the original (VATS.cpp): keeps the first command that is not of type 11 or 5 and not flagged,
// and stops once one is found.
struct FindVATSCommandFunc
{
    BSContainer::ForEachResult operator()(BSTSmartPointer<VATSCommand>& arspCommand) const
    {
        VATSCommand* pCommand = arspCommand.get();
        if (pCommand->eType != VATSCommand::kType11 && pCommand->eType != VATSCommand::kType5 && !(pCommand->ucFlags & 1))
            rspResult = arspCommand;
        return rspResult ? BSContainer::kStop : BSContainer::kContinue;
    }

    BSTSmartPointer<VATSCommand>& rspResult;

private:
    FindVATSCommandFunc& operator=(const FindVATSCommandFunc&);
};

template BSContainer::ForEachResult BSTArray<BSTSmartPointer<VATSCommand> >::ForEach<FindVATSCommandFunc>(const FindVATSCommandFunc& functor);
}   // namespace ns_BSTArray_ForEach_lambda_bbf9dfaf

// @f4 0x140fea550  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_ImpactData {
struct Element
{
    uint8_t unknown000[0x60];
};

class Visitor
{
public:
    uint32_t VATS_lambda_bea43af5_operator_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach_ImpactData(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach_ImpactData(Visitor* functor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = functor->VATS_lambda_bea43af5_operator_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_ImpactData

// @f4 0x140fea5c0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_VATSCalculator {
// src: reasoned (an item: its owner id at 0x08)
struct Item
{
    uint64_t unk00;
    uint32_t ownerID; // 0x08
};

// src: reasoned (the accumulation context)
struct VATSCalculator
{
    void*    rTarget; // 0x00
    uint32_t ownerID; // 0x08
    float    fEnemyDamage;   // 0x0C
};

float HitData_PredictVATSCommandHealthDamage(Item** item);
float Actor_DifficultyLevelAdjustHealthModifier(void* subject, float value);

// src: reasoned (an array of item pointers: data at 0x00, size at 0x10)
struct ItemArray
{
    int32_t BSTArray_ForEach_VATSCalculator(VATSCalculator* total);

    Item** data; // 0x00
    uint64_t         unk08;
    uint32_t         size; // 0x10
};

// Adds up the weighted values of the items with the context's owner. Always continues.
int32_t ItemArray::BSTArray_ForEach_VATSCalculator(VATSCalculator* functor)
{
    Item** it = size == 0 ? NULL : data;
    Item** end = size == 0 ? NULL : data + size;
    for (; it != end; ++it)
    {
        if (*it && (*it)->ownerID == functor->ownerID)
            functor->fEnemyDamage += Actor_DifficultyLevelAdjustHealthModifier(functor->rTarget, HitData_PredictVATSCommandHealthDamage(it));
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_VATSCalculator

// @f4 0x140fea640  game/ai/combat/CombatManager.h:183
namespace ns_CombatManager_ForEachCombatGroupTargetingActor_IdentifyNearestCombatantFunctor {
struct Item;

struct CombatManager {
    uint8_t pad0[0x10];
    Item** CombatGroups_m_pBase;
    uint8_t pad18[0x2];
    uint16_t CombatGroups_m_usSize;
    int ForEachCombatGroupTargetingActor(void* visitor, void* arg);
};

bool CombatGroup_IsTarget(Item* item, void* arg);
int IdentifyNearestCombatantFunctor_operator_call(void* visitor, Item* item);

int CombatManager::ForEachCombatGroupTargetingActor(void* arFunctor, void* apTarget)
{
    int result = 1;
    for (uint32_t i = 0; i < CombatGroups_m_usSize; i++)
    {
        if (result != 1)
        {
            break;
        }
        Item* item = CombatGroups_m_pBase[i];
        if (item && CombatGroup_IsTarget(item, apTarget))
        {
            result = IdentifyNearestCombatantFunctor_operator_call(arFunctor, item);
        }
        else
        {
            result = 1;
        }
    }
    return result;
}
}   // namespace ns_CombatManager_ForEachCombatGroupTargetingActor_IdentifyNearestCombatantFunctor

// @f4 0x140fea6d0  game/ai/combat/CombatManager.h:183
namespace ns_CombatManager_ForEachCombatGroupTargetingActor_WouldKillAllCombatantsAlreadyHaveTargetFunctor {
struct Item;

struct CombatManager {
    uint8_t pad0[0x10];
    Item** CombatGroups_m_pBase;
    uint8_t pad18[0x2];
    uint16_t CombatGroups_m_usSize;
    int ForEachCombatGroupTargetingActor(void* visitor, void* arg);
};

bool CombatGroup_IsTarget(Item* item, void* arg);
int WouldKillAllCombatantsAlreadyHaveTargetFunctor_operator_call(void* visitor, Item* item);

int CombatManager::ForEachCombatGroupTargetingActor(void* arFunctor, void* apTarget)
{
    int result = 1;
    for (uint32_t i = 0; i < CombatGroups_m_usSize; i++)
    {
        if (result != 1)
        {
            break;
        }
        Item* item = CombatGroups_m_pBase[i];
        if (item && CombatGroup_IsTarget(item, apTarget))
        {
            result = WouldKillAllCombatantsAlreadyHaveTargetFunctor_operator_call(arFunctor, item);
        }
        else
        {
            result = 1;
        }
    }
    return result;
}
}   // namespace ns_CombatManager_ForEachCombatGroupTargetingActor_WouldKillAllCombatantsAlreadyHaveTargetFunctor

// @f4 0x140fea760  game/ai/combat/CombatManager.h:183
namespace ns_CombatManager_ForEachCombatGroupTargetingActor_WouldKillAllCombatantsIdentifyNearestTargetFunctor {
struct Item;

struct CombatManager {
    uint8_t pad0[0x10];
    Item** CombatGroups_m_pBase;
    uint8_t pad18[0x2];
    uint16_t CombatGroups_m_usSize;
    int ForEachCombatGroupTargetingActor(void* visitor, void* arg);
};

bool CombatGroup_IsTarget(Item* item, void* arg);
int WouldKillAllCombatantsIdentifyNearestTargetFunctor_operator_call(void* visitor, Item* item);

int CombatManager::ForEachCombatGroupTargetingActor(void* arFunctor, void* apTarget)
{
    int result = 1;
    for (uint32_t i = 0; i < CombatGroups_m_usSize; i++)
    {
        if (result != 1)
        {
            break;
        }
        Item* item = CombatGroups_m_pBase[i];
        if (item && CombatGroup_IsTarget(item, apTarget))
        {
            result = WouldKillAllCombatantsIdentifyNearestTargetFunctor_operator_call(arFunctor, item);
        }
        else
        {
            result = 1;
        }
    }
    return result;
}
}   // namespace ns_CombatManager_ForEachCombatGroupTargetingActor_WouldKillAllCombatantsIdentifyNearestTargetFunctor

// @f4 0x140fea7f0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_VATSEvents_ModeChange_ArrayEqualFunctor {
struct BSTEventSinkVATSEvents_ModeChange;  // BSTEventSink<VATSEvents::ModeChange>

// BSTArray<BSTEventSink<VATSEvents::ModeChange>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSEvents_ModeChangePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<VATSEvents::ModeChange>*, BSTEventSink<VATSEvents::ModeChange>*>: tells whether two items are the same.
struct BSTEventSinkVATSEvents_ModeChangeEqualFunctor {
    bool operator()(const BSTEventSinkVATSEvents_ModeChange* a, const BSTEventSinkVATSEvents_ModeChange* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkVATSEvents_ModeChangePtrArray& arArray, BSTEventSinkVATSEvents_ModeChange*& arValue, BSTEventSinkVATSEvents_ModeChangeEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkVATSEvents_ModeChange**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_VATSEvents_ModeChange_ArrayEqualFunctor

// @f4 0x140fea850  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_VATSEvents_ModeChange {
struct BSTEventSinkVATSEvents_ModeChange;  // BSTEventSink<VATSEvents::ModeChange>

// BSTArray<BSTEventSink<VATSEvents::ModeChange>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSEvents_ModeChangePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkVATSEvents_ModeChangePtrArray& arArray, BSTEventSinkVATSEvents_ModeChange*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkVATSEvents_ModeChange**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_VATSEvents_ModeChange

// @f4 0x140fea8b0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_VATSCommand_ArrayEqualFunctor {
struct BSTEventSinkVATSCommand;  // BSTEventSink<VATSCommand>

// BSTArray<BSTEventSink<VATSCommand>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSCommandPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<VATSCommand>*, BSTEventSink<VATSCommand>*>: tells whether two items are the same.
struct BSTEventSinkVATSCommandEqualFunctor {
    bool operator()(const BSTEventSinkVATSCommand* a, const BSTEventSinkVATSCommand* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkVATSCommandPtrArray& arArray, BSTEventSinkVATSCommand*& arValue, BSTEventSinkVATSCommandEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkVATSCommand**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_VATSCommand_ArrayEqualFunctor

// @f4 0x140fea910  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_VATSCommand {
struct BSTEventSinkVATSCommand;  // BSTEventSink<VATSCommand>

// BSTArray<BSTEventSink<VATSCommand>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSCommandPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkVATSCommandPtrArray& arArray, BSTEventSinkVATSCommand*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkVATSCommand**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_VATSCommand

// @f4 0x140fea990  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_VATSEvents_ModeChange_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_VATSEvents_ModeChange_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_VATSEvents_ModeChange_BSTArrayHeapAllocator_ctor

// @f4 0x140fea9b0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_VATSCommand_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_VATSCommand_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_VATSCommand_BSTArrayHeapAllocator_ctor

// @f4 0x140fea9d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_VATSCommand {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_VATSCommand(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_VATSCommand

// @f4 0x140feaa80  bscore/bstevent.h:126
namespace ns_BSTEventSource_VATSEvents_ModeChange_ctor {
// BSTEventSource_VATSEvents_ModeChange_ctor: a constructor: a free spin lock, three empty arrays and a cleared flag; returns the object.
// src: reasoned (name unknown; BSTArray and BSSpinLock from the shared headers)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

// One BSTArray: its heap block, then its count.
struct Array {
    Array()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Array();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The engine's spin lock as this code sees it: both fields are written one at a time.
struct BSSpinLock {
    union {
        struct {
            volatile uint32_t owningThread;  // 00
            volatile uint32_t lockCount;     // 04
        };
        volatile uint64_t state;  // 00, both fields at once
    };
};

struct Object {
    Object* BSTEventSource_VATSEvents_ModeChange_ctor();

    BSSpinLock  lock;    // 00
    Array first;   // 08
    Array second;  // 20
    Array third;   // 38
    bool            flag;    // 50
};

Object* Object::BSTEventSource_VATSEvents_ModeChange_ctor()
{
    lock.owningThread = 0;
    lock.lockCount = 0;
    lock.state;  // read back once
    first.Array::Array();
    second.Array::Array();
    third.Array::Array();
    flag = false;
    return this;
}
}   // namespace ns_BSTEventSource_VATSEvents_ModeChange_ctor

// @f4 0x140feaaf0  bscore/bstevent.h:126
namespace ns_BSTEventSource_VATSCommand_ctor {
struct ArrayStorage
{
    void* data;
    uint32_t capacity;
};

struct ArraySize
{
    uint32_t count;
};

struct WorkArray
{
    ArrayStorage storage;
    ArraySize size;
};

struct BSSpinLock
{
    uint32_t owner;
    volatile uint32_t depth;

    BSSpinLock() : owner(0), depth(0) {}
};

struct WorkQueues
{
    BSSpinLock lock;
    WorkArray pending;
    WorkArray running;
    WorkArray completed;
    bool stopped;

    WorkQueues();
};

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
ArraySize* BSTArrayBase_ctor(ArraySize* size);

inline void InitializeArray(WorkArray& array)
{
    BSTArrayHeapAllocator_ctor(&array.storage);
    BSTArrayBase_ctor(&array.size);
}

WorkQueues::WorkQueues()
{
    InitializeArray(pending);
    InitializeArray(running);
    InitializeArray(completed);
    stopped = false;
}

WorkQueues* BSTEventSource_VATSCommand_ctor(WorkQueues* queues)
{
    queues->WorkQueues::WorkQueues();
    return queues;
}
}   // namespace ns_BSTEventSource_VATSCommand_ctor

// @f4 0x140feac30  game/ai/combat/VATS.cpp:3760
namespace ns_IdentifyNearestCombatantFunctor_ctor {
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void* out, void* self);

struct IdentifyNearestCombatantFunctor {
    uint64_t spNearest;
    uint32_t fNearestDistSq;
    uint32_t unk0c;
};

extern "C" IdentifyNearestCombatantFunctor* IdentifyNearestCombatantFunctor_ctor(IdentifyNearestCombatantFunctor* self)
{
    uint32_t value = BSUntypedPointerHandle_21_5_hNull;
    self->spNearest = 0;
    uint32_t local = value;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&local, self);
    self->fNearestDistSq = 0x4abebc20U;
    return self;
}
}   // namespace ns_IdentifyNearestCombatantFunctor_ctor

// @f4 0x140feac70  game/ai/combat/VATS.cpp:2950
namespace ns_VATSCalculator_ctor {
struct VATSCalculator;

struct Member8_Object
{
	char data[0x4];
};

struct VATSCalculator
{
	unsigned __int64 rTarget;
	Member8_Object hTarget;
	unsigned int fEnemyDamage;
};

void TESObjectREFR_GetHandle(unsigned __int64, void*);

VATSCalculator* VATSCalculator_ctor(VATSCalculator* apThis, unsigned __int64 arTarget)
{
	apThis->rTarget = arTarget;
	TESObjectREFR_GetHandle(arTarget, &apThis->hTarget);
	apThis->fEnemyDamage = 0;
	return apThis;
}
}   // namespace ns_VATSCalculator_ctor

// @f4 0x140feaca0  game/ai/combat/VATS.cpp:436
namespace ns_VATSCameraContext_ctor {
void UIUtils_PlayMenuSound_char(const char* soundName); // plays a UI sound by name
void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(void* object);          // releases a reference

extern const char str_UIVATSCameraOut[]; // "UIVATSCameraOut"

// A released-on-reset reference.
struct VATSCameraContext_ctor_Ptr
{
    void Reset()
    {
        if (void* p = ptr)
        {
            ptr = NULL;
            BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(p);
        }
    }
    void* ptr;
};

// Reasoned: the VATS camera state, reset when VATS ends.
class BGSCameraPath;
struct VATSCameraContext
{
    VATSCameraContext* VATSCameraContext_ctor();
    void VATSCameraContext_ClearContext(); // finishes the reset

    BGSCameraPath*   pForceCameraPath;        // 0x00
    uint8_t unk08[0x30];
    VATSCameraContext_ctor_Ptr target;    // 0x38
    VATSCameraContext_ctor_Ptr secondary; // 0x40
    uint8_t unk48[0x24];
    uint8_t bCalculateHitFrame;        // 0x6c
    bool    bForce1stPerson;        // 0x6d
    uint8_t unk6E[0x1b];
    bool    bPlayCameraZoomSounds; // 0x89
};

VATSCameraContext* VATSCameraContext::VATSCameraContext_ctor()
{
    pForceCameraPath = NULL;
    target.ptr = NULL;
    secondary.ptr = NULL;
    bForce1stPerson = false;
    if (bPlayCameraZoomSounds)
    {
        bPlayCameraZoomSounds = false;
        UIUtils_PlayMenuSound_char(str_UIVATSCameraOut);
    }
    bCalculateHitFrame = 0;
    target.Reset();
    secondary.Reset();
    VATSCameraContext_ClearContext();
    return this;
}
}   // namespace ns_VATSCameraContext_ctor

// @f4 0x140fead50  game/ai/combat/VATS.cpp:3722
namespace ns_WouldKillAllCombatantsIdentifyNearestTargetFunctor_ctor {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const uint32_t *handle, void **reference);

struct ReferenceDeadlineState {
  void *owner;
  void *reference;
  float deadline;
  bool enabled;
  bool cancelled;
};

// src: reasoned reference capture initialization with a default deadline.
ReferenceDeadlineState *InitializeReferenceDeadlineState(
    ReferenceDeadlineState *state, void *apSpell, bool enabled) {
  state->owner = apSpell;
  uint32_t handle = BSUntypedPointerHandle_21_5_hNull;
  state->reference = 0;
  BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&handle, &state->reference);
  state->enabled = enabled;
  state->deadline = 6250000.0f;
  state->cancelled = false;
  return state;
}
}   // namespace ns_WouldKillAllCombatantsIdentifyNearestTargetFunctor_ctor

// @f4 0x140feada0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_VATSEvents_ModeChange_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkVATSEvents_ModeChange;  // BSTEventSink<VATSEvents::ModeChange>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<VATSEvents::ModeChange>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSEvents_ModeChangePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_VATSEvents_ModeChange_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkVATSEvents_ModeChangePtrArray::BSTArray_BSTEventSink_VATSEvents_ModeChange_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_VATSEvents_ModeChange_BSTArrayHeapAllocator_dtor

// @f4 0x140feade0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_VATSCommand_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkVATSCommand;  // BSTEventSink<VATSCommand>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<VATSCommand>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSCommandPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_VATSCommand_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkVATSCommandPtrArray::BSTArray_BSTEventSink_VATSCommand_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_VATSCommand_BSTArrayHeapAllocator_dtor

// @f4 0x140feae20  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_VATSCommand {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_DestructItems_VATSCommand(Array* apThis, uint32_t auiStart, uint32_t auiCount);
void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void BSTArray_dtor_VATSCommand(Array* apThis)
{
	if (apThis->kAlloc.data)
	{
		BSTArray_DestructItems_VATSCommand(apThis, 0, apThis->kBase.size);
		apThis->kAlloc.Deallocate();
		apThis->kBase.size = 0;
	}
	BSTArrayBase_dtor(&apThis->kBase);
	BSTArrayHeapAllocator_dtor(&apThis->kAlloc);
}
}   // namespace ns_BSTArray_dtor_VATSCommand

// @f4 0x140feaed0
namespace ns_BSTEventSource_VATSEvents_ModeChange_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_VATSEvents_ModeChange_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_VATSEvents_ModeChange_dtor

// @f4 0x140feaf70
namespace ns_BSTEventSource_VATSCommand_dtor {
// Destructor of an object holding three engine arrays: tears them down in reverse order, freeing each one's heap
// block when it has one. The array destructors are not declared in the shared header yet, so they are called by
// placeholder.

void BSTArrayBase_dtor(BSTArrayBase* a_base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* a_allocator);

struct PtrArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void Destroy()
	{
		if (data) {
			Deallocate();
			size = 0;
		}
		BSTArrayBase_dtor(this);
		BSTArrayHeapAllocator_dtor(this);
	}
};

struct ArrayOwner
{
	void BSTEventSource_VATSCommand_dtor();

	uint64_t unk00;             // 00
	PtrArray first;   // 08
	PtrArray second;  // 20
	PtrArray third;   // 38
};

void ArrayOwner::BSTEventSource_VATSCommand_dtor()
{
	third.Destroy();
	second.Destroy();
	first.Destroy();
}
}   // namespace ns_BSTEventSource_VATSCommand_dtor

// @f4 0x140feb080  game/ai/combat/VATS.cpp:442
namespace ns_VATSCameraContext_dtor {
struct CameraNode;
void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(CameraNode* node);
void UIUtils_PlayMenuSound_char(const char* eventName);

struct VATSCameraContext
{
    char cameraState[0x38];
    CameraNode* spCameraCommand;
    CameraNode* spPreviousCommand;
    char trackingState[0x24];
    bool bCalculateHitFrame;
    char transitionState[0x1c];
    bool bPlayCameraZoomSounds;

    void VATSCameraContext_dtor();
};

void VATSCameraContext_ClearContext(VATSCameraContext* camera);

inline void ClearCameraNode(CameraNode*& node)
{
    if (CameraNode* previous = node)
    {
        node = 0;
        BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(previous);
    }
}

void VATSCameraContext::VATSCameraContext_dtor()
{
    if (bPlayCameraZoomSounds)
    {
        bPlayCameraZoomSounds = false;
        UIUtils_PlayMenuSound_char("UIVATSCameraOut");
    }

    bCalculateHitFrame = false;
    ClearCameraNode(spCameraCommand);
    ClearCameraNode(spPreviousCommand);
    VATSCameraContext_ClearContext(this);
    BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(spPreviousCommand);
    return BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(spCameraCommand);
}
}   // namespace ns_VATSCameraContext_dtor

// @f4 0x140feb3b0  game/ai/combat/VATS.cpp:2953
namespace ns_VATSCalculator_operator_call {
extern "C" float HitData_PredictVATSCommandHealthDamage(void** arg);
extern "C" float Actor_DifficultyLevelAdjustHealthModifier(void* object, float value);

// The target recorded by the argument; its type tag sits at 0x08.  src: reasoned name
struct TargetEntry {
    char pad00[8];
    uint32_t type;  // 0x08
};

// The accumulator: a target pointer, a matching tag and a running float.  src: reasoned name
struct MatchCounter {
    void* target;    // 0x00
    uint32_t type;   // 0x08
    float total;     // 0x0c
};

// Adds the sampled value to the running total when the target's tag matches.  src: reasoned name
int32_t MatchCounter_Sample(MatchCounter* self, void** aspCommand)
{
    TargetEntry* entry = (TargetEntry*)*aspCommand;
    if (entry != NULL && entry->type == self->type) {
        float value = HitData_PredictVATSCommandHealthDamage(aspCommand);
        self->total += Actor_DifficultyLevelAdjustHealthModifier(self->target, value);
    }
    return BSContainer::Continue;
}
}   // namespace ns_VATSCalculator_operator_call

// @f4 0x140feb6c0
namespace ns_BSTEventSink_TESDeathEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct TESDeathEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UTESDeathEvent@@@@)
template <>
class BSTEventSink<TESDeathEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<TESDeathEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<TESDeathEvent>* object, unsigned int flags)
{
    object->BSTEventSink<TESDeathEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_TESDeathEvent_scalar_deleting_dtor

// @f4 0x140feb710
namespace ns_BSTEventSink_ProjectileBeginUpdateEvent_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class ProjectileBeginUpdateEvent;

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@VProjectileBeginUpdateEvent@@@@)
template <>
class BSTEventSink<ProjectileBeginUpdateEvent> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<ProjectileBeginUpdateEvent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<ProjectileBeginUpdateEvent>* object, unsigned int flags)
{
    object->BSTEventSink<ProjectileBeginUpdateEvent>::~BSTEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTEventSink_ProjectileBeginUpdateEvent_scalar_deleting_dtor

// @f4 0x140feb760
namespace ns_BSTSmartPointer_scalar_deleting_dtor_VATSCommand {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

struct Object {
    void* member;  // 00
};
void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(void* member);

// Destroys the object (BSTSmartPointerIntrusiveRefCount_VATSCommand_Release on its member), freeing it on the engine heap when flags bit 0 is set.
Object* BSTSmartPointer_scalar_deleting_dtor_VATSCommand(Object* object, uint32_t flags)
{
    BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(object->member);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_VATSCommand

// @f4 0x140feb7c0
namespace ns_IValidateGoalFunctor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (.?AVIValidateGoalFunctor@@)
class IValidateGoalFunctor : public BSIntrusiveRefCounted {
public:
    virtual ~IValidateGoalFunctor() {}
};

// src: RTTI (slot 0 of IValidateGoalFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IValidateGoalFunctor* object, unsigned int flags)
{
    object->IValidateGoalFunctor::~IValidateGoalFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_IValidateGoalFunctor_scalar_deleting_dtor

// @f4 0x140feb810
namespace ns_VATS_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class VATS;

void VATS_dtor(VATS* object);  // VATS's destructor

// src: RTTI (slot 0 of VATS's vtable, .?AVVATS@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(VATS* object, unsigned int flags)
{
    VATS_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_VATS_scalar_deleting_dtor

// @f4 0x140feb870
namespace ns_VATSUtils_ValidateStrangerLineOfSightGoalToOriginFunctor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed


// src: RTTI (.?AVIValidateGoalFunctor@@)
class IValidateGoalFunctor : public BSIntrusiveRefCounted {
public:
    virtual ~IValidateGoalFunctor() {}
};

// src: RTTI (.?AVValidateStrangerLineOfSightGoalToOriginFunctor@VATSUtils@@)
namespace VATSUtils {
    class ValidateStrangerLineOfSightGoalToOriginFunctor : public IValidateGoalFunctor {
    public:
        virtual ~ValidateStrangerLineOfSightGoalToOriginFunctor() {}
    };
}

// src: RTTI (slot 0 of VATSUtils::ValidateStrangerLineOfSightGoalToOriginFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(VATSUtils::ValidateStrangerLineOfSightGoalToOriginFunctor* object, unsigned int flags)
{
    object->VATSUtils::ValidateStrangerLineOfSightGoalToOriginFunctor::~ValidateStrangerLineOfSightGoalToOriginFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_VATSUtils_ValidateStrangerLineOfSightGoalToOriginFunctor_scalar_deleting_dtor

// @f4 0x140feb8d0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_VATSEvents_ModeChange_BSTArrayHeapAllocator_Add {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_VATSEvents_ModeChange_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_BSTEventSink_VATSEvents_ModeChange_BSTArrayHeapAllocator_Add(BSTEventSinkAnimationDataCleanupEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_VATSEvents_ModeChange_BSTArrayHeapAllocator_Add

// @f4 0x140feb930  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_VATSCommand_BSTArrayHeapAllocator_Add {
struct BSTEventSinkVATSCommand;  // BSTEventSink<VATSCommand>

// BSTArray<BSTEventSink<VATSCommand>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSCommandPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkVATSCommand* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkVATSCommandPtrArray::Add(BSTEventSinkVATSCommand* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkVATSCommand*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkVATSCommand**>(data)[index]) BSTEventSinkVATSCommand*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_VATSCommand_BSTArrayHeapAllocator_Add

// @f4 0x140feb990  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_VATS_2 {
// The reference count that BSTSmartPointerIntrusiveRefCount uses.  src: modding community (Buffout 4 PDB)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

// src: modding community (Buffout 4 PDB); class key unknown (no RTTI)
class VATSCommand : public BSIntrusiveRefCounted {
};

// The policy of BSTSmartPointer for objects that carry their own count.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* object) { _InterlockedIncrement(&object->refCount); }
};

// A counted reference.  src: modding community (Buffout 4 PDB)
template <class T, template <class> class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other)
        : object(other.object)
    {
        if (other.object) {
            RefManager<T>::Acquire(other.object);
        }
    }

    T* object;
};

typedef BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> VATSCommandPtr;

// BSTArray<BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct VATSCommandPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const VATSCommandPtr& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item (one more reference) at the end; returns its index, or -1 when the block could not grow.
uint32_t VATSCommandPtrArray::Add(const VATSCommandPtr& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(VATSCommandPtr));
    if (index != (uint32_t)-1) {
        new (&static_cast<VATSCommandPtr*>(data)[index]) VATSCommandPtr(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_VATS_2

// @f4 0x140feba00  bscore/BSTObjectArena.h:176
void* BSTObjectArena_Reserve_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaScrapAlloc(void*, void*);

int BSTObjectArena_Add_VATS(void* apArg1, void* apArg2)
{
    void* result = BSTObjectArena_Reserve_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaScrapAlloc(apArg1, apArg2);
    if (result != 0)
    {
        *(int*)result = *(int*)apArg2;
    }
    int value = *(int*)((uint8_t*)apArg1 + 0x38);
    value--;
    return value;
}

// @f4 0x140feba30  bscore/BSTArray.inl:731
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized_VATSEvents(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}

// @f4 0x140feba70  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSTEventSink_VATSCommand_BSTArrayHeapAllocator_AddUninitialized {
struct BSTEventSinkVATSCommand;  // BSTEventSink<VATSCommand>

// BSTArray<BSTEventSink<VATSCommand>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSCommandPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkVATSCommandPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkVATSCommand*));
}
}   // namespace ns_BSTArray_BSTEventSink_VATSCommand_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140febab0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_VATSCommand {
struct BSTSmartPointerVATSCommandBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerVATSCommandBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerVATSCommandBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_VATSCommand

// @f4 0x140febaf0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_VATSEvents_ModeChange_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkVATSEvents_ModeChange;  // BSTEventSink<VATSEvents::ModeChange>

// BSTArray<BSTEventSink<VATSEvents::ModeChange>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSEvents_ModeChangePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkVATSEvents_ModeChangePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_VATSEvents_ModeChange_BSTArrayHeapAllocator_Clear

// @f4 0x140febb20  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTEventSink_VATSCommand_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkVATSCommand;  // BSTEventSink<VATSCommand>

// BSTArray<BSTEventSink<VATSCommand>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSCommandPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkVATSCommandPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_VATSCommand_BSTArrayHeapAllocator_Clear

// @f4 0x140febb50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_VATSCommand {
// BSTArray_Clear_VATSCommand: empties a heap array: when it has a buffer, destroys its elements (BSTArray_DestructItems_VATSCommand over the whole
// range), gives the buffer back when asked, and sets the size to 0. The array uses include/ BSTArray.h; the owning
// struct is a private stand-in in own words.

struct ElementArray
{
    void BSTArray_Clear_VATSCommand(bool release);
    void BSTArray_DestructItems_VATSCommand(uint32_t first, uint32_t count);   // destroys a range of elements

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ElementArray::BSTArray_Clear_VATSCommand(bool abFreeMemory)
{
    if (allocator.data)
    {
        BSTArray_DestructItems_VATSCommand(0, base.size);
        if (abFreeMemory)
            allocator.Deallocate();
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_VATSCommand

// @f4 0x140febb90  game/ai/combat/VATS.cpp:448
namespace ns_VATSCameraContext_ClearCamera {
class VATSCameraContext;
extern "C" void BGSCameraShot_FreeCamera(void* ptr);

extern "C" void VATSCameraContext_ClearCamera(VATSCameraContext* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* ptr = *reinterpret_cast<void**>(p + 0x18);
    if (ptr != nullptr) {
        BGSCameraShot_FreeCamera(ptr);
    }
    *reinterpret_cast<uint32_t*>(p + 0x50) = 0xBF800000U;
    *reinterpret_cast<uint64_t*>(p + 0x18) = 0;
    *reinterpret_cast<uint64_t*>(p + 0x48) = 0;
    *reinterpret_cast<uint64_t*>(p + 0x54) = 0;
    *reinterpret_cast<uint64_t*>(p + 0x5C) = 0;
}
}   // namespace ns_VATSCameraContext_ClearCamera

// @f4 0x140febbd0  game/ai/combat/VATS.cpp:473
namespace ns_VATSCameraContext_ClearContext {
class ImageSpaceModifierInstanceForm;
class ImageSpaceModifierInstanceRB;
class VATSCommand;

class BGSCameraShot
{
public:
    enum CAM_ACTION { };
    void FreeCamera() throw();
};

class ImageSpaceModifierInstance
{
public:
    static void Stop(ImageSpaceModifierInstance* apInstance) throw();
};

class ImageSpaceModifierInstanceForm : public ImageSpaceModifierInstance {};
class ImageSpaceModifierInstanceRB : public ImageSpaceModifierInstance {};

class NiPoint3
{
public:
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    float x, y, z;
};

extern NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO

template <class T>
class BSTSmartPointer
{
public:
    T* pObject;
};

class VATSCameraContext
{
public:
    void ClearContext();

    BGSCameraPath* pForceCameraPath;                        // 0x00
    BGSCameraPath* pCameraPath;                             // 0x08
    BSSimpleList<BGSCameraShot*>* pCameraList;              // 0x10
    BGSCameraShot* pCamera;                                 // 0x18
    ImageSpaceModifierInstanceForm* pImagespaceMod;         // 0x20
    ImageSpaceModifierInstanceRB* pTransitionImagespaceMod; // 0x28
    BGSCameraShot::CAM_ACTION eCameraAction;                // 0x30
    BSTSmartPointer<VATSCommand> spCameraCommand; // 0x38
    BSTSmartPointer<VATSCommand> spPreviousCommand; // 0x40
    float fCameraTimer;                                     // 0x48
    float fCameraMinTimer;                                  // 0x4c
    float fDynamicCamCutTime;                               // 0x50
    float fDynamicCamShotTimer;                             // 0x54
    float fDynamicCamActionTime;                            // 0x58
    float fDynamicCamIntroTime;                             // 0x5c
    float fDynamicCamOutroTime;                             // 0x60
    float fNextHitFrameSec;                                 // 0x64
    bool bAdvanceCameraShot;                                // 0x68
    bool bHasFollowCamera;                                  // 0x69
    bool bHasHitCamera;                                     // 0x6a
    bool bDynamicCameraTimes;                               // 0x6b
    bool bCalculateHitFrame;                                // 0x6c
    bool bForce1stPerson;                                   // 0x6d
    bool bCameraPathFinished;                               // 0x6e
    NiPoint3 DollyStartingPos;                              // 0x70
    float fDollyStartTime;                                  // 0x7c
    float fDollyPercentage;                                 // 0x80
    float fDollyTime;                                       // 0x84
    bool bDollyToNewPos;                                    // 0x88
    bool bPlayCameraZoomSounds;                             // 0x89
};

// src: PC_PDB_2019 0x140febbd0
void VATSCameraContext::ClearContext()
{
    DollyStartingPos = NiPoint3_ZERO;
    fDollyStartTime = -1.0f;
    fDollyPercentage = 0.0f;
    fDollyTime = 0.0f;
    bDollyToNewPos = false;
    bPlayCameraZoomSounds = false;
    if (pCamera)
        pCamera->FreeCamera();
    pCamera = 0;
    fCameraTimer = 0.0f;
    fCameraMinTimer = 0.0f;
    fDynamicCamCutTime = -1.0f;
    fDynamicCamShotTimer = 0.0f;
    fDynamicCamActionTime = 0.0f;
    fDynamicCamIntroTime = 0.0f;
    fDynamicCamOutroTime = 0.0f;
    pCameraPath = 0;
    pCameraList = 0;
    fNextHitFrameSec = 3.402823466e+38f;
    bAdvanceCameraShot = false;
    bHasFollowCamera = false;
    bHasHitCamera = false;
    bDynamicCameraTimes = false;
    bCameraPathFinished = true;
    eCameraAction = (BGSCameraShot::CAM_ACTION)0;
    if (pImagespaceMod)
        ImageSpaceModifierInstance::Stop(pImagespaceMod);
    pImagespaceMod = 0;
    if (pTransitionImagespaceMod)
        ImageSpaceModifierInstance::Stop(pTransitionImagespaceMod);
    pTransitionImagespaceMod = 0;
}
}   // namespace ns_VATSCameraContext_ClearContext

// @f4 0x140febc90  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_VATSEvents {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_VATSEvents()
{
}
}   // namespace ns_BSTArray_DestructItems_VATSEvents

// @f4 0x140febca0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSTEventSink_VATSCommand_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_BSTEventSink_VATSCommand_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_BSTEventSink_VATSCommand_BSTArrayHeapAllocator_DestructItems

// @f4 0x140febcb0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_VATSCommand {
class VATSCommand;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class R>
class BSTSmartPointer
{
public:
    T* pPointee;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
private:
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

struct NiAVObject
{
    virtual void unk00();
    virtual void DeleteThis();

    long m_uiRefCount;
};

struct HitData
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t ImpactData_spColObj_m_pObject;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t spAttackData_m_pObject;
    uint64_t Weapon_pObject;
    uint64_t Weapon_spInstanceData_pPtr;
    uint64_t pCriticalEffect;
    uint64_t pHitEffect;
};

class VATSCommand
{
public:
    long refCount;
    uint32_t eAction;
    uint64_t unk08;
    NiAVObject* handle;
    uint64_t unk18;
    HitData hitData;
    VATSCommand* self;
};

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

extern "C" void HitData_ClearVATSCommand(HitData* hitData);
extern "C" void HitData_dtor(HitData* hitData);
extern "C" void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
extern "C" void MemoryManager_Deallocate(uint64_t* heap, void* object, int mode);

// src: PC_PDB_2019 0x140febcb0
void BSTArray<BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> item_t;
    item_t* item = reinterpret_cast<item_t*>(this->data) + aiStartIndex;
    if (aiCount != 0)
    {
        unsigned __int64 remaining = aiCount;
        do
        {
            VATSCommand* object = item->pPointee;

            if (object)
            {
                if (object->refCount == 2 && object->self == object)
                    HitData_ClearVATSCommand(&object->hitData);

                long count0 = _InterlockedDecrement(&object->refCount);
                if (count0 == 0)
                {
                    HitData_dtor(&object->hitData);

                    NiAVObject* handle = object->handle;
                    if (handle)
                    {
                        if (_InterlockedDecrement(&handle->m_uiRefCount) == 0)
                            handle->DeleteThis();
                    }

                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
                }
            }

            ++item;
        } while (--remaining != 0);
    }
}
}   // namespace ns_BSTArray_DestructItems_VATSCommand

// @f4 0x140febd60  game/ai/combat/VATS.cpp:530
namespace ns_VATSCameraContext_EndPlayback {
extern "C" void UIUtils_PlayMenuSound_char(const char* name);
extern "C" void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(void* ptr);
extern "C" void VATSCameraContext_ClearContext(void* self);

class VATSCommand;
struct VATSCameraContext {
    uint8_t unk00[0x38];
    VATSCommand* spCameraCommand;
    VATSCommand* spPreviousCommand;
    uint8_t unk48[0x24];
    uint8_t bCalculateHitFrame;
    uint8_t bForce1stPerson;
    uint8_t unk6e[0x1b];
    uint8_t bPlayCameraZoomSounds;
};

extern "C" void VATSCameraContext_EndPlayback(VATSCameraContext* self)
{
    if (self->bPlayCameraZoomSounds != 0) {
        self->bPlayCameraZoomSounds = 0;
        UIUtils_PlayMenuSound_char("UIVATSCameraOut");
    }
    self->bCalculateHitFrame = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    void* p38 = self->spCameraCommand;
    if (p38 != nullptr) {
        self->spCameraCommand = nullptr;
        BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(p38);
    }
    void* p40 = self->spPreviousCommand;
    if (p40 != nullptr) {
        self->spPreviousCommand = nullptr;
        BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(p40);
    }
    VATSCameraContext_ClearContext(self);
    self->bForce1stPerson = 0;
}
}   // namespace ns_VATSCameraContext_EndPlayback

// @f4 0x140fec300  game/ai/combat/Projectile.h:581
// Reasoned: the object at 0x110 while the count at 0x120 is nonzero, else NULL.
struct Projectile_GetImpactData_VATS_Object
{
    void* Projectile_GetImpactData_VATS() const;

    uint8_t  unk000[0x110];
    void*    object; // 0x110
    uint8_t  unk118[8];
    uint32_t count;  // 0x120
};

void* Projectile_GetImpactData_VATS_Object::Projectile_GetImpactData_VATS() const
{
    if (count == 0)
        return NULL;
    return object;
}

// @f4 0x140fec320  game/ai/combat/Projectile.h:582
// Projectile_GetImpacts: returns address 0x110 into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* Projectile_GetImpacts(void* self) { return (char*)self + 0x110; }

// @f4 0x140fec330  bscore/BSTArray.inl:865
int64_t BSTArray_GetIndex_VATSCommand(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}

// @f4 0x140fec340  game/ai/combat/VATS.cpp:764
struct Node
{
    void* item;                 // 0x00
    Node* next;       // 0x08
};

struct List
{
    char pad00[0x10];
    Node* head;       // 0x10
};

void* VATSCameraContext_GetNextCamera(List* list, void* key)
{
    Node* node = list->head;
    if (key)
    {
        while (node)
        {
            Node* current = node;
            node = node->next;
            if (current->item == key)
                break;
        }
    }
    return node ? node->item : 0;
}

// @f4 0x140fec370  shared/tesforms/gameplay/BGSCameraShot.h:182
namespace ns_BGSCameraShot_GetNoTracer {
struct BGSCameraShot {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    void* cModel; void* f30; void* f38; void* f40; void* f48;
    void* f50; void* f58; void* f60;
    int Data_eTarget;
    unsigned int low : 4;
    unsigned int value : 1;
    bool GetNoTracer();
};

// src: reasoned - flag bit 4 of the dword at 0x6c
bool BGSCameraShot::GetNoTracer()
{
    return value ? true : false;
}
}   // namespace ns_BGSCameraShot_GetNoTracer

// @f4 0x140fec380  shared/tesforms/gameplay/BGSCameraShot.h:146
// The object whose float at 0x70 is read.
struct WideFloatHolder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    float value;
};

float BGSCameraShot_GetPlayerTimeMult(WideFloatHolder* self)
{
    return self->value;
}

// @f4 0x140fec390  bssystem/BSTSmartPointer.h:76
__int64 BSTSmartPointer_GetPtr_PathingRequestClosePoint(const __int64* value)
{
    return *value;
}

// @f4 0x140fec3a0  shared/tesforms/gameplay/BGSCameraShot.h:150
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    unsigned char pad70;
    unsigned char pad71;
    unsigned char pad72;
    unsigned char pad73;
    float unk74;
};

float BGSCameraShot_GetTargetTimeMult(C* self)
{
    return self->unk74;
}

// @f4 0x140fec8a0  bscore/BSTArray.inl:745
namespace ns_BSTArray_Insert_VATSCommand {

struct RefArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase count;
};

extern bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_Insert_VATSCommand(RefArray* self, uint32_t aiIndex, RefObj** aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&self->alloc);
    bool ok = BSTArrayBase_InsertUninitialized(&self->count, functor, self->alloc.data, self->alloc.capacity, aiIndex, 8);
    if (ok) {
        RefObj** slot = (RefObj**)self->alloc.data + aiIndex;
        if (slot) {
            *slot = *aValue;
            if (*aValue) _InterlockedIncrement((long*)&(*aValue)->refCount);
        }
    }
    return ok;
}
}   // namespace ns_BSTArray_Insert_VATSCommand

// @f4 0x140fec920  bscore/BSTArray.inl:1024
namespace ns_BSTArray_InsertUninitialized_VATSCommand {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_InsertUninitialized_VATSCommand(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_InsertUninitialized_VATSCommand(uint32_t aiIndex)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, aiIndex, 8);
}
}   // namespace ns_BSTArray_InsertUninitialized_VATSCommand

// @f4 0x140fec960  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_VATSEvents {
struct BSTEventSinkVATSEvents_ModeChange;  // BSTEventSink<VATSEvents::ModeChange>

// BSTArray<BSTEventSink<VATSEvents::ModeChange>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSEvents_ModeChangePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkVATSEvents_ModeChangePtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkVATSEvents_ModeChange*));
}
}   // namespace ns_BSTArray_MoveItems_VATSEvents

// @f4 0x140fec990  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTEventSink_VATSCommand_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkVATSCommand;  // BSTEventSink<VATSCommand>

// BSTArray<BSTEventSink<VATSCommand>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSCommandPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkVATSCommandPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BSTEventSinkVATSCommand*));
}
}   // namespace ns_BSTArray_BSTEventSink_VATSCommand_BSTArrayHeapAllocator_MoveItems

// @f4 0x140fec9c0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_VATSCommand {
struct BSTSmartPointerVATSCommandBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerVATSCommandBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerVATSCommandBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_MoveItems_VATSCommand

// @f4 0x140fec9f0  bscore/bstevent.h:207
namespace ns_BSTEventSource_VATSEvents_ModeChange_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_VATSEvents_ModeChange_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_VATSEvents_ModeChange_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_VATSEvents_ModeChange_Notify

// @f4 0x140feccf0  bscore/bstevent.h:207
namespace ns_BSTEventSource_VATSCommand_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_VATSCommand_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_VATSCommand_Notify(const UnknownEvent* arEvent)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(arEvent, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_VATSCommand_Notify

// @f4 0x140fed0a0  bscore/BSTArray.inl:1098
namespace ns_BSTArray_RRemoveAt_BSTSmartPointer {
struct Item
{
    uint64_t ptr;
};

class Iterator
{
public:
    Iterator() : pItem(0) {}
    Iterator(Item* apItem) : pItem(apItem) {}
    Iterator(const Iterator& arOther) : pItem(arOther.pItem) {}

    Item* pItem;
};

class Array
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator();
        return Iterator(pData + auiIndex);
    }

    void BSTArray_Remove_VATSCommand(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator BSTArray_RRemoveAt(Iterator aWhere);

    Item* pData;
    uint32_t uiCapacity;
    uint32_t uiPad;
    uint32_t uiSize;
};

Iterator Array::BSTArray_RRemoveAt(Iterator aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_Remove_VATSCommand(uiIndex, 1);
    return At(uiIndex - 1);
}
}   // namespace ns_BSTArray_RRemoveAt_BSTSmartPointer

// @f4 0x140fed110  bscore/bstevent.h:131
namespace ns_BSTEventSource_VATSEvents_ModeChange_RegisterSink {
// A list of pointers held in the engine's growable array.
struct EntryList
{
    BSTArrayHeapAllocator storage;   // 00
    BSTArrayBase base;               // 10
};

// Keeps pointers in three lists behind a spin lock: the active list, the
// alternate list used while the flag is set, and the list of pending entries.
struct EntryQueue
{
    BSSpinLock lock;         // 00
    EntryList current;       // 08
    EntryList alternate;     // 20
    EntryList pending;       // 38
    uint8_t useAlternate;    // 50
};

// Waits for the lock and takes it.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);

void BSTEventSource_VATSEvents_ModeChange_RegisterSink(EntryQueue* queue, void* pSink)
{
    if (!pSink)
        return;

    BSSpinLock_Lock(&queue->lock, 0);
    if (queue->useAlternate > 0)
    {
        EntryList* list = &queue->alternate;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == pSink)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        EntryList* list = &queue->current;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == pSink)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = pSink;
            }
        }
    }

    EntryList& pending = queue->pending;
    uint32_t pendingCount = pending.base.size;
    uint32_t pendingIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < pendingCount && pendingIndex == (uint32_t)-1; ++i)
    {
        if (static_cast<void* const*>(pending.storage.data)[i] == pSink)
            pendingIndex = i;
    }
    if (pendingIndex != (uint32_t)-1)
    {
        uint32_t tail = pending.base.size - pendingIndex - 1;
        uint32_t count = tail < 1 ? tail : 1;
        pending.base.MoveItems(pending.storage.data, pendingIndex,
            pending.base.size - count, count, sizeof(void*));
        --pending.base.size;
    }

    uint32_t lockCount = queue->lock.lockCount;
    if (lockCount - 1 == 0)
    {
        queue->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&queue->lock.lockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&queue->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_VATSEvents_ModeChange_RegisterSink

// @f4 0x140fed2c0  bscore/bstevent.h:131
namespace ns_BSTEventSource_VATSCommand_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_VATSCommand_RegisterSink(RegistrationLists* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(pSink);
	else
		lists->inactive.AddUnique(pSink);
	uint32_t index = lists->pending.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	uint32_t count = lists->lock.lockCount;
	if (count - 1 == 0)
	{
		lists->lock.owningThread = 0;
		_mm_mfence();
		_InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, count);
	}
	else
	{
		_InterlockedDecrement((long*)&lists->lock.lockCount);
	}
}
}   // namespace ns_BSTEventSource_VATSCommand_RegisterSink

// @f4 0x140fed470  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_VATSCommand {
// A BSTArray of 8-byte items: the heap block, then the element count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10

    void BSTArray_Remove_VATSCommand(uint32_t index, uint32_t count);
};
// Destroy `count` items starting at `index`.
void BSTArray_DestructItems_VATSCommand(ItemArray* array, uint32_t index, uint32_t count);

// BSTArray<T>::RemoveRange: destroy `count` items at `index` and close the gap (or just empty the array).
void ItemArray::BSTArray_Remove_VATSCommand(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == base.size)
    {
        if (allocator.data != NULL)
        {
            BSTArray_DestructItems_VATSCommand(this, 0, base.size);
            base.size = 0;
        }
    }
    else
    {
        BSTArray_DestructItems_VATSCommand(this, aiIndex, aiHowMany);
        base.MoveItems(allocator.data, aiIndex, aiIndex + aiHowMany, base.size - aiIndex - aiHowMany, 8);
        base.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_VATSCommand

// @f4 0x140fed500  bscore/BSTArray.inl:1076
namespace ns_BSTArray_RemoveAt_VATSCommand {
class VATSCommand;

struct BSTSmartPointerIntrusiveRefCount;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140fed500
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> > BSTArray<BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<VATSCommand, BSTSmartPointerIntrusiveRefCount> >);
}   // namespace ns_BSTArray_RemoveAt_VATSCommand

// @f4 0x140fed570  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_VATSEvents {
// A BSTArray of 8-byte elements on the heap allocator.
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes count elements at index by moving the array's tail into the gap (order not kept)
// src: reasoned name (BSTArray RemoveFast pattern)
void BSTPointerArrayRemoveFast(BSTPointerArray* array, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t size = array->base.size;
    uint32_t moveCount = aiHowMany;
    if (size - aiIndex - aiHowMany < aiHowMany) {
        moveCount = size - aiIndex - aiHowMany;
    }
    array->base.MoveItems(array->allocator.data, aiIndex, size - moveCount, moveCount, 8);
    array->base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_VATSEvents

// @f4 0x140fed5d0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BSTEventSink_VATSCommand_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_VATSCommand_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_BSTEventSink_VATSCommand_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140fed630  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_BSTSmartPointer_VATSCommand_BSTSmartPointerIntrusiveRefCount_BSTArrayIterator {
// addr: 0x140fdee10
// src: reasoned from PC_PDB_2019 0x140fdee10 (BSTArray<BSPointerHandleSmartPointer<Projectile handle>,BSTArrayHeapAllocator>::RemoveFast)

struct Item
{
    uint64_t ptr;
};

class Iterator
{
public:
    Iterator() : pItem(0) {}
    Iterator(Item* apItem) : pItem(apItem) {}
    Iterator(const Iterator& arOther) : pItem(arOther.pItem) {}

    Item* pItem;
};

class Array
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(Iterator aWhere)
    {
        return static_cast<unsigned int>(aWhere.pItem - pData);
    }

    Iterator At(unsigned int auiIndex)
    {
        if (empty())
            return Iterator();
        return Iterator(pData + auiIndex);
    }

    void BSTArray_RemoveFast_BSTSmartPointer_VATSCommand(unsigned int auiIndex, unsigned int auiHowMany);
    Iterator BSTArray_RemoveFast_VATSCommand_BSTArrayIterator(Iterator aWhere);

    Item* pData;   // 00
    uint32_t uiCapacity;     // 08
    uint32_t uiPad;          // 0c
    uint32_t uiSize;         // 10
};

Iterator Array::BSTArray_RemoveFast_VATSCommand_BSTArrayIterator(Iterator aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_RemoveFast_BSTSmartPointer_VATSCommand(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace ns_BSTArray_RemoveFast_BSTSmartPointer_VATSCommand_BSTSmartPointerIntrusiveRefCount_BSTArrayIterator

// @f4 0x140fed6a0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSTSmartPointer_VATSCommand_BSTSmartPointerIntrusiveRefCount_uint {
extern void BSTArray_DestructItems_VATSCommand(void* self, uint32_t index, uint32_t count);

void BSTArray_RemoveFast_BSTSmartPointer_VATSCommand(void* self, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - aiIndex - aiHowMany;
    uint32_t moveCount = (tail < aiHowMany) ? tail : aiHowMany;
    BSTArray_DestructItems_VATSCommand(self, aiIndex, aiHowMany);
    base->MoveItems(*reinterpret_cast<void**>(raw), aiIndex, base->size - moveCount, moveCount, 0x8);
    base->size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSTSmartPointer_VATSCommand_BSTSmartPointerIntrusiveRefCount_uint

// @f4 0x140fed720  bscore/BSTArray.inl:1173
namespace ns_BSTArray_RemoveLast_VATSCommand {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
};

unsigned __int64 BSTArray_DestructItems_VATSCommand(Object*, unsigned int, unsigned int);

void BSTArray_RemoveLast_VATSCommand(Object* apThis)
{
	unsigned __int64 vATSCommand = BSTArray_DestructItems_VATSCommand(apThis, apThis->u10 - 1, 1);
	unsigned __int64 v0 = vATSCommand;
	--apThis->u10;
}
}   // namespace ns_BSTArray_RemoveLast_VATSCommand

// @f4 0x140fed790  game/ai/combat/VATS.cpp:497
namespace ns_VATSCameraContext_ResetPlayback {
extern void UIUtils_PlayMenuSound_char(const char* message);
extern void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(void* block);

struct VatsCameraState;
extern VatsCameraState* VATSCameraContext_ClearContext(VatsCameraState* state);

// Layout of the camera state owned by the VATS UI.  src: reasoned name from the "UIVATSCameraOut" message.
struct VatsCameraState {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* cameraPtr38;
    void* cameraPtr40;
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint8_t byte6c;
    uint8_t unk6d;
    uint8_t unk6e;
    uint8_t unk6f;
    uint32_t unk70;
    uint32_t unk74;
    uint32_t unk78;
    uint32_t unk7c;
    uint32_t unk80;
    uint32_t unk84;
    uint8_t unk88;
    bool cameraActive89;

    // Clears the VATS camera state, releases its buffers and forwards to the base reset.
    // src: reasoned name from the "UIVATSCameraOut" message sent here.
    VatsCameraState* Clear();
};

VatsCameraState* VatsCameraState::Clear() {
    if (cameraActive89) {
        cameraActive89 = false;
        UIUtils_PlayMenuSound_char("UIVATSCameraOut");
    }
    byte6c = 0;
    void*& slot = cameraPtr38;
    if (slot) {
        void* block = slot;
        slot = nullptr;
        BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(block);
    }
    if (cameraPtr40) {
        void* block = cameraPtr40;
        cameraPtr40 = nullptr;
        BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(block);
    }
    return VATSCameraContext_ClearContext(this);
}
}   // namespace ns_VATSCameraContext_ResetPlayback

// @f4 0x140fed800  game/ai/combat/VATS.cpp:629
namespace ns_VATSCameraContext_ScaleByInversePlayerMult {
struct BGSCameraShot
{
    char pad00[0x70];
    float Data_fPlayerTimeMult;         // 0x70
    char pad74[4];
    float Data_fGlobalTimeMult;        // 0x78
};

extern void* BSTSingletonSDMBase_pinstanceS_VATS;

float VATS_GetPlayerUpdateMult(void* object);

float VATSCameraContext_ScaleByInversePlayerMult(float afTime, const BGSCameraShot& arCameraShot, bool abUseCurrentPlayerMult)
{
    float divisor;
    if (abUseCurrentPlayerMult)
        divisor = VATS_GetPlayerUpdateMult(BSTSingletonSDMBase_pinstanceS_VATS);
    else
        divisor = arCameraShot.Data_fPlayerTimeMult;
    divisor *= arCameraShot.Data_fGlobalTimeMult;
    if (divisor > 0.0f)
        afTime /= divisor;
    return afTime;
}
}   // namespace ns_VATSCameraContext_ScaleByInversePlayerMult

// @f4 0x140fed850  game/ai/combat/VATS.cpp:642
namespace ns_VATSCameraContext_ScaleByPlayerMult {
extern void* BSTSingletonSDMBase_pinstanceS_VATS;

float VATS_GetPlayerUpdateMult(void* source);

struct BGSCameraShot
{
    uint8_t unk00[0x70];
    float Data_fPlayerTimeMult;
    uint8_t unk74[0x78 - 0x74];
    float Data_fGlobalTimeMult;
};

float VATSCameraContext_ScaleByPlayerMult(float afTime, const BGSCameraShot& arCameraShot, bool abUseCurrentPlayerMult)
{
    float scale;
    if (abUseCurrentPlayerMult)
        scale = VATS_GetPlayerUpdateMult(BSTSingletonSDMBase_pinstanceS_VATS);
    else
        scale = arCameraShot.Data_fPlayerTimeMult;

    scale *= arCameraShot.Data_fGlobalTimeMult;

    if (scale > 0.0f)
        afTime *= scale;

    return afTime;
}
}   // namespace ns_VATSCameraContext_ScaleByPlayerMult

// @f4 0x140feda10  game/ai/combat/VATS.cpp:610
namespace ns_VATSCameraContext_StartCameraImagespaceMod {
extern float fVATSImageSpaceTransitionTime_uValue_str;

class TESImageSpaceModifier;

class ImageSpaceModifierInstanceForm {
public:
    bool StartTransition(TESImageSpaceModifier* apImod, float afStrengthStart, float afStrengthEnd, NiAVObject* apTarget);
    static ImageSpaceModifierInstanceForm* Trigger(TESImageSpaceModifier* apImod, float afStrength, NiAVObject* apTarget);

    void* unk00;
    void* unk08;
    unsigned int fStrength;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1C;
    unsigned int fAge;
    unsigned int flags;
};

class TESFileArray;
class BGSCameraShot {
public:
    NiAVObject* GetImagespaceTarget() const;

    void* unk00;
    TESFileArray* SourceFiles_pArray;
    void* unk10;
    void* unk18;
    void* unk20;
    void* cModel_pData;
    void* pTexturesA;
    void* pMaterialsA;
    void* pAddonsA;
    void* unk48;
    void* unk50;
    TESImageSpaceModifier* pImageSpaceMod;
};

class VATSCameraContext {
public:
    void StartCameraImagespaceMod();

    BGSCameraPath* pForceCameraPath;
    BGSCameraPath* pCameraPath;
    void* pCameraList;
    BGSCameraShot* pCameraShot;
    ImageSpaceModifierInstanceForm* pImageSpaceInstance;
};

// src: PC_PDB_2019 0x140feda10
void VATSCameraContext::StartCameraImagespaceMod()
{
    BGSCameraShot* shot = pCameraShot;
    if (shot) {
        struct ImodHolder { TESImageSpaceModifier* p; } imod = { shot->pImageSpaceMod };
        if (pImageSpaceInstance) {
            float fStart = fVATSImageSpaceTransitionTime_uValue_str;
            NiAVObject* pTarget = shot->GetImagespaceTarget();
            pImageSpaceInstance->StartTransition(imod.p, fStart, 1.0f, pTarget);
        } else {
            ImageSpaceModifierInstanceForm* inst = ImageSpaceModifierInstanceForm::Trigger(imod.p, 1.0f, shot->GetImagespaceTarget());
            pImageSpaceInstance = inst;
            if (inst) {
                inst->flags |= 1;
            }
        }
    }
}
}   // namespace ns_VATSCameraContext_StartCameraImagespaceMod

// @f4 0x140fedaa0  game/ai/combat/VATS.cpp:514
namespace ns_VATSCameraContext_StartPlayback {
extern float fVATSCamTransRBDownStart_uValue_str;
extern float fVATSCamTransRBRampDown_uValue_str;
extern float fVATSCamTransRBStart_uValue_str;
extern float fVATSCamTransRBRampup_uValue_str;

void UIUtils_PlayMenuSound_char(const char* name);
void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(void* object);
void VATSCameraContext_ClearContext(void* self);

struct ImageSpaceModifierInstanceRB
{
    char pad00[0x24];
    uint32_t flags;             // 0x24
};

ImageSpaceModifierInstanceRB* ImageSpaceModifierInstanceRB_Trigger(float a, float b, float c, float d, float e, float* size, float f);

struct Handle
{
    void* object;
    void Reset() { if (object) { void* p = object; object = 0; BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(p); } }
};
struct VATSCameraContext
{
    char pad00[0x28];
    ImageSpaceModifierInstanceRB* pTransitionImagespaceMod; // 0x28
    char pad30[8];
    Handle object38;  // 0x38
    Handle object40;  // 0x40
    char pad48[0x6c - 0x48];
    uint8_t bCalculateHitFrame;             // 0x6c
    char pad6d[0x89 - 0x6d];
    uint8_t bPlayCameraZoomSounds;             // 0x89

    void VATSCameraContext_StartPlayback();
};

void VATSCameraContext::VATSCameraContext_StartPlayback()
{
    if (bPlayCameraZoomSounds)
    {
        bPlayCameraZoomSounds = 0;
        UIUtils_PlayMenuSound_char("UIVATSCameraOut");
    }
    bCalculateHitFrame = 0;
    object38.Reset();
    object40.Reset();
    VATSCameraContext_ClearContext(this);
    float size[2] = { 0.5f, 0.5f };
    pTransitionImagespaceMod = ImageSpaceModifierInstanceRB_Trigger(0.0f, fVATSCamTransRBRampup_uValue_str, fVATSCamTransRBStart_uValue_str, fVATSCamTransRBRampDown_uValue_str, fVATSCamTransRBDownStart_uValue_str, size, 0.0f);
    if (pTransitionImagespaceMod)
        pTransitionImagespaceMod->flags |= 1;
}
}   // namespace ns_VATSCameraContext_StartPlayback

// @f4 0x140fedb60  bscore/bstevent.h:166
namespace ns_BSTEventSource_VATSEvents_ModeChange_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_VATSEvents(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_VATSEvents_ModeChange_UnregisterSink(ObjectLists* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_VATSEvents(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_VATSEvents_ModeChange_UnregisterSink

// @f4 0x140fedd00  bscore/bstevent.h:166
namespace ns_BSTEventSource_VATSCommand_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_VATSCommand_BSTArrayHeapAllocator_RemoveFast(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_VATSCommand_UnregisterSink(ObjectLists* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_BSTEventSink_VATSCommand_BSTArrayHeapAllocator_RemoveFast(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_VATSCommand_UnregisterSink

// @f4 0x140feeb00  game/ai/combat/VATS.cpp:1222
// src: PC_PDB_2019 0x140feeb00
// bool VATSCameraContext::UseNextCamera() (Game/AI/Combat/VATS.cpp): moves on to the camera shot after the current one
// in the camera list; marks the camera path finished when there is none.


// src: PC_PDB_2019 (VATSCameraContext, fields this function uses)
class VATSCommand;

bool VATSCameraContext::UseNextCamera()
{
    BGSCameraShot* pCurrent = pCamera;
    BSSimpleList<BGSCameraShot*>* pNode = pCameraList;
    if (pCurrent) {
        for (; pNode; pNode = pNode->m_pkNext) {
            if (pNode->m_item == pCurrent) {
                pNode = pNode->m_pkNext;
                break;
            }
        }
    }
    BGSCameraShot* pNextCamera = pNode ? pNode->m_item : 0;
    if (pNextCamera) {
        if (pCurrent)
            pCurrent->FreeCamera();
        fCameraTimer = 0.0f;
        fCameraMinTimer = 0.0f;
        fDynamicCamCutTime = -1.0f;
        fDynamicCamShotTimer = 0.0f;
        fDynamicCamActionTime = 0.0f;
        fDynamicCamIntroTime = 0.0f;
        fDynamicCamOutroTime = 0.0f;
        pCamera = pNextCamera;
    }
    bCameraPathFinished = pNextCamera == 0;
    return !bCameraPathFinished;
}

// @f4 0x142ab6260  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VATS {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VATS();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VATS() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VATS);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VATS

// @f4 0x142ab6290  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_VATS()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ab62a0  bscore/BSTScatterTable.h:163
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142ab62f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VATS {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VATS();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VATS()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VATS);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VATS

// @f4 0x142ab6300  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_VATS();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_VATS()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_VATS);
}

// @f4 0x142ab6310  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VATS {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VATS();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VATS()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VATS);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VATS

// @f4 0x142ab6320  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VATS {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VATS();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VATS()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VATS);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VATS

// @f4 0x142ab6330  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_VATS {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_VATS();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_VATS()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_VATS);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_VATS

// @f4 0x142ab6340  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_VATS {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_VATS();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_VATS()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_VATS);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_VATS

// @f4 0x142ab6350  bsmain/BSAttachTechniques.h:86
namespace ns_init_BSAttachTechniques_AttachTechniqueM_VATS {
void atexit_atonexit(void (*)());
void atexit_BSAttachTechniques_AttachTechniqueM_VATS();

void init_BSAttachTechniques_AttachTechniqueM_VATS()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_VATS);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_VATS

// @f4 0x142ab6360  game/ai/combat/VATS.cpp:1269
namespace ns_init_VATSUtils_CameraContext {
extern bool VATSUtils_CameraContext_bPlayCameraZoomSounds;
extern bool VATSUtils_CameraContext_bCalculateHitFrame;
extern void* VATSUtils_CameraContext_spCameraCommand_pPtr;
extern void* VATSUtils_CameraContext_spPreviousCommand_pPtr;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern float real_bf800000;
extern void* VATSUtils_CameraContext_pCamera;
extern uint64_t VATSUtils_CameraContext_fDollyPercentage;
extern uint16_t VATSUtils_CameraContext_bDollyToNewPos;
extern float VATSUtils_CameraContext_DollyStartingPos_x;
extern float VATSUtils_CameraContext_DollyStartingPos_y;
extern float VATSUtils_CameraContext_DollyStartingPos_z;
extern float VATSUtils_CameraContext_fDollyStartTime;
extern __m128 xmm_000000000000000000000000bf800000;
extern __m128 VATSUtils_CameraContext_fDynamicCamCutTime;
extern void* VATSUtils_CameraContext_pImagespaceMod;
extern uint64_t VATSUtils_CameraContext_fCameraTimer;
extern uint32_t VATSUtils_CameraContext_fDynamicCamOutroTime;
extern float real_7f7fffff;
extern float VATSUtils_CameraContext_fNextHitFrameSec;
extern uint64_t VATSUtils_CameraContext_pCameraPath;
extern uint64_t VATSUtils_CameraContext_pCameraList;
extern uint32_t VATSUtils_CameraContext_bAdvanceCameraShot;
extern bool VATSUtils_CameraContext_bCameraPathFinished;
extern uint32_t VATSUtils_CameraContext_eCameraAction;
extern void* VATSUtils_CameraContext_pTransitionImagespaceMod;

void UIUtils_PlayMenuSound_char(const char* text);
void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(void* object);
void BGSCameraShot_FreeCamera(void* object);
void ImageSpaceModifierInstance_Stop(void* object);
void atexit_VATSUtils_CameraContext();
void atexit_atonexit(void (*callback)());

// Resets the VATS camera state: plays the camera-out sound if needed, releases the held objects and
// restores the default values, then registers the exit handler.
void init_VATSUtils_CameraContext()
{
    if (VATSUtils_CameraContext_bPlayCameraZoomSounds) {
        VATSUtils_CameraContext_bPlayCameraZoomSounds = false;
        UIUtils_PlayMenuSound_char("UIVATSCameraOut");
    }

    void* object = VATSUtils_CameraContext_spCameraCommand_pPtr;
    VATSUtils_CameraContext_bCalculateHitFrame = false;
    if (object) {
        VATSUtils_CameraContext_spCameraCommand_pPtr = 0;
        BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(object);
    }

    object = VATSUtils_CameraContext_spPreviousCommand_pPtr;
    if (object) {
        VATSUtils_CameraContext_spPreviousCommand_pPtr = 0;
        BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(object);
    }

    void* camera = VATSUtils_CameraContext_pCamera;
    VATSUtils_CameraContext_fDollyPercentage = 0;
    VATSUtils_CameraContext_bDollyToNewPos = 0;
    VATSUtils_CameraContext_DollyStartingPos_x = NiPoint3_ZERO;
    VATSUtils_CameraContext_DollyStartingPos_y = NiPoint3_ZERO_y;
    VATSUtils_CameraContext_DollyStartingPos_z = NiPoint3_ZERO_z;
    VATSUtils_CameraContext_fDollyStartTime = real_bf800000;
    if (camera) {
        BGSCameraShot_FreeCamera(camera);
    }

    VATSUtils_CameraContext_fDynamicCamCutTime = xmm_000000000000000000000000bf800000;
    object = VATSUtils_CameraContext_pImagespaceMod;
    VATSUtils_CameraContext_pCamera = 0;
    VATSUtils_CameraContext_fCameraTimer = 0;
    VATSUtils_CameraContext_fDynamicCamOutroTime = 0;
    VATSUtils_CameraContext_fNextHitFrameSec = real_7f7fffff;
    VATSUtils_CameraContext_pCameraPath = 0;
    VATSUtils_CameraContext_pCameraList = 0;
    VATSUtils_CameraContext_bAdvanceCameraShot = 0;
    VATSUtils_CameraContext_bCameraPathFinished = true;
    VATSUtils_CameraContext_eCameraAction = 0;
    if (object) {
        ImageSpaceModifierInstance_Stop(object);
    }

    object = VATSUtils_CameraContext_pTransitionImagespaceMod;
    VATSUtils_CameraContext_pImagespaceMod = 0;
    if (object) {
        ImageSpaceModifierInstance_Stop(object);
    }
    VATSUtils_CameraContext_pTransitionImagespaceMod = 0;
    atexit_atonexit(atexit_VATSUtils_CameraContext);
}
}   // namespace ns_init_VATSUtils_CameraContext

// @f4 0x142ab64b0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_VATS {
extern float DEG_1_VATS;
extern float DEG_15_VATS;

// Derives one global setting from another at startup.
void init_DEG_15_VATS()
{
    DEG_15_VATS = DEG_1_VATS * 15.0f;
}
}   // namespace ns_init_DEG_15_VATS

// @f4 0x142ab64d0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_VATS;
extern float DEG_1_VATS;

void init_DEG_1_VATS()
{
    DEG_1_VATS = DEG_TO_RAD_VATS;
}

// @f4 0x142ab64f0  game/ai/combat/VATS.cpp:1271
namespace ns_init_VATSUtils_DeferredPathHelper {
void atexit_atonexit(void (*)());
void atexit_VATSUtils_DeferredPathHelper();

void init_VATSUtils_DeferredPathHelper()
{
    atexit_atonexit(atexit_VATSUtils_DeferredPathHelper);
}
}   // namespace ns_init_VATSUtils_DeferredPathHelper

// @f4 0x142ab6500  game/ai/combat/VATS.cpp:1272
namespace ns_init_VATSUtils_DeferredPathLoc {
extern float NiPoint3_INFINITY_POINT3;
extern float NiPoint3_INFINITY_POINT3_y;
extern float NiPoint3_INFINITY_POINT3_z;
extern float VATSUtils_DeferredPathLoc;
extern float VATSUtils_DeferredPathLoc_y;
extern float VATSUtils_DeferredPathLoc_z;

void init_VATSUtils_DeferredPathLoc()
{
    VATSUtils_DeferredPathLoc = NiPoint3_INFINITY_POINT3;
    VATSUtils_DeferredPathLoc_y = NiPoint3_INFINITY_POINT3_y;
    VATSUtils_DeferredPathLoc_z = NiPoint3_INFINITY_POINT3_z;
}
}   // namespace ns_init_VATSUtils_DeferredPathLoc

// @f4 0x142ab6540  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_VATS[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_VATS()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_VATS, 0);
}

// @f4 0x142ab6550  game/ai/combat/VATS.cpp:202
namespace ns_init_VATSFillCrit {
class BSFixedString;

extern BSFixedString VATSFillCrit;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_VATSFillCrit();

// src: The initializer's string literal supplies the name.
void InitializeVATSFillCritFixedString()
{
    BSFixedString_ctor_char(&VATSFillCrit, "VATSFillCrit");
    atexit_atonexit(atexit_VATSFillCrit);
}
}   // namespace ns_init_VATSFillCrit

// @f4 0x142ab68e0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_VATS {
extern float fHk2BSScaleSC_VATS;
extern float fBS2HkScaleSC_VATS;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_VATS()
{
    fBS2HkScaleSC_VATS = 1.0f / fHk2BSScaleSC_VATS;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_VATS

// @f4 0x142ab6900  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_VATS {
extern float DEG_15_VATS;
extern float fMaxAngleToConsiderForwardC_VATS;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_VATS()
{
    fMaxAngleToConsiderForwardC_VATS = DEG_15_VATS;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_VATS

// @f4 0x142ab6920  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATS {
extern float DEG_15_VATS;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATS;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATS()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATS = DEG_15_VATS;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_VATS

// @f4 0x142ab6940  bspathfinding/MovementDefines.h:205
extern float DEG_1_VATS;
extern float fSmallAngleS_VATS;

void init_Movement_Constants_fSmallAngleS_VATS()
{
    fSmallAngleS_VATS = DEG_1_VATS;
}

// @f4 0x142ab6960  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_VATS {
extern float DEG_1_VATS;
extern float fSmallAngleSpeedS_VATS;

void init_Movement_Constants_fSmallAngleSpeedS_VATS()
{
    fSmallAngleSpeedS_VATS = DEG_1_VATS;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_VATS

// @f4 0x142ab7320  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_VATS {
extern float fBS2HkScaleSC_VATS;
extern float vBS2HkScaleSC_VATS;
extern float vBS2HkScaleSC_m128_f32_1_VATS;
extern float vBS2HkScaleSC_m128_f32_2_VATS;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_VATS()
{
    vBS2HkScaleSC_VATS = fBS2HkScaleSC_VATS;
    vBS2HkScaleSC_m128_f32_1_VATS = fBS2HkScaleSC_VATS;
    vBS2HkScaleSC_m128_f32_2_VATS = fBS2HkScaleSC_VATS;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_VATS

// @f4 0x142ab7350  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_VATS {
extern float fHk2BSScaleSC_VATS;
extern float vHk2BSScaleSC_VATS;
extern float vHk2BSScaleSC_m128_f32_1_VATS;
extern float vHk2BSScaleSC_m128_f32_2_VATS;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_VATS()
{
    vHk2BSScaleSC_VATS = fHk2BSScaleSC_VATS;
    vHk2BSScaleSC_m128_f32_1_VATS = fHk2BSScaleSC_VATS;
    vHk2BSScaleSC_m128_f32_2_VATS = fHk2BSScaleSC_VATS;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_VATS

// @f4 0x142be9180
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VATS {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VATS()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_VATS

// @f4 0x142be91e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VATS {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VATS()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_VATS

// @f4 0x142be91f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_VATS {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_VATS()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_VATS

// @f4 0x142be9200
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VATS {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VATS()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_VATS

// @f4 0x142be9210
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_VATS()
{
}

// @f4 0x142be9220
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_VATS {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_VATS()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_VATS

// @f4 0x142be9230
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_VATS {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_VATS()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_VATS

// @f4 0x142be9240
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_VATS {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_VATS;
void BSTScatterTableBase_dtor_BSAttachTechniques(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_VATS() { BSTScatterTableBase_dtor_BSAttachTechniques(&AttachTechniqueM_at_8_VATS); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_VATS

// @f4 0x142be9250
namespace ns_atexit_VATSUtils_CameraContext {
extern unsigned char VATSUtils_CameraContext[];
extern unsigned char VATSUtils_CameraContext_bCalculateHitFrame;
extern unsigned char VATSUtils_CameraContext_bPlayCameraZoomSounds;
extern void* VATSUtils_CameraContext_spCameraCommand_pPtr;
extern void* VATSUtils_CameraContext_spPreviousCommand_pPtr;
void BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(void*);
void VATSCameraContext_ClearContext(void*);
void UIUtils_PlayMenuSound_char(const char*);

void atexit_VATSUtils_CameraContext()
{
    if (VATSUtils_CameraContext_bPlayCameraZoomSounds != 0)
    {
        VATSUtils_CameraContext_bPlayCameraZoomSounds = 0;
        UIUtils_PlayMenuSound_char("UIVATSCameraOut");
    }
    VATSUtils_CameraContext_bCalculateHitFrame = 0;
    if (VATSUtils_CameraContext_spCameraCommand_pPtr != 0)
    {
        void* value = VATSUtils_CameraContext_spCameraCommand_pPtr;
        VATSUtils_CameraContext_spCameraCommand_pPtr = 0;
        BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(value);
    }
    if (VATSUtils_CameraContext_spPreviousCommand_pPtr != 0)
    {
        void* value2 = VATSUtils_CameraContext_spPreviousCommand_pPtr;
        VATSUtils_CameraContext_spPreviousCommand_pPtr = 0;
        BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(value2);
    }
    VATSCameraContext_ClearContext(VATSUtils_CameraContext);
    BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(VATSUtils_CameraContext_spPreviousCommand_pPtr);
    BSTSmartPointerIntrusiveRefCount_VATSCommand_Release(VATSUtils_CameraContext_spCameraCommand_pPtr);
}
}   // namespace ns_atexit_VATSUtils_CameraContext

// @f4 0x142be92e0
namespace ns_atexit_VATSUtils_DeferredPathHelper {
extern "C" void BSActorPathingMessageQueue_scalar_deleting_dtor(void* self, int flags);
extern "C" void* VATSUtils_DeferredPathHelper_spRequest_pPtr;
extern "C" void* VATSUtils_DeferredPathHelper;

struct RefCounted {
    void** vtable;
    volatile long refCount;
};

struct RefCounted_142be92e0b {
    volatile long refCount;
};

typedef void (*DtorFn)(void*, int);

extern "C" void atexit_VATSUtils_DeferredPathHelper()
{
    RefCounted* a = static_cast<RefCounted*>(VATSUtils_DeferredPathHelper_spRequest_pPtr);
    if (a != nullptr) {
        if (_InterlockedDecrement(&a->refCount) == 0) {
            delete reinterpret_cast<BSPathingRequest*>(a);
        }
    }
    RefCounted_142be92e0b* b = static_cast<RefCounted_142be92e0b*>(VATSUtils_DeferredPathHelper);
    if (b != nullptr) {
        if (_InterlockedDecrement(&b->refCount) == 0) {
            BSActorPathingMessageQueue_scalar_deleting_dtor(b, 1);
        }
    }
}
}   // namespace ns_atexit_VATSUtils_DeferredPathHelper

// @f4 0x142be9330
namespace ns_atexit_VATSFillCrit {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char VATSFillCrit;
void BSFixedString_dtor(void *object);

void atexit_VATSFillCrit() { BSFixedString_dtor(&VATSFillCrit); }
}   // namespace ns_atexit_VATSFillCrit

// @f4 0x142be9b00
namespace ns_atexit_anonymous_namespace_QModeChangeSource_src {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_VATSEvents(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray src_pPendingUnregistersA_pBuffer_VATS;
extern ElementArray src_pPendingRegistersA_pBuffer_VATS;
extern ElementArray src_pSinksA_pBuffer_VATS;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_VATSEvents(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_anonymous_namespace_QModeChangeSource_src() {
    DestroyArray(&src_pPendingUnregistersA_pBuffer_VATS);
    DestroyArray(&src_pPendingRegistersA_pBuffer_VATS);
    DestroyArray(&src_pSinksA_pBuffer_VATS);
}
}   // namespace ns_atexit_anonymous_namespace_QModeChangeSource_src

// @f4 0x142be9bf0
namespace ns_atexit_anonymous_namespace_QVATSCommandSource_src {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_BSTEventSink_VATSCommand_BSTArrayHeapAllocator_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray src_pPendingUnregistersA_pBuffer_VATS_2;
extern ElementArray src_pPendingRegistersA_pBuffer_VATS_2;
extern ElementArray src_pSinksA_pBuffer_VATS_2;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_BSTEventSink_VATSCommand_BSTArrayHeapAllocator_DestructItems(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_anonymous_namespace_QVATSCommandSource_src() {
    DestroyArray(&src_pPendingUnregistersA_pBuffer_VATS_2);
    DestroyArray(&src_pPendingRegistersA_pBuffer_VATS_2);
    DestroyArray(&src_pSinksA_pBuffer_VATS_2);
}
}   // namespace ns_atexit_anonymous_namespace_QVATSCommandSource_src
