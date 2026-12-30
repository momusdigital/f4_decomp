// Functions of shared/ai/BGSProcessContext in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "shared/IAIWorldLocation.h"

// @f4 0x140716ca0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProcessContext_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x140716cc0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSProcessContext_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSProcessContext_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140716d00  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSProcessContext_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140716d10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcessContext_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcessContext_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcessContext_lambda_3917b636_operator_call

// @f4 0x140716d60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcessContext_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcessContext_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcessContext_lambda_4b841932_operator_call

// @f4 0x140716db0  shared/ai/BGSProcessContext.cpp:59
namespace ns_BGSVisitProceduresProcess_Visit {
struct ActorPackage
{
    char pad00[0x24];
    uint32_t iModifiedPackageFlag;             // 0x24

    bool IsActive() const { return (uint8_t)(iModifiedPackageFlag >> 3) & 1; }
};

struct BGSProcessParams
{
    char pad00[0x18];
    ActorPackage* info;       // 0x18
    char pad20[0x33 - 0x20];
    uint8_t stop;               // 0x33
};

struct BGSProcessContext
{
    BGSProcessParams* rParams;       // 0x00
};

class IProcedure
{
public:
    virtual void v00();
    virtual void Copy();
    virtual void Compare();
    virtual void Save();
    virtual void Load();
    virtual void InitItem();
    virtual void Validate();
    virtual void ValidateExecState();
    virtual void CreateExecState();
    virtual void InitExecState();
    virtual void InitActorLocation();
    virtual void InitActorAnimPose();
    virtual void Visit(BGSProcessContext* item);   // slot 12
};

class BGSVisitProceduresProcess
{
public:
    virtual void v00();
    virtual void BGSVisitProceduresProcess_Visit(IProcedure* visitor, BGSProcessContext& item);   // slot 1

    bool active;                // 0x08
};

void BGSVisitProceduresProcess::BGSVisitProceduresProcess_Visit(IProcedure* apProcedure, BGSProcessContext& arContext)
{
    if (arContext.rParams->info->IsActive())
        active = true;
    apProcedure->Visit(&arContext);
    if (arContext.rParams->stop)
        active = false;
}
}   // namespace ns_BGSVisitProceduresProcess_Visit

// @f4 0x140716e10  shared/ai/BGSProcessContext.cpp:78
namespace ns_BGSVisitProceduresInitActorLocation_dtor {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef void (*StoredCallback2)(uint64_t, uint64_t);
extern uint8_t IVisitProcedures_vftable[];
extern uint8_t BGSVisitProceduresInitActorLocation_vftable[];
uint64_t BSTSingletonImplicit_QInstance_IAIWorldLocation();
uint64_t BSTFactoryManager_GetFactory_IAIWorldLocation(uint64_t, uint64_t);

void BGSVisitProceduresInitActorLocation_dtor(uint64_t *self)

{
  int64_t *value1;
  uint64_t value2;
  uint64_t iAIWorldLocation;
  int64_t *iAIWorldLocation2;

  value1 = (int64_t *)self[1];
  *self = (uint64_t)BGSVisitProceduresInitActorLocation_vftable;
  if (value1 != (int64_t *)0x0) {
    value2 = (*reinterpret_cast<const StoredCallback1*>((*value1 + 0xb8)))((uint64_t)(value1));
    iAIWorldLocation = BSTSingletonImplicit_QInstance_IAIWorldLocation();
    iAIWorldLocation2 = (int64_t *)BSTFactoryManager_GetFactory_IAIWorldLocation((uint64_t)(iAIWorldLocation),(uint64_t)(value2));
    if (iAIWorldLocation2 != (int64_t *)0x0) {
      (*reinterpret_cast<const StoredCallback2*>((*iAIWorldLocation2 + 0x10)))((uint64_t)(iAIWorldLocation2), (uint64_t)(value1));
    }
  }
  self[1] = 0;
  *self = (uint64_t)IVisitProcedures_vftable;
  return;
}
}   // namespace ns_BGSVisitProceduresInitActorLocation_dtor

// @f4 0x140716e90  shared/ai/BGSProcessContext.cpp:121
namespace ns_BGSVisitProceduresInitActorLocation_Visit {
struct Ctx {
    char pad[0x32];
    uint8_t flag;
};

struct BGSVisitProceduresInitActorLocation;

struct IProcedure {
    virtual void v0();
    virtual void Copy();
    virtual void Compare();
    virtual void Save();
    virtual void Load();
    virtual void InitItem();
    virtual void Validate();
    virtual void ValidateExecState();
    virtual void CreateExecState();
    virtual void InitExecState();
    virtual void Process(Ctx** ctx, BGSVisitProceduresInitActorLocation* visitor);
};

struct BGSVisitProceduresInitActorLocation {
    virtual void v0();
    virtual void BGSVisitProceduresInitActorLocation_Visit(IProcedure* target, Ctx** ctx);
    char pad[0x21 - 0x8];
    uint8_t bLocationFound;
};

void BGSVisitProceduresInitActorLocation::BGSVisitProceduresInitActorLocation_Visit(IProcedure* apProcedure, Ctx** arContext) {
    if (!bLocationFound) {
        apProcedure->Process(arContext, this);
        if (bLocationFound)
            (*arContext)->flag = 0;
    }
}
}   // namespace ns_BGSVisitProceduresInitActorLocation_Visit

// @f4 0x140716ee0  shared/ai/BGSProcessContext.cpp:86
namespace ns_BGSVisitProceduresInitActorLocation_SetInitialLocation {
class BGSVisitProceduresInitActorLocation;
struct Owner;
void * ScatterTableFindValue(Owner *, unsigned __int64 const &);
class BGSVisitProceduresInitActorLocation {
public:
    void SetInitialLocation(IAIWorldLocation const * apLoc);
};

uint8_t * BSTSingletonImplicit_QInstance_IAIWorldLocation();

// src: PC_PDB_2019 0x140716ee0
void BGSVisitProceduresInitActorLocation::SetInitialLocation(IAIWorldLocation const * apLoc)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apLoc;
    int64_t *v1;
    uint64_t *p_Var2;
    int64_t *v4;
    uint64_t v5;

    if (a1 != (uint8_t *)0x0) {
        v1 = *(int64_t **)(self + 8);
        if (v1 != (int64_t *)0x0) {
            p_Var2 = (uint64_t *)(*(uint64_t (**)(int64_t *))(*v1 + 0xb8))(v1);
            v4 = (int64_t *)(((uint8_t *)(ScatterTableFindValue((Owner *)((uint8_t *)(BSTSingletonImplicit_QInstance_IAIWorldLocation())), *(unsigned __int64 const *)(p_Var2)))));
            if (v4 != (int64_t *)0x0) {
                (*(void (**)(int64_t *, int64_t *))(*v4 + 0x10))(v4,v1);
            }
        }
        v5 = (*(uint64_t (**)(uint8_t *))(*(int64_t *)a1 + 8))(a1);
        self[0x21] = (uint8_t)0x1;
        *(uint64_t *)(self + 8) = v5;
    }
    return;
}
}   // namespace ns_BGSVisitProceduresInitActorLocation_SetInitialLocation

// @f4 0x140716f70  shared/ai/BGSProcessContext.cpp:99
struct Record
{
    unsigned __int64 field00, field08;
    void* object;
    unsigned __int64 field18;
    unsigned char field20;
    unsigned char assigned;
};

// src: reasoned - stores a nonnull object pointer and marks the record as assigned.
void AssignNonnullObject(Record* record, void* object)
{
    if (object)
    {
        record->object = object;
        record->assigned = 1;
    }
}

// @f4 0x140716f90  shared/ai/BGSProcessContext.cpp:109
namespace ns_BGSVisitProceduresInitActorLocation_SetInitialRef {
struct HandleTarget {
    uint64_t pad00;
    uint32_t refFlags;
};

struct HandleEntry {
    uint32_t flags;
    uint32_t pad04;
    HandleTarget* obj;
};

extern "C" HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

struct BGSVisitProceduresInitActorLocation {
    uint8_t pad00[0x18];
    uint32_t hInitialRef;
    uint8_t pad1c[5];
    uint8_t bLocationFound;
};

static __forceinline bool IsValidHandle(uint32_t h) {
    uint32_t idx = h & 0x1fffff;
    HandleEntry& e = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[idx];
    if (!(e.flags & (1u << 26))) {
        return false;
    }
    if (((e.flags ^ h) & 0x3e00000) != 0) {
        return false;
    }
    return (e.obj->refFlags >> 11) == idx;
}

extern "C" void BGSVisitProceduresInitActorLocation_SetInitialRef(BGSVisitProceduresInitActorLocation* self, const uint32_t* ahRef) {
    uint32_t h = *ahRef;
    if (IsValidHandle(h)) {
        self->hInitialRef = h;
        self->bLocationFound = 1;
    }
}
}   // namespace ns_BGSVisitProceduresInitActorLocation_SetInitialRef

// @f4 0x140716ff0  shared/ai/BGSProcessContext.cpp:140
class Arg1;

class Arg1
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11(unsigned __int64);
};

void BGSVisitProceduresInitActorAnimPose_Visit(void*, Arg1* apArg1, unsigned __int64 auiArg2)
{
	apArg1->V11(auiArg2);
}

// @f4 0x140717010  shared/ai/BGSProcessContext.cpp:162
namespace ns_BGSVisitProceduresCheckGuardWarnTarget_ctor {
struct BGSVisitProceduresCheckGuardWarnTarget;

struct BGSVisitProceduresCheckGuardWarnTarget
{
	void** pVtable;
	unsigned __int64 rFormList;
	unsigned char bResult;
};

extern void* BGSVisitProceduresCheckGuardWarnTarget_vftable[];

BGSVisitProceduresCheckGuardWarnTarget* BGSVisitProceduresCheckGuardWarnTarget_ctor(BGSVisitProceduresCheckGuardWarnTarget* apThis, unsigned __int64 arList)
{
	apThis->rFormList = arList;
	apThis->bResult = 0;
	apThis->pVtable = BGSVisitProceduresCheckGuardWarnTarget_vftable;
	return apThis;
}
}   // namespace ns_BGSVisitProceduresCheckGuardWarnTarget_ctor

// @f4 0x140717030  shared/ai/BGSProcessContext.cpp:169
namespace ns_BGSVisitProceduresCheckGuardWarnTarget_Visit {
struct BGSVisitProceduresCheckGuardWarnTarget
{
    uint8_t unknown000[8];
    void* rFormList;
    uint8_t bResult;
};

struct IProcedure
{
    virtual void unknown000();
    virtual void Copy();
    virtual void Compare();
    virtual void Save();
    virtual void Load();
    virtual void InitItem();
    virtual void Validate();
    virtual void ValidateExecState();
    virtual void CreateExecState();
    virtual void InitExecState();
    virtual void InitActorLocation();
    virtual void InitActorAnimPose();
    virtual void Process();
    virtual void GetFollowTarget();
    virtual void GetEscortTargets();
    virtual uint8_t CheckGuardWarnTargets(void* context, void* value);
};

void BGSVisitProceduresCheckGuardWarnTarget_Visit(BGSVisitProceduresCheckGuardWarnTarget* object, IProcedure* apProcedure, void* arContext)
{
    if (object->bResult == 0)
        object->bResult = apProcedure->CheckGuardWarnTargets(arContext, object->rFormList);
}
}   // namespace ns_BGSVisitProceduresCheckGuardWarnTarget_Visit

// @f4 0x140717070  shared/ai/BGSProcessContext.cpp:55
struct Actor; // src: PDB 1.10.155
struct TESQuest; // src: PDB 1.10.155
struct BGSPackageDataList; // src: PDB 1.10.155
struct ActorPackage; // src: PDB 1.10.155
struct IVisitProcedures; // src: PDB 1.10.155

enum PROCESS_TYPE // src: PDB 1.10.155
{
};

int __cdecl Actor_GetProcessLevel(Actor *); // src: PDB 1.10.155

struct BGSProcessParams // src: PDB 1.10.155
{
  BGSProcessParams(
    Actor *arProcessingActor,
    ActorPackage *arActorPackage,
    TESQuest *apQuest,
    BGSPackageDataList *aPackageData,
    bool abEvaluateConditions,
    IVisitProcedures *arVisitor,
    float afSeconds,
    bool abPackageDone,
    bool abLoadIntoFurniture);

  Actor *rProcessingActor;          // +0x00
  TESQuest *pQuest;                 // +0x08
  BGSPackageDataList *PackageData;  // +0x10
  ActorPackage *rActorPackage;      // +0x18
  IVisitProcedures *rVisitor;       // +0x20
  float fSeconds;                   // +0x28
  PROCESS_TYPE eProcessLevel;       // +0x2c (4 bytes)
  bool bPackageDone;                // +0x30
  bool bEvaluateConditions;         // +0x31
  bool bContinueProcessing;         // +0x32
  bool bProcedureControlsSpeedAtPathEnd; // +0x33
  bool bLoadIntoFurniture;          // +0x34
};

BGSProcessParams::BGSProcessParams(
    Actor *arProcessingActor,
    ActorPackage *arActorPackage,
    TESQuest *apQuest,
    BGSPackageDataList *aPackageData,
    bool abEvaluateConditions,
    IVisitProcedures *arVisitor,
    float afSeconds,
    bool abPackageDone,
    bool abLoadIntoFurniture)
{
  PackageData = aPackageData;
  rProcessingActor = arProcessingActor;
  fSeconds = afSeconds;
  pQuest = apQuest;
  rActorPackage = arActorPackage;
  rVisitor = arVisitor;
  eProcessLevel = (PROCESS_TYPE)Actor_GetProcessLevel(arProcessingActor);
  bContinueProcessing = 0;
  bProcedureControlsSpeedAtPathEnd = 0;
  bPackageDone = abPackageDone;
  bEvaluateConditions = abEvaluateConditions;
  bLoadIntoFurniture = abLoadIntoFurniture;
}

// @f4 0x1407170e0  shared/ai/BGSProcessContext.cpp:180
struct OwnerState
{
    char reserved[0x30];
    bool dirty;
};

struct StateFlags
{
    OwnerState* owner;
    char reserved08[8];
    bool flagA;
    bool flagB;
    bool notifyOwner;
};

// src: reasoned name (sets both flags; marks the owner dirty when notification is on)
void StateFlags_SetBoth(StateFlags* state)
{
    state->flagA = true;
    state->flagB = true;
    if (state->notifyOwner)
        state->owner->dirty = true;
}

// @f4 0x140717100  shared/ai/BGSProcessContext.cpp:191
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void BGSProcessContext_SetNodeFailed(UnkObject* self) {
    self->unk10 = 1;
}

// @f4 0x140717110  shared/ai/BGSProcessContext.cpp:149
class DispatchInterface_16 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t BGSVisitProceduresGetSandboxExecState_Visit(uint64_t self, uint64_t apProcedure, uint64_t arContext)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_16*>(apProcedure)->Invoke();
    if (static_cast<uint8_t>(callResult1) == 0) {
        return callResult1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arContext + 0x8);
    *reinterpret_cast<uint64_t*>(self + 0x8) = value3;
    return value3;
}

// @f4 0x140717160  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcessContext_lambda_91f793ca_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x1407171e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcessContext_lambda_713c5051_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcessContext_lambda_713c5051_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcessContext_lambda_713c5051_operator_call

// @f4 0x140717270  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcessContext_lambda_3a356778_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcessContext_lambda_3a356778_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcessContext_lambda_3a356778_operator_call

// @f4 0x140717290  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcessContext_lambda_3a356778_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcessContext_lambda_3a356778_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcessContext_lambda_3a356778_helper_func_cdecl

// @f4 0x1407172e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcessContext_lambda_476cef33_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSProcessContext_lambda_476cef33_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BGSProcessContext_lambda_476cef33_operator_call

// @f4 0x140717330  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcessContext_lambda_476cef33_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x1407173a0
namespace ns_BGSVisitProceduresCheckGuardWarnTarget_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IVisitProcedures_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSVisitProceduresCheckGuardWarnTarget_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IVisitProcedures_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSVisitProceduresCheckGuardWarnTarget_scalar_deleting_dtor

// @f4 0x1407173f0
namespace ns_BGSVisitProceduresInitActorLocation_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSVisitProceduresInitActorLocation_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSVisitProceduresInitActorLocation_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSVisitProceduresInitActorLocation_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BGSVisitProceduresInitActorLocation_scalar_deleting_dtor

// @f4 0x142a62530  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcessContext {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcessContext();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcessContext() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcessContext);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcessContext

// @f4 0x142a62560  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcessContext()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a62570  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcessContext {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcessContext();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcessContext()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcessContext);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcessContext

// @f4 0x142a62580  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcessContext {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcessContext();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcessContext()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcessContext);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcessContext

// @f4 0x142a62590  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcessContext {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcessContext();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcessContext()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcessContext);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcessContext

// @f4 0x142a625a0  bscore/bscoremath.h:47
extern float DEG_1_BGSProcessContext;
extern float DEG_15_BGSProcessContext;

// Derives one global setting from another at startup.
void init_DEG_15_BGSProcessContext()
{
    DEG_15_BGSProcessContext = DEG_1_BGSProcessContext * 15.0f;
}

// @f4 0x142a625c0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSProcessContext {
extern float DEG_TO_RAD_BGSProcessContext;
extern float DEG_1_BGSProcessContext;

void init_DEG_1_BGSProcessContext()
{
    DEG_1_BGSProcessContext = DEG_TO_RAD_BGSProcessContext;
}
}   // namespace ns_init_DEG_1_BGSProcessContext

// @f4 0x142a625e0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSProcessContext[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcessContext()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcessContext, 0);
}

// @f4 0x142a625f0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcessContext {
extern float fHk2BSScaleSC_BGSProcessContext;
extern float fBS2HkScaleSC_BGSProcessContext;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSProcessContext()
{
    fBS2HkScaleSC_BGSProcessContext = 1.0f / fHk2BSScaleSC_BGSProcessContext;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcessContext

// @f4 0x142a62610  bspathfinding/MovementDefines.h:247
extern float DEG_15_BGSProcessContext;
extern float fMaxAngleToConsiderForwardC_BGSProcessContext;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcessContext()
{
    fMaxAngleToConsiderForwardC_BGSProcessContext = DEG_15_BGSProcessContext;
}

// @f4 0x142a62630  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcessContext {
extern float DEG_1_BGSProcessContext;
extern float fSmallAngleS_BGSProcessContext;

void init_Movement_Constants_fSmallAngleS_BGSProcessContext()
{
    fSmallAngleS_BGSProcessContext = DEG_1_BGSProcessContext;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcessContext

// @f4 0x142a62650  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcessContext {
extern float DEG_1_BGSProcessContext;
extern float fSmallAngleSpeedS_BGSProcessContext;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcessContext()
{
    fSmallAngleSpeedS_BGSProcessContext = DEG_1_BGSProcessContext;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcessContext

// @f4 0x142a62670  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcessContext {
extern float fBS2HkScaleSC_BGSProcessContext;
extern float vBS2HkScaleSC_BGSProcessContext;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcessContext;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcessContext;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BGSProcessContext()
{
    vBS2HkScaleSC_BGSProcessContext = fBS2HkScaleSC_BGSProcessContext;
    vBS2HkScaleSC_m128_f32_1_BGSProcessContext = fBS2HkScaleSC_BGSProcessContext;
    vBS2HkScaleSC_m128_f32_2_BGSProcessContext = fBS2HkScaleSC_BGSProcessContext;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcessContext

// @f4 0x142a626a0  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_BGSProcessContext;
extern float vHk2BSScaleSC_BGSProcessContext;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcessContext;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcessContext;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BGSProcessContext()
{
    vHk2BSScaleSC_BGSProcessContext = fHk2BSScaleSC_BGSProcessContext;
    vHk2BSScaleSC_m128_f32_1_BGSProcessContext = fHk2BSScaleSC_BGSProcessContext;
    vHk2BSScaleSC_m128_f32_2_BGSProcessContext = fHk2BSScaleSC_BGSProcessContext;
}

// @f4 0x142bbc720
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcessContext {
// src: modding community (handle reference count: low 10 bits count references)
struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long refCount; // 0x08
};

struct HandleEntry
{
    uint32_t           handle;    // 0x00
    BSHandleRefObject* reference; // 0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[0x200000];

// Runs at exit: releases the reference held by every entry of the handle table, last entry first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcessContext()
{
    HandleEntry* entry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[0x200000];
    for (int32_t i = 0x1FFFFF; i >= 0; --i)
    {
        --entry;
        BSHandleRefObject* reference = entry->reference;
        if (reference)
        {
            if (((_InterlockedExchangeAdd(&reference->refCount, -1) - 1) & 0x3FF) == 0)
            {
                reference->DeleteThis();
            }
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcessContext

// @f4 0x142bbc780
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcessContext {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcessContext()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcessContext

// @f4 0x142bbc790
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcessContext {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcessContext()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcessContext

// @f4 0x142bbc7a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcessContext {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcessContext()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcessContext
