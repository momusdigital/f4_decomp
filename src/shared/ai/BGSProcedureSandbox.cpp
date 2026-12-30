// Functions of shared/ai/BGSProcedureSandbox in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "BSFixedString.h"
#include <float.h>
#include "BSScrapArray.h"
#include <cstdint>
#include <string.h>
#include "BSSpinLock.h"
#include "shared/ArrayCount.h"
#include "shared/AutoRegisterFactory.h"
#include "shared/BGSProcedureParamInfo.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/DispatchView.h"
#include "shared/FactoryBase.h"
#include "shared/Form.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/IProcedure.h"
#include "shared/InternedString.h"
#include "shared/ManagedObject.h"
#include "shared/Member10_Object.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "TESObjectREFR.h"
#include "shared/IAIWorldLocation.h"
#include "TESForm.h"
#include "shared/BSPathingRequest.h"
#include "BSPointerHandle.h"
#include "shared/ArrayEqualFunctor.h"
#include "types/Calendar.h"
#include "types/BGSProcedureSandboxExecState.h"
#include "types/CustomActorPackageData.h"
#include "types/BSActorPathingMessageQueue.h"
#include "types/SandBoxRefEvalFilter.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "types/IAITarget.h"
#include "types/AiFormulas.h"
#include "types/PackageTarget.h"
#include "enums/BGSSandbox.h"
#include "enums/BSContainer.h"

// @f4 0x1406f2fd0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProcedureSandbox_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1406f2ff0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSProcedureSandbox_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSProcedureSandbox_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x1406f3030  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSProcedureSandbox_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1406f3040  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureSandbox_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureSandbox_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureSandbox_lambda_3917b636_operator_call

// @f4 0x1406f3090  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureSandbox_lambda_4b841932_operator_call {
// A record whose top flag bits give its kind.
struct Record {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};


extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

// Passes a record of kind 0x10000000 or 0x20000000 to the dispatcher's sink; always reports success.
bool BGSProcedureSandbox_lambda_4b841932_operator_call(void* unused, Record** aHandle)
{
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSProcedureSandbox_lambda_4b841932_operator_call

// @f4 0x1406f30f0  game/ai/AIProcess.h:1380
namespace ns_BGSProcedureSandbox_lambda_cb5c12be_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureSandbox_lambda_cb5c12be_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureSandbox_lambda_cb5c12be_operator_call

// @f4 0x1406f3120  game/ai/AIProcess.h:1395
namespace ns_BGSProcedureSandbox_lambda_1dc3bda0_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureSandbox_lambda_1dc3bda0_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureSandbox_lambda_1dc3bda0_operator_call

// @f4 0x1406f32f0  shared/ai/BGSProcedureSandbox.cpp:328
namespace ns_SandBoxTarget_LoadGame {
struct SandBoxTarget;

struct Member4_Object
{
	char data[0x4];
};

struct Member8_Object
{
	char data[0x4];
};

struct Memberc_Object
{
	char data[0x4];
};

struct SandBoxTarget
{
	char pad00[0x4];
	Member4_Object k4;
	Member8_Object k8;
	Memberc_Object kc;
	Member10_Object k10;
    void LoadGame(unsigned __int64 auiArg1);
};

void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(unsigned __int64, SandBoxTarget*);

void SandBoxTarget::LoadGame(unsigned __int64 apLoadGameBuffer)
{
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &k4, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &k8, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &k10, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &kc, 4, 4);
	BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, this);
}
}   // namespace ns_SandBoxTarget_LoadGame

// @f4 0x1406f3370  shared/ai/BGSProcedureSandbox.cpp:344
namespace ns_SandboxFurnitureInfo_ctor_BGSProcedureSandbox {
struct SandboxFurnitureInfo {
    int32_t uiCurrentPathToEntryIndex;        // 0x00
    int64_t spPathToRequest;        // 0x08
    char pad[0x28 - 0x10];
    char sub[0x40 - 0x28];   // 0x28
    int32_t uiCurrentPathToMarkerID;    // 0x40
    char pad2[4];
    uint8_t bHasWalkingEnter;     // 0x48
};

void SubgraphIdentifier_ctor_BSSubGraphDataTypes(void* p);

SandboxFurnitureInfo* SandboxFurnitureInfo_ctor_BGSProcedureSandbox(SandboxFurnitureInfo* self)
{
    self->uiCurrentPathToEntryIndex = 0;
    self->spPathToRequest = 0;
    SubgraphIdentifier_ctor_BSSubGraphDataTypes(self->sub);
    self->uiCurrentPathToMarkerID = -1;
    self->bHasWalkingEnter = 0;
    return self;
}
}   // namespace ns_SandboxFurnitureInfo_ctor_BGSProcedureSandbox

// @f4 0x1406f33f0  shared/ai/BGSProcedureSandbox.cpp:352
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t newCapacity);

struct Buffer {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void SandboxFurnitureInfo_SaveGame(uint32_t* value, Buffer* buffer)
{
    uint32_t newSize = buffer->size + 4;
    uint32_t val = *value;
    if (newSize > buffer->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, newSize);
    }
    uint32_t size = buffer->size;
    uint8_t* data = buffer->data;
    *reinterpret_cast<uint32_t*>(data + size) = val;
    buffer->size = newSize;
}

// @f4 0x1406f3460  shared/ai/BGSProcedureSandbox.cpp:259
namespace ns_BGSProcedureSandbox_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedureSandbox@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureSandbox {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureSandbox_GetSandbox();  // vtable slot 24
};

// Returns the constant 16 for this class.
uint32_t BGSProcedureSandbox::GetNumParamsExpected()
{
    return 16;
}
}   // namespace ns_BGSProcedureSandbox_GetNumParamsExpected

// @f4 0x1406f40b0  shared/ai/BGSProcedureSandbox.cpp:266
namespace ns_BGSProcedureSandbox_InitSDM {
class BGSProcedureSandbox; // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* BSFixedString_ctor_char( BSFixedString* outStr, const char* text );
extern "C" void           BSFixedString_operator_assign_2( BSFixedString* dst, const BSFixedString* src );
extern "C" void           BSFixedString_dtor( BSFixedString* str );
extern "C" void           BSCRC32_GenerateCRC_uint64( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void BSTScatterTableBase_Rehash_IProcedure( ProcedureFactoryTable* table );
extern "C" int  atexit_atonexit( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    BSFixedString_operator_assign_2( this, BSFixedString_ctor_char( &temp, text ) );
    BSFixedString_dtor( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureSandbox, IProcedure>      ProcedureSandboxCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes;
extern "C" uint64_t      autoRegBGSProcedureSandbox;
extern "C" uint32_t      S18_BGSProcedureSandbox;
extern "C" void          atexit_BGSProcedureSandbox_InitSDM_autoRegBGSProcedureSandbox();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedureSandboxFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes.Assign( "Sandbox" );

    if ( ( S18_BGSProcedureSandbox & 1 ) == 0 )
    {
        S18_BGSProcedureSandbox |= 1;
        void* self = new ( &autoRegBGSProcedureSandbox )
            AutoRegisterFactory<ProcedureSandboxCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureSandbox ) AutoRegisterCreator<BGSProcedureSandbox, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureSandbox_InitSDM_autoRegBGSProcedureSandbox );
    }
}
}   // namespace ns_BGSProcedureSandbox_InitSDM

// @f4 0x1406f4490  shared/ai/BGSProcedureSandbox.cpp:3681
namespace ns_BGSProcedureSandboxExecState_CleanUp {
uint64_t BGSSceneFillerSingleton_UnRegisterSceneFiller(uint64_t, uint64_t);
class IProcedureTreeExecState {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t CleanUp(uint64_t) = 0;
};
uint64_t AIProcess_SetSandboxLocation(uint64_t, uint32_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton;

uint64_t BGSProcedureSandboxExecState_CleanUp(BGSProcedureSandboxExecState* self, uint64_t arContext)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arContext);
    const uint64_t value2 = BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton;
    const uint64_t callResult1 = BGSSceneFillerSingleton_UnRegisterSceneFiller(value2, value1);
    const uint64_t value4 = reinterpret_cast<uint64_t>(self->pProcedureExecState);
    if (value4 == 0) {
        return callResult1;
    }
    reinterpret_cast<IProcedureTreeExecState*>(value4)->CleanUp(arContext);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arContext);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value7 + 0x300);
    if (value8 == 0) {
        return value7;
    }
    const uint64_t callResult3 = AIProcess_SetSandboxLocation(value8, 0);
    return callResult3;
}
}   // namespace ns_BGSProcedureSandboxExecState_CleanUp

// @f4 0x1406f44f0  shared/ai/BGSProcedureSandbox.cpp:3707
namespace ns_BGSProcedureSandboxExecState_RecycleChildren {
// An object handed back to the shared handler registry: slot 23 (vtable offset 0xB8) gives its key.
class IAIWorldLocation {
public:
    virtual void Unk00();
    virtual void Clone();
    virtual void RecycleChildren();
    virtual void IsInSameSpaceAs();
    virtual void GetRefDistanceSqFrom();
    virtual void IsRefAt();
    virtual void GetOrientation();
    virtual void GetLocationCoord();
    virtual void GetParentCell();
    virtual void GetWorldSpace();
    virtual void GetOuterBoundRadius();
    virtual void GetRadius();
    virtual void IsMobile();
    virtual void GetPathingShouldOrientAtEnd();
    virtual void GetPreferSoftPathing();
    virtual void GetPathingOrientAtEndTolerance();
    virtual void GetWorldLocation();
    virtual void IsSpherical();
    virtual void GetAsRef();
    virtual void IsValid();
    virtual void IsAirborne();
    virtual void GetHeight();
    virtual void SetRadius();
    virtual void* GetHandlerKey();  // 23
};

// An object handed back to the procedure handler registry: slot 5 (vtable offset 0x28) gives its key.
class IProcedureTreeExecState {
public:
    virtual void Unk00();
    virtual void CleanUp();
    virtual void RecycleChildren();
    virtual void GetDialogueTopicSelection();
    virtual void GetHoldPositionLocation();
    virtual void* GetHandlerKey();  // 5
};

// A handler: slot 2 releases an object.
class SandboxExecHandler {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Release(void* object);  // 2
};

// A reference-counted object (count at +0x08; slot 0 deletes it).
class BSPathingRequest {
public:
    virtual void DeleteThis(uint32_t flags);  // 0
    volatile long refCount;  // 08
};

// An intrusively counted block (count at +0x00).
struct BSActorPathingMessageQueue {
    volatile long refCount;  // 00
};

// One 0x50-byte sandbox entry: a counted object at +0x08.
struct SandboxExecEntry {
    void* unk00;                   // 00
    BSPathingRequest* item;   // 08
    char unk10[0x40];              // 10
};

// A growable array: its data, capacity and size.
struct SandboxExecArray {
    void* data;         // 00
    uint64_t capacity;  // 08
    uint32_t size;      // 10
};

// The sandbox procedure's running state.
struct BGSProcedureSandboxExecState {
    void* vtable;                              // 00
    uint32_t eState;                            // 08
    char unk0C[0x04];                          // 0C
    SandboxExecArray PotentialTargets;                   // 10
    SandboxExecArray PotentialFurnitures;                  // 28
    IAIWorldLocation* pLocation;     // 40
    char unk48[0x10];                          // 48
    BSActorPathingMessageQueue* spPathToFurnitureQueue;                 // 58
    uint32_t iNumPendingPathRequests;                            // 60
    char unk64[0x0C];                          // 64
    IProcedureTreeExecState* pProcedureExecState;      // 70
};

void BGSProcedureSandboxExecState_ReleaseReservations(BGSProcedureSandboxExecState* state);                       // resets the base state
void BSTArrayHeapAllocator_Deallocate(SandboxExecArray* array);                       // frees an array's storage
void* BSTSingletonImplicit_QInstance_IProcedureTreeExecState();                                             // the procedure handler registry
SandboxExecHandler* BSTFactoryManager_GetFactory_IProcedureTreeExecState(void* registry, void* key);      // a procedure handler, or NULL
void* BSTSingletonImplicit_QInstance_IAIWorldLocation();                                             // the shared handler registry
SandboxExecHandler* BSTFactoryManager_GetFactory_IAIWorldLocation(void* registry, void* key);      // a shared handler, or NULL
void BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue* shared, uint32_t flags);     // deletes the block

// Frees an array's storage, if it has any, and empties it.
inline void SandboxExecClear(SandboxExecArray& array)
{
    if (array.data) {
        BSTArrayHeapAllocator_Deallocate(&array);
        array.size = 0;
    }
}

// Drops the reference on a shared block and forgets it.
inline void SandboxExecReset(BSActorPathingMessageQueue*& shared)
{
    BSActorPathingMessageQueue* block = shared;
    if (block) {
        shared = NULL;
        if (_InterlockedDecrement(&block->refCount) == 0) {
            BSActorPathingMessageQueue_scalar_deleting_dtor(block, 1);
        }
    }
}

// src: RTTI .?AVBGSProcedureSandboxExecState@@, virtual function slot 2; the real name is not known yet.
// Clears the state: resets the base, frees its point list and its entries (dropping each entry's object), hands both
// held objects back to their handlers, drops the shared block and puts a finished phase (4) back to 1.
void BGSProcedureSandboxExecState_RecycleChildren(BGSProcedureSandboxExecState* state)
{
    BGSProcedureSandboxExecState_ReleaseReservations(state);
    SandboxExecClear(state->PotentialTargets);
    SandboxExecEntry* entries = static_cast<SandboxExecEntry*>(state->PotentialFurnitures.data);
    if (entries) {
        const uint32_t count = state->PotentialFurnitures.size;
        for (uint32_t i = 0; i < count; ++i) {
            BSPathingRequest* item = entries[i].item;
            if (item && _InterlockedDecrement(&item->refCount) == 0) {
                item->DeleteThis(1);
            }
        }
        BSTArrayHeapAllocator_Deallocate(&state->PotentialFurnitures);
        state->PotentialFurnitures.size = 0;
    }
    if (state->eState == BGSSandbox::STATE_TESTING_FURNITURE_PATHS) {
        state->eState = BGSSandbox::STATE_GETTING_UP;
    }
    IProcedureTreeExecState* procedureObject = state->pProcedureExecState;
    if (procedureObject) {
        SandboxExecHandler* handler = BSTFactoryManager_GetFactory_IProcedureTreeExecState(BSTSingletonImplicit_QInstance_IProcedureTreeExecState(), procedureObject->GetHandlerKey());
        if (handler) {
            handler->Release(procedureObject);
        }
    }
    IAIWorldLocation* object = state->pLocation;
    state->pProcedureExecState = NULL;
    if (object) {
        SandboxExecHandler* handler = BSTFactoryManager_GetFactory_IAIWorldLocation(BSTSingletonImplicit_QInstance_IAIWorldLocation(), object->GetHandlerKey());
        if (handler) {
            handler->Release(object);
        }
    }
    state->pLocation = NULL;
    SandboxExecReset(state->spPathToFurnitureQueue);
    state->iNumPendingPathRequests = 0;
    if (state->eState == BGSSandbox::STATE_TESTING_FURNITURE_PATHS) {
        state->eState = BGSSandbox::STATE_GETTING_UP;
    }
}
}   // namespace ns_BGSProcedureSandboxExecState_RecycleChildren

// @f4 0x1406f4640  shared/ai/BGSProcedureSandbox.cpp:2741
struct Process;

struct Actor
{
    uint8_t            unk000[0x300];
    Process* process; // 0x300
};

void     AIProcess_SetTarget(Process* process, Actor* actor, const int32_t& value);
uint32_t Actor_GetProcessLevel(Actor* actor); // the actor's state

struct Handler
{
    void BGSProcedureSandboxExecState_Process(Actor** const* actor);
    void BGSProcedureSandboxExecState_ProcessHigh(Actor** const* actor); // handles state 0
    void BGSProcedureSandboxExecState_ProcessLow(Actor** const* actor); // handles states 1 to 3

    uint8_t  unk00[0xB8];
    uint32_t value; // 0xB8
};

// Passes the value to the actor's process, then handles the actor by its state.
void Handler::BGSProcedureSandboxExecState_Process(Actor** const* actor)
{
    Actor* a = **actor;
    if (a->process)
    {
        AIProcess_SetTarget(a->process, a, value);
        switch (Actor_GetProcessLevel(a))
        {
        case 0:
            BGSProcedureSandboxExecState_ProcessHigh(actor);
            break;
        case 1:
        case 2:
        case 3:
            return BGSProcedureSandboxExecState_ProcessLow(actor);
        }
    }
}

// @f4 0x1406f5e30  shared/ai/BGSProcedureSandbox.cpp:1308
namespace ns_BGSProcedureSandboxExecState_SetProcedureAndTarget {
class PackageTarget;
class BGSProcessParams;

enum PACK_TARG_TYPE
{
    PTT_REF = 0
};

namespace BGSSandbox
{
    enum PROCEDURE
    {
        PROC_SIT = 0,
        PROC_SLEEP = 1,
        PROC_EAT = 2,
        PROC_FURNITURE = 3,
        PROC_WANDER = 4,
        PROC_IDLE_MARKER = 5,
        PROC_ANY_FURNITURE = 6
    };
}

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& aRhs) : Handle(aRhs) {}
    BSPointerHandle& operator=(const BSPointerHandle& aRhs)
    {
        this->iBits = aRhs.iBits;
        return *this;
    }
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 aValue, unsigned int auiSeed);
}

class AiFormulas
{
public:
    static float ComputeRandomSandboxSubProcessDuration(float afEnergy, int aeProcedure);
};

class PackageTarget
{
public:
    void SetTargType(PACK_TARG_TYPE aeType);
    void SetTargReference(BSPointerHandle<TESObjectREFR> ahRef);
};

struct BGSProcedureCleanUpContext
{
    void* pActor;      // 00
    void* pTarget;     // 08
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void CleanUp(BGSProcedureCleanUpContext& arContext);
    virtual void RecycleChildren();
    virtual void GetDialogueTopicSelection();
    virtual void GetHoldPositionLocation();
    virtual const BSFixedString& GetTypeName() const;
};

template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator();
    virtual T* CreateObject() const;
    virtual void DestroyObject(T* apObject) const;
};

struct FactoryEntry
{
    BSFixedString key;                                  // 00
    IBSTCreator<IProcedureTreeExecState>* pValue;       // 08
    FactoryEntry* pNext;                                // 10
};

class BSTProcedureFactoryManager
{
public:
    uint32_t unk00;              // 00
    uint32_t unk04;              // 04
    uint32_t uiFree;             // 08
    uint32_t uiSize;             // 0C
    uint32_t unk10;              // 10
    uint32_t unk14;              // 14
    FactoryEntry* pTerminator;   // 18
    uint8_t Storage[0x1800];     // 20
    FactoryEntry* pTable;        // 1820
};

BSTProcedureFactoryManager& BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
IBSTCreator<IProcedureTreeExecState>* BSTFactoryManager_GetFactory_IProcedureTreeExecState(BSTProcedureFactoryManager& arManager, const BSFixedString& arName);

extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;
float Calendar_GetHour(Calendar* apCalendar);

extern BSFixedString BGSTypedItem_TypeName_BGSProcedureSitSleepExecState;
extern BSFixedString BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName;
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureWanderExecState;
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState;

class BGSProcedureSitSleepExecState : public IProcedureTreeExecState
{
public:
    void InitSit(IAITarget* apTarget);
    void InitSleep(IAITarget* apTarget);
};

class BGSProcedureEatExecState : public IProcedureTreeExecState
{
public:
    void Init(bool abStart);
};

class BGSProcedureWanderExecState : public IProcedureTreeExecState
{
public:
    void Init(const IAIWorldLocation* apLocation, bool abPreferred, float afMinDist);
};

class BGSProcedureUseIdleMarkerExecState : public IProcedureTreeExecState
{
public:
    void Init(BSPointerHandle<TESObjectREFR> ahMarker, bool abStart);
};

class BGSProcessParams
{
public:
    void* pActor;        // 00
    uint8_t unk08[0x10];
    void* pTarget;       // 18
};

class BGSProcessContext
{
public:
    BGSProcessParams& rParams;               // 00
    IProcedureTreeExecState& rExecState;     // 08
    bool bNodeDone;                          // 10
    bool bNodeSucceeded;                     // 11
    bool bSuccessCompletesPackage;           // 12
};

class BGSPackageDataRef
{
public:
    void* pVTable;                 // 00
    uint8_t unk08[0x10];
    PackageTarget* pTarget;        // 18
};

class BGSProcedureSandboxExecState
{
public:
    void SetProcedureAndTarget(BGSProcessContext& arContext, BGSSandbox::PROCEDURE aeProcedure,
                               BSPointerHandle<TESObjectREFR> ahTarget);

    void* pVTable;                                     // 00
    uint8_t unk08[0x38];
    const IAIWorldLocation* pLocation;                 // 40
    uint8_t unk48[0x20];
    BGSSandbox::PROCEDURE eProcedure;                  // 68
    IProcedureTreeExecState* pProcedureExecState;      // 70
    BGSPackageDataRef TargetWrapper;                   // 78
    float fProcedureDuration;                          // 98
    float fLastTimeChanged;                            // 9C
    uint8_t unkA0[0x18];
    BSPointerHandle<TESObjectREFR> hCurrentTargetObject; // B8
    uint8_t unkBC[0x14];
    float fEnergy;                                     // D0
    float fMinWanderDist;                              // D4
    uint8_t unkD8[0xF];
    bool bWanderPreferred;                             // E7
};

static const FactoryEntry* GetAt(const BSTProcedureFactoryManager& arManager, unsigned int aHashValue,
                                 const BSFixedString& aKey)
{
    const FactoryEntry* result = 0;
    if (arManager.pTable)
    {
        const FactoryEntry* entry = &arManager.pTable[(arManager.uiSize - 1) & aHashValue];
        if (entry && entry->pNext)
        {
            do
            {
                if (entry->key.pData == aKey.pData)
                {
                    result = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != arManager.pTerminator);
        }
    }
    return result;
}

static __forceinline IProcedureTreeExecState* CreateExecState(const BSFixedString& aName)
{
    IProcedureTreeExecState* result = 0;
    BSTProcedureFactoryManager& manager = BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, (unsigned __int64)aName.pData, 0);
    const FactoryEntry* entry = GetAt(manager, hash, aName);
    if (entry)
    {
        IBSTCreator<IProcedureTreeExecState>* creator = entry->pValue;
        if (creator)
            result = creator->CreateObject();
    }
    return result;
}

// src: PC_PDB_2019 0x1406f5e30
void BGSProcedureSandboxExecState::SetProcedureAndTarget(BGSProcessContext& arContext,
                                                         BGSSandbox::PROCEDURE aeProcedure,
                                                         BSPointerHandle<TESObjectREFR> ahTarget)
{
    if (pProcedureExecState)
    {
        BGSProcedureCleanUpContext cleanUpContext;
        cleanUpContext.pActor = arContext.rParams.pActor;
        cleanUpContext.pTarget = arContext.rParams.pTarget;
        pProcedureExecState->CleanUp(cleanUpContext);
        IProcedureTreeExecState* old = pProcedureExecState;
        if (old)
        {
            const BSFixedString& name = old->GetTypeName();
            IBSTCreator<IProcedureTreeExecState>* creator = BSTFactoryManager_GetFactory_IProcedureTreeExecState(BSTSingletonImplicit_QInstance_IProcedureTreeExecState(), name);
            if (creator)
                creator->DestroyObject(old);
        }
        pProcedureExecState = 0;
    }
    eProcedure = aeProcedure;
    hCurrentTargetObject = ahTarget;
    fLastTimeChanged = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar);
    fProcedureDuration = AiFormulas::ComputeRandomSandboxSubProcessDuration(fEnergy, eProcedure);
    PackageTarget* target = TargetWrapper.pTarget;
    target->SetTargType(PTT_REF);
    target->SetTargReference(hCurrentTargetObject);

    IProcedureTreeExecState* state;
    switch (aeProcedure)
    {
    case BGSSandbox::PROC_SIT:
    case BGSSandbox::PROC_FURNITURE:
    case BGSSandbox::PROC_ANY_FURNITURE:
        state = CreateExecState(BGSTypedItem_TypeName_BGSProcedureSitSleepExecState);
        pProcedureExecState = state;
        static_cast<BGSProcedureSitSleepExecState*>(state)->InitSit((IAITarget*)&TargetWrapper);
        break;
    case BGSSandbox::PROC_SLEEP:
        state = CreateExecState(BGSTypedItem_TypeName_BGSProcedureSitSleepExecState);
        pProcedureExecState = state;
        static_cast<BGSProcedureSitSleepExecState*>(state)->InitSleep((IAITarget*)&TargetWrapper);
        break;
    case BGSSandbox::PROC_EAT:
        state = CreateExecState(BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName);
        pProcedureExecState = state;
        static_cast<BGSProcedureEatExecState*>(state)->Init(true);
        break;
    case BGSSandbox::PROC_WANDER:
        state = CreateExecState(BGSTypedItem_TypeName_BGSProcedureWanderExecState);
        pProcedureExecState = state;
        static_cast<BGSProcedureWanderExecState*>(state)->Init(pLocation, bWanderPreferred, fMinWanderDist);
        break;
    case BGSSandbox::PROC_IDLE_MARKER:
        state = CreateExecState(BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState);
        pProcedureExecState = state;
        static_cast<BGSProcedureUseIdleMarkerExecState*>(state)->Init(hCurrentTargetObject, false);
        break;
    }
}
}   // namespace ns_BGSProcedureSandboxExecState_SetProcedureAndTarget

// @f4 0x1406f6440  shared/ai/BGSProcedureSandbox.cpp:466

// BGSProcedureSandboxExecState::IsActivityFinished  // src: PDB 1.10.155

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_Calendar;
extern const float real_41c00000;  // 24.0f
extern const float real_c1c00000;  // -24.0f

uint32_t Calendar_GetMidnightsPassed(Calendar* calendar);
float Calendar_GetHour(Calendar* calendar);


bool BGSProcedureSandboxExecState::IsActivityFinished(bool* abJustEndedTodayOut)
{
    unsigned int midnightsPassed = Calendar_GetMidnightsPassed(reinterpret_cast<Calendar*>(BSTSingletonSDMBase_pinstanceS_Calendar));
    float hour = Calendar_GetHour(reinterpret_cast<Calendar*>(BSTSingletonSDMBase_pinstanceS_Calendar));
    bool justEndedToday = false;

    if (eActivity == -1)
        return true;

    unsigned int endDay = iActivityStartDay;
    float endTime = fActivityDuration + fActivityStartHour;
    while (endTime >= real_41c00000)
    {
        endTime = endTime + real_c1c00000;
        ++endDay;
    }

    if (midnightsPassed == endDay)
    {
        if (!(hour >= endTime))
            return false;
        justEndedToday = true;
    }
    else if (midnightsPassed < endDay)
    {
        return false;
    }

    if (abJustEndedTodayOut != nullptr)
        *abJustEndedTodayOut = justEndedToday;
    return true;
}


// @f4 0x1406f6500  shared/ai/BGSProcedureSandbox.cpp:503
namespace ns_BGSProcedureSandboxExecState_IsActivityActive {
extern const float real_41c00000;   // 24.0f
extern const float real_c1c00000;   // -24.0f
class Calendar {
public:
    uint32_t GetMidnightsPassed() const;
    float Calendar_GetHour() const;   // Calendar::GetHour
};
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;   // Calendar singleton
class BGSProcedureSandboxExecState {
public:
    virtual ~BGSProcedureSandboxExecState();
protected:
    bool IsActivityActive() const;
    uint64_t unk08;
    uint64_t PotentialTargets_pBuffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t PotentialFurnitures_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t pLocation;
    uint64_t pAllowedTargets;
    uint64_t spPathRequest_pPtr;
    uint64_t spPathToFurnitureQueue_pPtr;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t pProcedureExecState;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t TargetWrapper_NameAndFlags;
    uint64_t TargetWrapper_Pointer;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint32_t hPrevTargetObject_iBits;
    uint32_t uiStartDay;     // c4
    float fStartHour;        // c8
    float fDuration;         // cc
    uint64_t unkd0;
    int32_t iActivity;       // d8
};

// src: PC_PDB_2019 0x1406f6500
bool BGSProcedureSandboxExecState::IsActivityActive() const {
    uint32_t uiDay = BSTSingletonSDMBase_pinstanceS_Calendar->GetMidnightsPassed();
    float fHour = BSTSingletonSDMBase_pinstanceS_Calendar->Calendar_GetHour();
    if (iActivity == -1)
        return true;
    float fStart = fStartHour;
    uint32_t uiEndDay = uiStartDay;
    float fEnd = fStart + fDuration;
    while (fEnd >= real_41c00000) {
        fEnd += real_c1c00000;
        ++uiEndDay;
    }
    if (uiDay < uiStartDay || uiDay > uiEndDay)
        return false;
    if (uiDay == uiStartDay && !(fHour >= fStart))
        return false;
    if (uiDay == uiEndDay && fHour >= fEnd)
        return false;
    return true;
}
}   // namespace ns_BGSProcedureSandboxExecState_IsActivityActive

// @f4 0x1406f65b0  shared/ai/BGSProcedureSandbox.cpp:593
namespace ns_BGSProcedureSandboxExecState_SetUpNextActivity {

extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;
extern "C" float Calendar_GetHour(const Calendar* calendar);


class BGSProcedureSandboxExecState {
protected:
    bool IsActivityFinished(bool* endedToday);
    void SetUpNextActivity();

private:
    char previousState[0xc4];
    unsigned activityDay;
    float activityStart;
    float activityDuration;
    char activityData[8];
    int activity;
};

// src: PC_PDB_2019 0x1406f65b0
void BGSProcedureSandboxExecState::SetUpNextActivity() {
    bool bjustEndedToday = false;
    if (!IsActivityFinished(&bjustEndedToday))
        return;
    const unsigned today = BSTSingletonSDMBase_pinstanceS_Calendar->GetMidnightsPassed();
    const float hour = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar);
    const bool avoidRepeat = bjustEndedToday;
    float fstart = FLT_MAX;
    float fduration = FLT_MAX;
    float bestDelay = FLT_MAX;
    float bestStart = FLT_MAX;
    float bestDuration = FLT_MAX;
    unsigned bestDay = 0;
    int bestActivity = -2;
    bool found = false;

    for (int candidate = 0; candidate < 4; ++candidate) {
        AiFormulas::ComputeRandomSandboxActivityStartAndDuration(candidate, fstart, fduration);
        const bool passed = hour >= fstart + fduration;
        if (avoidRepeat && !passed && candidate == activity)
            continue;

        const float delay = (passed ? fstart + 24.0f : fstart) - hour;
        const bool startsNow = !(delay > 0.0f);
        if (startsNow || !(delay >= bestDelay)) {
            bestDelay = delay;
            bestActivity = candidate;
            bestStart = fstart;
            bestDay = passed ? today + 1 : today;
            bestDuration = fduration;
            found = true;
            if (startsNow)
                break;
        }
    }

    if (found) {
        activityStart = bestStart;
        activityDuration = bestDuration;
        activity = bestActivity;
        activityDay = bestDay;
    }
}
}   // namespace ns_BGSProcedureSandboxExecState_SetUpNextActivity

// @f4 0x1406f8ad0  shared/ai/BGSProcedureSandbox.cpp:1853
namespace ns_BGSProcedureSandboxExecState_SaveGame {

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: symbol map (BSPointerHandle<TESObjectREFR>)
struct ObjectRefHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectRefHandle& handle, TESObjectREFR*& ref);

// src: reasoned name (counted reference pointer returned by a handle lookup)
struct ObjectRefPointer
{
    TESObjectREFR* m_pointer;
};

// src: reasoned name (resolves a reference handle to a counted pointer)
inline ObjectRefPointer LookupRef(const ObjectRefHandle& h)
{
    ObjectRefHandle handle = h;
    ObjectRefPointer ref;
    ref.m_pointer = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(handle, ref.m_pointer);
    return ref;
}

// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveString(const char* string, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};


// src: RTTI (PathingRequest)
class PathingRequest : public BSPathingRequest
{
};


// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer(const BSTSmartPointer& other) : m_pointer(other.m_pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U>& other) : m_pointer(other.m_pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamWrite)
class BSPathingStreamWrite
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void DoWriteNumericID();
    // src: reasoned name (slot 12, writes a pathing request smart pointer)
    virtual void WriteRequest(const BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamSaveGame); constructor and destructor are out of line
struct PathingStreamSaveGame
{
    void PathingStreamSaveGame_ctor(BGSSaveGameBuffer* buffer);                // constructor
    void PathingStreamSaveGame_dtor();                                         // destructor

    BSPathingStreamWrite& Stream() { return *reinterpret_cast<BSPathingStreamWrite*>(this); }

    void* m_vtable;                 // 00
    BGSSaveGameBuffer* m_buffer;    // 08
};

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void Clone();
    virtual void RecycleChildren();
    virtual void IsInSameSpaceAs();
    virtual void GetRefDistanceSqFrom();
    virtual void IsRefAt();
    virtual void GetOrientation();
    virtual void GetLocationCoord();
    virtual void GetParentCell();
    virtual void GetWorldSpace();
    virtual void GetOuterBoundRadius();
    virtual void GetRadius();
    virtual void IsMobile();
    virtual void GetPathingShouldOrientAtEnd();
    virtual void GetPreferSoftPathing();
    virtual void GetPathingOrientAtEndTolerance();
    virtual void GetWorldLocation();
    virtual void IsSpherical();
    virtual void GetAsRef();
    virtual void IsValid();
    virtual void IsAirborne();
    virtual void GetHeight();
    virtual void SetRadius();
    // src: reasoned name (slot 23, the type name saved before the location)
    virtual const BSFixedString& GetSaveTypeName() const;
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;       // slot 24
};

// src: symbol map (BSTArray<BSPointerHandle<TESObjectREFR>, BSTArrayHeapAllocator>)
class ObjectRefHandleArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ObjectRefHandle& operator[](uint32_t index) const { return static_cast<ObjectRefHandle*>(data)[index]; }
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void CleanUp();
    virtual void RecycleChildren();
    virtual void GetDialogueTopicSelection();
    virtual void GetHoldPositionLocation();
    // src: reasoned name (slot 5, the type name saved before the state)
    virtual const BSFixedString& GetSaveTypeName() const;
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);   // slot 6
};

// src: PC_PDB_2019 (AITimeStamp)
struct AITimeStamp
{
    void SaveGame(BGSSaveGameBuffer* buffer) const;

    float m_time;
};

// src: PC_PDB_2019 (SandBoxTarget)
struct SandBoxTarget
{
    void SaveGame(BGSSaveFormBuffer* buffer) const;

    uint8_t pad00[0x14];
};

// src: PC_PDB_2019 (SandboxFurnitureInfo)
struct SandboxFurnitureInfo
{
    uint32_t uiFurniture;
    uint8_t pad04[0x50 - 0x04];
};

// src: symbol map (BSTArray<SandBoxTarget, BSTArrayHeapAllocator>)
class SandBoxTargetArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    SandBoxTarget& operator[](uint32_t index) const { return static_cast<SandBoxTarget*>(data)[index]; }
};

// src: symbol map (BSTArray<SandboxFurnitureInfo, BSTArrayHeapAllocator>)
class SandboxFurnitureInfoArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    SandboxFurnitureInfo& operator[](uint32_t index) const { return static_cast<SandboxFurnitureInfo*>(data)[index]; }
};


namespace BGSSandbox
{
    enum STATE { };
    enum PROCEDURE { };
    enum ACTIVITY { };
}

// src: PC_PDB_2019 (BGSPackageDataRef)
struct BGSPackageDataRef
{
    uint8_t pad00[0x20];
};

// src: PC_PDB_2019 (BGSProcedureSandboxExecState)
class BGSProcedureSandboxExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    // src: reasoned name (saves the form ID of the reference behind a handle)
    static void SaveRef(BGSSaveFormBuffer* buffer, const ObjectRefHandle& handle)
    {
        ObjectRefPointer ref = LookupRef(handle);
        buffer->SaveFormID(ref.m_pointer, 0);
        if (ref.m_pointer)
            ref.m_pointer->DecRefHandle();
    }

    BGSSandbox::STATE eState;                                       // 08
    SandBoxTargetArray PotentialTargets;                            // 10
    SandboxFurnitureInfoArray PotentialFurnitures;                  // 28
    const IAIWorldLocation* pLocation;                              // 40
    const PackageTarget* pAllowedTargets;                           // 48
    BSTSmartPointer<BSPathingRequest> spPathRequest;                // 50
    BSActorPathingMessageQueue* spPathToFurnitureQueue;             // 58
    int32_t iNumPendingPathRequests;                                // 60
    uint32_t uiBitFlag;                                             // 64
    BGSSandbox::PROCEDURE eProcedure;                               // 68
    IProcedureTreeExecState* pProcedureExecState;                   // 70
    BGSPackageDataRef TargetWrapper;                                // 78
    float fProcedureDuration;                                       // 98
    float fLastTimeChanged;                                         // 9c
    AITimeStamp NextTimeToChangeLocations;                          // a0
    AITimeStamp NextTimeToScanWorld;                                // a4
    AITimeStamp AtLocationLongEnough;                               // a8
    int32_t iIdleMarkers;                                           // ac
    float HeightUp;                                                 // b0
    float HeightDown;                                               // b4
    ObjectRefHandle hCurrentTargetObject;                           // b8
    uint8_t cCurrentTargetMarker;                                   // bc
    ObjectRefHandle hPrevTargetObject;                              // c0
    uint32_t iActivityStartDay;                                     // c4
    float fActivityStartHour;                                       // c8
    float fActivityDuration;                                        // cc
    float fEnergy;                                                  // d0
    float fMinWanderDist;                                           // d4
    BGSSandbox::ACTIVITY eActivity;                                 // d8
    uint8_t ucProcedureWeight[7];                                   // dc
    bool bStarted;                                                  // e3
    bool bShouldPickNewProcedure;                                   // e4
    bool bChair;                                                    // e5
    bool bBed;                                                      // e6
    bool bWanderPreferred;                                          // e7
    bool bMightHaveNextLocation;                                    // e8
    bool bReservationWasStolen;                                     // e9
    bool bUseOwnedOnly;                                             // ea
    bool bSceneFiller;                                              // eb
};

// src: PC_PDB_2019 0x1406f8ad0
void BGSProcedureSandboxExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData)
{
    apSaveGameBuffer->SaveDataEndian(&eState, sizeof(eState), sizeof(eState), 0);
    apSaveGameBuffer->SaveDataEndian(&eProcedure, sizeof(eProcedure), sizeof(eProcedure), 0);
    apSaveGameBuffer->Write(fProcedureDuration);
    apSaveGameBuffer->Write(fLastTimeChanged);
    apSaveGameBuffer->Write(bStarted);
    NextTimeToChangeLocations.SaveGame(apSaveGameBuffer);
    NextTimeToScanWorld.SaveGame(apSaveGameBuffer);
    AtLocationLongEnough.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(bShouldPickNewProcedure);
    apSaveGameBuffer->Write(bChair);
    apSaveGameBuffer->Write(bBed);
    apSaveGameBuffer->Write(bWanderPreferred);
    apSaveGameBuffer->Write(iIdleMarkers);
    apSaveGameBuffer->Write(cCurrentTargetMarker);
    apSaveGameBuffer->Write(iActivityStartDay);
    apSaveGameBuffer->Write(fActivityStartHour);
    apSaveGameBuffer->Write(fActivityDuration);
    apSaveGameBuffer->Write(fEnergy);
    apSaveGameBuffer->SaveDataEndian(&eActivity, sizeof(eActivity), sizeof(eActivity), 0);
    apSaveGameBuffer->SaveDataEndian(ucProcedureWeight, sizeof(ucProcedureWeight), sizeof(ucProcedureWeight[0]), 0);
    SaveRef(apSaveGameBuffer, hCurrentTargetObject);
    SaveRef(apSaveGameBuffer, hPrevTargetObject);
    const SandBoxTargetArray* targets = &PotentialTargets;
    const uint32_t targetCount = targets ? PotentialTargets.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(targetCount);
    for (uint32_t i = 0; i < targetCount; ++i)
        (*targets)[i].SaveGame(apSaveGameBuffer);
    bool bhasLocation = pLocation != 0;
    apSaveGameBuffer->Write(bhasLocation);
    if (bhasLocation) {
        apSaveGameBuffer->SaveString(pLocation->GetSaveTypeName().QString(), 0);
        pLocation->SaveGame(apSaveGameBuffer);
    }
    if (pProcedureExecState) {
        apSaveGameBuffer->SaveString(pProcedureExecState->GetSaveTypeName().QString(), 0);
        pProcedureExecState->SaveGame(apSaveGameBuffer, apCustomData);
    } else {
        apSaveGameBuffer->SaveString("", 0);
    }
    apSaveGameBuffer->Write(uiBitFlag);
    PathingStreamSaveGame stream;
    stream.PathingStreamSaveGame_ctor(apSaveGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest(spPathRequest);
    stream.Stream().WriteRequest(sprequest);
    apSaveGameBuffer->Write(fMinWanderDist);
    apSaveGameBuffer->Write(bReservationWasStolen);
    apSaveGameBuffer->Write(bSceneFiller);
    apSaveGameBuffer->Write(bUseOwnedOnly);
    apSaveGameBuffer->Write(HeightUp);
    apSaveGameBuffer->Write(HeightDown);
    const SandboxFurnitureInfoArray* furnitures = &PotentialFurnitures;
    const uint32_t furnitureCount = furnitures ? PotentialFurnitures.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(furnitureCount);
    for (uint32_t i = 0; i < furnitureCount; ++i)
        apSaveGameBuffer->Write((*furnitures)[i].uiFurniture);
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.PathingStreamSaveGame_dtor();
}
}   // namespace ns_BGSProcedureSandboxExecState_SaveGame

// @f4 0x1406f9120  shared/ai/BGSProcedureSandbox.cpp:1925
namespace ns_BGSProcedureSandboxExecState_LoadGame {
struct SaveReader;
struct LoadContext;
struct Entry { unsigned formId, first, second, third, fourth; };
struct InternedName { const char* text; };
struct Procedure;
struct ProcedureFactory { virtual ~ProcedureFactory(); virtual Procedure* Create() = 0; };
struct Bucket { const char* key; ProcedureFactory* factory; Bucket* next; };
struct Registry;
struct BGSProcedureSandboxExecState;
struct PathReader { void** methods; SaveReader* reader; };

extern void BGSLoadGameBuffer_LoadDataEndian(SaveReader*, void*, unsigned, unsigned);
extern void AITimeStamp_LoadGame(void*, SaveReader*);
extern void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(SaveReader*, void*);
extern unsigned BGSLoadGameBuffer_LoadVariableSizedValue(SaveReader*);
extern void BSTArray_SandBoxTarget_BSTArrayHeapAllocator_SetSize(void*, unsigned);
extern void BSTArray_SandboxFurnitureInfo_BSTArrayHeapAllocator_SetSize(void*, unsigned);
extern void BSFixedString_ctor(InternedName*);
extern void BSFixedString_dtor(InternedName*);
extern void BGSLoadGameBuffer_LoadStringA_BSFixedString(SaveReader*, InternedName*);
extern Registry* BSTSingletonImplicit_QInstance_IAIWorldLocation();
extern Registry* BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
extern void BSCRC32_GenerateCRC_uint64(unsigned*, const char*, unsigned);
extern void PathingStreamLoadGame_ctor(PathReader*, SaveReader*);
extern void PathingStreamLoadGame_dtor(PathReader*);
template<class T> inline T& member(void* object, size_t offset)
{
    return *reinterpret_cast<T*>(static_cast<char*>(object) + offset);
}
template<unsigned BucketOffset>
inline void FindEntry(Registry* registry, const InternedName& name, Bucket*& found)
{
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(&hash, name.text, 0);
    Bucket* buckets = member<Bucket*>(registry, BucketOffset);
    Bucket* result = 0;
    if (buckets) {
        Bucket* entry = &buckets[hash & (member<unsigned>(registry, 0xc) - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == name.text) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != member<Bucket*>(registry, 0x18));
        }
    }
    found = result;
}
struct ProcedureMethods {
    void* baseMethods[7];
    void (*loadState)(Procedure*, SaveReader*, LoadContext*);
    void* procedureMethods[17];
    void (*loadProcedure)(Procedure*, SaveReader*);
};
struct Procedure { ProcedureMethods* methods; };
struct PathMethods {
    void* inherited[13];
    void (*readPath)(PathReader*, void*);
};

void BGSProcedureSandboxExecState_LoadGame(BGSProcedureSandboxExecState* state, SaveReader* apLoadGameBuffer, LoadContext* apCustomData)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &member<unsigned>(state, 0x8), 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &member<unsigned>(state, 0x68), 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &member<unsigned>(state, 0x98), 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &member<unsigned>(state, 0x9c), 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &member<unsigned char>(state, 0xe3), 1, 1);
    AITimeStamp_LoadGame(&member<float>(state, 0xa0), apLoadGameBuffer);
    AITimeStamp_LoadGame(&member<float>(state, 0xa4), apLoadGameBuffer);
    AITimeStamp_LoadGame(&member<float>(state, 0xa8), apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &member<unsigned char>(state, 0xe4), 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &member<unsigned char>(state, 0xe5), 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &member<unsigned char>(state, 0xe6), 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &member<unsigned char>(state, 0xe7), 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &member<unsigned>(state, 0xac), 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &member<unsigned char>(state, 0xbc), 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &member<unsigned>(state, 0xc4), 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &member<unsigned>(state, 0xc8), 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &member<unsigned>(state, 0xcc), 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &member<unsigned>(state, 0xd0), 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &member<unsigned>(state, 0xd8), 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &member<unsigned char>(state, 0xdc), 7, 1);
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &member<unsigned>(state, 0xb8));
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &member<unsigned>(state, 0xc0));
    unsigned count = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    Entry*& entries = member<Entry*>(state, 0x10);
    BSTArray_SandBoxTarget_BSTArrayHeapAllocator_SetSize(&entries, count);
    for (unsigned i = 0; i < count; ++i) {
        Entry& entry = entries[i];
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &entry.first, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &entry.second, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &entry.fourth, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &entry.third, 4, 4);
        BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &entry.formId);
    }
    bool hasProcedure;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &hasProcedure, 1, 1);
    if (hasProcedure) {
        InternedName string;
        BSFixedString_ctor(&string);
        BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, &string);
        Procedure* procedure = 0;
        Bucket* entry;
        FindEntry<0x1a0>(BSTSingletonImplicit_QInstance_IAIWorldLocation(), string, entry);
        if (entry && entry->factory) procedure = entry->factory->Create();
        procedure->methods->loadProcedure(procedure, apLoadGameBuffer);
        member<Procedure*>(state, 0x40) = procedure;
        BSFixedString_dtor(&string);
    }
    {
    InternedName string;
    BSFixedString_ctor(&string);
    BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, &string);
    Procedure* child = 0;
        Bucket* entry;
        FindEntry<0x1820>(BSTSingletonImplicit_QInstance_IProcedureTreeExecState(), string, entry);
        if (entry && entry->factory) child = entry->factory->Create();
    if (child) {
        child->methods->loadState(child, apLoadGameBuffer, apCustomData);
        member<Procedure*>(state, 0x70) = child;
    }
    BSFixedString_dtor(&string);
    }
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &member<unsigned>(state, 0x64), 4, 4);
    PathReader stream;
    PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
    reinterpret_cast<PathMethods*>(stream.methods)->readPath(&stream, &member<char>(state, 0x50));
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &member<unsigned>(state, 0xd4), 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &member<unsigned char>(state, 0xe9), 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &member<unsigned char>(state, 0xeb), 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &member<unsigned char>(state, 0xea), 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &member<unsigned>(state, 0xb0), 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &member<unsigned>(state, 0xb4), 4, 4);
    unsigned locations = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    char*& records = member<char*>(state, 0x28);
    BSTArray_SandboxFurnitureInfo_BSTArrayHeapAllocator_SetSize(&records, locations);
    for (unsigned i = 0; i < locations; ++i) BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, records + i * size_t(0x50), 4, 4);
    member<bool>(state, 0xe8) = true;
    PathingStreamLoadGame_dtor(&stream);
}
}   // namespace ns_BGSProcedureSandboxExecState_LoadGame

// @f4 0x1406faf80  shared/ai/BGSProcedureSandbox.cpp:1444
namespace ns_IsTargetRefAllowed {
// addr: 0x1406faf80
// src: PC_PDB_2019 0x1406faf80
// src: public symbol name, PC_PDB_2019 0x1406faf80

struct TESForm
{
    void** vtbl;
    uint8_t pad08[0x12];
    uint8_t cFormType;
};

struct BGSKeywordForm
{
    void** vtbl;
};

struct TESObjectREFR
{
    uint8_t pad00[0x50];
    BGSKeywordForm keywordForm;
    uint8_t pad58[0x88];
    TESForm* pBaseObject;
};

struct ListVisitor
{
    bool* pbResult;
    TESObjectREFR* pRef;
};

extern "C" void BGSListForm_ForEachInList_lambda_b3b0934e(TESForm* apList, ListVisitor* apVisitor);

// IsTargetRefAllowed
bool IsTargetRefAllowed(TESObjectREFR* apRef, TESForm* apAllowedTargetDefinition, bool abRecurseIntoLists)
{
    bool bresult = false;
    if (apAllowedTargetDefinition) {
        if (((bool (*)(TESForm*))apAllowedTargetDefinition->vtbl[0x170 / 8])(apAllowedTargetDefinition)) {
            bresult = apRef->pBaseObject == apAllowedTargetDefinition;
            return bresult;
        }
        uint8_t formType = apAllowedTargetDefinition->cFormType;
        if (formType == 4) {
            return ((bool (*)(BGSKeywordForm*, TESForm*, void*))apRef->keywordForm.vtbl[1])(&apRef->keywordForm, apAllowedTargetDefinition, 0);
        }
        if (abRecurseIntoLists && formType == 0x5E) {
            ListVisitor visitor;
            visitor.pbResult = &bresult;
            visitor.pRef = apRef;
            BGSListForm_ForEachInList_lambda_b3b0934e(apAllowedTargetDefinition, &visitor);
        }
        return bresult;
    }
    return false;
}
}   // namespace ns_IsTargetRefAllowed

// @f4 0x1406fb070  shared/ai/BGSProcedureSandbox.cpp:1460
namespace ns_BGSProcedureSandbox_lambda_b3b0934e_operator_call {
uint64_t IsTargetRefAllowed(uint64_t, uint64_t, uint32_t);

uint32_t BGSProcedureSandbox_lambda_b3b0934e_operator_call(uint64_t self, uint64_t pforEachForm)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint64_t callResult1 = IsTargetRefAllowed(value1, pforEachForm, 0);
    if (!(static_cast<uint8_t>(callResult1) == 0)) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self);
        *reinterpret_cast<uint8_t*>(value3) = 1;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureSandbox_lambda_b3b0934e_operator_call

// @f4 0x1406fb720  shared/ai/BGSProcedureSandbox.cpp:3956
namespace ns_UnitTestBGSProcedureSandbox {
struct BSFixedString {
    const char* data;
};

struct Obj {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct Val {
    void** vtbl;
    Obj* GetObj() {
        typedef Obj* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct Entry {
    const char* key;
    Val* val;
    Entry* next;
};

extern "C" {
    extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes;
    void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, const char* key, uint32_t seed);
}

struct Table {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    Entry* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    Entry* entries;

    Entry* Find(uint32_t h, const BSFixedString& key) {
        Entry* res = 0;
        if (entries) {
            Entry* cur = &entries[h & (capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key.data) {
                        res = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        return res;
    }
};

extern "C" Table* BSTSingletonImplicit_QInstance_IProcedure();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry() {
    Table* tbl = BSTSingletonImplicit_QInstance_IProcedure();
    const BSFixedString& k = BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes;
    uint32_t h;
    BSCRC32_GenerateCRC_uint64(&h, k.data, 0);
    Entry* found = tbl->Find(h, k);
    if (found && found->val) {
        Obj* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace ns_UnitTestBGSProcedureSandbox

// @f4 0x1406fb7e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureSandbox_lambda_2a29c028_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureSandbox_lambda_2a29c028_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureSandbox_lambda_2a29c028_operator_call

// @f4 0x1406fb860  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureSandbox_lambda_3c48fb1f_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureSandbox_lambda_3c48fb1f_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureSandbox_lambda_3c48fb1f_operator_call

// @f4 0x1406fb910  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureSandbox_lambda_f8cc4d5e_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedureSandbox_lambda_f8cc4d5e_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureSandbox_lambda_f8cc4d5e_operator_call

// @f4 0x1406fb930  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureSandbox_lambda_f8cc4d5e_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureSandbox_lambda_f8cc4d5e_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureSandbox_lambda_f8cc4d5e_helper_func_cdecl

// @f4 0x1406fb9c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureSandbox_lambda_e19bf426_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureSandbox_lambda_e19bf426_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedureSandbox_lambda_e19bf426_operator_call

// @f4 0x1406fba10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureSandbox_lambda_e19bf426_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureSandbox_lambda_e19bf426_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedureSandbox_lambda_e19bf426_helper_func_cdecl

// @f4 0x1406fba90  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureSandbox_lambda_2bb1ca08_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureSandbox_lambda_2bb1ca08_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureSandbox_lambda_2bb1ca08_operator_call

// @f4 0x1406fbad0  game/ai/AIProcess.h:1453
namespace ns_BGSProcedureSandbox_lambda_753ef7e3_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedureSandbox_lambda_753ef7e3_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureSandbox_lambda_753ef7e3_operator_call

// @f4 0x1406fbb10  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureSandbox_lambda_d053dd28_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureSandbox_lambda_d053dd28_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureSandbox_lambda_d053dd28_operator_call

// @f4 0x1406fbb60  bscore/BSTArray.inl:629
namespace ns_BSTArray_int_BSScrapArrayAllocator_Add_unsigned_int {
struct Object;
struct Elem1_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Elem1_8
{
	unsigned int u0;
};

unsigned int BSTArray_int_BSScrapArrayAllocator_Add_unsigned_int(Object* apThis, unsigned int aP0)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm18, capacity2, 4);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_8* v1 = (Elem1_8*)&((Elem1_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = (unsigned int)aP0;
	}
	}
	return r0;
}
}   // namespace ns_BSTArray_int_BSScrapArrayAllocator_Add_unsigned_int

// @f4 0x1406fbbc0  bscore/bstarrayalg.h:351
namespace ns_AddUnique_SandBoxTarget_BSTArrayHeapAllocator {

template <int IndexBits, int FlagBits>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};


namespace BGSSandbox
{
enum PROCEDURE
{
    kNone = 0
};
}

class SandBoxTarget
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    BGSSandbox::PROCEDURE eProcedure;
    int iBaseScore;
    unsigned int iFurnitureIndex;
    int iCachedScore;

    bool operator==(const SandBoxTarget& arOther) const
    {
        return hTarget.uiHandle == arOther.hTarget.uiHandle && eProcedure == arOther.eProcedure;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& arValue);
    const T& operator[](unsigned int auiIndex) const
    {
        return static_cast<const T*>(this->data)[auiIndex];
    }
    unsigned int Find(const T& arValue) const
    {
        unsigned int uiIndex = ~0u;
        for (unsigned int i = 0; i < this->size && uiIndex == ~0u; ++i)
        {
            if ((*this)[i] == arValue)
            {
                uiIndex = i;
            }
        }
        return uiIndex;
    }
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arValue);

// src: PC_PDB_2019 0x1406fbbc0
template <>
unsigned int AddUnique<SandBoxTarget, BSTArrayHeapAllocator>(
    BSTArray<SandBoxTarget, BSTArrayHeapAllocator>& arArray,
    const SandBoxTarget& arValue)
{
    unsigned int uiIndex = arArray.Find(arValue);
    if (uiIndex == ~0u)
    {
        uiIndex = arArray.Add(arValue);
    }
    return uiIndex;
}
}   // namespace ns_AddUnique_SandBoxTarget_BSTArrayHeapAllocator

// @f4 0x1406fbc30  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BGSProcedureSandbox {
template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;
    BSTTuple(const BSTTuple& rhs) : first(rhs.first), second(rhs.second) {}
};

typedef BSTTuple<unsigned int, float> Entry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x1406fbc30
void BSTArray<Entry, BSTArrayHeapAllocator>::ConstructItems<const Entry&>(
    unsigned aiStartIndex, unsigned aiCount, const Entry& aP0)
{
    Entry* next = static_cast<Entry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_BGSProcedureSandbox

// @f4 0x1406fbd70  bscore/bstarrayalg.h:197
namespace ns_Find_SandBoxTarget {
class SandBoxTarget {
public:
    bool operator==(const SandBoxTarget& other) const {
        return targetKey == other.targetKey && targetIndex == other.targetIndex;
    }
private:
    unsigned targetKey;
    unsigned targetIndex;
    unsigned char remainingData[12];
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->data)[index];
    }
};


template<class T, class F, class A, class V>
// src: PC_PDB_2019 0x1406fbd70
unsigned Find(const BSTArray<T, A>& arArray, const V& arValue, unsigned aiStartIndex, const F& arFunctor) {
    unsigned found = ~0u;
    const unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arFunctor(arArray[i], arValue))
            found = i;
    }
    return found;
}

typedef BSTArray<SandBoxTarget, BSTArrayHeapAllocator> Targets;
typedef ArrayEqualFunctor<SandBoxTarget, SandBoxTarget> Equal;
template unsigned Find<SandBoxTarget, Equal, BSTArrayHeapAllocator, SandBoxTarget>(
    const Targets&, const SandBoxTarget&, unsigned, const Equal&);
}   // namespace ns_Find_SandBoxTarget

// @f4 0x1406fbdd0  bscore/bstarrayalg.h:220
namespace ns_Find_SandBoxTarget_BSTArrayHeapAllocator_SandBoxTarget {
struct Entry
{
    uint32_t first;
    uint32_t second;
    uint8_t unknown008[0xc];
};

struct Object
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

int Find_SandBoxTarget_BSTArrayHeapAllocator_SandBoxTarget(Object* arArray, const uint32_t* arValue)
{
    int found = -1;
    uint32_t index = 0;
    uint32_t count = arArray->count;
    if (count != 0)
    {
        do
        {
            if (found != -1)
                break;
            Entry* entries = arArray->entries;
            if (entries[index].first == arValue[0] && entries[index].second == arValue[1])
                found = (int)index;
            ++index;
        } while (index < count);
    }
    return found;
}
}   // namespace ns_Find_SandBoxTarget_BSTArrayHeapAllocator_SandBoxTarget

// @f4 0x1406fbe20  shared/tesforms/gameplay/BGSListForm.h:75
namespace ns_BGSListForm_ForEachInList_lambda_b3b0934e {
struct Element
{
    uint8_t unknown000[0x8];
};

bool IsTargetRefAllowed(void* context, Element* element, uint32_t flags);

struct BGSListForm
{
    uint8_t unknown000[0x20];
    Element** ArrayOfForms_pBuffer;
    uint8_t unknown028[0x8];
    uint32_t ArrayOfForms_iSize;
};

struct Result
{
    uint8_t* found;
    void* unknown008;
};

void BGSListForm_ForEachInList_lambda_b3b0934e(BGSListForm* array, Result* arFunc)
{
    Element** begin = array->ArrayOfForms_iSize == 0 ? 0 : array->ArrayOfForms_pBuffer;
    Element** end = array->ArrayOfForms_iSize == 0 ? 0 : array->ArrayOfForms_pBuffer + array->ArrayOfForms_iSize;
    for (Element** entry = begin; entry != end; ++entry)
    {
        if (IsTargetRefAllowed(arFunc->unknown008, *entry, 0))
        {
            *arFunc->found = 1;
            break;
        }
    }
}
}   // namespace ns_BGSListForm_ForEachInList_lambda_b3b0934e

// @f4 0x1406fbeb0  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSProcedureSandbox {
class BGSProcedureSandbox;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(BSFixedString& key, IBSTCreator<IProcedure>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSandbox, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureSandbox, IProcedure > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IProcedure>* creator = this;
        BSTSingletonImplicit_QInstance_IProcedure()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BGSProcedureSandbox, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSandbox, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureSandbox, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSandbox, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureSandbox

// @f4 0x1406fbf00  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSProcedureSandbox {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_BGSProcedureSandbox;

FactoryBase* BSTSingletonImplicit_QInstance_IProcedure(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSProcedureSandbox(AutoRegisterFactory* object, void* aIdentifier) {
    object->vtable = &AutoRegisterFactory_vftable_BGSProcedureSandbox;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_IProcedure(object);
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(&base->field_08, aIdentifier, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureSandbox

// @f4 0x1406fbf50
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureSandboxParamTypes_ctor {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureSandboxParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray {
    ParamArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParameterArray {
    ParameterArray() { bPointerMode = false; }

    ParamArray ParametersA;  // 00
    bool                 bPointerMode;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase();

    ParameterArray  params;  // 08
    uint32_t             uiFlags;   // 28
    uint64_t             pFlagOverrides;   // 30
};

// A procedure with a fixed table of parameter types.  src: RTTI
template <class Base, const BGSProcedureParamInfo* PARAMS>
class BGSProcedureTyped : public Base {
public:
    BGSProcedureTyped();
    virtual ~BGSProcedureTyped();
};

template <class Base, const BGSProcedureParamInfo* PARAMS>
BGSProcedureTyped<Base, PARAMS>::BGSProcedureTyped()
{
}

template BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes>::BGSProcedureTyped();
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureSandboxParamTypes_ctor

// @f4 0x1406fbfb0  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_int_ctor_BGSProcedureSandbox {
// The same machine code as BSTArray<uint,BSScrapArrayAllocator>::BSTArray<uint,BSScrapArrayAllocator>(uint) (0x14004da30); the declarations below are named after that copy's types.

class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<uint, BSScrapArrayAllocator>
class UintScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    UintScrapBSTArray* BSScrapArray_int_ctor_BGSProcedureSandbox(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
UintScrapBSTArray* UintScrapBSTArray::BSScrapArray_int_ctor_BGSProcedureSandbox(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, sizeof(uint32_t));
    return this;
}
}   // namespace ns_BSScrapArray_int_ctor_BGSProcedureSandbox

// @f4 0x1406fc020  bscore/BSTArray.inl:56
namespace ns_BSTArray_int_BSScrapArrayAllocator_ctor_BGSProcedureSandbox {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<int, BSScrapArrayAllocator>
class IntScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    IntScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
IntScrapBSTArray* IntScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, sizeof(int32_t));
    return this;
}
}   // namespace ns_BSTArray_int_BSScrapArrayAllocator_ctor_BGSProcedureSandbox

// @f4 0x1406fc0f0  bscore/BSTArray.inl:43
namespace ns_BSTArray_SandBoxTarget_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_SandBoxTarget_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_SandBoxTarget_BSTArrayHeapAllocator_ctor

// @f4 0x1406fc110  bscore/BSTArray.inl:43
namespace ns_BSTArray_SandboxFurnitureInfo_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_SandboxFurnitureInfo_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_SandboxFurnitureInfo_BSTArrayHeapAllocator_ctor

// @f4 0x1406fc2c0  shared/ai/BGSProcedureSandbox.h:206
namespace ns_BGSProcedureSandbox_ctor {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureSandbox)


void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct ParameterArray
{
    ParameterArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BGSProcedureBaseUnknown28
{
    BGSProcedureBaseUnknown28() : count(0), data(0) {}

    uint32_t count;
    void* data;
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : Parameters_bPointerMode(false)
    {
    }
    virtual ~BGSProcedureBase();

    ParameterArray unknown08;
    bool Parameters_bPointerMode;
    BGSProcedureBaseUnknown28 unknown28;
};

// src: RTTI
class BGSProcedureSandbox : public BGSProcedureBase
{
public:
    BGSProcedureSandbox();
};

BGSProcedureSandbox::BGSProcedureSandbox()
{
}
}   // namespace ns_BGSProcedureSandbox_ctor

// @f4 0x1406fc370
namespace ns_SandboxFurnitureInfo_ctor_BGSProcedureSandbox_2 {
// SandboxFurnitureInfo_ctor_BGSProcedureSandbox_2: copies a procedure parameter record from a_other, taking a new reference to the
// shared target. Returns this record.

class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long refCount;
};

class TESIdleForm;
struct SandboxFurnitureInfo
{
    SandboxFurnitureInfo* SandboxFurnitureInfo_ctor_BGSProcedureSandbox_2(const SandboxFurnitureInfo& a_other);

    unsigned int uiCurrentPathToEntryIndex;
    BSPathingRequest* spPathToRequest;
    unsigned int CurrentPathToEntry_Position_x;
    unsigned int CurrentPathToEntry_Position_y;
    unsigned int CurrentPathToEntry_Position_z;
    TESIdleForm* CurrentPathToEntry_pIdle;
    void* CurrentPathToEntry_SubGraphID;
    unsigned int CurrentPathToEntry_fRotation;
    unsigned int CurrentPathToEntry_fLeftFootAnimTime;
    unsigned int CurrentPathToEntry_fRightFootAnimTime;
    unsigned int pad3c;
    unsigned int uiCurrentPathToMarkerID;
    unsigned int uiCurrentProcedureTargetIndex;
    bool bHasWalkingEnter;
};

SandboxFurnitureInfo* SandboxFurnitureInfo::SandboxFurnitureInfo_ctor_BGSProcedureSandbox_2(const SandboxFurnitureInfo& a_other)
{
    uiCurrentPathToEntryIndex = a_other.uiCurrentPathToEntryIndex;
    spPathToRequest = a_other.spPathToRequest;
    if (a_other.spPathToRequest) {
        _InterlockedIncrement(&a_other.spPathToRequest->refCount);
    }
    CurrentPathToEntry_Position_x = a_other.CurrentPathToEntry_Position_x;
    CurrentPathToEntry_Position_y = a_other.CurrentPathToEntry_Position_y;
    CurrentPathToEntry_Position_z = a_other.CurrentPathToEntry_Position_z;
    CurrentPathToEntry_pIdle = a_other.CurrentPathToEntry_pIdle;
    CurrentPathToEntry_SubGraphID = a_other.CurrentPathToEntry_SubGraphID;
    CurrentPathToEntry_fRotation = a_other.CurrentPathToEntry_fRotation;
    CurrentPathToEntry_fLeftFootAnimTime = a_other.CurrentPathToEntry_fLeftFootAnimTime;
    CurrentPathToEntry_fRightFootAnimTime = a_other.CurrentPathToEntry_fRightFootAnimTime;
    uiCurrentPathToMarkerID = a_other.uiCurrentPathToMarkerID;
    uiCurrentProcedureTargetIndex = a_other.uiCurrentProcedureTargetIndex;
    bHasWalkingEnter = a_other.bHasWalkingEnter;
    return this;
}
}   // namespace ns_SandboxFurnitureInfo_ctor_BGSProcedureSandbox_2

// @f4 0x1406fc3e0
namespace ns_AutoRegisterCreator_dtor_BGSProcedureSandbox {
// Object whose vtable is installed here (src: RTTI IBSTCreator<IProcedure>).
struct IBSTCreator_IProcedure {
    const void* const* vtable;
};

// vtable of IBSTCreator<IProcedure> (src: RTTI .?AU?$IBSTCreator@VIProcedure@@@@)
extern const void* const IBSTCreator_IProcedure_vftable[];

// src: RTTI (constructor of IBSTCreator<IProcedure> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_IProcedure(IBSTCreator_IProcedure* object)
{
    object->vtable = IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_AutoRegisterCreator_dtor_BGSProcedureSandbox

// @f4 0x1406fc3f0
namespace ns_AutoRegisterFactory_dtor_BGSProcedureSandbox {
// Object whose vtable is installed here (src: RTTI IBSTCreator<IProcedure>).
struct IBSTCreator_IProcedure {
    const void* const* vtable;
};

// vtable of IBSTCreator<IProcedure> (src: RTTI .?AU?$IBSTCreator@VIProcedure@@@@)
extern const void* const IBSTCreator_IProcedure_vftable[];

// src: RTTI (constructor of IBSTCreator<IProcedure> with nothing to do but install its vtable) (one of several per-unit copies installing this vtable, so the name carries the address)
void ConstructIBSTCreator_IProcedure(IBSTCreator_IProcedure* object)
{
    object->vtable = IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_AutoRegisterFactory_dtor_BGSProcedureSandbox

// @f4 0x1406fc400
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureSandboxParamTypes_dtor {
void BGSProcedureBase_dtor();

void BGSProcedureTyped_BGSProcedureBase_kProcedureSandboxParamTypes_dtor(void)
{
    BGSProcedureBase_dtor();
    return;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureSandboxParamTypes_dtor

// @f4 0x1406fc410
namespace ns_BGSTypedItem_BGSProcedureSandboxExecState_IProcedureTreeExecState_dtor {
// src: RTTI
class IProcedureTreeExecState
{
public:
    IProcedureTreeExecState() {}
    virtual ~IProcedureTreeExecState();

    void BGSTypedItem_BGSProcedureSandboxExecState_IProcedureTreeExecState_dtor();
};

// Installs the class vtable (the body of an empty constructor or destructor).
void IProcedureTreeExecState::BGSTypedItem_BGSProcedureSandboxExecState_IProcedureTreeExecState_dtor()
{
    this->IProcedureTreeExecState::IProcedureTreeExecState();
}
}   // namespace ns_BGSTypedItem_BGSProcedureSandboxExecState_IProcedureTreeExecState_dtor

// @f4 0x1406fc420
namespace ns_BSScrapArray_int_dtor {
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<int, BSScrapArrayAllocator>
struct IntArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_int_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void IntArrayScrap::BSScrapArray_int_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_int_dtor

// @f4 0x1406fc450  bscore/BSTArray.inl:155
namespace ns_BSTArray_int_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_int_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_int_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_int_BSScrapArrayAllocator_dtor

// @f4 0x1406fc480  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_dtor {
struct BSTTupleUintFloat;  // BSTTuple<uint,float>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTTuple<uint,float>, BSTArrayHeapAllocator>
struct BSTTupleUintFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTTupleUintFloatArray::BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_dtor

// @f4 0x1406fc4c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_SandBoxTarget_BSTArrayHeapAllocator_dtor {
struct SandBoxTarget;  // SandBoxTarget
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<SandBoxTarget, BSTArrayHeapAllocator>
struct SandBoxTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_SandBoxTarget_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void SandBoxTargetArray::BSTArray_SandBoxTarget_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_SandBoxTarget_BSTArrayHeapAllocator_dtor

// @f4 0x1406fc500  bscore/BSTArray.inl:155
namespace ns_BSTArray_SandboxFurnitureInfo_BSTArrayHeapAllocator_dtor {
struct Object;
struct Object2;
struct Object3;
struct BSPathingRequest;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object3
{
    BSPathingRequest* m0; // +0x0
};

struct BSPathingRequest
{
    virtual void unk0(int);
    int uiRefCount; // +0x8
};


void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(Object*);
void BSTArrayHeapAllocator_dtor(Object*);

void BSTArray_SandboxFurnitureInfo_BSTArrayHeapAllocator_dtor(Object* apArg1)
{
    Object3* value7 = (Object3*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object3* value6 = (Object3*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = &apArg1->m0->m8;
            int value2 = apArg1->m10;
            Object3* cur = (Object3*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                if (cur->m0 != 0)
                {
                    BSPathingRequest* value5 = cur->m0;
                    if (_InterlockedDecrement((long*)&cur->m0->uiRefCount) == 0)
                    {
                        value5->unk0(1);
                    }
                }
                cur = (Object3*)((uint8_t*)cur + 0x50);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value6 = cur;
        }
        BSTArrayHeapAllocator_Deallocate(apArg1);
        apArg1->m10 = 0;
        value7 = value6;
    }
    BSTArrayBase_dtor(&apArg1->m10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_SandboxFurnitureInfo_BSTArrayHeapAllocator_dtor

// @f4 0x1406fc580  bscore/bstbinaryheap.inl:48
namespace ns_BSTBinaryHeap_dtor_BSTTuple {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTBinaryHeap_dtor_BSTTuple(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTBinaryHeap_dtor_BSTTuple

// @f4 0x1406fc5c0
namespace ns_BSTDefaultBinaryHeap_dtor_BSTTuple {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTDefaultBinaryHeap_dtor_BSTTuple(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTDefaultBinaryHeap_dtor_BSTTuple

// @f4 0x1406fc610
namespace ns_BSTPriorityQueue_dtor_BSTTuple {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void BSTPriorityQueue_dtor_BSTTuple(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTPriorityQueue_dtor_BSTTuple

// @f4 0x1406fc7b0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureSandbox {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureSandbox(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedure_vftable;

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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureSandbox

// @f4 0x1406fc800
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureSandbox {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureSandbox(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedure_vftable;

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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureSandbox

// @f4 0x1406fc850
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureSandboxParamTypes {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureSandboxParamTypes(void* apArg1, int apArg2)
{
    BGSProcedureBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureSandboxParamTypes

// @f4 0x1406fc8b0
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureSandboxExecState {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSProcedureSandboxExecState(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IProcedureTreeExecState_vftable;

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
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureSandboxExecState

// @f4 0x1406fc900

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<BGSProcedureSandbox, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureSandbox_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}

// @f4 0x1406fc950
namespace ns_BGSProcedureSandbox_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureSandbox, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureSandbox
{
public:
	virtual ~BGSProcedureSandbox() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureSandbox_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureSandbox::BGSProcedureSandbox_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureSandbox::~BGSProcedureSandbox();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureSandbox_scalar_deleting_dtor

// @f4 0x1406fc9b0
namespace ns_BGSProcedureSandboxExecState_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureSandboxExecState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureSandboxExecState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSProcedureSandboxExecState_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSProcedureSandboxExecState_scalar_deleting_dtor

// @f4 0x1406fca10
namespace ns_SandboxFurnitureInfo_scalar_deleting_dtor {
class HeapManager;

extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void MemoryManager_Deallocate(HeapManager* manager, void* block, bool aligned);

class NiRefObject
{
public:
    virtual ~NiRefObject();

    long refCount;
};

struct SandboxFurnitureInfo
{
    SandboxFurnitureInfo* SandboxFurnitureInfo_scalar_deleting_dtor(uint32_t flags);

    void* unk00;
    NiRefObject* spPathToRequest;
};

// Releases the held reference and frees the holder when bit 0 of flags is set.
SandboxFurnitureInfo* SandboxFurnitureInfo::SandboxFurnitureInfo_scalar_deleting_dtor(uint32_t flags)
{
    NiRefObject* current = spPathToRequest;
    if (current && _InterlockedDecrement(&current->refCount) == 0) {
        delete current;
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_SandboxFurnitureInfo_scalar_deleting_dtor

// @f4 0x1406fca80  bscore/BSTArray.inl:602
namespace ns_BSTArray_int_BSScrapArrayAllocator_Add {
class ScrapHeap;

// BSTArray<int, BSScrapArrayAllocator>
struct IntArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(int&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t IntArrayScrap::Add(int&& amValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(int));
    new (&static_cast<int*>(data)[index]) int(amValue);
    return index;
}
}   // namespace ns_BSTArray_int_BSScrapArrayAllocator_Add

// @f4 0x1406fcae0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_Add {
// BSTTuple<uint,float>
struct BSTTupleUintFloat {
    BSTTupleUintFloat(const BSTTupleUintFloat& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint32_t value0;
    uint32_t value1;
};

// BSTArray<BSTTuple<uint,float>, BSTArrayHeapAllocator>
struct BSTTupleUintFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleUintFloat& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleUintFloatArray::Add(const BSTTupleUintFloat& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleUintFloat));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleUintFloat*>(data)[index]) BSTTupleUintFloat(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_Add

// @f4 0x1406fcb50  bscore/BSTArray.inl:584
namespace ns_BSTArray_SandBoxTarget_BSTArrayHeapAllocator_Add {
// SandBoxTarget
struct SandBoxTarget {
    SandBoxTarget(const SandBoxTarget& other)
    {
        value0 = other.value0;
        value1 = other.value1;
        value2 = other.value2;
        value3 = other.value3;
        value4 = other.value4;
    }

    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
    uint32_t value4;
};

// BSTArray<SandBoxTarget, BSTArrayHeapAllocator>
struct SandBoxTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const SandBoxTarget& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t SandBoxTargetArray::Add(const SandBoxTarget& aValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(SandBoxTarget));
    if (index != (uint32_t)-1) {
        new (&static_cast<SandBoxTarget*>(data)[index]) SandBoxTarget(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_SandBoxTarget_BSTArrayHeapAllocator_Add

// @f4 0x1406fcbd0  bscore/BSTArray.inl:602
namespace ns_BSTArray_SandboxFurnitureInfo_BSTArrayHeapAllocator_Add {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void* a_base, void* a_functor, uint32_t a_capacity, uint32_t a_elemSize);
extern void SandboxFurnitureInfo_ctor_BGSProcedureSandbox_2(void* a_elem, const void* a_src);

struct Functor {
    void* vftable;
    void* m_allocator;
};

struct Array {
    uint8_t* m_o00;
    uint32_t m_o08;
    uint32_t m_o0c;
    uint8_t m_o10[8];
};

uint32_t BSTArray_SandboxFurnitureInfo_BSTArrayHeapAllocator_Add(Array* a_this, const void* amValue) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.m_allocator = a_this;
    uint32_t idx = BSTArrayBase_AddUninitialized(a_this->m_o10, &functor, a_this->m_o08, 0x50);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
    uint8_t* elem = a_this->m_o00 + (static_cast<uint64_t>(idx) * 0x50);
    if (elem) {
        SandboxFurnitureInfo_ctor_BGSProcedureSandbox_2(elem, amValue);
    }
    return idx;
}
}   // namespace ns_BSTArray_SandboxFurnitureInfo_BSTArrayHeapAllocator_Add

// @f4 0x1406fcc50  bscore/BSTArray.inl:731
namespace ns_BSTArray_int_BSScrapArrayAllocator_AddUninitialized {
class ScrapHeap;

// BSTArray<int, BSScrapArrayAllocator>
struct IntArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IntArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(int) */);
}
}   // namespace ns_BSTArray_int_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1406fcc90  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_BSTTuple_uint_float {
struct BSTTupleUintFloat;  // BSTTuple<uint,float>

// BSTArray<BSTTuple<uint,float>, BSTArrayHeapAllocator>
struct BSTTupleUintFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleUintFloatArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTTuple<uint,float>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSTTuple_uint_float

// @f4 0x1406fccd0  bscore/BSTArray.inl:731
namespace ns_BSTArray_SandBoxTarget_BSTArrayHeapAllocator_AddUninitialized {
struct SandBoxTarget;  // SandBoxTarget

// BSTArray<SandBoxTarget, BSTArrayHeapAllocator>
struct SandBoxTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t SandBoxTargetArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 20  /* sizeof(SandBoxTarget) */);
}
}   // namespace ns_BSTArray_SandBoxTarget_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1406fcd10  bscore/BSTArray.inl:731
namespace ns_BSTArray_SandboxFurnitureInfo_BSTArrayHeapAllocator_AddUninitialized {
struct SandboxFurnitureInfo;  // SandboxFurnitureInfo

// BSTArray<SandboxFurnitureInfo, BSTArrayHeapAllocator>
struct SandboxFurnitureInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t SandboxFurnitureInfoArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 80  /* sizeof(SandboxFurnitureInfo) */);
}
}   // namespace ns_BSTArray_SandboxFurnitureInfo_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1406fcd50  bscore/BSTArray.inl:1188
namespace ns_BSTArray_int_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_int_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_int_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_int_BSScrapArrayAllocator_Clear

// @f4 0x1406fcd80  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_Clear {
struct BSTTupleUintFloat;  // BSTTuple<uint,float>

// BSTArray<BSTTuple<uint,float>, BSTArrayHeapAllocator>
struct BSTTupleUintFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTTupleUintFloatArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_Clear

// @f4 0x1406fcdb0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_SandBoxTarget_BSTArrayHeapAllocator_Clear {
struct SandBoxTarget;  // SandBoxTarget

// BSTArray<SandBoxTarget, BSTArrayHeapAllocator>
struct SandBoxTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void SandBoxTargetArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_SandBoxTarget_BSTArrayHeapAllocator_Clear

// @f4 0x1406fcde0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_SandboxFurnitureInfo_BSTArrayHeapAllocator_Clear {
struct BSPathingRequest {
    virtual void* Destroy(uint32_t flags);
    uint32_t uiRefCount;
};

struct Slot_BSTArray_SandboxFurnitureInfo_BSTArrayHeapAllocator_Clear {
    void* field0;
    BSPathingRequest* shared;
    void* field10;
    void* field18;
    void* field20;
    void* field28;
    void* field30;
    void* field38;
    void* field40;
    void* field48;
};

struct List_BSTArray_SandboxFurnitureInfo_BSTArrayHeapAllocator_Clear : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_SandboxFurnitureInfo_BSTArrayHeapAllocator_Clear(uint8_t freeMemory);
};

void List_BSTArray_SandboxFurnitureInfo_BSTArrayHeapAllocator_Clear::BSTArray_SandboxFurnitureInfo_BSTArrayHeapAllocator_Clear(uint8_t abFreeMemory)
{
    Slot_BSTArray_SandboxFurnitureInfo_BSTArrayHeapAllocator_Clear* slot = (Slot_BSTArray_SandboxFurnitureInfo_BSTArrayHeapAllocator_Clear*)data;
    if (slot) {
        if (size) {
            size_t n = size;
            do {
                BSPathingRequest* held = slot->shared;
                if (held) {
                    if (_InterlockedDecrement((long*)&held->uiRefCount) == 0)
                        held->Destroy(1);
                }
                ++slot;
                --n;
            } while (n);
        }
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_SandboxFurnitureInfo_BSTArrayHeapAllocator_Clear

// @f4 0x1406fce60  bscore/BSTArray.inl:1313
namespace ns_BSTArray_SandBoxTarget_BSTArrayHeapAllocator_ConstructDefaultItems {
struct Entry
{
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
    uint32_t value4;
};

struct EntryArray
{
    Entry* entries;
};

void BSTArray_SandBoxTarget_BSTArrayHeapAllocator_ConstructDefaultItems(EntryArray* object, uint32_t aiStartIndex, uint32_t aiCount)
{
    Entry* entry = &object->entries[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (entry != nullptr)
        {
            entry->value0 = 0;
            entry->value1 = 0xffffffff;
            entry->value2 = 0;
            entry->value3 = 0xffffffff;
            entry->value4 = 0;
        }
        ++entry;
    }
}
}   // namespace ns_BSTArray_SandBoxTarget_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x1406fcea0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_SandboxFurnitureInfo {
class FurnitureMarkerState;
extern FurnitureMarkerState* SubgraphIdentifier_ctor_BSSubGraphDataTypes(FurnitureMarkerState*) throw();

class FurnitureMarkerState {
public:
    FurnitureMarkerState() { SubgraphIdentifier_ctor_BSSubGraphDataTypes(this); }
private:
    void* marker;
    unsigned char markerData[16];
};

struct FurnitureHandle {
    FurnitureHandle() : value(0) {}
    unsigned value;
};

class BSPathingRequest;
class SandboxFurnitureInfo {
public:
    SandboxFurnitureInfo() : furniture(nullptr), markerIndex(-1), inUse(false) {}
private:
    FurnitureHandle handle;
    BSPathingRequest* furniture;
    unsigned char locationData[24];
    FurnitureMarkerState markerState;
    int markerIndex;
    unsigned markerFlags;
    bool inUse;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template <>
// src: PC_PDB_2019 0x1406fcea0
void BSTArray<SandboxFurnitureInfo, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    SandboxFurnitureInfo* next = static_cast<SandboxFurnitureInfo*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) SandboxFurnitureInfo;
}
}   // namespace ns_BSTArray_ConstructDefaultItems_SandboxFurnitureInfo

// @f4 0x1406fcfa0  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSProcedureSandbox_IProcedure_Destroy(void*, IProcedure* product)
{
    delete product;
}
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406fcfc0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_int_BSScrapArrayAllocator_DestructItems()
{
}

// @f4 0x1406fcfd0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x1406fcfe0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_SandBoxTarget_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x1406fcff0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_SandboxFurnitureInfo_BSTArrayHeapAllocator_DestructItems {
struct BSPathingRequest
{
    virtual void Destroy(uint32_t flags) throw();
    volatile long refCount;     // 0x08
};

struct Ptr
{
    BSPathingRequest* object;
    ~Ptr() throw()
    {
        BSPathingRequest* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Destroy(1);
    }
};
struct Element
{
    uint64_t pad00;
    Ptr object;    // 0x08
    char pad10[0x50 - 0x10];
};

struct Array
{
    Element* data;        // 0x00
};

void BSTArray_SandboxFurnitureInfo_BSTArrayHeapAllocator_DestructItems(Array* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    Element* element = &array->data[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
        element[i].~Element();
}
}   // namespace ns_BSTArray_SandboxFurnitureInfo_BSTArrayHeapAllocator_DestructItems

// @f4 0x1406fd120  shared/ai/BGSProcedure.h:354
namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureSandboxParamTypes {
extern const BGSProcedureParamInfo kProcedureSandboxParamTypes_2[];

uint8_t BGSProcedureTyped_GetParamRequired_kProcedureSandboxParamTypes(const void*, uint32_t iparamIndex)
{
    return kProcedureSandboxParamTypes_2[iparamIndex].type;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureSandboxParamTypes

// @f4 0x1406fd140  shared/ai/BGSProcedureSandbox.h:169
namespace ns_SandboxFurnitureInfo_GetPathRequest {
struct SandboxFurnitureInfo {
    uint64_t unk00;
    uint8_t unk08;
    void* GetPathRequest();
};

void* SandboxFurnitureInfo::GetPathRequest() {
    return &unk08;
}
}   // namespace ns_SandboxFurnitureInfo_GetPathRequest

// @f4 0x1406fd150  shared/ai/BGSProcedureSandbox.h:173
namespace ns_SandboxFurnitureInfo_GetPathToData {
struct SandboxFurnitureInfo;
struct EntryPoint;
struct Arg2;

struct SandboxFurnitureInfo
{
	char pad00[0x10];
	unsigned int CurrentPathToEntry_Position_x;
	unsigned int CurrentPathToEntry_Position_y;
	unsigned int CurrentPathToEntry_Position_z;
	char pad1c[0x4];
	unsigned __int64 CurrentPathToEntry_pIdle;
	unsigned __int64 CurrentPathToEntry_SubGraphID;
	unsigned int CurrentPathToEntry_fRotation;
	unsigned int CurrentPathToEntry_fLeftFootAnimTime;
	unsigned int CurrentPathToEntry_fRightFootAnimTime;
	char pad3c[0x4];
	unsigned int uiCurrentPathToMarkerID;
    void GetPathToData(EntryPoint* apArg1, Arg2* apArg2);
};

struct EntryPoint
{
	unsigned int Position_x;
	unsigned int Position_y;
	unsigned int Position_z;
	char pad0c[0x4];
	unsigned __int64 pIdle;
	unsigned __int64 SubGraphID;
	unsigned int fRotation;
	unsigned int fLeftFootAnimTime;
	unsigned int fRightFootAnimTime;
};

struct Arg2
{
	unsigned int u0;
};

void SandboxFurnitureInfo::GetPathToData(EntryPoint* arEntryPoint, Arg2* auiMarkerID)
{
	arEntryPoint->Position_x = CurrentPathToEntry_Position_x;
	arEntryPoint->Position_y = CurrentPathToEntry_Position_y;
	arEntryPoint->Position_z = CurrentPathToEntry_Position_z;
	arEntryPoint->pIdle = CurrentPathToEntry_pIdle;
	arEntryPoint->SubGraphID = CurrentPathToEntry_SubGraphID;
	arEntryPoint->fRotation = CurrentPathToEntry_fRotation;
	arEntryPoint->fLeftFootAnimTime = CurrentPathToEntry_fLeftFootAnimTime;
	arEntryPoint->fRightFootAnimTime = CurrentPathToEntry_fRightFootAnimTime;
	unsigned int u402 = uiCurrentPathToMarkerID;
	auiMarkerID->u0 = u402;
}
}   // namespace ns_SandboxFurnitureInfo_GetPathToData

// @f4 0x1406fd190  shared/ai/BGSProcedureSandbox.cpp:1415
class TESQuest;

TESQuest* SandBoxRefEvalFilter::GetQuest() {
    return pQuest;
}

// @f4 0x1406fd1a0  shared/ai/BGSProcedureSandbox.cpp:1417

// src: reasoned - field accessor at offset 0x20
float SandBoxRefEvalFilter::GetRadius()
{
    return fRadius;
}

// @f4 0x1406fd1b0  shared/ai/BGSProcedureSandbox.cpp:1416

BGSProcedureSandboxExecState* SandBoxRefEvalFilter::GetSandBoxActorPackageData() {
    return pPackData;
}

// @f4 0x1406fd1c0  shared/ai/BGSProcedureSandbox.h:215
namespace ns_BGSProcedureSandbox_GetSandbox {
class BGSProcedureSandbox;

bool BGSProcedureSandbox_GetSandbox(const BGSProcedureSandbox*)
{
    return true;
}
}   // namespace ns_BGSProcedureSandbox_GetSandbox

// @f4 0x1406fd1d0  shared/ai/BGSProcedureSandbox.h:294
namespace ns_BGSProcedureSandboxExecState_GetSandboxProcedure {
struct BGSProcedureSandboxExecState
{
    uint8_t unk00[0x68];
    uint32_t eProcedure; // 0x68
    uint32_t GetSandboxProcedure() const;
};

// Returns the 32-bit field at offset 0x68.
uint32_t BGSProcedureSandboxExecState::GetSandboxProcedure() const
{
    return eProcedure;
}
}   // namespace ns_BGSProcedureSandboxExecState_GetSandboxProcedure

// @f4 0x1406fd1e0  shared/ai/BGSProcedureSandbox.h:126
// Returns the 32-bit value stored at offset 4 of the object.
// src: reasoned name from the field read
int SandBoxTarget_GetSandboxProcedure(int* object)
{
    return object[1];
}

// @f4 0x1406fd1f0  shared/ai/BGSProcedureSandbox.h:125
int* SandBoxTarget_GetTarget(const int* src, int* dst)
{
    *dst = *src;
    return dst;
}

// @f4 0x1406fd200  shared/ai/BGSProcedureSandbox.h:174
struct SandboxFurnitureInfo {
    uint64_t unk00;
    uint64_t spPathToRequest;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t CurrentPathToEntry_pIdle;
    uint64_t CurrentPathToEntry_SubGraphID;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint8_t bHasWalkingEnter;
    unsigned int HasWalkingEnter();
};

unsigned int SandboxFurnitureInfo::HasWalkingEnter() {
    return bHasWalkingEnter;
}

// @f4 0x1406fd210  bscore/BSTArray.inl:1486
namespace ns_BSTArray_int_BSScrapArrayAllocator_InitialReserve {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_int_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_int_BSScrapArrayAllocator_InitialReserve(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, 4);
}
}   // namespace ns_BSTArray_int_BSScrapArrayAllocator_InitialReserve

// @f4 0x1406fd250  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_BGSProcedureSandbox {
extern const char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
void BSTArrayBase_InitialReserve(void* storage, const DispatchView* view, uint32_t index, uint32_t width);

void BSTArray_InitialReserve_BGSProcedureSandbox(void* self, uint32_t aiReserveSize)
{
    DispatchView view = { BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, self };
    BSTArrayBase_InitialReserve(static_cast<unsigned char*>(self) + 0x10, &view, aiReserveSize, 8);
}
}   // namespace ns_BSTArray_InitialReserve_BGSProcedureSandbox

// @f4 0x1406fd290  game/ai/Actor.h:1148
extern "C" float Actor_GetFloatHeight();

extern "C" bool Actor_IsFloating()
{
    float val = Actor_GetFloatHeight();
    return (val > 0.0f);
}

// @f4 0x1406fd2e0  bscore/bstbinaryheap.inl:353
namespace ns_BSTBinaryHeap_MoveDown_BSTTuple {
// src: reasoned name, an item and its heap priority.
struct PriorityHeapEntry {
    uint32_t item;
    float priority;
};

// src: reasoned name, an array-backed binary heap.
struct PriorityHeap : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t SiftDown(uint32_t index);
};

// src: reasoned name, moves an entry down the heap and returns its final index.
uint32_t PriorityHeap::SiftDown(uint32_t aiIndex)
{
    if (aiIndex >= size / 2) {
        return aiIndex;
    }

    PriorityHeapEntry tempBuffer;
    memcpy_s(&tempBuffer, sizeof(tempBuffer), &static_cast<PriorityHeapEntry*>(data)[aiIndex], sizeof(tempBuffer));

    const uint32_t startIndex = aiIndex;
    while (aiIndex < size / 2) {
        uint32_t child = 2 * aiIndex + 1;
        if (child < size - 1) {
            const uint32_t right = child + 1;
            const PriorityHeapEntry* entries = static_cast<const PriorityHeapEntry*>(data);
            if (!(entries[right].priority >= entries[child].priority)) {
                child = right;
            }
        }

        PriorityHeapEntry* entries = static_cast<PriorityHeapEntry*>(data);
        if (!(tempBuffer.priority >= entries[child].priority)) {
            break;
        }

        memcpy_s(&entries[aiIndex], sizeof(tempBuffer), &entries[child], sizeof(tempBuffer));
        aiIndex = child;
    }

    if (aiIndex != startIndex) {
        memcpy_s(&static_cast<PriorityHeapEntry*>(data)[aiIndex], sizeof(tempBuffer), &tempBuffer, sizeof(tempBuffer));
    }

    return aiIndex;
}
}   // namespace ns_BSTBinaryHeap_MoveDown_BSTTuple

// @f4 0x1406fd3d0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_MoveItems {
struct BSTTupleUintFloat;  // BSTTuple<uint,float>

// BSTArray<BSTTuple<uint,float>, BSTArrayHeapAllocator>
struct BSTTupleUintFloatArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTTupleUintFloatArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(BSTTuple<uint,float>) */);
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_MoveItems

// @f4 0x1406fd400  bscore/BSTArray.inl:1478
namespace ns_BSTArray_SandBoxTarget_BSTArrayHeapAllocator_MoveItems {
struct SandBoxTarget;  // SandBoxTarget

// BSTArray<SandBoxTarget, BSTArrayHeapAllocator>
struct SandBoxTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void SandBoxTargetArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 20  /* sizeof(SandBoxTarget) */);
}
}   // namespace ns_BSTArray_SandBoxTarget_BSTArrayHeapAllocator_MoveItems

// @f4 0x1406fd430  bscore/bstbinaryheap.inl:313
// addr: 0x1406fd430
// src: public symbol name, PC_PDB_2019 0x1406fd430

struct Tuple
{
    unsigned int first;
    float second;
};

struct Heap
{
    Tuple* data;
};

unsigned int BSTBinaryHeap_MoveUp_BSTTuple(Heap* self, unsigned int aiIndex)
{
    if (aiIndex == 0)
        return 0;

    Tuple tempBuffer;
    memcpy_s(&tempBuffer, sizeof(tempBuffer), &self->data[aiIndex], sizeof(tempBuffer));
    unsigned int origIndex = aiIndex;
    while (aiIndex > 0)
    {
        unsigned int parent = (aiIndex - 1) >> 1;
        if (tempBuffer.second >= self->data[parent].second)
            break;
        memcpy_s(&self->data[aiIndex], sizeof(tempBuffer), &self->data[parent], sizeof(tempBuffer));
        aiIndex = parent;
    }
    if (aiIndex != origIndex)
        memcpy_s(&self->data[aiIndex], sizeof(tempBuffer), &tempBuffer, sizeof(tempBuffer));
    return aiIndex;
}

// @f4 0x1406fd560  bscore/bstbinaryheap.inl:106
namespace ns_BSTBinaryHeap_PopImpl_BSTTuple {
// A heap of pointers kept in the engine's dynamic array, the top element first.
struct PointerHeap : BSTArrayHeapAllocator, BSTArrayBase {
    bool BSTBinaryHeap_PopImpl_BSTTuple();
    void BSTBinaryHeap_MoveDown_BSTTuple(uint32_t index);

    void** items() { return static_cast<void**>(data); }

    // Removes count elements at an index without keeping the order: the gap is filled from the end.
    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t after = size - index - count;
        uint32_t moved = after < count ? after : count;
        uint32_t source = size - moved;
        MoveItems(data, index, source, moved, sizeof(void*));
        size -= count;
    }

    void RemoveLast() { --size; }
};

// Removes the top element; false when the heap is empty.  With more than one element the last one takes the
// top's place and BSTBinaryHeap_MoveDown_BSTTuple moves it down to where it belongs.
bool PointerHeap::BSTBinaryHeap_PopImpl_BSTTuple()
{
    if (size == 0) {
        return false;
    }
    if (size == 1) {
        RemoveFast(0, 1);
        return true;
    }
    void** first = &items()[0];
    void** last = &items()[size - 1];
    void* top = *first;
    *first = *last;
    *last = top;
    RemoveLast();
    BSTBinaryHeap_MoveDown_BSTTuple(0);
    return true;
}
}   // namespace ns_BSTBinaryHeap_PopImpl_BSTTuple

// @f4 0x1406fd5f0  bscore/bstbinaryheap.inl:144
namespace ns_BSTBinaryHeap_PushImpl_BSTTuple {
// bstarray-template.h: BSTArray<T, Allocator>, the engine's dynamic array template, written over the shared base
// types of kit include/BSTArray.h (standards Q5: BSTArrayBase, BSTArrayHeapAllocator and BSTArrayAllocatorFunctor
// come from there and are never redefined here).
//
// Layout (PC_PDB_2019 class records: 24 bytes for the heap form, 32 for the scrap form, header bscore/bstarray.h):
//   class BSTArray<T, A> : public A, public BSTArrayBase    A at +0, BSTArrayBase (size) after it
//   BSTArrayHeapAllocator  { void* data; uint32_t capacity; }                     BSTArrayBase at +0x10
//   BSScrapArrayAllocator  { ScrapHeap* heap; void* data; uint32_t capacity; }    BSTArrayBase at +0x18
//
// Member and parameter names are the game's (PC_PDB_2019): Add(aValue) in a const& and an && form, AddUninitialized()
// and DestructItems(aiStartIndex, aiCount) (both private), Clear(abFreeMemory), the copy constructor (out of line).
// Every member is inline, so a function that uses them gets the code the game's compiler inlined. An out-of-line copy
// of a member is matched by explicit instantiation under its real name, e.g.
//   class bhkPhysicsSystem;
//   // src: PC_PDB_2019 0x141d93e40
//   template uint32_t BSTArray<bhkPhysicsSystem*, BSScrapArrayAllocator>::Add(bhkPhysicsSystem* const&);
// (forward declarations are enough for pointer elements), or by a FUN_ wrapper that calls the member.
//
// The base constructors and destructors are out of line in the game, but kit BSTArray.h does not declare them yet, so
// they are called by placeholder (as the kit header says). That is exact for functions WITHOUT an exception frame.
// Functions WITH a frame, and the append sites of rule R1450, need the kit change in the notes at the end.
//
// Needs, before this text: #include "f4_common.h", #include <new>, #include "BSTArray.h".

// ---------------------------------------------------------------------------------------------------------------
// Out-of-line base constructors and destructors (bound in the shared symbol map under their real names).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator()
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator() (protected)
void BSTArrayBase_ctor(BSTArrayBase* base);                 // BSTArrayBase::BSTArrayBase()
void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase::~BSTArrayBase() (protected)

// ---------------------------------------------------------------------------------------------------------------
// The thread scrap-heap allocator. Its constructor is inline in the game (three zero stores); Deallocate is out of
// line (0x141b114b0, bound by name). No destructor runs for it.  src: RTTI (class key), PC_PDB_2019 (Deallocate)
class ScrapHeap;

// Allocator-specific halves of the BSTArray constructor and destructor (overloads, so no traits types are needed).
inline void BSTArrayConstructAllocator(BSTArrayHeapAllocator* allocator) { BSTArrayHeapAllocator_ctor(allocator); }
inline void BSTArrayConstructAllocator(BSScrapArrayAllocator*) {}
inline void BSTArrayDestroyAllocator(BSTArrayHeapAllocator* allocator) { BSTArrayHeapAllocator_dtor(allocator); }
inline void BSTArrayDestroyAllocator(BSScrapArrayAllocator*) {}

// ---------------------------------------------------------------------------------------------------------------
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // In a constructor body the compiler null-tests `this` before converting it to a base pointer (measured: 53 bytes
    // instead of 32). The base subobject starts at its only member, so its address is taken there instead. This goes
    // away with the kit change (base constructors declared): then the body is empty.
    BSTArray()
    {
        BSTArrayConstructAllocator(this);
        BSTArrayBase_ctor(reinterpret_cast<BSTArrayBase*>(&size));
    }

    ~BSTArray()
    {
        Clear(true);
        BSTArrayBase_dtor(this);
        BSTArrayDestroyAllocator(this);
    }

    // Out of line in the game (one per element type, bound by its real name where the symbol map has it, e.g.
    // BSTArray<NVFlex::DebrisTemplate*>::BSTArray(const BSTArray&) at 0x140260820).
    BSTArray(const BSTArray& aRhs);

    T& operator[](uint32_t aIndex) const { return static_cast<T*>(this->data)[aIndex]; }

    // push_back: grow by one through the allocator's functor, then copy-construct in place unless the grow failed.
    uint32_t Add(const T& aValue)
    {
        uint32_t index = AddUninitialized();
        if (index != 0xFFFFFFFF) {
            new (&static_cast<T*>(this->data)[index]) T(aValue);
        }
        return index;
    }

    // The rvalue overload. It has no -1 test in the game (0x141ce8f70, 0x1402617d0, 0x141d7a2e0); with no move
    // constructor in T it copy-constructs.
    uint32_t Add(T&& aValue)
    {
        uint32_t index = AddUninitialized();
        new (&static_cast<T*>(this->data)[index]) T(aValue);
        return index;
    }

    // Destroys the items, frees the block only when asked; the size drops to 0 either way (if there is a block).
    void Clear(bool abFreeMemory)
    {
        if (this->data) {
            DestructItems(0, size);
            if (abFreeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }

    // BSTArrayBase::MoveItems over this array's block and element size.
    void MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
    {
        BSTArrayBase::MoveItems(this->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(T));
    }

private:
    // The capacity is read before the functor is built: the other order moves `this` to rax (measured, 0x14005f340).
    // (The EH-framed copies, e.g. 0x141d2f7c0, have the other order; they need the kit change anyway.)
    uint32_t AddUninitialized()
    {
        uint32_t capacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
    }

    // Exactly this loop: a count-down, an end pointer or a do/while each give a different size (measured, 0x14005f400).
    void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        T* item = static_cast<T*>(this->data) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            item[i].~T();
        }
    }
};

// ---------------------------------------------------------------------------------------------------------------
// Notes
// - Kit change that unlocks the rest (measured with a local copy of the kit header carrying it): declare in
//   kit BSTArray.h
//     BSTArrayHeapAllocator();            protected: ~BSTArrayHeapAllocator();     (0x141b10fd0, 0x141b11250)
//     BSTArrayBase();                     protected: ~BSTArrayBase();              (0x141b10d00, 0x141b10fc0)
//     IAllocatorFunctor: virtual ~IAllocatorFunctor() {}    (the vtables' fourth entry, the scalar deleting dtor)
//   and drop the placeholders here (empty constructor body, destructor body Clear(true) only). Measured: the EH-framed
//   constructor 0x141d23650, destructor 0x141d236d0, scrap destructor 0x142935d80 and Add 0x141d344e0 match; the
//   R1450 append site 0x1402617d0 matches (the functor's base destructor gives the IAllocatorFunctor vtable store);
//   and the non-EH copies 0x140e0d490, 0x141722190, 0x141d93e40, 0x140010660, 0x1406fd5f0 still match (checked
//   without /EHsc, as the verifier does). That covers rule R1450 (1,074 open functions) and the EH-framed users (112).
// - NiPointer<T> elements: the copy constructor that matches the game stores the pointer, re-reads the source,
//   counts, and stores again (0x141da2df0).
// - Near miss: Clear of NiPointer elements (0x14005f380, 0x141da3020): only the register-save slots differ (the game
//   leaves `this`'s home slot unused); not solved by six spellings of Clear and four of DestructItems.

template <class T1, class T2>
struct BSTTuple {
    BSTTuple(const BSTTuple& aRhs) : first(aRhs.first), second(aRhs.second) {}

    T1 first;
    T2 second;
};

namespace TupleUtils {
    template <class T1, class T2> class SecondObjectGreaterThanOperator;
}

template <class T, class Compare, class Allocator>
class BSTBinaryHeap : public BSTArray<T, Allocator> {
protected:
    bool PushImpl(const T& aValue);
    uint32_t MoveUp(uint32_t aiIndex);
};

// src: PC_PDB_2019 0x1406fd5f0
template <class T, class Compare, class Allocator>
bool BSTBinaryHeap<T, Compare, Allocator>::PushImpl(const T& arElement)
{
    uint32_t index = this->Add(arElement);
    bool added = index != 0xFFFFFFFF;
    if (added) {
        MoveUp(index);
    }
    return added;
}

template bool BSTBinaryHeap<BSTTuple<uint32_t, float>, TupleUtils::SecondObjectGreaterThanOperator<uint32_t, float>, BSTArrayHeapAllocator>::PushImpl(const BSTTuple<uint32_t, float>&);
}   // namespace ns_BSTBinaryHeap_PushImpl_BSTTuple

// @f4 0x1406fd6e0  shared/ai/BGSProcedure.h:342
namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureSandboxParamTypes {
extern const BGSProcedureParamInfo kProcedureSandboxParamTypes_2[];

const char* BGSProcedureTyped_QExpectedParamName_kProcedureSandboxParamTypes(const void*, uint32_t iparamIndex)
{
    return kProcedureSandboxParamTypes_2[iparamIndex].name;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureSandboxParamTypes

// @f4 0x1406fd700  shared/ai/BGSProcedure.h:336
namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureSandboxParamTypes {
struct IndexedObjectRecord { void* object; void* metadata; void* context; };
extern IndexedObjectRecord kProcedureSandboxParamTypes_0_pTypeCheck[];
// src: reasoned name; reads the object pointer from a fixed table of three-pointer records.
void* GetIndexedObjectRecord(void* context, unsigned int iparamIndex)
{
    return kProcedureSandboxParamTypes_0_pTypeCheck[iparamIndex].object;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureSandboxParamTypes

// @f4 0x1406fd720  shared/ai/BGSProcedure.h:348
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureSandboxParamTypes {
// BGSProcedureTyped_QExpectedParamTypeName_kProcedureSandboxParamTypes: calls virtual function 1 of the object in entry a_index of the table kProcedureSandboxParamTypes_0_pTypeCheck.
// src: reasoned (name unknown)
class IPackageDataTypeCheck {
public:
    virtual void Unk00();
    virtual void GetTypeName();  // 08
};

struct Entry {
    IPackageDataTypeCheck* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry kProcedureSandboxParamTypes_0_pTypeCheck[];

struct Object {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_kProcedureSandboxParamTypes(uint32_t a_index);
};

void Object::BGSProcedureTyped_QExpectedParamTypeName_kProcedureSandboxParamTypes(uint32_t iparamIndex)
{
    kProcedureSandboxParamTypes_0_pTypeCheck[iparamIndex].object->GetTypeName();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureSandboxParamTypes

// @f4 0x1406fd740  bscore/bstsingleton.h:200
namespace ns_BSTSingletonSDM_QInstance_BGSSceneFillerSingleton {
extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton;

uint64_t BSTSingletonSDM_QInstance_BGSSceneFillerSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton;
}
}   // namespace ns_BSTSingletonSDM_QInstance_BGSSceneFillerSingleton

// @f4 0x1406fd750  bscore/bstsingleton.h:138
namespace ns_BSTSingletonSDMBase_QInstance_BGSSceneFillerSingleton {
extern "C" uint64_t BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton;

uint64_t BSTSingletonSDMBase_QInstance_BGSSceneFillerSingleton()
{
    return BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_BGSSceneFillerSingleton

// @f4 0x1406fd760  bscore/bstsingleton.h:81
namespace ns_BSTSingletonSDMBase_QInstancePtr_BGSSceneFillerSingleton {
// Returns the address of the static data object bound at this address.
extern "C" const char BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton;

const char* BSTSingletonSDMBase_QInstancePtr_BGSSceneFillerSingleton()
{
    return &BSTSingletonSDMBase_pinstanceS_BGSSceneFillerSingleton;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_BGSSceneFillerSingleton

// @f4 0x1406fd770  shared/ai/BGSProcessContext.h:252
// Reasoned: whether the first flag (0x10) is set and the second (0x11) clear.
struct BGSProcessContext_QNodeFailed_Object
{
    bool BGSProcessContext_QNodeFailed() const;

    uint8_t unk00[0x10];
    bool    first;  // 0x10
    bool    second; // 0x11
};

bool BGSProcessContext_QNodeFailed_Object::BGSProcessContext_QNodeFailed() const
{
    if (first && !second)
        return true;
    return false;
}

// @f4 0x1406fd790  bscore/bstpriorityqueue.h:169
// Stand-in for the object whose field at 0x10 is read.
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    int32_t unk10;
};

int32_t BSTPriorityQueue_QSize(UnkObject* self) {
    return self->unk10;
}

// @f4 0x1406fd7a0  bscore/bstbinaryheap.inl:296
// Reads the word at offset 0x10 of the object.
// src: reasoned name from the field offset it reads
int BSTBinaryHeap_QSizeImpl(int* object)
{
    return object[4];
}

// @f4 0x1406fd7b0  bspathfinding/BSPathingStart.h:87
// Returns the float at offset 0x30 of the object, the twelfth float slot.
float BSPathingStart_QTangent(float* fields)
{
    return fields[12];
}

// @f4 0x1406fd7c0  bspathfinding/BSPathingStart.h:91
struct BSPathingStart {
    void* unk00;
    void* unk08;
    BSNavmeshInfo* Location_pNavMesh;
    void* Location_pNavMeshes;
    BSPathingCell* Location_spCell;
    uint8_t b28;
    uint8_t b29;
    uint8_t Location_uiFlags;
    uint8_t Location_uiClientData;
    uint32_t QTangentType() const;
};

uint32_t BSPathingStart::QTangentType() const
{
    return Location_uiClientData & 3;
}

// @f4 0x1406fd7d0  shared/ai/BGSProcedure.h:313
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureSandboxParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureSandboxParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureSandboxParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureSandboxParamTypes_QType

// @f4 0x1406fd7e0  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_BGSProcedureSandboxExecState_IProcedureTreeExecState_QType {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureSandboxExecState;

class BGSProcedureSandboxExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureSandboxExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureSandboxExecState, IProcedureTreeExecState>::QType() const
{
    return BGSTypedItem_TypeName_BGSProcedureSandboxExecState;
}
}   // namespace ns_BGSTypedItem_BGSProcedureSandboxExecState_IProcedureTreeExecState_QType

// @f4 0x1406fd7f0  shared/ai/BGSProcedure.h:314
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureSandboxParamTypes_QTypeS {
// Returns the address of the static data object bound at this address.
extern "C" const char BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes;

const char* BGSProcedureTyped_BGSProcedureBase_kProcedureSandboxParamTypes_QTypeS()
{
    return &BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureSandboxParamTypes_QTypeS

// @f4 0x1406fd800  shared/ai/BGSProcedureSandbox.h:298
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0xEA.
uint8_t BGSProcedureSandboxExecState_QUseOwnedOnly(void* object)
{
    return *(static_cast<char*>(object) + 0xEA);
}

// @f4 0x1406fd810  bscore/BSTArray.inl:1146
void BSTArray_BSTTuple_unsigned_int_float_BSTArrayHeapAllocator_RemoveFast_BGSProcedureSandbox(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x1406fd870  bscore/BSTArray.inl:1146
void BSTArray_SandBoxTarget_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 20);
    array->elements.size -= count;
}

// @f4 0x1406fda10  bscore/BSTArray.inl:380
namespace ns_BSTArray_SandBoxTarget_BSTArrayHeapAllocator_SetSize {
struct SandBoxTarget;  // SandBoxTarget
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<SandBoxTarget, BSTArrayHeapAllocator>
struct SandBoxTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_SandBoxTarget_BSTArrayHeapAllocator_ConstructDefaultItems(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool SandBoxTargetArray::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        result = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, 20  /* sizeof(SandBoxTarget) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, 20  /* sizeof(SandBoxTarget) */);
        }
        if (result) {
            BSTArray_SandBoxTarget_BSTArrayHeapAllocator_ConstructDefaultItems(size, aiNewSize - size);
        }
    } else if (aiNewSize >= size) {
        BSTArray_SandBoxTarget_BSTArrayHeapAllocator_ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}
}   // namespace ns_BSTArray_SandBoxTarget_BSTArrayHeapAllocator_SetSize

// @f4 0x1406fdab0  bscore/BSTArray.inl:380
namespace ns_BSTArray_SandboxFurnitureInfo_BSTArrayHeapAllocator_SetSize {
// addr: 0x1406fdab0
// src: public symbol name, PC_PDB_2019 0x1406fdab0

struct BSPathingRequest {
    virtual void DeleteThis(uint32_t flags);
    volatile long refCount;
};

class SandboxFurnitureInfo {
public:
    char pad[8];
    BSPathingRequest* ref;
    char pad2[0x50 - 0x10];

    ~SandboxFurnitureInfo() {
        BSPathingRequest* r = ref;
        if (r && _InterlockedDecrement(&r->refCount) == 0)
            r->DeleteThis(1);
    }
};

class SandboxFurnitureInfoArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* a, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* a, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
void BSTArray_ConstructDefaultItems_SandboxFurnitureInfo(SandboxFurnitureInfoArray* arr, uint32_t index, uint32_t count);
void BSTArray_SandboxFurnitureInfo_BSTArrayHeapAllocator_DestructItems(SandboxFurnitureInfoArray* arr, uint32_t index, uint32_t count);

bool BSTArray_SandboxFurnitureInfo_BSTArrayHeapAllocator_SetSize(SandboxFurnitureInfoArray* arr, uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        if (arr->data) {
            SandboxFurnitureInfo* items = (SandboxFurnitureInfo*)arr->data;
            uint32_t n = arr->size;
            for (uint32_t i = 0; i < n; ++i)
                items[i].~SandboxFurnitureInfo();
            arr->size = 0;
        }
    } else if (aiNewSize == arr->size) {
        ok = true;
    } else {
        if (aiNewSize > arr->capacity) {
            if (arr->capacity == 0)
                ok = BSTArrayHeapAllocator_Allocate(arr, aiNewSize, sizeof(SandboxFurnitureInfo));
            else
                ok = BSTArrayHeapAllocator_Reallocate(arr, aiNewSize, arr->size, 0, 0, sizeof(SandboxFurnitureInfo));
            if (ok)
                BSTArray_ConstructDefaultItems_SandboxFurnitureInfo(arr, arr->size, aiNewSize - arr->size);
        } else if (aiNewSize < arr->size) {
            BSTArray_SandboxFurnitureInfo_BSTArrayHeapAllocator_DestructItems(arr, aiNewSize, arr->size - aiNewSize);
        } else {
            BSTArray_ConstructDefaultItems_SandboxFurnitureInfo(arr, arr->size, aiNewSize - arr->size);
        }
    }
    if (ok)
        arr->size = aiNewSize;
    return ok;
}
}   // namespace ns_BSTArray_SandboxFurnitureInfo_BSTArrayHeapAllocator_SetSize

// @f4 0x142a5e940  bsmain/bspointerhandlemanager.h:615
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureSandbox();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureSandbox() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureSandbox);
}

// @f4 0x142a5e970  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureSandbox()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a5e980  bscore/bstsingleton.h:138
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

// @f4 0x142a5e9d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureSandbox {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureSandbox();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureSandbox()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureSandbox);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureSandbox

// @f4 0x142a5e9e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureSandbox {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureSandbox();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureSandbox()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureSandbox);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureSandbox

// @f4 0x142a5e9f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureSandbox {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureSandbox();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureSandbox()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureSandbox);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureSandbox

// @f4 0x142a5ea00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureSandbox {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureSandbox();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureSandbox()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureSandbox);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureSandbox

// @f4 0x142a5ea10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureSandbox {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureSandbox();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureSandbox()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureSandbox);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureSandbox

// @f4 0x142a5ea20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureSandbox {
// Registers the onexit handler with the CRT registration routine.
extern "C" int atexit_atonexit(void* function);
extern "C" char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureSandbox;

int register_onexit_handler()  // src: reasoned name - onexit registration thunk
{
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureSandbox);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureSandbox

// @f4 0x142a5ea30  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureSandbox {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureSandbox();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureSandbox()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureSandbox);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureSandbox

// @f4 0x142a5ea50  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes_BGSProcedureSandbox {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes_BGSProcedureSandbox();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes_BGSProcedureSandbox()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes_BGSProcedureSandbox);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes_BGSProcedureSandbox

// @f4 0x142a5ea70  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_BGSProcedureSandbox {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_BGSProcedureSandbox();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_BGSProcedureSandbox()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_BGSProcedureSandbox);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_BGSProcedureSandbox

// @f4 0x142a5ea90  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes_BGSProcedureSandbox {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes_BGSProcedureSandbox();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes_BGSProcedureSandbox()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes_BGSProcedureSandbox);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes_BGSProcedureSandbox

// @f4 0x142a5eab0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes_BGSProcedureSandbox {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes_BGSProcedureSandbox();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes_BGSProcedureSandbox()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes_BGSProcedureSandbox);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes_BGSProcedureSandbox

// @f4 0x142a5ead0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes_BGSProcedureSandbox {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes_BGSProcedureSandbox();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes_BGSProcedureSandbox()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes_BGSProcedureSandbox);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes_BGSProcedureSandbox

// @f4 0x142a5eaf0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes_BGSProcedureSandbox {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes_BGSProcedureSandbox();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes_BGSProcedureSandbox()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes_BGSProcedureSandbox);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes_BGSProcedureSandbox

// @f4 0x142a5eb10  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSProcedureSandbox {
extern unsigned char BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSProcedureSandbox();

void init_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSProcedureSandbox()
{
    BSFixedString_ctor(BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSProcedureSandbox);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSProcedureSandbox

// @f4 0x142a5eb30  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureSandbox {
extern unsigned char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureSandbox();

void init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureSandbox()
{
    BSFixedString_ctor(BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureSandbox);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureSandbox

// @f4 0x142a5eb50  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureSandbox {
extern unsigned char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureSandbox();

void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureSandbox()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureSandbox);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureSandbox

// @f4 0x142a5eb70  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName_BGSProcedureSandbox {
extern unsigned char BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName_BGSProcedureSandbox();

void init_BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName_BGSProcedureSandbox()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName_BGSProcedureSandbox);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName_BGSProcedureSandbox

// @f4 0x142a5eb90  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_BGSProcedureSandbox {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureSandboxExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_BGSProcedureSandbox();

void init_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_BGSProcedureSandbox()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureSandboxExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_BGSProcedureSandbox);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_BGSProcedureSandbox

// @f4 0x142a5ebb0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureSitSleepExecState_BGSProcedureSandbox {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureSitSleepExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureSitSleepExecState_BGSProcedureSandbox();

void init_BGSTypedItem_TypeName_BGSProcedureSitSleepExecState_BGSProcedureSandbox()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureSitSleepExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureSitSleepExecState_BGSProcedureSandbox);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureSitSleepExecState_BGSProcedureSandbox

// @f4 0x142a5ebd0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureSandbox {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeProcedure[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureSandbox();

void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureSandbox()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureSandbox);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureSandbox

// @f4 0x142a5ebf0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureSandbox {
extern unsigned char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureSandbox();

void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureSandbox()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureSandbox);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureSandbox

// @f4 0x142a5ec10  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureSandbox {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureSandbox();

void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureSandbox()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureSandbox);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureSandbox

// @f4 0x142a5ec30  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureSandbox {
extern unsigned char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureSandbox();

void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureSandbox()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureSandbox);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureSandbox

// @f4 0x142a5ec50  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureSandbox {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureSandbox();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureSandbox()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureSandbox);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureSandbox

// @f4 0x142a5ec70  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureSandbox {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureSandbox();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureSandbox()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureSandbox);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureSandbox

// @f4 0x142a5ec90  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureSandbox {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureSandbox();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureSandbox()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureSandbox);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureSandbox

// @f4 0x142a5ecb0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureSandbox {
extern unsigned char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureSandbox();

void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureSandbox()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureSandbox);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureSandbox

// @f4 0x142a5ecd0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureSandbox {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureSandbox();

void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureSandbox()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureSandbox);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureSandbox

// @f4 0x142a5ecf0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState_BGSProcedureSandbox {
extern InternedString BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState;
void atexit_BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState_BGSProcedureSandbox();

InternedString* BSFixedString_ctor(InternedString* string);
int atexit_atonexit(void (*cleanup)());

int init_BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState_BGSProcedureSandbox()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState);
    return atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState_BGSProcedureSandbox);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState_BGSProcedureSandbox

// @f4 0x142a5ed10  shared/ai/BGSTypedItem.h:57
// dynamic initializer for 'BGSTypedItem<BGSProcedureWanderExecState,IProcedureTreeExecState>::TypeName'  // src: PDB 1.10.155

extern unsigned char BGSTypedItem_TypeName_BGSProcedureWanderExecState[];                 // TypeName fixed string

void BSFixedString_ctor(void* self);                        // BSFixedString::BSFixedString  // src: PDB 1.10.155
__int64 atexit_atonexit(__int64 callback);               // register an atexit callback
void atexit_BGSTypedItem_TypeName_BGSProcedureWanderExecState_BGSProcedureSandbox();                                  // atexit destructor for TypeName  // src: PDB 1.10.155

__int64 init_BGSTypedItem_TypeName_BGSProcedureWanderExecState_BGSProcedureSandbox()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureWanderExecState);
    return atexit_atonexit((__int64)atexit_BGSTypedItem_TypeName_BGSProcedureWanderExecState_BGSProcedureSandbox);
}

// @f4 0x142a5ed30  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSProcedureSandbox {
extern float DEG_1_BGSProcedureSandbox;
extern float real_41700000;
extern float DEG_15_BGSProcedureSandbox;

void init_DEG_15_BGSProcedureSandbox()
{
	DEG_15_BGSProcedureSandbox = real_41700000 * DEG_1_BGSProcedureSandbox;
}
}   // namespace ns_init_DEG_15_BGSProcedureSandbox

// @f4 0x142a5ed50  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSProcedureSandbox {
extern float DEG_TO_RAD_BGSProcedureSandbox;
extern float DEG_1_BGSProcedureSandbox;

void init_DEG_1_BGSProcedureSandbox()
{
    DEG_1_BGSProcedureSandbox = DEG_TO_RAD_BGSProcedureSandbox;
}
}   // namespace ns_init_DEG_1_BGSProcedureSandbox

// @f4 0x142a5ed70  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSProcedureSandbox[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureSandbox()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureSandbox, 0);
}

// @f4 0x142a5eea0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureSandbox {
extern float fHk2BSScaleSC_BGSProcedureSandbox;
extern float fBS2HkScaleSC_BGSProcedureSandbox;

float init_bhkConvert_fBS2HkScaleSC_BGSProcedureSandbox()
{
    fBS2HkScaleSC_BGSProcedureSandbox = 1.0f / fHk2BSScaleSC_BGSProcedureSandbox;
    return 1.0f / fHk2BSScaleSC_BGSProcedureSandbox;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureSandbox

// @f4 0x142a5eec0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureSandbox {
extern float DEG_15_BGSProcedureSandbox;
extern float fMaxAngleToConsiderForwardC_BGSProcedureSandbox;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureSandbox()
{
    fMaxAngleToConsiderForwardC_BGSProcedureSandbox = DEG_15_BGSProcedureSandbox;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureSandbox

// @f4 0x142a5eee0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureSandbox {
extern float DEG_15_BGSProcedureSandbox;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureSandbox;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureSandbox()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureSandbox = DEG_15_BGSProcedureSandbox;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureSandbox

// @f4 0x142a5ef00  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureSandbox {
extern float DEG_1_BGSProcedureSandbox;
extern float fSmallAngleS_BGSProcedureSandbox;

void init_Movement_Constants_fSmallAngleS_BGSProcedureSandbox()
{
    fSmallAngleS_BGSProcedureSandbox = DEG_1_BGSProcedureSandbox;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureSandbox

// @f4 0x142a5ef20  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureSandbox {
extern float DEG_1_BGSProcedureSandbox;
extern float fSmallAngleSpeedS_BGSProcedureSandbox;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureSandbox()
{
    fSmallAngleSpeedS_BGSProcedureSandbox = DEG_1_BGSProcedureSandbox;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureSandbox

// @f4 0x142a5efb0  shared/ai/BGSProcedureSandbox.cpp:238
namespace ns_init_kProcedureSandboxParamTypes {
struct PackageDataTypeCheck {
    const void* dispatch;
};

struct PackageParameter {
    const char* name;
    const PackageDataTypeCheck* type;
    bool required;
};

extern PackageParameter kProcedureSandboxParamTypes_2[];
int atexit_atonexit(void (*cleanup)());

extern unsigned BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation;
extern PackageDataTypeCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
extern const void* const BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation[];
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation();

static inline const PackageDataTypeCheck* GetLocationType()
{
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation.dispatch = BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation);
    }
    return &BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
}

extern unsigned BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool;
extern PackageDataTypeCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
extern const void* const BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable[];
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool();

static inline const PackageDataTypeCheck* GetBoolType()
{
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool.dispatch = BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    return &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
}

extern unsigned BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat;
extern PackageDataTypeCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
extern const void* const BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable[];
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat();

static inline const PackageDataTypeCheck* GetFloatType()
{
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat.dispatch = BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    return &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
}

extern unsigned BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector;
extern PackageDataTypeCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector;
extern const void* const BGSPackageDataTypeCheck_vftable_BGSPackageDataTargetSelector[];
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector();

static inline const PackageDataTypeCheck* GetTargetSelectorType()
{
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTargetSelector |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector.dispatch = BGSPackageDataTypeCheck_vftable_BGSPackageDataTargetSelector;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector);
    }
    return &BGSPackageDataTypeCheck_Instance_BGSPackageDataTargetSelector;
}

void init_kProcedureSandboxParamTypes()
{
    kProcedureSandboxParamTypes_2[0].type = GetLocationType();
    kProcedureSandboxParamTypes_2[0].required = true;

    kProcedureSandboxParamTypes_2[1].name = "AllowEating";
    kProcedureSandboxParamTypes_2[1].type = GetBoolType();
    kProcedureSandboxParamTypes_2[1].required = true;

    kProcedureSandboxParamTypes_2[2].name = "AllowSleeping";
    kProcedureSandboxParamTypes_2[2].type = GetBoolType();
    kProcedureSandboxParamTypes_2[2].required = true;

    kProcedureSandboxParamTypes_2[3].name = "AllowConversation";
    kProcedureSandboxParamTypes_2[3].type = GetBoolType();
    kProcedureSandboxParamTypes_2[3].required = true;

    kProcedureSandboxParamTypes_2[4].name = "AllowIdleMarkers";
    kProcedureSandboxParamTypes_2[4].type = GetBoolType();
    kProcedureSandboxParamTypes_2[4].required = true;

    kProcedureSandboxParamTypes_2[5].name = "AllowSitting";
    kProcedureSandboxParamTypes_2[5].type = GetBoolType();
    kProcedureSandboxParamTypes_2[5].required = true;

    kProcedureSandboxParamTypes_2[6].name = "AllowWandering";
    kProcedureSandboxParamTypes_2[6].type = GetBoolType();
    kProcedureSandboxParamTypes_2[6].required = true;

    kProcedureSandboxParamTypes_2[7].name = "WanderPreferredPath";
    kProcedureSandboxParamTypes_2[7].type = GetBoolType();
    kProcedureSandboxParamTypes_2[7].required = false;

    kProcedureSandboxParamTypes_2[8].name = "Energy";
    kProcedureSandboxParamTypes_2[8].type = GetFloatType();
    kProcedureSandboxParamTypes_2[8].required = false;

    kProcedureSandboxParamTypes_2[9].name = "AllowSpecialFurniture";
    kProcedureSandboxParamTypes_2[9].type = GetBoolType();
    kProcedureSandboxParamTypes_2[9].required = false;

    kProcedureSandboxParamTypes_2[10].name = "MinWanderDistance";
    kProcedureSandboxParamTypes_2[10].type = GetFloatType();
    kProcedureSandboxParamTypes_2[10].required = false;

    kProcedureSandboxParamTypes_2[11].name = "BeSceneFiller";
    kProcedureSandboxParamTypes_2[11].type = GetBoolType();
    kProcedureSandboxParamTypes_2[11].required = false;

    kProcedureSandboxParamTypes_2[12].name = "UseOwnedOnly";
    kProcedureSandboxParamTypes_2[12].type = GetBoolType();
    kProcedureSandboxParamTypes_2[12].required = false;

    kProcedureSandboxParamTypes_2[13].name = "AllowedTargets";
    kProcedureSandboxParamTypes_2[13].type = GetTargetSelectorType();
    kProcedureSandboxParamTypes_2[13].required = false;

    kProcedureSandboxParamTypes_2[14].name = "HeightUp";
    kProcedureSandboxParamTypes_2[14].type = GetFloatType();
    kProcedureSandboxParamTypes_2[14].required = false;

    kProcedureSandboxParamTypes_2[15].name = "HeightDown";
    kProcedureSandboxParamTypes_2[15].type = GetFloatType();
    kProcedureSandboxParamTypes_2[15].required = false;
}
}   // namespace ns_init_kProcedureSandboxParamTypes

// @f4 0x142a5f450  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureSandbox {
extern float fBS2HkScaleSC_BGSProcedureSandbox;
extern float vBS2HkScaleSC_BGSProcedureSandbox;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedureSandbox;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedureSandbox;

void init_bhkConvert_vBS2HkScaleSC_BGSProcedureSandbox()
{
	vBS2HkScaleSC_BGSProcedureSandbox = fBS2HkScaleSC_BGSProcedureSandbox;
	vBS2HkScaleSC_m128_f32_1_BGSProcedureSandbox = fBS2HkScaleSC_BGSProcedureSandbox;
	vBS2HkScaleSC_m128_f32_2_BGSProcedureSandbox = fBS2HkScaleSC_BGSProcedureSandbox;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureSandbox

// @f4 0x142a5f480  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureSandbox {
extern float fHk2BSScaleSC_BGSProcedureSandbox;
extern float vHk2BSScaleSC_BGSProcedureSandbox;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedureSandbox;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedureSandbox;

void init_bhkConvert_vHk2BSScaleSC_BGSProcedureSandbox()
{
	vHk2BSScaleSC_BGSProcedureSandbox = fHk2BSScaleSC_BGSProcedureSandbox;
	vHk2BSScaleSC_m128_f32_1_BGSProcedureSandbox = fHk2BSScaleSC_BGSProcedureSandbox;
	vHk2BSScaleSC_m128_f32_2_BGSProcedureSandbox = fHk2BSScaleSC_BGSProcedureSandbox;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureSandbox

// @f4 0x142bbb540
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureSandbox {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureSandbox()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureSandbox

// @f4 0x142bbb5a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureSandbox {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureSandbox()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureSandbox

// @f4 0x142bbb5b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureSandbox {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureSandbox()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureSandbox

// @f4 0x142bbb5c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureSandbox {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureSandbox()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureSandbox

// @f4 0x142bbb5d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureSandbox {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureSandbox()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureSandbox

// @f4 0x142bbb5e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureSandbox {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureSandbox()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureSandbox

// @f4 0x142bbb5f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureSandbox {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureSandbox()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureSandbox

// @f4 0x142bbb600
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureSandbox {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureSandbox() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureSandbox

// @f4 0x142bbb610
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes_BGSProcedureSandbox {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes_BGSProcedureSandbox() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureEatParamTypes_BGSProcedureSandbox

// @f4 0x142bbb620
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_BGSProcedureSandbox {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_BGSProcedureSandbox() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSandboxParamTypes_BGSProcedureSandbox

// @f4 0x142bbb630
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes_BGSProcedureSandbox {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes_BGSProcedureSandbox() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes_BGSProcedureSandbox

// @f4 0x142bbb640
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes_BGSProcedureSandbox {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes_BGSProcedureSandbox() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes_BGSProcedureSandbox

// @f4 0x142bbb650
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes_BGSProcedureSandbox {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes_BGSProcedureSandbox() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes_BGSProcedureSandbox

// @f4 0x142bbb660
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes_BGSProcedureSandbox {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes_BGSProcedureSandbox() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureWanderParamTypes_BGSProcedureSandbox

// @f4 0x142bbb670
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSProcedureSandbox {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSProcedureSandbox() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPrimitive_BGSAIWorldLocation_TypeName_BGSProcedureSandbox

// @f4 0x142bbb680
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureSandbox {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureSandbox() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureSandbox

// @f4 0x142bbb690
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureSandbox {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureSandbox() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureSandbox

// @f4 0x142bbb6a0
namespace ns_atexit_BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName_BGSProcedureSandbox {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName_BGSProcedureSandbox() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureEatExecState_IProcedureTreeExecState_TypeName_BGSProcedureSandbox

// @f4 0x142bbb6b0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_BGSProcedureSandbox {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureSandboxExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_BGSProcedureSandbox() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureSandboxExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureSandboxExecState_BGSProcedureSandbox

// @f4 0x142bbb6c0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureSitSleepExecState_BGSProcedureSandbox {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureSitSleepExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureSitSleepExecState_BGSProcedureSandbox() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureSitSleepExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureSitSleepExecState_BGSProcedureSandbox

// @f4 0x142bbb6d0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureSandbox {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureSandbox() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureSandbox

// @f4 0x142bbb6e0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureSandbox() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }

// @f4 0x142bbb6f0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureSandbox {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureSandbox() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureSandbox

// @f4 0x142bbb700
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureSandbox {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureSandbox() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureSandbox

// @f4 0x142bbb710
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureSandbox {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureSandbox() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureSandbox

// @f4 0x142bbb720
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureSandbox {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureSandbox() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureSandbox

// @f4 0x142bbb730
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureSandbox {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureSandbox() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureSandbox

// @f4 0x142bbb740
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureSandbox {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureSandbox() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureSandbox

// @f4 0x142bbb750
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureSandbox {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureSandbox() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureSandbox

// @f4 0x142bbb760
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState_BGSProcedureSandbox {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState_BGSProcedureSandbox() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState_BGSProcedureSandbox

// @f4 0x142bbb770
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureWanderExecState_BGSProcedureSandbox {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureWanderExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureWanderExecState_BGSProcedureSandbox() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureWanderExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureWanderExecState_BGSProcedureSandbox

// @f4 0x142bbb780
namespace ns_atexit_BGSProcedureSandbox_InitSDM_autoRegBGSProcedureSandbox {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureSandbox;

void atexit_BGSProcedureSandbox_InitSDM_autoRegBGSProcedureSandbox()
{
    autoRegBGSProcedureSandbox = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedureSandbox_InitSDM_autoRegBGSProcedureSandbox
