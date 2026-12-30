// Functions of shared/nvflex/NVFlex in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdio.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "Actor.h"
#include <math.h>
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include <type_traits>
#include "Setting.h"
#include "shared/BGSEquipIndex.h"
#include "shared/TESObjectWEAP.h"
#include "shared/BSTArrayIterator.h"
#include "types/TESObjectCELL.h"
#include "TESObjectREFR.h"

// @f4 0x140267d70  shared/nvflex/nvflex.cpp:292
namespace ns_NVFlex_Initialize {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);

static __forceinline void *HeapAllocate(unsigned __int64 aSize) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer)->Allocate(aSize, 0, false);
}

class BSThread {
public:
    enum StackSize { kStackSize16K = 0x4000 };
    bool Initialize(StackSize aeStackSize, const char *apName);
    void SetThreadPriority(int aiPriority);
};

extern "C" int flexInit(int version, void (*errorFunc)(int, const char *, const char *, int), int deviceIndex);
extern void NVFlex_errorCallback(int, const char *, const char *, int);
extern const char str_Error_d_could_not_initialize_flex[];

namespace NVFlex {
class DebrisInstanceManager;
template <class T> class SingletonSDMOpShared {
public:
    static T *Create();
};

class Simulation {
public:
    static void *operator new(size_t aSize) { return HeapAllocate(aSize); }
    static void operator delete(void *) {}
    Simulation();
    char data[0x748];
};

class FlexThread : public BSThread {
public:
    static void *operator new(size_t aSize) { return HeapAllocate(aSize); }
    static void operator delete(void *) {}
    FlexThread();
    char data[0x68];
};

void InitDebris();
void Initialize();
}

struct SimulationArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern bool bNVFlexEnable_uValue_str;
extern bool NVFlex_disabled;
extern char NVFlex_critSec[];
extern NVFlex::DebrisInstanceManager *BSTSingletonSDMBase_pinstanceS_NVFlex;
extern NVFlex::FlexThread *NVFlex_flexThread;
extern SimulationArray NVFlex_sims;

namespace NVFlex {
// src: PC_PDB_2019 0x140267d70
void Initialize() {
    if (bNVFlexEnable_uValue_str == true) {
        EnterCriticalSection(NVFlex_critSec);
        int result = flexInit(90, NVFlex_errorCallback, -1);
        if (result) {
            printf(str_Error_d_could_not_initialize_flex, result);
            NVFlex_disabled = true;
        } else {
            if (!BSTSingletonSDMBase_pinstanceS_NVFlex)
                BSTSingletonSDMBase_pinstanceS_NVFlex = SingletonSDMOpShared<DebrisInstanceManager>::Create();
            NVFlex_disabled = false;
            Simulation *pSimulation = new Simulation();
            uint32_t uiCapacity = NVFlex_sims.allocator.capacity;
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&NVFlex_sims.allocator);
            uint32_t index = NVFlex_sims.base.AddUninitialized(functor, uiCapacity, sizeof(Simulation *));
            new (static_cast<Simulation **>(NVFlex_sims.allocator.data) + index) Simulation *(pSimulation);
            InitDebris();
            NVFlex_flexThread = new FlexThread();
            NVFlex_flexThread->Initialize(BSThread::kStackSize16K, 0);
            NVFlex_flexThread->SetThreadPriority(0);
        }
        LeaveCriticalSection(NVFlex_critSec);
    }
}
}
}   // namespace ns_NVFlex_Initialize

// @f4 0x140267f30  shared/nvflex/nvflex.cpp:323
namespace ns_NVFlex_Shutdown {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void *);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void *, long, long *);
extern "C" void flexShutdown();

class FlexSimulation {
public:
    static void operator delete(void *apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
    ~FlexSimulation();
};

namespace NVFlex {
class DebrisInstanceManager {
public:
    virtual ~DebrisInstanceManager();
    virtual void DeleteThis();
    long refCount;
};

class FlexThread {
public:
    virtual ~FlexThread();
    char threadState[0x48];
    bool bShutdown;
    char threadState2[0x7];
    void *hSemaphore;
};

void ShutdownDebris();
void Shutdown();
}

struct IteratorBase {
    ~IteratorBase() {}
};
struct SimulationIterator : IteratorBase {
    FlexSimulation **current;
    explicit SimulationIterator(FlexSimulation **p) : current(p) {}
    FlexSimulation *&operator*() const { return *current; }
    SimulationIterator &operator++() {
        ++current;
        return *this;
    }
    bool operator!=(const SimulationIterator &other) const { return current != other.current; }
};
struct SimulationArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    SimulationIterator begin() {
        FlexSimulation **first;
        if (!base.size)
            first = 0;
        else
            first = static_cast<FlexSimulation **>(allocator.data);
        return SimulationIterator(first);
    }
    SimulationIterator end() {
        FlexSimulation **last;
        if (!base.size)
            last = 0;
        else
            last = static_cast<FlexSimulation **>(allocator.data) + base.size;
        return SimulationIterator(last);
    }
};

extern bool bNVFlexEnable_uValue_str;
extern bool NVFlex_disabled;
extern char NVFlex_critSec[];
extern NVFlex::DebrisInstanceManager *BSTSingletonSDMBase_pinstanceS_NVFlex;
extern NVFlex::DebrisInstanceManager *NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance;
extern NVFlex::FlexThread *NVFlex_flexThread;
extern SimulationArray NVFlex_sims;

namespace NVFlex {
// src: PC_PDB_2019 0x140267f30
void Shutdown() {
    if (bNVFlexEnable_uValue_str && !NVFlex_disabled) {
        EnterCriticalSection(NVFlex_critSec);
        NVFlex_flexThread->bShutdown = true;
        ReleaseSemaphore(NVFlex_flexThread->hSemaphore, 1, 0);
        delete NVFlex_flexThread;
        NVFlex_flexThread = 0;
        ShutdownDebris();
        for (FlexSimulation *pSimulation : NVFlex_sims)
            delete pSimulation;
        flexShutdown();
        if (BSTSingletonSDMBase_pinstanceS_NVFlex) {
            DebrisInstanceManager *pInstance = NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance;
            if (pInstance == BSTSingletonSDMBase_pinstanceS_NVFlex && pInstance) {
                NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance = 0;
                if (!_InterlockedDecrement(&pInstance->refCount))
                    pInstance->DeleteThis();
            }
            BSTSingletonSDMBase_pinstanceS_NVFlex = 0;
        }
        LeaveCriticalSection(NVFlex_critSec);
    }
}
}
}   // namespace ns_NVFlex_Shutdown

// @f4 0x140268430  shared/nvflex/nvflex.cpp:664
namespace ns_NVFlex_SpawnDebrisFromImpact {

class TESObjectCELL;


// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

extern bool NVFlex_screenShot;
extern bool bNVFlexEnable_uValue_str;
extern bool NVFlex_disabled;
extern unsigned char NVFlex_spawnCritSec[];
extern const char str_empty[];
extern "C" __declspec(dllimport) void* __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void* __stdcall LeaveCriticalSection(void*);
void* NVFlex_Timer_NVFlex_timer_CPU_ctor(void*, const char*);
void* NVFlex_Timer_NVFlex_timer_CPU_dtor(void*);

namespace NVFlex {
void TestScreenShot(const char* nifName, const BSFixedString& matName, const char* collideeName, bool takeShot);

// A queued debris impact.
class ImpactEntry {
public:
    ImpactEntry() {}
    __forceinline ImpactEntry(const ImpactEntry& o)
        : cell(o.cell), force(o.force), decalSize(o.decalSize), nifName(o.nifName), matName(o.matName),
          collideeName(o.collideeName), hitLoc(o.hitLoc), n(o.n) {}

    TESObjectCELL* cell;
    float force;
    float decalSize;
    const char* nifName;
    BSFixedString matName;
    const char* collideeName;
    NiPoint3 hitLoc;
    NiPoint3 n;
};

struct ImpactArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
}

extern NVFlex::ImpactArray NVFlex_debrisEvents;

namespace NVFlex {
// src: PC_PDB_2019 0x140268430
void SpawnDebrisFromImpact(TESObjectCELL* cell, const char* collideeName, float force, float decalSize, const char* nifName, const BSFixedString& matName, const NiPoint3& hitLoc, const NiPoint3& n)
{
    unsigned char t[32];
    NVFlex_Timer_NVFlex_timer_CPU_ctor(t, "NVFlex::SpawnDebrisFromImpact");
    if (!collideeName)
        collideeName = str_empty;
    if (!nifName)
        nifName = str_empty;
    if (NVFlex_screenShot)
        TestScreenShot(nifName, matName, collideeName, NVFlex_screenShot);
    if (bNVFlexEnable_uValue_str && !NVFlex_disabled) {
        if (!NVFlex_screenShot)
            TestScreenShot(nifName, matName, collideeName, false);
        ImpactEntry e;
        e.cell = cell;
        e.force = force;
        e.decalSize = decalSize;
        e.nifName = nifName;
        e.matName = matName;
        e.collideeName = collideeName;
        e.hitLoc.x = hitLoc.x;
        e.hitLoc.y = hitLoc.y;
        e.hitLoc.z = hitLoc.z;
        e.n.x = n.x;
        e.n.y = n.y;
        e.n.z = n.z;
        EnterCriticalSection(NVFlex_spawnCritSec);
        uint32_t capacity = NVFlex_debrisEvents.allocator.capacity;
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &NVFlex_debrisEvents.allocator;
        uint32_t index = NVFlex_debrisEvents.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(ImpactEntry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff)
            new (static_cast<ImpactEntry*>(NVFlex_debrisEvents.allocator.data) + index) ImpactEntry(e);
        LeaveCriticalSection(NVFlex_spawnCritSec);
    }
    NVFlex_Timer_NVFlex_timer_CPU_dtor(t);
}
}
}   // namespace ns_NVFlex_SpawnDebrisFromImpact

// @f4 0x140268680  shared/nvflex/nvflex.cpp:700
namespace ns_NVFlex_SpawnDebrisFromCreature {
// Spawns flex debris from a creature hit by a weapon whose projectile the creature's template accepts.
// src: PC_PDB_2019 0x140268680

struct CriticalSectionStandIn;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CriticalSectionStandIn* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CriticalSectionStandIn* section);


struct TBO_InstanceData {
    virtual void DeleteThis(uint32_t flags);
    volatile long refCount;
};

struct TESAmmo;

struct BGSProjectile {
    uint8_t formHeader[0x14];
    uint32_t formID;
    uint8_t baseData[0xb0];
    float speed;
};

struct BGSObjectInstance {
    TESObjectWEAP* object;
    TBO_InstanceData* instanceData;

    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = instanceData;
        if (pData && _InterlockedDecrement(&pData->refCount) == 0)
            pData->DeleteThis(1);
    }
};

class MagicItem;
class AlchemyItem;
struct ProjectileLaunchData {
    NiPoint3 origin;
    NiPoint3 contactNormal;
    BGSProjectile* pProjectileBase;
    Actor* pShooter;
    CombatController* pShooterCombatController;
    BGSObjectInstance fromWeapon;
    TESAmmo* pFromAmmo;
    BGSEquipIndex equipIndex;
    float fZAngle;
    float fXAngle;
    float fYAngle;
    TESObjectREFR* pWorldSpace;
    TESObjectCELL* pParentCell;
    MagicItem* pSpell;
    void* pTargetRef;
    AlchemyItem* pIgnoreRef;
    float fPower;
    float fScale;
    uint32_t uiCastingSource;
    uint32_t uiAreaOfEffect;
    void* pEnchantItem;
    void* pPoison;

    ProjectileLaunchData();
};


struct CreatureTemplate {
    uint64_t templateKey;
    void* debrisSource;
    uint8_t templateData[0x0c];
    uint32_t projectileFormID;
};

struct DebrisSpawn {
    TESObjectCELL* cell;
    void* debrisSource;
    NiPoint3 position;
    NiPoint3 velocity;
};

struct DebrisSpawnArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern bool bNVFlexEnable_uValue_str;
extern bool NVFlex_disabled;
extern DebrisSpawnArray NVFlex_creatureEvents;
extern CriticalSectionStandIn NVFlex_spawnCritSec;

void ProjectileLaunchData_ctor_TESDataHandler(ProjectileLaunchData* launchData);
CreatureTemplate* NVFlex_GetCreatureTemplate(const char* className);
BGSProjectile* TESObjectWEAP_GetProjectile(TESObjectWEAP* weapon, TESAmmo* ammo, TBO_InstanceData* instanceData);
const char* Actor_GetClassFullName(Actor* actor);
TESAmmo* Actor_GetCurrentAmmo(Actor* actor, BGSEquipIndex equipIndex);
bool Projectile_SetOriginAndDirection(ProjectileLaunchData& launchData);
void BGSObjectInstance_operator_assign(BGSObjectInstance* target, const BGSObjectInstance& source);

inline ProjectileLaunchData::ProjectileLaunchData()
{
    ProjectileLaunchData_ctor_TESDataHandler(this);
}

void NVFlex_SpawnDebrisFromCreature(const BGSObjectInstance& weapon, Actor& actor, BGSEquipIndex equipIndex)
{
    if (!bNVFlexEnable_uValue_str || NVFlex_disabled)
        return;
    CreatureTemplate* pTemplate = NVFlex_GetCreatureTemplate(Actor_GetClassFullName(&actor));
    if (!pTemplate)
        return;
    TESAmmo* pAmmo = Actor_GetCurrentAmmo(&actor, equipIndex);
    BGSProjectile* pProjectile = TESObjectWEAP_GetProjectile(weapon.object, pAmmo, weapon.instanceData);
    if (pTemplate->projectileFormID && pProjectile->formID != pTemplate->projectileFormID)
        return;

    ProjectileLaunchData launchData;
    launchData.pProjectileBase = pProjectile;
    launchData.pShooter = &actor;
    launchData.pShooterCombatController = actor.pCombatController;
    BGSObjectInstance_operator_assign(&launchData.fromWeapon, weapon);
    launchData.pFromAmmo = pAmmo;
    launchData.equipIndex = equipIndex;
    launchData.pParentCell = actor.pParentCell;
    launchData.pIgnoreRef = 0;
    if (Projectile_SetOriginAndDirection(launchData)) {
        const float fPitch = -launchData.fXAngle;
        const float fSpeed = pProjectile->speed;
        const float fHorizontal = cosf(fPitch) * fSpeed;
        const NiPoint3 kVelocity(sinf(launchData.fZAngle) * fHorizontal, cosf(launchData.fZAngle) * fHorizontal, sinf(fPitch) * fSpeed);
        DebrisSpawn e = { launchData.pParentCell, pTemplate->debrisSource, launchData.origin, kVelocity };
        EnterCriticalSection(&NVFlex_spawnCritSec);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&NVFlex_creatureEvents.allocator);
        const uint32_t uiIndex = NVFlex_creatureEvents.base.AddUninitialized(functor, NVFlex_creatureEvents.allocator.capacity, sizeof(DebrisSpawn));
        if (uiIndex != 0xffffffff) {
            DebrisSpawn* pSlot = static_cast<DebrisSpawn*>(NVFlex_creatureEvents.allocator.data) + uiIndex;
            if (pSlot)
                new (pSlot) DebrisSpawn(e);
        }
        LeaveCriticalSection(&NVFlex_spawnCritSec);
    }
}
}   // namespace ns_NVFlex_SpawnDebrisFromCreature

// @f4 0x140268950  shared/nvflex/nvflex.cpp:760
namespace ns_NVFlex_SpawnExplosion {


// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

extern bool bNVFlexEnable_uValue_str;
extern bool NVFlex_disabled;
extern unsigned char NVFlex_spawnCritSec[];
extern const char str_Non_Weapon[]; // "Non Weapon"
extern const char str_Power_Armor[]; // "Power Armor"
extern "C" __declspec(dllimport) void* __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void* __stdcall LeaveCriticalSection(void*);

class TESForm {
public:
    virtual ~TESForm();
    char formFields[0xc];
    unsigned formID;
};

class TESFullName {
public:
    const char* GetFullName() const throw() {
        struct Methods {
            void* baseMethods[8];
            const char* (*getFullName)(const TESFullName*);
        };
        const char* name = (*reinterpret_cast<Methods* const*>(this))->getFullName(this);
        return name;
    }
    void* vtable;
};

class TESObjectWEAP {
public:
    char weaponFields[0x68];
    TESFullName fullName;
};

class BGSExplosion : public TESForm {
public:
    char explosionFields[0x11c - sizeof(TESForm)];
    float force;
};

class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    volatile long refCount;
};

template <class T>
class BGSObjectInstanceT {
public:
    T* object;
    TBO_InstanceData* instanceData;
    ~BGSObjectInstanceT() throw() {
        TBO_InstanceData* p = instanceData;
        if (p && !_InterlockedDecrement(&p->refCount))
            delete p;
    }
};

namespace NVFlex {
// A queued explosion.
class SpawnExplosionEvent {
public:
    SpawnExplosionEvent() {}
    __forceinline SpawnExplosionEvent(const SpawnExplosionEvent& o)
        : cell(o.cell), name(o.name), position(o.position), radius(o.radius), force(o.force), bias(o.bias),
          lifetime(o.lifetime) {}

    TESObjectCELL* cell;
    const char* name;
    NiPoint3 position;
    float radius;
    float force;
    float bias;
    float lifetime;
};

struct ExplosionArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
}

extern NVFlex::ExplosionArray NVFlex_explosionEvents;

namespace NVFlex {
// src: PC_PDB_2019 0x140268950
void SpawnExplosion(TESObjectCELL* cell, BGSExplosion* expBase, BGSObjectInstanceT<TESObjectWEAP> weapInst, const NiPoint3& position, float radius, float bias, float lifetime)
{
    if (!bNVFlexEnable_uValue_str || NVFlex_disabled)
        return;
    float force = expBase->force;
    if (!(force > 0.0f))
        return;
    {
        {
            const char* name;
            if (weapInst.object)
                name = weapInst.object->fullName.GetFullName();
            else if (expBase->formID == 0x49193 || expBase->formID == 0x84284)
                name = str_Power_Armor;
            else
                name = str_Non_Weapon;
            SpawnExplosionEvent e;
            e.cell = cell;
            e.name = name;
            e.position = position;
            e.radius = radius;
            e.force = force;
            e.bias = bias;
            e.lifetime = lifetime;
            EnterCriticalSection(NVFlex_spawnCritSec);
            uint32_t capacity = NVFlex_explosionEvents.allocator.capacity;
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &NVFlex_explosionEvents.allocator;
            uint32_t index = NVFlex_explosionEvents.base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(SpawnExplosionEvent));
            if (index != 0xffffffff)
                new (static_cast<SpawnExplosionEvent*>(NVFlex_explosionEvents.allocator.data) + index) SpawnExplosionEvent(e);
            LeaveCriticalSection(NVFlex_spawnCritSec);
        }
    }
}
}
}   // namespace ns_NVFlex_SpawnExplosion

// @f4 0x140268d50  shared/nvflex/nvflex.cpp:356
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_NVFlex_ProcessDebrisEvents {
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

class TESObjectCELL;
class hknpBSWorld;

namespace NVFlex {
struct DebrisTemplate {
  const char *path;
  void *asset;
  float scale, frequency, normalVelocity, randomVelocity, lifetime;
};
struct SpawnDebrisEvent {
  TESObjectCELL *cell;
  float force, decalSize;
  const char *nifName;
  BSFixedString matName;
  const char *collideeName;
  NiPoint3 hitLoc, n;
};
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

extern const hknpBSWorld *getHavokWorld();
// The lock and unlock calls have distinct targets and pass the world as the receiver.
extern void hknpBSWorld_markForRead(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *);
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *);
struct WorldLock {
  const hknpBSWorld *world;
  enum Mode { Read, Write, None } mode;
  WorldLock(const hknpBSWorld *w) : world(w), mode(Read) {
    if (!bhkAutoWorldMark_UseEmptyMarks)
      hknpBSWorld_markForRead(w);
    else {
      world = 0;
      mode = None;
    }
  }
  ~WorldLock() {
    if (world) {
      if (mode == Read)
        hknpBSWorld_unmarkForRead(world);
      else
        hknpBSWorld_unmarkForWrite(world);
    }
  }
};

class Simulation {
public:
  void beginAddDebris(TESObjectCELL *cell);
  bool addRigid(TESObjectCELL *cell, const NiPoint3 &pos, const NiPoint3 &vel,
                const NiPoint3 &n, DebrisTemplate *debris);
  void endAddDebris(TESObjectCELL *cell);
};
extern Simulation **NVFlex_sims;
extern DebrisTemplate *GetDebris(const char *nifName, const BSFixedString &matName,
                                  const char *collideeName, float decalSize);
extern NiPoint3 NiPoint3Neg10To10(const NiPoint3 &offset);
extern void ValidateSpawnLocation(const hknpBSWorld *apWorld, NiPoint3 origin,
                                  NiPoint3 &pos, NiPoint3 &n);
extern NiPoint3 NiPoint3Neg1To1(const NiPoint3 &base, float offset);

template <class T> struct BSTArrayIterator {
  BSTArrayIterator(T *p) : m_ptr(p) {}
  BSTArrayIterator &operator++() {
    ++m_ptr;
    return *this;
  }
  bool operator!=(const BSTArrayIterator &other) const {
    return m_ptr != other.m_ptr;
  }
  T &operator*() const { return *m_ptr; }

  T *m_ptr;
};

typedef BSTArray<SpawnDebrisEvent, BSTArrayHeapAllocator> SpawnDebrisEvents;
extern SpawnDebrisEvents NVFlex_debrisEvents;

static inline BSTArrayIterator<SpawnDebrisEvent> begin(SpawnDebrisEvents &events) {
  return events.size == 0 ? 0 : static_cast<SpawnDebrisEvent *>(events.data);
}
static inline BSTArrayIterator<SpawnDebrisEvent> end(SpawnDebrisEvents &events) {
  return events.size == 0 ? 0 : static_cast<SpawnDebrisEvent *>(events.data) + events.size;
}

extern const char str_NVFlex_ProcessDebrisEvents[];
namespace timer {
class CPU;
}
template <class Clock> class Timer {
public:
  Timer(const char *);
  ~Timer();
  const char *name;
  double enterTime;
  bool myTimerOff;
};

// src: PC_PDB_2019 0x140268d50
void ProcessDebrisEvents() {
  Timer<timer::CPU> t(str_NVFlex_ProcessDebrisEvents);
  bool validate = false;
  const hknpBSWorld *world = getHavokWorld();
  if (world) {
    WorldLock lock(world);
    validate = true;
  }
  // Reuse one slot for the event copy and release its material name after each batch.
  std::aligned_storage<sizeof(SpawnDebrisEvent),
                       std::alignment_of<SpawnDebrisEvent>::value>::type storage;
  for (const auto &source : NVFlex_debrisEvents) {
    SpawnDebrisEvent &event = *new (&storage) SpawnDebrisEvent(source);
    const NiPoint3 offset = event.n * 20.0f;
    float z = offset.z;
    z += event.hitLoc.z;
    NiPoint3 loc(event.hitLoc.x + offset.x, event.hitLoc.y + offset.y, z);
    int count = int(event.force) > 1 ? int(event.force) : 1;
    (*NVFlex_sims)->beginAddDebris(event.cell);
    for (int i = 0; i < count; ++i) {
      DebrisTemplate *debris = GetDebris(
          event.nifName, event.matName, event.collideeName, event.decalSize);
      if (debris) {
        NiPoint3 pos = NiPoint3Neg10To10(loc);
        NiPoint3 n = event.n;
        if (validate)
          ValidateSpawnLocation(world, event.hitLoc, pos, n);
        NiPoint3 vel = NiPoint3Neg1To1(n * debris->normalVelocity, debris->randomVelocity);
        if (!(*NVFlex_sims)->addRigid(event.cell, pos, vel, n, debris))
          break;
      }
    }
    (*NVFlex_sims)->endAddDebris(event.cell);
    event.~SpawnDebrisEvent();
  }
  SpawnDebrisEvent *events = static_cast<SpawnDebrisEvent *>(NVFlex_debrisEvents.data);
  if (events) {
    unsigned count = NVFlex_debrisEvents.size;
    for (unsigned i = 0; i < count; ++i)
      events[i].~SpawnDebrisEvent();
    NVFlex_debrisEvents.size = 0;
  }
}
} // namespace NVFlex
}   // namespace ns_NVFlex_ProcessDebrisEvents
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1402692f0  shared/nvflex/nvflex.cpp:435
namespace ns_NVFlex_ProcessCreatureEvents {
extern struct CreatureTemplate *NVFlex_GetCreatureTemplate(char const *creatureName);
extern int BSRandom_Int_2(int aMin, int aMax);
extern void NVFlex_Simulation_beginAddDebris(void *self, class TESObjectCELL *cell);
extern struct DebrisTemplate *NVFlex_GetDebrisFromType(int type);
extern class NiPoint3 NVFlex_NiPoint3Neg10To10(class NiPoint3 const &offset);
extern float BSRandom_Float(float aMin, float aMax);
extern class NiPoint3 NVFlex_NiPoint3Neg1To1(class NiPoint3 const &base, float offset);
extern bool NVFlex_Simulation_addRigid(void *self, class TESObjectCELL *cell,
                          class NiPoint3 const &pos, class NiPoint3 const &vel,
                          class NiPoint3 const &__formal, void *debris);
extern void NVFlex_Simulation_endAddDebris(void *self, class TESObjectCELL *cell);
struct CreatureTemplate {
  float minSpeed, maxSpeed, spreadMin, spreadMax;
  int minCount, maxCount, type;
};
struct DebrisTemplate {
  char properties[28];
  float spread;
};
struct CreatureEvent {
  TESObjectCELL *cell;
  const char *name;
  NiPoint3 pos, vel;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  typedef BSTArrayIterator<T> iterator;
  iterator begin() { return iterator(size == 0 ? 0 : static_cast<T *>(data)); }
  iterator end() {
    return iterator(size == 0 ? 0 : static_cast<T *>(data) + size);
  }
};
extern BSTArray<CreatureEvent> NVFlex_creatureEvents;
extern void **NVFlex_sims;
namespace NVFlex {
namespace timer {
class CPU;
}
template <class Clock> class Timer {
public:
  Timer(const char *) throw();
  ~Timer() throw();
  char state[24];
};
// src: PC_PDB_2019 0x1402692f0
void ProcessCreatureEvents() {
  Timer<timer::CPU> t("NVFlex::ProcessCreatureEvents");
  for (auto event : NVFlex_creatureEvents) {
    CreatureTemplate *creature = NVFlex_GetCreatureTemplate(event.name);
    if (!creature)
      return;
    NiPoint3 origin = event.pos;
    int count = BSRandom_Int_2(creature->minCount, creature->maxCount);
    NVFlex_Simulation_beginAddDebris(*NVFlex_sims, event.cell);
    for (int i = 0; i < count; ++i) {
      DebrisTemplate *debris = NVFlex_GetDebrisFromType(creature->type);
      if (debris) {
        NiPoint3 pos = NVFlex_NiPoint3Neg10To10(origin);
        NiPoint3 vel = NVFlex_NiPoint3Neg1To1(
            event.vel * BSRandom_Float(creature->minSpeed, creature->maxSpeed),
            debris->spread);
        if (!NVFlex_Simulation_addRigid(*NVFlex_sims, event.cell, pos, vel, vel, debris))
          break;
      }
    }
    NVFlex_Simulation_endAddDebris(*NVFlex_sims, event.cell);
  }
  if (NVFlex_creatureEvents.data)
    NVFlex_creatureEvents.size = 0;
}
} // namespace NVFlex
}   // namespace ns_NVFlex_ProcessCreatureEvents

// @f4 0x1429bd910  shared/nvflex/nvflex.cpp:156
namespace ns_init_bNVFlexEnable {
// src: PC_PDB_2019 0x1429bd910: bNVFlexEnable. One definition, two functions: its dynamic initializer 0x1429bd910 and its atexit
// destructor 0x142b60e80.
SettingT<INIPrefSettingCollection> bNVFlexEnable("bNVFlexEnable:NVFlex", false);
}   // namespace ns_init_bNVFlexEnable

// @f4 0x142b60e80
// src: PC_PDB_2019 0x1429bd910: bNVFlexEnable. One definition, two functions: its dynamic initializer 0x1429bd910 and its atexit
// destructor 0x142b60e80.
SettingT<INIPrefSettingCollection> bNVFlexEnable("bNVFlexEnable:NVFlex", false);
