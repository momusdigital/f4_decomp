// Functions of bsanimation/BSiStateTaggingUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "shared/EntryManager.h"
#include "shared/HandleOwner.h"
#include "shared/ManagedObject.h"
#include "shared/SharedObject.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1418b1000  bsanimation/BSiStateTaggingUtils.cpp:92
namespace ns_BSiStateTaggingUtils_TagStateMachinesForiState {
// The iStateTaggingFunctor vtable.  src: RTTI (??_7iStateTaggingFunctor...)
extern "C" char iStateTaggingFunctor_vftable[];

// The tagging functor.  src: PC_PDB_2019
struct GraphInspectionFunctor
{
    void* m_pVtable;   // 0x00
};

// The tagging parameters.  src: PC_PDB_2019
struct GraphInspectionConfiguration
{
    float fOffsetTime;            // 0x00
    unsigned char bCheckClips;    // 0x04
    unsigned char bCheckStateMachines;    // 0x05
    unsigned char bUpdateBehavior;    // 0x06
    unsigned char bRecurseAllBlenderChildren;    // 0x07
    unsigned char bCheckModifiers;    // 0x08
    unsigned char bInitiallyInactive;    // 0x09
    unsigned char bCheckAllMSGChildren;    // 0x0a
    unsigned char bActivateWhileRecursing;    // 0x0b
    unsigned char bRestoring;    // 0x0c
};

// Runs the graph inspection.  src: PC_PDB_2019
extern "C" bool BShkbUtils_GraphInspection(GraphInspectionConfiguration* a1, void* a2, GraphInspectionFunctor* a3);

// Tags the state machines for the character.
// src: PC_PDB_2019
bool BSiStateTaggingUtils_TagStateMachinesForiState(void* arCharacterToLink)
{
    GraphInspectionConfiguration taggingConfiguration;
    taggingConfiguration.fOffsetTime = 0.0f;
    taggingConfiguration.bCheckClips = 0;
    taggingConfiguration.bCheckStateMachines = 1;
    taggingConfiguration.bUpdateBehavior = 1;
    taggingConfiguration.bRecurseAllBlenderChildren = 1;
    taggingConfiguration.bCheckModifiers = 0;
    taggingConfiguration.bInitiallyInactive = 1;
    taggingConfiguration.bActivateWhileRecursing = 0;
    taggingConfiguration.bRestoring = 0;
    taggingConfiguration.bCheckAllMSGChildren = 1;

    GraphInspectionFunctor taggingFunctor;
    taggingFunctor.m_pVtable = iStateTaggingFunctor_vftable;

    return BShkbUtils_GraphInspection(&taggingConfiguration, arCharacterToLink, &taggingFunctor);
}
}   // namespace ns_BSiStateTaggingUtils_TagStateMachinesForiState

// @f4 0x1418b1070  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSiStateTaggingUtils_lambda_32d618c3_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BSiStateTaggingUtils_lambda_32d618c3_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BSiStateTaggingUtils_lambda_32d618c3_operator_call

// @f4 0x1418b1100  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSiStateTaggingUtils_lambda_fc4d154b_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BSiStateTaggingUtils_lambda_fc4d154b_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_BSiStateTaggingUtils_lambda_fc4d154b_operator_call

// @f4 0x1418b1150  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSiStateTaggingUtils_lambda_fc4d154b_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x1418b11d0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_BSiStateTaggingStateListener_dtor {
// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_BSiStateTaggingStateListener_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace ns_hkRefPtr_BSiStateTaggingStateListener_dtor

// @f4 0x1418b1240  Havok/behavior/custom/generator/bsistatetagging/BSiStateTaggingGenerator.h:102
namespace ns_BSiStateTaggingStateListener_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* BSiStateTaggingStateListener_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_BSiStateTaggingStateListener_operator_new

// @f4 0x1418b1280  bsanimation/BSiStateTaggingUtils.cpp:68
void iStateTaggingFunctor_operator_call(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg3 + 0x43);
    if (value1 != 0x15) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg3 + 0x90);
    if (value2 == 0) {
        return;
    }
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value2 + 0x43);
    if (value3 != 4) {
        return;
    }
    *reinterpret_cast<uint64_t*>(value2 + 0x30) = 8;
    return;
}

// @f4 0x1418b12b0
namespace ns_iStateTaggingFunctor_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVGraphInspectionFunctor@BShkbUtils@@)
namespace BShkbUtils {
    class GraphInspectionFunctor {
    public:
        virtual ~GraphInspectionFunctor() {}
    };
}

// src: RTTI (.?AVSearchAllStateMachineChildrenFunctor@BShkbUtils@@)
namespace BShkbUtils {
    class SearchAllStateMachineChildrenFunctor : public BShkbUtils::GraphInspectionFunctor {
    public:
        virtual ~SearchAllStateMachineChildrenFunctor() {}
    };
}

// src: RTTI (.?AViStateTaggingFunctor@?A0x027b6e5d@@; in an anonymous namespace in the original)
class iStateTaggingFunctor : public BShkbUtils::SearchAllStateMachineChildrenFunctor {
public:
    virtual ~iStateTaggingFunctor() {}
};

// src: RTTI (slot 0 of iStateTaggingFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(iStateTaggingFunctor* object, unsigned int flags)
{
    object->iStateTaggingFunctor::~iStateTaggingFunctor();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_iStateTaggingFunctor_scalar_deleting_dtor

// @f4 0x1418b1490  Havok/common/base/types/hkrefptr.inl:139
// Object with a 16-bit reference count in the low half of the word at +0x08; the upper half (+0x0A) is non-zero
// while the object is counted.
class BSiStateTaggingStateListener
{
public:
    virtual ~BSiStateTaggingStateListener();
    virtual void Unk_08();
    virtual void getClassType();
    virtual void DeleteThis();

    union
    {
        long m_memSizeAndRefCount;  // 08
        struct
        {
            uint16_t refCount;  // 08
            uint16_t flags;     // 0A
        };
    };
};

void hkRefPtr_BSiStateTaggingStateListener_setAndDontIncrementRefCount(BSiStateTaggingStateListener** slot, BSiStateTaggingStateListener* object)
{
    BSiStateTaggingStateListener* old = *slot;
    if (old && old != object && old->flags != 0)
    {
        long expected;
        long desired;
        do
        {
            expected = old->m_memSizeAndRefCount;
            desired = (((expected - 1) ^ expected) & 0xFFFF) ^ expected;
        } while (_InterlockedCompareExchange(&old->m_memSizeAndRefCount, desired, expected) != expected);
        if ((uint16_t)desired == 0)
            old->DeleteThis();
    }
    *slot = object;
}

// @f4 0x142ae2240  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BSiStateTaggingUtils[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSiStateTaggingUtils()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSiStateTaggingUtils, 0);
}
