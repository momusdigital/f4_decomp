// Functions of game/ai/TESActionData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MagicTarget.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <emmintrin.h>
#include "MemoryManager.h"
#include <stddef.h>
#include <stdint.h>
#include <windows.h>
#include <new>
#include "shared/ConstructedObject.h"
#include "shared/EntryManager.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "ActorState.h"
#include "TESObjectREFR.h"
#include "types/BGSAction.h"

// @f4 0x140f1e6c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESActionData_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool TESActionData_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_TESActionData_lambda_3917b636_operator_call

// @f4 0x140f1e710  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESActionData_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool TESActionData_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_TESActionData_lambda_4b841932_operator_call

// @f4 0x140f1e820  game/ai/TESActionData.cpp:30
namespace ns_TESActionData_GetActorState {
// The actor state of the action's reference at +8: when it is an actor (ACHR), its ActorState base; otherwise null.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (TESForm); formType after CommonLibF4 TESForms.h
class TESForm
{
public:
    virtual ~TESForm();

    unsigned char spRef_m_pObject[0x12];
    uint8_t formType;   // 1A (ENUM_FORM_ID: 0x41 is kACHR)
};

// src: RTTI (TESObjectREFR); its bases and members up to +0x110 as one block
class TESObjectREFR : public TESForm
{
public:
    unsigned char unknown020[0xF0];
};



// src: RTTI (Actor; TESObjectREFR at +0, MagicTarget at +0x110, ActorState at +0x128)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: RTTI (TESActionData; bases BGSActionData, ActionInput); the reference field is named by its offset
class TESActionData
{
public:
    virtual ~TESActionData();
    ActorState* GetActorState() const;

    TESObjectREFR* spRef_m_pObject;   // 008
};

ActorState* TESActionData::GetActorState() const
{
    TESObjectREFR* reference = spRef_m_pObject;
    Actor* actor = NULL;
    if (reference)
        actor = reference->formType == 0x41 ? static_cast<Actor*>(reference) : NULL;
    return actor;
}
}   // namespace ns_TESActionData_GetActorState

// @f4 0x140f1e850  game/ai/TESActionData.cpp:39
namespace ns_TESActionData_GetActionQueue {
class TESActionData;

int TESActionData_GetActionQueue(const TESActionData*)
{
    return 0;
}
}   // namespace ns_TESActionData_GetActionQueue

// @f4 0x140f1e860  game/ai/TESActionData.cpp:48
// Hands out a value.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void Unknown43();
    virtual void Unknown44();
    virtual void Unknown45();
    virtual void Unknown46();
    virtual void Unknown47();
    virtual void Unknown48();
    virtual void Unknown49();
    virtual void Unknown50();
    virtual void Unknown51();
    virtual void Unknown52();
    virtual void Unknown53();
    virtual void Unknown54();
    virtual void Unknown55();
    virtual void Unknown56();
    virtual void Unknown57();
    virtual void Unknown58();
    virtual void Unknown59();
    virtual void Unknown60();
    virtual void Unknown61();
    virtual void Unknown62();
    virtual void Unknown63();
    virtual void Unknown64();
    virtual void Unknown65();
    virtual void Unknown66();
    virtual void Unknown67();
    virtual void Unknown68();
    virtual void Unknown69();
    virtual void Unknown70();
    virtual void Unknown71();
    virtual void Unknown72();
    virtual void Unknown73();
    virtual void Unknown74();
    virtual void Unknown75();
    virtual void Unknown76();
    virtual void Unknown77();
    virtual void Unknown78();
    virtual void Unknown79();
    virtual void Unknown80();
    virtual void Unknown81();
    virtual void Unknown82();
    virtual void Unknown83();
    virtual void Unknown84();
    virtual void Unknown85();
    virtual void Unknown86();
    virtual void* Get() = 0;  // vtable +0x2b8
};

// An object with an optional part at +0x8.  src: reasoned name
struct Owner {
    char unknown000[0x8];
    Part* part;

    void* TESActionData_GetAnimationSequencer();
};

// The part's value, or null when there is no part.
void* Owner::TESActionData_GetAnimationSequencer()
{
    return part ? part->Get() : 0;
}

// @f4 0x140f1e880  game/ai/TESActionData.cpp:69
extern void* BSTSingletonSDMBase_pinstanceS_ActorMediator;
void ActorMediator_DoAction(void*, void*);

void TESActionData_DoIt(void* apArg1)
{
    ActorMediator_DoAction(BSTSingletonSDMBase_pinstanceS_ActorMediator, apArg1);
}

// @f4 0x140f1e8a0  bsmain/BSQueuedResourceCollection.h:216
struct Pair { int value; };

Pair* TESActionData_lambda_c9b19c4a_ctor(Pair* self, Pair* other)
{
    self->value = other->value;
    return self;
}

// @f4 0x140f1e8b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESActionData_lambda_c9b19c4a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool TESActionData_lambda_c9b19c4a_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_TESActionData_lambda_c9b19c4a_operator_call

// @f4 0x140f1e930  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESActionData_lambda_0cbff03c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool TESActionData_lambda_0cbff03c_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_TESActionData_lambda_0cbff03c_operator_call

// @f4 0x140f1e9c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESActionData_lambda_379bbe13_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESActionData_lambda_379bbe13_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESActionData_lambda_379bbe13_operator_call

// @f4 0x140f1e9e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESActionData_lambda_379bbe13_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool TESActionData_lambda_379bbe13_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESActionData_lambda_379bbe13_helper_func_cdecl

// @f4 0x140f1ea30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESActionData_lambda_f3f84950_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESActionData_lambda_f3f84950_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESActionData_lambda_f3f84950_operator_call

// @f4 0x140f1ea80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESActionData_lambda_f3f84950_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESActionData_lambda_f3f84950_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESActionData_lambda_f3f84950_helper_func_cdecl

// @f4 0x140f1eae0  game/ai/TESActionData.h:38
// Base constructor of the object.
void BGSActionData_ctor(ConstructedObject* object);

extern const char TESActionData_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* TESActionData_ctor(ConstructedObject* object)
{
    BGSActionData_ctor(object);
    object->vtable = &TESActionData_vftable;
    return object;
}

// @f4 0x140f1eb10  game/ai/TESActionData.h:37
namespace ns_TESActionData_CopyTo {
class TESIdleForm;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount> class BSTSmartPointer { T* object; };
namespace BSStringPool { struct Entry; }

class BSFixedString {
public:
    BSFixedString& operator=(const BSFixedString& source);
private:
    BSStringPool::Entry* entry;
};

class ActionInput {
protected:
    virtual ~ActionInput();
    void CopyTo(ActionInput& result) const;

private:
    enum ACTIONPRIORITY : unsigned int;
    struct Data { unsigned int value; };

    BSTSmartPointer<TESObjectREFR, BSTSmartPointerIntrusiveRefCount> ref;
    BSTSmartPointer<TESObjectREFR, BSTSmartPointerIntrusiveRefCount> targetRef;
    BGSAction* action;
    ACTIONPRIORITY priority;
    Data data;
};

class ActionOutput {
public:
    BSFixedString animEvent;
    BSFixedString targetAnimEvent;
    enum SequenceType { kNoSequence, kSequence, kSequenceEnd };
    SequenceType sequenceType;
    TESIdleForm* idleSequence;
    TESIdleForm* selectedIdle;
    unsigned int sequenceIndex;

    void CopyTo(ActionOutput& result) const
    {
        result.animEvent = animEvent;
        result.sequenceType = sequenceType;
        const unsigned int index = sequenceIndex;
        result.idleSequence = idleSequence;
        result.sequenceIndex = index;
    }
};

class BGSActionData : public ActionInput, public ActionOutput {
    unsigned int flags;
};

class TESActionData : public BGSActionData {
protected:
    void CopyTo(BGSActionData& result) const;
};

// src: PC_PDB_2019 0x140f1eb10
void TESActionData::CopyTo(BGSActionData& result) const
{
    ActionInput::CopyTo(result);
    ActionOutput::CopyTo(result);
}
}   // namespace ns_TESActionData_CopyTo

// @f4 0x142aade50  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESActionData {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESActionData();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESActionData() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESActionData);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESActionData

// @f4 0x142aade80  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TESActionData()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142aade90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESActionData {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESActionData();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESActionData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESActionData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESActionData

// @f4 0x142aadea0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESActionData {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESActionData();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESActionData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESActionData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESActionData

// @f4 0x142aadeb0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESActionData {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESActionData();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESActionData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESActionData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESActionData

// @f4 0x142aadec0  bscore/bscoremath.h:47
extern float DEG_1_TESActionData;
extern float real_41700000;
extern float DEG_15_TESActionData;

void init_DEG_15_TESActionData()
{
	DEG_15_TESActionData = real_41700000 * DEG_1_TESActionData;
}

// @f4 0x142aadee0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_TESActionData {
extern float DEG_TO_RAD_TESActionData;
extern float DEG_1_TESActionData;

void init_DEG_1_TESActionData()
{
    DEG_1_TESActionData = DEG_TO_RAD_TESActionData;
}
}   // namespace ns_init_DEG_1_TESActionData

// @f4 0x142aadf00  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_TESActionData[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TESActionData()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TESActionData, 0);
}

// @f4 0x142aadf10  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_TESActionData {
extern float fHk2BSScaleSC_TESActionData;
extern float fBS2HkScaleSC_TESActionData;

float init_bhkConvert_fBS2HkScaleSC_TESActionData()
{
    fBS2HkScaleSC_TESActionData = 1.0f / fHk2BSScaleSC_TESActionData;
    return 1.0f / fHk2BSScaleSC_TESActionData;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TESActionData

// @f4 0x142aadf30  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESActionData {
extern float DEG_15_TESActionData;
extern float fMaxAngleToConsiderForwardC_TESActionData;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TESActionData()
{
    fMaxAngleToConsiderForwardC_TESActionData = DEG_15_TESActionData;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TESActionData

// @f4 0x142aadf50  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_TESActionData {
extern float DEG_1_TESActionData;
extern float fSmallAngleS_TESActionData;

void init_Movement_Constants_fSmallAngleS_TESActionData()
{
    fSmallAngleS_TESActionData = DEG_1_TESActionData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TESActionData

// @f4 0x142aadf70  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESActionData {
extern float DEG_1_TESActionData;
extern float fSmallAngleSpeedS_TESActionData;

void init_Movement_Constants_fSmallAngleSpeedS_TESActionData()
{
    fSmallAngleSpeedS_TESActionData = DEG_1_TESActionData;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TESActionData

// @f4 0x142aadf90  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_TESActionData {
extern float fBS2HkScaleSC_TESActionData;
extern float vBS2HkScaleSC_TESActionData;
extern float vBS2HkScaleSC_m128_f32_1_TESActionData;
extern float vBS2HkScaleSC_m128_f32_2_TESActionData;

void init_bhkConvert_vBS2HkScaleSC_TESActionData()
{
	vBS2HkScaleSC_TESActionData = fBS2HkScaleSC_TESActionData;
	vBS2HkScaleSC_m128_f32_1_TESActionData = fBS2HkScaleSC_TESActionData;
	vBS2HkScaleSC_m128_f32_2_TESActionData = fBS2HkScaleSC_TESActionData;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TESActionData

// @f4 0x142aadfc0  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_TESActionData;
extern float vHk2BSScaleSC_TESActionData;
extern float vHk2BSScaleSC_m128_f32_1_TESActionData;
extern float vHk2BSScaleSC_m128_f32_2_TESActionData;

void init_bhkConvert_vHk2BSScaleSC_TESActionData()
{
	vHk2BSScaleSC_TESActionData = fHk2BSScaleSC_TESActionData;
	vHk2BSScaleSC_m128_f32_1_TESActionData = fHk2BSScaleSC_TESActionData;
	vHk2BSScaleSC_m128_f32_2_TESActionData = fHk2BSScaleSC_TESActionData;
}

// @f4 0x142be4cd0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESActionData {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESActionData()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TESActionData

// @f4 0x142be4d30
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESActionData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESActionData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TESActionData

// @f4 0x142be4d40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESActionData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESActionData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TESActionData

// @f4 0x142be4d50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESActionData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESActionData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TESActionData
