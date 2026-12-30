// Functions of game/ai/HighActorCuller in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "types/BSMultiBoundNode.h"
#include "types/BSMultiBound.h"
#include "types/BSMultiBoundSphere.h"
#include "types/NiCamera.h"
#include "enums/PROCESS_TYPE.h"

// @f4 0x140e92af0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HighActorCuller_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool HighActorCuller_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_HighActorCuller_lambda_3917b636_operator_call

// @f4 0x140e92b40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HighActorCuller_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool HighActorCuller_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_HighActorCuller_lambda_4b841932_operator_call

// @f4 0x140e92b90  game/ai/HighActorCuller.cpp:32
namespace ns_HighActorCuller_ctor {
extern "C" void* HighActorCuller_vftable;
extern "C" void* BSFadeNodeCuller_vftable;
extern "C" void NiCullingProcess_ctor(void* self, uint32_t value);

struct HighActorCuller {
    void* vtable;
    uint32_t eType;
    uint32_t pad0c;
    void* vtable10;
    uint8_t unk18[0x118];
    BSMultiBoundNode* spMBNode_m_pObject;
    BSMultiBound* spMB_m_pObject;
    BSMultiBoundSphere* spMBSphere_m_pObject;
};

extern "C" HighActorCuller* HighActorCuller_ctor(HighActorCuller* self)
{
    self->vtable = &HighActorCuller_vftable;
    self->eType = PROCESS_TYPE_HIGH;
    NiCullingProcess_ctor(&self->vtable10, 0);
    self->vtable10 = &BSFadeNodeCuller_vftable;
    self->spMBNode_m_pObject = nullptr;
    self->spMB_m_pObject = nullptr;
    self->spMBSphere_m_pObject = nullptr;
    return self;
}
}   // namespace ns_HighActorCuller_ctor

// @f4 0x140e92f70  game/ai/HighActorCuller.cpp:73
namespace ns_HighActorCuller_Operate {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
struct NiBound {
  NiPoint3 center;
  union {
    float radius;
    int iRadius;
  };
};
class BSFadeNode;
class NiAVObject {
public:
  struct Methods {
    void *objectMethods[6];
    BSFadeNode *(*IsFadeNode)(NiAVObject *);
  } *methods;
  char sceneState[168];
  NiBound m_kWorldBound;
  char objectState[72];
  unsigned __int64 m_uFlags;
  bool HasFlag(unsigned bit) const { return (m_uFlags >> bit) & 1; }
};
class BSFadeNode : public NiAVObject {
public:
  char nodeState[144];
  float fCurrentFade;
};
class BSMultiBoundSphere {
public:
  struct Methods {
    void *multiboundMethods[48];
    void (*SetCenter)(BSMultiBoundSphere *, const NiPoint3 &);
  } *methods;
  char shapeState[16];
  NiPoint3 Center;
  float Radius;
};
class NiCamera {
public:
  char cameraState[160];
  NiPoint3 worldTranslate;
};
class NiCullingProcess {
public:
  struct Methods {
    void *cullMethods[25];
    void (*Process)(NiCullingProcess *, NiAVObject *);
  } *methods;
  char processState[16];
  const NiCamera *m_pkCamera;
};
class BSFadeNodeCuller : public NiCullingProcess {
  char cullerState[256];
};
class TESObjectREFR {};
class Actor : public TESObjectREFR {
public:
  char actorState[0x484];
  unsigned nVisFlags : 4;
};
extern NiAVObject *TESObjectREFR_Get3D(const TESObjectREFR *);
extern bool BSShaderUtil_GetMultiBoundVisibleAgainstActiveOccluders_BSMultiBound(const NiPoint3 &, NiCullingProcess &, BSMultiBound *);
class HighActorCuller {
  char operatorState[8];
  BSFadeNodeCuller Culler;
  class BSMultiBoundNode *spMBNode;
  BSMultiBound *spMB;
  BSMultiBoundSphere *spMBSphere;

public:
  virtual void Operate(Actor *apMob);
};

// src: PC_PDB_2019 0x140e92f70
void HighActorCuller::Operate(Actor *apMob) {
  NiAVObject *obj = TESObjectREFR_Get3D(apMob);
  unsigned flags = 0;
  if (obj) {
    BSFadeNode *fade;
    if (obj->HasFlag(14) && (fade = obj->methods->IsFadeNode(obj)) != 0) {
      flags = 2;
      Culler.methods->Process(&Culler, obj);
      if (!(fade->fCurrentFade < 0.00001f))
        flags |= 4;
      if (!fade->HasFlag(39) && (flags & 4)) {
        flags |= 1;
        NiBound kbound = fade->m_kWorldBound;
        spMBSphere->methods->SetCenter(spMBSphere, kbound.center);
        const NiCamera *camera = Culler.m_pkCamera;
        BSMultiBound *bound = spMB;
        spMBSphere->Radius = kbound.radius;
        if (!BSShaderUtil_GetMultiBoundVisibleAgainstActiveOccluders_BSMultiBound(camera->worldTranslate, Culler, bound)) {
          if (!fade->HasFlag(11))
            fade->m_uFlags |= 1ULL << 39;
          flags &= ~2u;
        }
      }
    } else
      obj->m_uFlags |= 1ULL << 39;
  }
  apMob->nVisFlags = flags;
}
}   // namespace ns_HighActorCuller_Operate

// @f4 0x140e93100  game/ai/HighActorCuller.cpp:137
namespace ns_HighActorCuller_Run {
extern "C" void HighActorCuller_Init(void* self);
extern "C" void NiCullingProcess_SetFrustum(void* self, void* other);
extern "C" void ProcessLists_IterateMobs(void* self, void* obj);
extern "C" void BSReadWriteLock_LockForRead(void* self);
extern "C" void BSTScatterTableBase_ForEachImpl_lambda_264b3742(void* self, void** out);
extern "C" void BSReadWriteLock_UnlockRead(void* self);
extern "C" void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern "C" void* pLoadedReferenceCollection;

struct HighActorCuller {
    uint8_t unk00[0x10];
    uint8_t unk10[0x18];
    void* Culler_m_pkCamera;
    uint8_t unk30[0x110];
    BSMultiBoundSphere* spMBSphere;
};

extern "C" void HighActorCuller_Run(HighActorCuller* self, uint8_t* apCamera)
{
    if (self->spMBSphere == nullptr) {
        HighActorCuller_Init(self);
    } else {
        self->Culler_m_pkCamera = apCamera;
        NiCullingProcess_SetFrustum(&self->unk10, apCamera + 0x160);
    }
    ProcessLists_IterateMobs(BSTSingletonSDMBase_pinstanceS_ProcessLists, self);
    void* obj = self;
    uint8_t* rbx = reinterpret_cast<uint8_t*>(pLoadedReferenceCollection) + 0xe0;
    BSReadWriteLock_LockForRead(rbx);
    void* out = &obj;
    BSTScatterTableBase_ForEachImpl_lambda_264b3742(rbx + 0x10, &out);
    if (rbx != nullptr) {
        BSReadWriteLock_UnlockRead(rbx);
    }
}
}   // namespace ns_HighActorCuller_Run

// @f4 0x140e931a0  game/ai/HighActorCuller.cpp:158
extern "C" bool TESObjectREFR_GetEditorDead(void* self);

struct Cls {
    void* unk00;
};

extern "C" int HighActorCuller_lambda_524687b9_operator_call(Cls* self, void* obj)
{
    void* target = nullptr;
    if (*(reinterpret_cast<uint8_t*>(obj) + 0x1a) == 0x41) {
        target = obj;
    }
    if (TESObjectREFR_GetEditorDead(target)) {
        void* v = self->unk00;
        void** vtbl = *reinterpret_cast<void***>(v);
        reinterpret_cast<void(*)(void*, void*)>(vtbl[1])(v, target);
    }
    return 1;
}

// @f4 0x140e93200  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HighActorCuller_lambda_0cd467fd_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool HighActorCuller_lambda_0cd467fd_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_HighActorCuller_lambda_0cd467fd_operator_call

// @f4 0x140e93280  bsmain/BSQueuedResourceCollection.h:216
namespace ns_HighActorCuller_lambda_c3833a5c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool HighActorCuller_lambda_c3833a5c_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_HighActorCuller_lambda_c3833a5c_operator_call

// @f4 0x140e93310  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HighActorCuller_lambda_70cb4b05_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool HighActorCuller_lambda_70cb4b05_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_HighActorCuller_lambda_70cb4b05_operator_call

// @f4 0x140e93330  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HighActorCuller_lambda_70cb4b05_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool HighActorCuller_lambda_70cb4b05_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_HighActorCuller_lambda_70cb4b05_helper_func_cdecl

// @f4 0x140e93380  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HighActorCuller_lambda_c8332158_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HighActorCuller_lambda_c8332158_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_HighActorCuller_lambda_c8332158_operator_call

// @f4 0x140e933d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_HighActorCuller_lambda_c8332158_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool HighActorCuller_lambda_c8332158_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_HighActorCuller_lambda_c8332158_helper_func_cdecl

// @f4 0x140e93630  shared/tesforms/world/BGSLoadedReferenceCollection.h:59
namespace ns_LoadedReferenceMap_ForEachRef_lambda_524687b9 {
class LockedKeyCollection;
class KeyTable;

void BSReadWriteLock_LockForRead(BSSpinLock* lock);
void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
void BSTScatterTableBase_ForEachImpl_lambda_264b3742(KeyTable* table, const uintptr_t* key);

// src: reasoned name from protecting the key-table operation with a read lock.
void AccessLockedKeyTable(LockedKeyCollection* collection, uintptr_t arFunctor)
{
    BSSpinLock* lock = reinterpret_cast<BSSpinLock*>(collection);
    BSReadWriteLock_LockForRead(lock);

    const uintptr_t requestedKey = arFunctor;
    KeyTable* table = reinterpret_cast<KeyTable*>(reinterpret_cast<unsigned char*>(collection) + 0x10);
    BSTScatterTableBase_ForEachImpl_lambda_264b3742(table, &requestedKey);

    if (lock) {
        BSReadWriteLock_UnlockRead(lock);
    }
}
}   // namespace ns_LoadedReferenceMap_ForEachRef_lambda_524687b9

// @f4 0x140e936a0  gamebryo/corelibs/nimain/nismartpointer.h:155
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSMultiBoundSphere_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}

// @f4 0x140e93710
namespace ns_HighActorCuller_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class HighActorCuller;

void HighActorCuller_dtor(HighActorCuller* object);  // HighActorCuller's destructor

// src: RTTI (slot 0 of HighActorCuller's vtable, .?AVHighActorCuller@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(HighActorCuller* object, unsigned int flags)
{
    HighActorCuller_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_HighActorCuller_scalar_deleting_dtor

// @f4 0x142aa9680  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HighActorCuller {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HighActorCuller();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HighActorCuller() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HighActorCuller);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_HighActorCuller

// @f4 0x142aa96b0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_HighActorCuller()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142aa96c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HighActorCuller {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HighActorCuller();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HighActorCuller()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HighActorCuller);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HighActorCuller

// @f4 0x142aa96d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HighActorCuller {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HighActorCuller();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HighActorCuller()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HighActorCuller);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HighActorCuller

// @f4 0x142aa96e0  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HighActorCuller();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HighActorCuller()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HighActorCuller);
}

// @f4 0x142aa96f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HighActorCuller {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HighActorCuller();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HighActorCuller()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HighActorCuller);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HighActorCuller

// @f4 0x142aa9700  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HighActorCuller {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HighActorCuller();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HighActorCuller()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HighActorCuller);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HighActorCuller

// @f4 0x142aa9710  bscore/bscoremath.h:47
namespace ns_init_DEG_15_HighActorCuller {
extern float DEG_1_HighActorCuller;
extern float real_41700000;
extern float DEG_15_HighActorCuller;

void init_DEG_15_HighActorCuller()
{
	DEG_15_HighActorCuller = real_41700000 * DEG_1_HighActorCuller;
}
}   // namespace ns_init_DEG_15_HighActorCuller

// @f4 0x142aa9730  bscore/bscoremath.h:44
namespace ns_init_DEG_1_HighActorCuller {
extern float DEG_TO_RAD_HighActorCuller;
extern float DEG_1_HighActorCuller;

void init_DEG_1_HighActorCuller()
{
    DEG_1_HighActorCuller = DEG_TO_RAD_HighActorCuller;
}
}   // namespace ns_init_DEG_1_HighActorCuller

// @f4 0x142aa9750  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_HighActorCuller[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_HighActorCuller()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_HighActorCuller, 0);
}

// @f4 0x142aa9760  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_HighActorCuller {
extern float fHk2BSScaleSC_HighActorCuller;
extern float fBS2HkScaleSC_HighActorCuller;

float init_bhkConvert_fBS2HkScaleSC_HighActorCuller()
{
    fBS2HkScaleSC_HighActorCuller = 1.0f / fHk2BSScaleSC_HighActorCuller;
    return 1.0f / fHk2BSScaleSC_HighActorCuller;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_HighActorCuller

// @f4 0x142aa9780  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HighActorCuller {
extern float DEG_15_HighActorCuller;
extern float fMaxAngleToConsiderForwardC_HighActorCuller;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_HighActorCuller()
{
    fMaxAngleToConsiderForwardC_HighActorCuller = DEG_15_HighActorCuller;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_HighActorCuller

// @f4 0x142aa97a0  bspathfinding/MovementDefines.h:205
extern float DEG_1_HighActorCuller;
extern float fSmallAngleS_HighActorCuller;

void init_Movement_Constants_fSmallAngleS_HighActorCuller()
{
    fSmallAngleS_HighActorCuller = DEG_1_HighActorCuller;
}

// @f4 0x142aa97c0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HighActorCuller {
extern float DEG_1_HighActorCuller;
extern float fSmallAngleSpeedS_HighActorCuller;

void init_Movement_Constants_fSmallAngleSpeedS_HighActorCuller()
{
    fSmallAngleSpeedS_HighActorCuller = DEG_1_HighActorCuller;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_HighActorCuller

// @f4 0x142aa97e0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_HighActorCuller {
extern float fBS2HkScaleSC_HighActorCuller;
extern float vBS2HkScaleSC_HighActorCuller;
extern float vBS2HkScaleSC_m128_f32_1_HighActorCuller;
extern float vBS2HkScaleSC_m128_f32_2_HighActorCuller;

void init_bhkConvert_vBS2HkScaleSC_HighActorCuller()
{
	vBS2HkScaleSC_HighActorCuller = fBS2HkScaleSC_HighActorCuller;
	vBS2HkScaleSC_m128_f32_1_HighActorCuller = fBS2HkScaleSC_HighActorCuller;
	vBS2HkScaleSC_m128_f32_2_HighActorCuller = fBS2HkScaleSC_HighActorCuller;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_HighActorCuller

// @f4 0x142aa9810  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_HighActorCuller {
extern float fHk2BSScaleSC_HighActorCuller;
extern float vHk2BSScaleSC_HighActorCuller;
extern float vHk2BSScaleSC_m128_f32_1_HighActorCuller;
extern float vHk2BSScaleSC_m128_f32_2_HighActorCuller;

void init_bhkConvert_vHk2BSScaleSC_HighActorCuller()
{
	vHk2BSScaleSC_HighActorCuller = fHk2BSScaleSC_HighActorCuller;
	vHk2BSScaleSC_m128_f32_1_HighActorCuller = fHk2BSScaleSC_HighActorCuller;
	vHk2BSScaleSC_m128_f32_2_HighActorCuller = fHk2BSScaleSC_HighActorCuller;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_HighActorCuller

// @f4 0x142be0070
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142be00d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HighActorCuller {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HighActorCuller()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_HighActorCuller

// @f4 0x142be00e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HighActorCuller {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HighActorCuller()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_HighActorCuller

// @f4 0x142be00f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HighActorCuller {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HighActorCuller()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_HighActorCuller

// @f4 0x142be0100
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_HighActorCuller()
{
}

// @f4 0x142be0110
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HighActorCuller {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HighActorCuller()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_HighActorCuller
