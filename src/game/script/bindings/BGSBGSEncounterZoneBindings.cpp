// Functions of game/script/bindings/BGSBGSEncounterZoneBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "shared/BSSemaphore.h"
#include "shared/EntryManager.h"
#include "shared/HandlePolicy.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/PapyrusVariable.h"
#include "shared/ScriptObjectRef.h"
#include "shared/Sink.h"
#include "BSScrapArray.h"
#include "Actor.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include "types/BGSKeyword.h"
#include "types/BGSEncounterZone.h"
#include "types/PositionPlayerEvent.h"

// @f4 0x1413a6590  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSBGSEncounterZoneBindings_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1413a65b0  bsmain/BSModelDB.h:365
void BSTSmartPointerPrivate_IfHelperDummy();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &BSTSmartPointerPrivate_IfHelperDummy;
}

bool BGSBGSEncounterZoneBindings_lambda_3763db3e_operator_call(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}

// @f4 0x1413a65f0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSBGSEncounterZoneBindings_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1413a6600  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSBGSEncounterZoneBindings_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSBGSEncounterZoneBindings_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSBGSEncounterZoneBindings_lambda_3917b636_operator_call

// @f4 0x1413a6650  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBGSEncounterZoneBindings_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSBGSEncounterZoneBindings_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_BGSBGSEncounterZoneBindings_lambda_4b841932_operator_call

// @f4 0x1413a66a0  game/script/bindings/BGSBGSEncounterZoneBindings.cpp:29
void BGSEncounterZone_SetDetachTime(void*, uint32_t);
void BGSEncounterZone_SetZoneLevel(void*, int);

void GameScript_mem_EncounterZone_Reset(void*, uint32_t value2, void* object)
{
    BGSEncounterZone_SetDetachTime(object, value2 | 0xffffffff);
    BGSEncounterZone_SetZoneLevel(object, 0);
}

// @f4 0x1413a6880  game/script/bindings/BGSBGSEncounterZoneBindings.cpp:83

struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct ScrapPointerCollector {
    uint32_t BGSBGSEncounterZoneBindings_lambda_ae89de01_operator_call(void* item);

    ScrapPointerArray* array;
};

// Appends item to the collected array; always continues.
uint32_t ScrapPointerCollector::BGSBGSEncounterZoneBindings_lambda_ae89de01_operator_call(void* item) {
    ScrapPointerArray* items = array;
    uint32_t capacity = items->allocator.capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&items->allocator);
    uint32_t index = items->base.AddUninitialized(functor, capacity, sizeof(void*));
    if (index != 0xffffffff) {
        new (&static_cast<void**>(items->allocator.data)[index]) void*(item);
    }
    return 1;
}

// @f4 0x1413a6900  game/script/bindings/BGSBGSEncounterZoneBindings.cpp:101
namespace ns_GameScript_mem_EncounterZone_CountActors {
namespace BSScript { class IVirtualMachine; }

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) : iBits(rhs.iBits) {}
    uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};
typedef BSPointerHandle<Actor> ActorHandle;

template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator(const BSTArrayIterator& other) : pEntry(other.pEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }

    T* pEntry;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { if (size == 0) return 0; return static_cast<T*>(data); }
    BSTArrayIterator<T> end() { if (size == 0) return 0; return static_cast<T*>(data) + size; }
};
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
class ProcessLists : public BSTEventSink<PositionPlayerEvent>,
                     public BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer>
{
public:
    BSSemaphore MovementSyncSema;
    float fCrimeUpdateTimer;
    float fRemoveExcessDeadTimer;
    int iNumberHighActors;
    int iNumberFullyEnabledHighActors;
    int iCrimeNumber;
    ActorHandle hStatdetect;
    bool bRunDetection;
    bool bShowDetectionStats;
    bool bProcessHigh;
    bool bProcessLow;
    bool bProcessMHigh;
    bool bProcessMLow;
    bool bProcessSche;
    bool bShowSubtitle;
    bool bUpdatingLowList;
    float fSecondsPassedNoProcess;
    BSTArray<ActorHandle> HighActorHandleArray;
    BSTArray<ActorHandle> LowActorHandleArray;
    BSTArray<ActorHandle> MiddleHighActorHandleArray;
    BSTArray<ActorHandle> MiddleLowActorHandleArray;
    BSTArray<ActorHandle>* AllProcessArrays[4];  // One entry per process level.
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;  // pinstanceS

namespace BSContainer {
    enum ForEachResult { STOP, CONTINUE };
}

// Counting visitor the lambda captures by reference (adds one per matching actor). Name is a guess.
struct CountActor {
    int& count;
};

struct lambda_8a7466084a65bc66e5a651a5a7392753 {
    BGSEncounterZone* apSelf;
    BGSKeyword*& required;
    BGSKeyword*& excluded;
    CountActor& visitor;
};

extern BSContainer::ForEachResult BGSBGSEncounterZoneBindings_lambda_8a746608_operator_call(
    const lambda_8a7466084a65bc66e5a651a5a7392753*, ActorHandle);

namespace GameScript {
namespace {
// src: PC_PDB_2019 0x1413a6900
int mem_EncounterZone_CountActors(BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
    BGSEncounterZone* apSelf, BGSKeyword* arg1, BGSKeyword* arg2)
{
    int count = 0;
    CountActor visitor = { count };
    BGSKeyword* required = arg1;
    BGSKeyword* excluded = arg2;
    lambda_8a7466084a65bc66e5a651a5a7392753 visit = { apSelf, required, excluded, visitor };
    ProcessLists* lists = BSTSingletonSDMBase_pinstanceS_ProcessLists;
    BSContainer::ForEachResult result = BSContainer::CONTINUE;
    for (unsigned int level = 0; level < 4 && result == BSContainer::CONTINUE; ++level) {
        BSTArray<ActorHandle>* actors = lists->AllProcessArrays[level];
        for (ActorHandle handle : *actors) {
            result = BGSBGSEncounterZoneBindings_lambda_8a746608_operator_call(&visit, handle);
            if (result != BSContainer::CONTINUE)
                break;
        }
    }
    return count;
}
}
}
}   // namespace ns_GameScript_mem_EncounterZone_CountActors

// @f4 0x1413a6a10  game/script/bindings/BGSBGSEncounterZoneBindings.cpp:121
namespace ns_GameScript_BindBGSEncounterZoneTypeToScript {
struct Holder {
    Sink* sink;
};

// Reports entry 106 as "EncounterZone".  src: STRING "EncounterZone"
void GameScript_BindBGSEncounterZoneTypeToScript(Holder* apVM)
{
    apVM->sink->Report(106, "EncounterZone");
}
}   // namespace ns_GameScript_BindBGSEncounterZoneTypeToScript

// @f4 0x1413a6c20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSBGSEncounterZoneBindings_lambda_2a34ea8c_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSBGSEncounterZoneBindings_lambda_2a34ea8c_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSBGSEncounterZoneBindings_lambda_2a34ea8c_operator_call

// @f4 0x1413a6ca0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSBGSEncounterZoneBindings_lambda_5aef0fbe_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BGSBGSEncounterZoneBindings_lambda_5aef0fbe_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BGSBGSEncounterZoneBindings_lambda_5aef0fbe_operator_call

// @f4 0x1413a6d30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBGSEncounterZoneBindings_lambda_3e4d24b2_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSBGSEncounterZoneBindings_lambda_3e4d24b2_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSBGSEncounterZoneBindings_lambda_3e4d24b2_operator_call

// @f4 0x1413a6d80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBGSEncounterZoneBindings_lambda_3e4d24b2_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSBGSEncounterZoneBindings_lambda_3e4d24b2_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSBGSEncounterZoneBindings_lambda_3e4d24b2_helper_func_cdecl

// @f4 0x1413a6e00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBGSEncounterZoneBindings_lambda_896736dc_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSBGSEncounterZoneBindings_lambda_896736dc_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSBGSEncounterZoneBindings_lambda_896736dc_operator_call

// @f4 0x1413a6e20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSBGSEncounterZoneBindings_lambda_896736dc_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool BGSBGSEncounterZoneBindings_lambda_896736dc_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSBGSEncounterZoneBindings_lambda_896736dc_helper_func_cdecl

// @f4 0x1413a72b0  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_Actor_BGSBGSEncounterZoneBindings {
struct ObjectTypeInfo;
struct SharedCountedVTable {
    void (*destroy)(ObjectTypeInfo* self, uint32_t flags);
};
struct ObjectTypeInfo {
    SharedCountedVTable* vtable;
    uint32_t uiRefCount;
    uint32_t field_0c;
    void* sName;
};

struct Object {
    void* field_00;
    ObjectTypeInfo* pType;
};

struct Holder {
    Object* pair;
};

struct IObjectHandlePolicy;
struct SinkVTable {
    void* slot_00;
    bool (*accept)(IObjectHandlePolicy* self, uint32_t value, void* item);
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* (*current)(IObjectHandlePolicy* self);
    void* (*open)(IObjectHandlePolicy* self, uint32_t kind, void* context);
};
struct IObjectHandlePolicy {
    SinkVTable* vtable;
};

struct IVirtualMachine;
struct SourceVTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* slot_30;
    void* slot_38;
    void* slot_40;
    void* slot_48;
    void* slot_50;
    void* slot_58;
    bool (*probe)(IVirtualMachine* self, void* payload, uint32_t* result);
    void* slot_0x68;
    void* slot_70;
    void* slot_78;
    void* slot_80;
    void* slot_88;
    void* slot_90;
    void* slot_98;
    void* slot_a0;
    void* slot_a8;
    void* slot_b0;
    void* slot_b8;
    void* slot_c0;
    void* slot_c8;
    void* slot_d0;
    void* slot_d8;
    void* slot_e0;
    void* slot_e8;
    void* slot_f0;
    void* slot_f8;
    void* slot_100;
    void* slot_108;
    void* slot_110;
    void* slot_118;
    void* slot_120;
    void* slot_128;
    void* slot_130;
    void* slot_138;
    void* slot_140;
    void* slot_148;
    void* slot_150;
    void* slot_158;
    void* slot_160;
    void* slot_168;
    void* slot_170;
    void* slot_178;
    void* slot_180;
    void* slot_188;
    void* slot_190;
    void* slot_198;
    void* slot_1a0;
    void* (*target)(IVirtualMachine* self);
};
struct IVirtualMachine {
    SourceVTable* vtable;
};

void BSScript_ObjectBindPolicy_BindObject(void* object, Holder* holder, void* item);

// Generic: forwards a shared item through a sink when the probe accepts it.
void BSScript_Internal_BindCObject_Actor_BGSBGSEncounterZoneBindings(Holder* holder, void* akCObj, IObjectHandlePolicy* akHandlePolicy, IVirtualMachine* arVM)
{
    ObjectTypeInfo* held = 0;
    uint32_t value = 0;
    if (holder->pair->pType) {
        held = holder->pair->pType;
        _InterlockedIncrement(reinterpret_cast<long*>(&held->uiRefCount));
    }
    if (arVM->vtable->probe(arVM, &held->sName, &value)) {
        void* item = akHandlePolicy->vtable->open(akHandlePolicy, 0x41, akCObj);
        if (akHandlePolicy->vtable->accept(akHandlePolicy, value, item) || item == akHandlePolicy->vtable->current(akHandlePolicy)) {
            BSScript_ObjectBindPolicy_BindObject(arVM->vtable->target(arVM), holder, item);
        }
    }
    if (held) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&held->uiRefCount)) == 0) {
            held->vtable->destroy(held, 1);
        }
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_Actor_BGSBGSEncounterZoneBindings

// @f4 0x1413a7380  game/ai/ProcessLists.h:546
namespace ns_ProcessLists_ForAllActors_lambda_8a746608 {
enum ForEachResult { kStop, kContinue };

struct ActorVisitor;

ForEachResult BGSBGSEncounterZoneBindings_lambda_8a746608_operator_call(const ActorVisitor& aVisitor, const uint32_t& arValue);

class ActorHandleArray
{
public:
    class iterator
    {
    public:
        iterator(uint32_t* apEntry) : entry(apEntry) {}
        uint32_t operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        uint32_t* entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : data);
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : data + size);
    }

    template <class F>
    ForEachResult ForEach(const F& arFunctor) const
    {
        ForEachResult result = kContinue;
        for (iterator it = begin(), last = end(); it != last; ++it) {
            result = BGSBGSEncounterZoneBindings_lambda_8a746608_operator_call(arFunctor, *it);
            if (result != kContinue)
                break;
        }
        return result;
    }

    uint32_t* data;
    uint32_t capacity;
    uint32_t unknown0C;
    uint32_t size;
};

class ProcessLists
{
public:
    ForEachResult ForAllActors(const ActorVisitor& aVisitor) const;

    uint64_t unknown00[20];
    ActorHandleArray* AllProcessArrays[4];
};

// src: PC_PDB_2019 0x1413a7380 (ProcessLists::ForAllActors<lambda>; placeholder name)
ForEachResult ProcessLists::ForAllActors(const ActorVisitor& aVisitor) const
{
    ForEachResult result = kContinue;
    for (uint32_t i = 0; i < 4 && result == kContinue; ++i)
        result = AllProcessArrays[i]->ForEach(aVisitor);
    return result;
}
}   // namespace ns_ProcessLists_ForAllActors_lambda_8a746608

// @f4 0x1413a7410  game/ai/ProcessLists.h:546
namespace ns_ProcessLists_ForAllActors_lambda_ceb76a2c {
enum ForEachResult { kStop, kContinue };

struct ActorVisitor;

ForEachResult BGSBGSEncounterZoneBindings_lambda_ceb76a2c_operator_call(const ActorVisitor& aVisitor, const uint32_t& arValue);

class ActorHandleArray
{
public:
    class iterator
    {
    public:
        iterator(uint32_t* apEntry) : entry(apEntry) {}
        uint32_t operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        uint32_t* entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : data);
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : data + size);
    }

    template <class F>
    ForEachResult ForEach(const F& arFunctor) const
    {
        ForEachResult result = kContinue;
        for (iterator it = begin(), last = end(); it != last; ++it) {
            result = BGSBGSEncounterZoneBindings_lambda_ceb76a2c_operator_call(arFunctor, *it);
            if (result != kContinue)
                break;
        }
        return result;
    }

    uint32_t* data;
    uint32_t capacity;
    uint32_t unknown0C;
    uint32_t size;
};

class ProcessLists
{
public:
    ForEachResult ForAllActors(const ActorVisitor& aVisitor) const;

    uint64_t unknown00[20];
    ActorHandleArray* AllProcessArrays[4];
};

// src: PC_PDB_2019 0x1413a7410 (ProcessLists::ForAllActors<lambda>; placeholder name)
ForEachResult ProcessLists::ForAllActors(const ActorVisitor& aVisitor) const
{
    ForEachResult result = kContinue;
    for (uint32_t i = 0; i < 4 && result == kContinue; ++i)
        result = AllProcessArrays[i]->ForEach(aVisitor);
    return result;
}
}   // namespace ns_ProcessLists_ForAllActors_lambda_ceb76a2c

// @f4 0x1413a74a0  bscore/BSTArray.h:700
class Visitor
{
public:
    uint32_t BGSBGSEncounterZoneBindings_lambda_8a746608_operator_call(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach_lambda_8a746608(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach_lambda_8a746608(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->BGSBGSEncounterZoneBindings_lambda_8a746608_operator_call(&value);
        if (result != 1)
            break;
    }
    return result;
}

// @f4 0x1413a7520  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_ceb76a2c {
struct FormVisitor;
struct FormId
{
    uint32_t value;
};

uint32_t BGSBGSEncounterZoneBindings_lambda_ceb76a2c_operator_call(FormVisitor* visitor, const FormId& id);

struct FormIdArray
{
    FormId* entries;
    uint32_t capacity;
    uint32_t allocator;
    uint32_t count;

    FormId* GetIterator(uint32_t index)
    {
        FormId* iterator = 0;
        if (count)
        {
            iterator = entries + index;
        }
        return iterator;
    }

    uint32_t BSTArray_ForEach_lambda_ceb76a2c(FormVisitor* visitor);
};

uint32_t FormIdArray::BSTArray_ForEach_lambda_ceb76a2c(FormVisitor* functor)
{
    FormId* begin = GetIterator(0);
    FormId* end = GetIterator(count);
    uint32_t result = 1;
    while (begin != end)
    {
        FormId id = *begin;
        result = BGSBGSEncounterZoneBindings_lambda_ceb76a2c_operator_call(functor, id);
        if (result != 1)
        {
            break;
        }
        ++begin;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_ceb76a2c

// @f4 0x1413a75a0  game/script/bindings/BGSBGSEncounterZoneBindings.cpp:42
namespace ns_GameScript_ForEachEncounterZoneActor_lambda_7d356661 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

class BGSKeyword;
class BGSEncounterZone;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// src: PC_PDB_2019 (ProcessLists: the four process-level actor lists at 0xa0)
class ProcessLists
{
public:
    enum
    {
        PROCESS_LEVEL_COUNT = 4,
    };

    char cProcessLists[0xa0];
    BSTArray<BSPointerHandle<Actor> >* pAllProcesses[PROCESS_LEVEL_COUNT];
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;   // ProcessLists::pinstanceS

namespace GameScript
{
    namespace
    {
        // Visits an actor of the encounter zone that has the required keyword and not the excluded one.
        template <class F>
        class lambda_8a7466084a65bc66e5a651a5a7392753
        {
        public:
            BSContainer::ForEachResult operator()(BSPointerHandle<Actor> ahActor) const { return BGSBGSEncounterZoneBindings_lambda_8a746608_operator_call(ahActor); }
            BSContainer::ForEachResult BGSBGSEncounterZoneBindings_lambda_8a746608_operator_call(BSPointerHandle<Actor> ahActor) const;   // <lambda_8a74...>::operator()

            const BGSEncounterZone& rZone;
            BGSKeyword*& rpRequired;
            BGSKeyword*& rpExcluded;
            const F& rFunctor;
        };

        // The script functor the actors are handed to.
        class lambda_7d356661ac978a88bed37038154ffeb8
        {
        };

        // Calls the functor for each loaded actor in the encounter zone (with the required keyword, without the excluded one).
        // src: PC_PDB_2019 0x1413a75a0
        template <class F>
        void ForEachEncounterZoneActor(const BGSEncounterZone& arZone, BGSKeyword* apRequired, BGSKeyword* apExcluded, const F& functor)
        {
            ProcessLists* pLists = BSTSingletonSDMBase_pinstanceS_ProcessLists;
            const lambda_8a7466084a65bc66e5a651a5a7392753<F> kVisitor = { arZone, apRequired, apExcluded, functor };
            BSContainer::ForEachResult eResult = BSContainer::Continue;
            for (unsigned int i = 0; i < ProcessLists::PROCESS_LEVEL_COUNT && eResult == BSContainer::Continue; ++i)
                eResult = pLists->pAllProcesses[i]->ForEach(kVisitor);
        }

        template void ForEachEncounterZoneActor<lambda_7d356661ac978a88bed37038154ffeb8>(const BGSEncounterZone& arZone, BGSKeyword* apRequired,
                                                                                       BGSKeyword* apExcluded,
                                                                                       const lambda_7d356661ac978a88bed37038154ffeb8& functor);
    }
}
}   // namespace ns_GameScript_ForEachEncounterZoneActor_lambda_7d356661

// @f4 0x1413a7650  game/script/bindings/BGSBGSEncounterZoneBindings.cpp:42
namespace ns_GameScript_ForEachEncounterZoneActor_lambda_ae89de01 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

class BGSKeyword;
class BGSEncounterZone;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// src: PC_PDB_2019 (ProcessLists: the four process-level actor lists at 0xa0)
class ProcessLists
{
public:
    enum
    {
        PROCESS_LEVEL_COUNT = 4,
    };

    char cProcessLists[0xa0];
    BSTArray<BSPointerHandle<Actor> >* pAllProcesses[PROCESS_LEVEL_COUNT];
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;   // ProcessLists::pinstanceS

namespace GameScript
{
    namespace
    {
        // Visits an actor of the encounter zone that has the required keyword and not the excluded one.
        template <class F>
        class lambda_ceb76a2ce2581d2dc1e5d0cd88da9f2f
        {
        public:
            BSContainer::ForEachResult operator()(BSPointerHandle<Actor> ahActor) const { return BGSBGSEncounterZoneBindings_lambda_ceb76a2c_operator_call(ahActor); }
            BSContainer::ForEachResult BGSBGSEncounterZoneBindings_lambda_ceb76a2c_operator_call(BSPointerHandle<Actor> ahActor) const;   // <lambda_ceb7...>::operator()

            const BGSEncounterZone& rZone;
            BGSKeyword*& rpRequired;
            BGSKeyword*& rpExcluded;
            const F& rFunctor;
        };

        // The script functor the actors are handed to.
        class lambda_ae89de014c9ac0de9be5861038cc5a8c
        {
        };

        // Calls the functor for each loaded actor in the encounter zone (with the required keyword, without the excluded one).
        // src: PC_PDB_2019 0x1413a7650
        template <class F>
        void ForEachEncounterZoneActor(const BGSEncounterZone& arZone, BGSKeyword* apRequired, BGSKeyword* apExcluded, const F& functor)
        {
            ProcessLists* pLists = BSTSingletonSDMBase_pinstanceS_ProcessLists;
            const lambda_ceb76a2ce2581d2dc1e5d0cd88da9f2f<F> kVisitor = { arZone, apRequired, apExcluded, functor };
            BSContainer::ForEachResult eResult = BSContainer::Continue;
            for (unsigned int i = 0; i < ProcessLists::PROCESS_LEVEL_COUNT && eResult == BSContainer::Continue; ++i)
                eResult = pLists->pAllProcesses[i]->ForEach(kVisitor);
        }

        template void ForEachEncounterZoneActor<lambda_ae89de014c9ac0de9be5861038cc5a8c>(const BGSEncounterZone& arZone, BGSKeyword* apRequired,
                                                                                       BGSKeyword* apExcluded,
                                                                                       const lambda_ae89de014c9ac0de9be5861038cc5a8c& functor);
    }
}
}   // namespace ns_GameScript_ForEachEncounterZoneActor_lambda_ae89de01

// @f4 0x1413a7700  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_BGSEncounterZone_void_ctor {
struct EncounterZone;
typedef void (*EncounterZoneCallback)(EncounterZone* zone);

union TypeInfo
{
    void* complexType;
    uint32_t uData_eRawType;

    TypeInfo() : complexType(0) {}

    void SetNone()
    {
        uData_eRawType = 0;
    }
};

struct NativeFunction
{
    const void* vtable;
    uint32_t referenceCount;
    const char* functionName;
    const char* className;
    const char* stateName;
    TypeInfo resultType;
    uint8_t argumentMetadata[0x20];
    EncounterZoneCallback callback;
};

extern const void* BSScript_NativeFunction0_BGSEncounterZone_void_vftable[];
extern __declspec(thread) int32_t etMemContextS;

void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunction* function, const char* name, const char* className, bool isStatic, uint32_t parameterCount);

struct AllocationScope
{
    int32_t previous;

    void Enter()
    {
        previous = etMemContextS;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

NativeFunction* BSScript_NativeFunction0_BGSEncounterZone_void_ctor(NativeFunction* function, const char* asName,
                            const char* asObjName, EncounterZoneCallback apStub)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, asName, asObjName, false, 0);
    function->callback = apStub;
    function->vtable = BSScript_NativeFunction0_BGSEncounterZone_void_vftable;

    AllocationScope scope;
    scope.Enter();
    TypeInfo result;
    result.SetNone();
    function->resultType = result;
    scope.Leave();
    return function;
}
}   // namespace ns_BSScript_NativeFunction0_BGSEncounterZone_void_ctor

// @f4 0x1413a7ae0
namespace ns_BSScript_NativeFunction0_BGSEncounterZone_void_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_BGSEncounterZone_void_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction0_BGSEncounterZone_void_scalar_deleting_dtor

// @f4 0x1413a7b40
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSEncounterZone_int {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_BGSEncounterZone_int(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSEncounterZone_int

// @f4 0x1413a7ba0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSEncounterZone_ArrayWrapper {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_BGSEncounterZone_ArrayWrapper(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSEncounterZone_ArrayWrapper

// @f4 0x1413a7dd0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSEncounterZone_0 {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction(void* arSelf, NativeFunction apStub, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* argument = BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable(arSelf, apVM);
    if (argument)
        apStub(apVM, auiStackID, argument);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSEncounterZone_0

// @f4 0x1413a7eb0  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable {
extern HandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern ScriptObjectRef* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == 1 ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x6a)
void* UnpackScriptForm(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->IsHandleObjectAvailable(0x6au, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->obj;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->HandleIsType(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x6au, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSEncounterZone_ExtractFromVariable

// @f4 0x1413a7f70  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_BGSEncounterZone_void_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_BGSEncounterZone_void_HasStub(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_BGSEncounterZone_void_HasStub

// @f4 0x1413a7f80  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_BGSEncounterZone_int {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_BGSEncounterZone_int(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_BGSEncounterZone_int

// @f4 0x1413a7f90  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_HasStub_BGSEncounterZone_Actor {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct Attached12ed {
    unsigned long long f0000[10];
    void* attached;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_HasStub_BGSEncounterZone_Actor(Attached12ed* self)
{
    return self->attached != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_HasStub_BGSEncounterZone_Actor

// @f4 0x1413a7fa0  bsscript/bsscripttypetraits.h:94
class NiObject {
public:
    bool BSScript_SelfTraits_BGSEncounterZone_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_BGSEncounterZone_IsValid()
{
    return vtable != 0;
}

// @f4 0x1413a7fb0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_BGSEncounterZone_void_MarshallAndDispatch {
struct ScriptVM;
struct ScriptArguments;
struct ScriptOutput;
struct ScratchAllocator;
struct ScriptResult;
typedef void (*ScriptCallback)(ScriptVM*, uint32_t stackId, ScriptArguments*);

struct StackFrame
{
    ScratchAllocator* allocator;
};

uint32_t BSScript_Stack_GetPageForFrame(ScratchAllocator* allocator, const StackFrame* block);
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSEncounterZone_0(ScriptOutput* output, ScriptCallback callback, ScriptVM* vm, uint32_t stackId, ScriptResult* result);

struct NativeScriptCall
{
    uint8_t functionMetadata[0x50];
    ScriptCallback callback;
};

bool BSScript_NativeFunction0_BGSEncounterZone_void_MarshallAndDispatch(NativeScriptCall* call, ScriptOutput* arSelf, ScriptVM* arVM,
                    uint32_t auiStackID, ScriptResult* arRetVal, const StackFrame* arStackFrame)
{
    BSScript_Stack_GetPageForFrame(arStackFrame->allocator, arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BGSEncounterZone_0(arSelf, call->callback, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction0_BGSEncounterZone_void_MarshallAndDispatch

// @f4 0x1413a8010  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSEncounterZone_int {
class BGSEncounterZone;
class BGSKeyword;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
BGSKeyword* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_BGSEncounterZone_int(BSScript::Variable& baseValue, void* callback, BGSKeyword* arg1, BGSKeyword* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<BGSEncounterZone, int, BGSKeyword*, BGSKeyword*>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    BGSKeyword* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    BGSKeyword* arg2 = 1 < arStackFrame.size ? BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page), arVM) : nullptr;
    return BSScript_NativeFunction2_StubHandler_CallStub_BGSEncounterZone_int(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSEncounterZone_int

// @f4 0x1413a80f0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSEncounterZone_ArrayWrapper {
class Actor;
class BGSEncounterZone;
class BGSKeyword;

namespace BSScript {

class IVirtualMachine;
class Stack;

template <class T>
class ArrayWrapper {};

class Variable {
public:
    uint64_t type;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } value;
};

class StackFrame {
public:
    Stack* parent;
    void* previousFrame;
    void* owningFunction;
    void* owningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t extra;
    uint32_t size;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
BGSKeyword* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_BGSEncounterZone_ArrayWrapper(BSScript::Variable& baseValue, void* callback, BGSKeyword* arg1, BGSKeyword* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* callback;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<BGSEncounterZone, BSScript::ArrayWrapper<Actor*>, BGSKeyword*, BGSKeyword*>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t page = BSScript_Stack_GetPageForFrame(arStackFrame.parent, &arStackFrame);
    BGSKeyword* arg1 = 0 < arStackFrame.size ? BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 0, page), arVM) : nullptr;
    BGSKeyword* arg2 = 1 < arStackFrame.size ? BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.parent, &arStackFrame, 1, page), arVM) : nullptr;
    return BSScript_NativeFunction2_StubHandler_CallStub_BGSEncounterZone_ArrayWrapper(arSelf, callback, arg1, arg2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSEncounterZone_ArrayWrapper

// @f4 0x1413a81d0  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_BGSEncounterZone_TypeMatches {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool __fastcall Check(uint32_t id, void* val);
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* akVar) {
    bool ok = (BSScript_TypeInfo_GetRawType(akVar) == 1);
    const bool& cond = ok;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(akVar);
        if (sub && BSScript_Object_pHandlePolicy->Check(0x6a, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSEncounterZone_TypeMatches

// @f4 0x142ad67f0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSBGSEncounterZoneBindings {
extern float DEG_1_BGSBGSEncounterZoneBindings;
extern float DEG_15_BGSBGSEncounterZoneBindings;

// Derives one global setting from another at startup.
void init_DEG_15_BGSBGSEncounterZoneBindings()
{
    DEG_15_BGSBGSEncounterZoneBindings = DEG_1_BGSBGSEncounterZoneBindings * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSBGSEncounterZoneBindings

// @f4 0x142ad6810  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSBGSEncounterZoneBindings {
extern float DEG_TO_RAD_BGSBGSEncounterZoneBindings;
extern float DEG_1_BGSBGSEncounterZoneBindings;

void init_DEG_1_BGSBGSEncounterZoneBindings()
{
    DEG_1_BGSBGSEncounterZoneBindings = DEG_TO_RAD_BGSBGSEncounterZoneBindings;
}
}   // namespace ns_init_DEG_1_BGSBGSEncounterZoneBindings

// @f4 0x142ad6830  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSBGSEncounterZoneBindings[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSBGSEncounterZoneBindings()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSBGSEncounterZoneBindings, 0);
}

// @f4 0x142ad6840  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSBGSEncounterZoneBindings {
extern float fHk2BSScaleSC_BGSBGSEncounterZoneBindings;
extern float fBS2HkScaleSC_BGSBGSEncounterZoneBindings;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSBGSEncounterZoneBindings()
{
    fBS2HkScaleSC_BGSBGSEncounterZoneBindings = 1.0f / fHk2BSScaleSC_BGSBGSEncounterZoneBindings;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSBGSEncounterZoneBindings

// @f4 0x142ad6860  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSBGSEncounterZoneBindings {
extern float DEG_15_BGSBGSEncounterZoneBindings;
extern float fMaxAngleToConsiderForwardC_BGSBGSEncounterZoneBindings;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSBGSEncounterZoneBindings()
{
    fMaxAngleToConsiderForwardC_BGSBGSEncounterZoneBindings = DEG_15_BGSBGSEncounterZoneBindings;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSBGSEncounterZoneBindings

// @f4 0x142ad6880  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSBGSEncounterZoneBindings {
extern float DEG_1_BGSBGSEncounterZoneBindings;
extern float fSmallAngleS_BGSBGSEncounterZoneBindings;

void init_Movement_Constants_fSmallAngleS_BGSBGSEncounterZoneBindings()
{
    fSmallAngleS_BGSBGSEncounterZoneBindings = DEG_1_BGSBGSEncounterZoneBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSBGSEncounterZoneBindings

// @f4 0x142ad68a0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSBGSEncounterZoneBindings {
extern float DEG_1_BGSBGSEncounterZoneBindings;
extern float fSmallAngleSpeedS_BGSBGSEncounterZoneBindings;

void init_Movement_Constants_fSmallAngleSpeedS_BGSBGSEncounterZoneBindings()
{
    fSmallAngleSpeedS_BGSBGSEncounterZoneBindings = DEG_1_BGSBGSEncounterZoneBindings;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSBGSEncounterZoneBindings

// @f4 0x142ad68c0  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSEncounterZoneBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSEncounterZoneBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSEncounterZoneBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSEncounterZoneBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSEncounterZoneBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSEncounterZoneBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSEncounterZoneBindings

// @f4 0x142ad68f0  bsscript/bsscriptconstants.h:42
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BGSBGSEncounterZoneBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSEncounterZoneBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSEncounterZoneBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSEncounterZoneBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSEncounterZoneBindings);
}

// @f4 0x142ad6920  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSEncounterZoneBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSEncounterZoneBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSEncounterZoneBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSEncounterZoneBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSEncounterZoneBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSEncounterZoneBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSEncounterZoneBindings

// @f4 0x142ad6950  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSEncounterZoneBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSEncounterZoneBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSEncounterZoneBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSEncounterZoneBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSEncounterZoneBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSEncounterZoneBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSEncounterZoneBindings

// @f4 0x142ad6980  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSEncounterZoneBindings {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSEncounterZoneBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSEncounterZoneBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSEncounterZoneBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSEncounterZoneBindings, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSEncounterZoneBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSEncounterZoneBindings

// @f4 0x142ad69b0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSBGSEncounterZoneBindings {
extern float fBS2HkScaleSC_BGSBGSEncounterZoneBindings;
extern float vBS2HkScaleSC_BGSBGSEncounterZoneBindings;
extern float vBS2HkScaleSC_m128_f32_1_BGSBGSEncounterZoneBindings;
extern float vBS2HkScaleSC_m128_f32_2_BGSBGSEncounterZoneBindings;

void init_bhkConvert_vBS2HkScaleSC_BGSBGSEncounterZoneBindings()
{
	vBS2HkScaleSC_BGSBGSEncounterZoneBindings = fBS2HkScaleSC_BGSBGSEncounterZoneBindings;
	vBS2HkScaleSC_m128_f32_1_BGSBGSEncounterZoneBindings = fBS2HkScaleSC_BGSBGSEncounterZoneBindings;
	vBS2HkScaleSC_m128_f32_2_BGSBGSEncounterZoneBindings = fBS2HkScaleSC_BGSBGSEncounterZoneBindings;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSBGSEncounterZoneBindings

// @f4 0x142ad69e0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSBGSEncounterZoneBindings {
extern float fHk2BSScaleSC_BGSBGSEncounterZoneBindings;
extern float vHk2BSScaleSC_BGSBGSEncounterZoneBindings;
extern float vHk2BSScaleSC_m128_f32_1_BGSBGSEncounterZoneBindings;
extern float vHk2BSScaleSC_m128_f32_2_BGSBGSEncounterZoneBindings;

void init_bhkConvert_vHk2BSScaleSC_BGSBGSEncounterZoneBindings()
{
	vHk2BSScaleSC_BGSBGSEncounterZoneBindings = fHk2BSScaleSC_BGSBGSEncounterZoneBindings;
	vHk2BSScaleSC_m128_f32_1_BGSBGSEncounterZoneBindings = fHk2BSScaleSC_BGSBGSEncounterZoneBindings;
	vHk2BSScaleSC_m128_f32_2_BGSBGSEncounterZoneBindings = fHk2BSScaleSC_BGSBGSEncounterZoneBindings;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSBGSEncounterZoneBindings

// @f4 0x142bf87a0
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

// @f4 0x142bf8830
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSEncounterZoneBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSBGSEncounterZoneBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSEncounterZoneBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSEncounterZoneBindings); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSEncounterZoneBindings

// @f4 0x142bf8840
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSEncounterZoneBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSBGSEncounterZoneBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSEncounterZoneBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSEncounterZoneBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSEncounterZoneBindings

// @f4 0x142bf8850
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSEncounterZoneBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSBGSEncounterZoneBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSEncounterZoneBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSEncounterZoneBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSEncounterZoneBindings

// @f4 0x142bf8860
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSEncounterZoneBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSBGSEncounterZoneBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSEncounterZoneBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSEncounterZoneBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSEncounterZoneBindings

// @f4 0x142bf8870
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSEncounterZoneBindings {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSBGSEncounterZoneBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSEncounterZoneBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSEncounterZoneBindings); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSEncounterZoneBindings
