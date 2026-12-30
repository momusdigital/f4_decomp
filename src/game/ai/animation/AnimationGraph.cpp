// Functions of game/ai/animation/AnimationGraph in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include "shared/EntryManager.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "types/AnimationGraph.h"

// @f4 0x140f8c370  game/ai/animation/AnimationGraph.cpp:20
namespace ns_AnimationGraph_ctor {
class AnimationGraph;
extern void* BSTSingletonSDMBase_pinstanceS_AnimationGraph;

void* AnimationGraph_ctor(AnimationGraph* object)
{
    BSTSingletonSDMBase_pinstanceS_AnimationGraph = object;
    return object;
}
}   // namespace ns_AnimationGraph_ctor

// @f4 0x140f8c390  game/ai/animation/AnimationGraph.cpp:24
namespace ns_AnimationGraph_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_AnimationGraph;

void AnimationGraph_dtor()
{
    BSTSingletonSDMBase_pinstanceS_AnimationGraph = 0;
}
}   // namespace ns_AnimationGraph_dtor

// @f4 0x140f8c3b0  game/ai/animation/AnimationGraph.cpp:29


// The thing being consulted: every owner carries one inline at +0x48, and a question put to it
// is answered by whichever handler that entry installs at +0x08 of its own table.
class Entry
{
public:
    virtual bool unknown0();
    virtual bool matches(const void* subject);
};

// Whose entry does the asking.
class TESObjectREFR
{
public:
    char unknown00[0x48];
    Entry entry;
};

// What the caller is working through: the owner to ask, and the thing to ask it about, held
// inline from +0x28.
class BGSActionData
{
public:
    char unknown00[0x8];
    TESObjectREFR* spRef;
    char unknown10[0x18];
    uint64_t AnimEvent;
};

// AnimationGraph_ProcessEvent  // src: unknown
//
// A request that names no owner has no answer to give. The caller's own identity, which arrives
// ahead of the request, does not enter into the answer.
bool AnimationGraph::ProcessEvent(BGSActionData& request)
{
    TESObjectREFR* owner = request.spRef;

    if (owner != 0) {
        return owner->entry.matches(&request.AnimEvent);
    }

    return false;
}


// @f4 0x140f8c3e0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* AnimationGraph_lambda_eccae576_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140f8c3f0  bsmain/BSQueuedResourceCollection.h:216
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool AnimationGraph_lambda_eccae576_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}

// @f4 0x140f8c470  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AnimationGraph_lambda_7bf5cd20_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool AnimationGraph_lambda_7bf5cd20_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_AnimationGraph_lambda_7bf5cd20_operator_call

// @f4 0x140f8c500  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AnimationGraph_lambda_129b7f31_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool AnimationGraph_lambda_129b7f31_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_AnimationGraph_lambda_129b7f31_operator_call

// @f4 0x140f8c550  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AnimationGraph_lambda_129b7f31_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AnimationGraph_lambda_129b7f31_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_AnimationGraph_lambda_129b7f31_helper_func_cdecl

// @f4 0x140f8c5d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AnimationGraph_lambda_714fcfa6_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool AnimationGraph_lambda_714fcfa6_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_AnimationGraph_lambda_714fcfa6_operator_call

// @f4 0x140f8c5f0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool AnimationGraph_lambda_714fcfa6_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x142ab3720  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AnimationGraph {
// Global instance whose address is handed to atexit_atonexit.  src: referenced
// directly by this thunk in the executable at 0x142be7d80.
extern unsigned char atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AnimationGraph;

// Consumes the global instance passed in rcx.  src: call target of this thunk.
void atexit_atonexit(unsigned char* instance);

// Forwards the global instance to atexit_atonexit without building a stack frame.
// Name unknown; this is the address-only placeholder.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AnimationGraph()
{
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AnimationGraph);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AnimationGraph

// @f4 0x142ab3730  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AnimationGraph {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AnimationGraph();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AnimationGraph()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AnimationGraph);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AnimationGraph

// @f4 0x142ab3740  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_AnimationGraph[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_AnimationGraph()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_AnimationGraph, 0);
}

// @f4 0x142be7d80
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AnimationGraph()
{
}

// @f4 0x142be7d90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AnimationGraph {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AnimationGraph()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_AnimationGraph
