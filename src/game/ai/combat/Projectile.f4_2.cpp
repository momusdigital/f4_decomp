// Functions of game/ai/combat/Projectile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <float.h>
#include "shared/HandleManager.h"
#include "shared/BSPointerHandleManagerInterface.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "types/BSClonePools.h"
#include "types/ProjectileBeginUpdateEvent.h"
#include "types/ActorCause.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSMagicShaderParticles.h"
#include "types/EffectSetting.h"

// @f4 0x140fc8fa0  game/ai/combat/Projectile.cpp:320
namespace ns_Projectile_Manager_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase*, void*, unsigned int, unsigned int, unsigned int);
extern void Projectile_PreCacheCollisionShapes();
extern BSClonePools* BSClonePools_ctor(BSClonePools*);
extern BSClonePools BSTSingletonSDMOpStaticBuffer_BSClonePools_QBuffer_cBuffer;
extern BSClonePools* BSTSingletonSDMBase_pinstanceS_BSClonePools;
extern unsigned iProjectileMaxRefCount_uValue_str;
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContext() { etMemContextS = previous; }
};

template<class T>
struct BSTArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    void SetAllocSize(unsigned count) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        BSTArrayBase_SetAllocSize(&base, &functor, allocator.capacity, count, sizeof(T));
    }
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};
class Projectile {
public:
    struct WobbleControl;
    class Manager;
};
extern Projectile::Manager* BSTSingletonSDMBase_pinstanceS_Projectile;
struct ManagerSingleton {
    ManagerSingleton(Projectile::Manager* manager) { BSTSingletonSDMBase_pinstanceS_Projectile = manager; }
};
template<class Interface> struct BSPointerHandleSmartPointer {
    void* value;
};
struct ProjectileSpinLock : BSSpinLock {
    ProjectileSpinLock() { owningThread = 0; lockCount = 0; }
};
template<class Event>
struct BSTEventSource {
    ProjectileSpinLock lock;
    BSTArray<void*> sinks, pendingRegisters, pendingUnregisters;
    bool notifying;
    BSTEventSource() : lock(), notifying(false) {}
};
class Projectile::Manager {
    ManagerSingleton singleton;
    typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Projectile, HandleManager> > Handle;
    BSTArray<Handle> UnlimitedA, LimitedA, PendingA;
    ProjectileSpinLock ProjectileLock;
    BSTArray<WobbleControl> WobbleA;
    BSTEventSource<ProjectileBeginUpdateEvent> ProjectileCreatedSource;
public:
    Manager();
};
// src: PC_PDB_2019 0x140fc8fa0
Projectile::Manager::Manager() : singleton(this), ProjectileLock() {
    MemoryContext context(106);
    if (!BSTSingletonSDMBase_pinstanceS_BSClonePools)
        BSTSingletonSDMBase_pinstanceS_BSClonePools = BSClonePools_ctor(&BSTSingletonSDMOpStaticBuffer_BSClonePools_QBuffer_cBuffer);
    Projectile_PreCacheCollisionShapes();
    LimitedA.SetAllocSize(iProjectileMaxRefCount_uValue_str);
}
}   // namespace ns_Projectile_Manager_ctor

// @f4 0x140fc99a0  game/ai/combat/Projectile.cpp:731
namespace ns_Projectile_ctor {
class TESForm {
public:
  virtual ~TESForm();
  char formData[24];
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
};
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
public:
  TESObjectREFR();
  char referenceData[0xb0];
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator &);
extern void BSTArrayBase_ctor(BSTArrayBase &);
template <class T> struct BSTArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  BSTArray() {
    BSTArrayHeapAllocator_ctor(allocator);
    BSTArrayBase_ctor(count);
  }
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};
extern const NiPoint3 NiPoint3_ZERO;
class __declspec(align(16)) NiTransform {
  float rotation[12], translation[3], scale;

public:
  NiTransform() : scale(1.0f) {}
};
template <class T> struct NiPointer {
  T *ptr;
  NiPointer() : ptr(0) {}
};
struct BSSoundHandle {
  unsigned soundID;
  unsigned char assumeSuccess, state;
  BSSoundHandle() : soundID(~0u), assumeSuccess(0), state(0) {}
};
class TBO_InstanceData;
class BGSObjectInstance {
  void *object, *instanceData;

public:
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
};
class TESObjectWEAP;
template <class T> struct BGSObjectInstanceT : BGSObjectInstance {
  BGSObjectInstanceT() : BGSObjectInstance(0, 0) {}
};
class bhkNPCollisionObject;
class NiLight;
class BGSExplosion;
class MagicItem;
class EffectSetting;
class QueuedFile;
class NiNode;
class BSMagicShaderParticles;
class NiAVObject;
class TESAmmo;
struct BGSEquipIndex {
  unsigned index;
  BGSEquipIndex() : index(~0u) {}
  ~BGSEquipIndex() {}
};
class Projectile : public TESObjectREFR {
  struct ImpactData;
  BSTArray<ImpactData> ImpactsA;
  NiTransform kFollowOffset;
  NiPointer<bhkNPCollisionObject> spCollisionObject;
  NiPointer<TESObjectREFR> spDroppedRefr;
  NiPoint3 MovementDirection, Velocity;
  NiPointer<NiLight> spLight;
  NiPointer<ActorCause> spActorCause;
  unsigned hShooter, hDesiredTarget;
  BSSoundHandle hSndHandle, hSndCountdown;
  BGSExplosion *pExplosion;
  MagicItem *pSpell;
  int eCastingSource;
  EffectSetting *pAVEffect;
  NiPointer<QueuedFile> spProjectileDBFiles;
  void *hMuzzleFlashDBHandle;
  NiPointer<NiNode> spMuzzleFlashArt;
  BSMagicShaderParticles *pParticles;
  int eTargetLimb;
  NiPointer<NiAVObject> spTargetLimbObj;
  NiAVObject *pClonePoolKey;
  float fPower, fSpeedMult, fRange, fAge, fDamage, fAlpha, fExplosionTimer,
      fBlinkTimer;
  BGSObjectInstanceT<TESObjectWEAP> WeaponSource;
  TESAmmo *pAmmoSource;
  BGSEquipIndex EquipIndex;
  float fDistanceMoved, fMovementDelta, fScale;
  unsigned __int64 uiFlags;
  bool bArtRequested, bAnimationsLoaded;

public:
  Projectile();
  virtual ~Projectile();
};
extern void NiTransform_MakeIdentity(NiTransform *);
extern void Projectile_Initialize(Projectile *);

// src: PC_PDB_2019 0x140fc99a0
Projectile::Projectile()
    : MovementDirection(NiPoint3_ZERO), Velocity(NiPoint3_ZERO), hShooter(0),
      hDesiredTarget(0), pExplosion(0), pSpell(0), eCastingSource(4),
      pAVEffect(0), hMuzzleFlashDBHandle(0), pParticles(0), eTargetLimb(-1),
      pClonePoolKey(0), fPower(1.0f), fSpeedMult(1.0f), fRange(0), fAge(0),
      fDamage(0), fAlpha(1.0f), fExplosionTimer(FLT_MAX), fBlinkTimer(0),
      pAmmoSource(0), fDistanceMoved(0), fMovementDelta(0), fScale(1.0f),
      uiFlags(0), bArtRequested(false), bAnimationsLoaded(false) {
  NiTransform_MakeIdentity(&kFollowOffset);
  Projectile_Initialize(this);
}
}   // namespace ns_Projectile_ctor

// @f4 0x140fc9bc0  game/ai/combat/Projectile.cpp:782
namespace ns_Projectile_ctor_ProjectileLaunchData {
class TESForm {
public:
  virtual ~TESForm();
  char formState[0x18];
};
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent {
struct Event;
}
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
  char referenceState[0xb0];

public:
  TESObjectREFR();
};
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
extern const NiPoint3 NiPoint3_ZERO;
struct __declspec(align(16)) NiTransform {
  char rotationAndTranslation[0x3c];
  float scale;
  NiTransform() : scale(1.0f) {}
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
struct ImpactArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  ImpactArray() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&count);
  }
};
template <class T> struct NiPointer {
  T *pointer;
  NiPointer() : pointer(0) {}
};
struct BSSoundHandle {
  unsigned id;
  unsigned short state;
  BSSoundHandle() : id(~0u), state(0) {}
};
class MagicItem;
class ProjectileLaunchData {
public:
  char trajectory[0x68];
  MagicItem *spell;
  int castingSource;
};
struct WeaponInstance;
extern void BGSObjectInstance_ctor_TESForm(WeaponInstance *, void *, void *);
struct WeaponInstance {
  void *object;
  void *data;
  WeaponInstance() { BGSObjectInstance_ctor_TESForm(this, 0, 0); }
};
class Projectile;
extern void Projectile_InitializeFromLaunch(Projectile *, const ProjectileLaunchData &);
extern void SetDwordBitAt10Mask8(unsigned *, bool);

class BGSExplosion;
class TESAmmo;
class Projectile : public TESObjectREFR {
public:
  Projectile(const ProjectileLaunchData &arData);
  virtual ~Projectile();
  ImpactArray ImpactsA;
  NiTransform kFollowOffset;
  NiPointer<void> spCollisionObject;
  NiPointer<TESObjectREFR> spDroppedRefr;
  NiPoint3 MovementDirection, Velocity;
  NiPointer<void> spLight, spActorCause;
  unsigned hShooter, hDesiredTarget;
  BSSoundHandle hSndHandle, hSndCountdown;
  BGSExplosion* pExplosion;
  MagicItem *pSpell;
  int eCastingSource;
  EffectSetting* pAVEffect;
  NiPointer<void> spProjectileDBFiles;
  void *hMuzzleFlashDBHandle;
  NiPointer<void> spMuzzleFlashArt;
  BSMagicShaderParticles* pParticles;
  int eTargetLimb;
  void *spTargetLimbObj, *pClonePoolKey;
  float fPower, fSpeedMult, fRange, fAge, fDamage, fAlpha, fExplosionTimer,
      fBlinkTimer;
  WeaponInstance WeaponSource;
  TESAmmo* pAmmoSource;
  struct BGSEquipIndex {
    unsigned index;
    BGSEquipIndex(unsigned i = ~0u) : index(i) {}
  };
  BGSEquipIndex EquipIndex;
  float fDistanceMoved, fMovementDelta, fScale;
  unsigned __int64 uiFlags;
  bool bArtRequested, bAnimationsLoaded;
};

// src: PC_PDB_2019 0x140fc9bc0
Projectile::Projectile(const ProjectileLaunchData &arData)
    : spCollisionObject(), spDroppedRefr(), MovementDirection(NiPoint3_ZERO),
      Velocity(NiPoint3_ZERO), spLight(), spActorCause(), hShooter(0),
      hDesiredTarget(0), pExplosion(0), pSpell(arData.spell),
      eCastingSource(arData.castingSource), pAVEffect(0),
      spProjectileDBFiles(), hMuzzleFlashDBHandle(0), spMuzzleFlashArt(),
      pParticles(0), eTargetLimb(-1), spTargetLimbObj(0), pClonePoolKey(0),
      fPower(1.0f), fSpeedMult(1.0f), fRange(0), fAge(0), fDamage(0),
      fAlpha(1.0f), fExplosionTimer(FLT_MAX), fBlinkTimer(0), pAmmoSource(0) {
  fDistanceMoved = 0;
  fMovementDelta = 0;
  fScale = 1.0f;
  uiFlags = 0;
  bArtRequested = bAnimationsLoaded = false;
  Projectile_InitializeFromLaunch(this, arData);
  SetDwordBitAt10Mask8(reinterpret_cast<unsigned *>(this), false);
}
}   // namespace ns_Projectile_ctor_ProjectileLaunchData
