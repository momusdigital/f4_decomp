// Functions of shared/ai/BGSPackageProcedureSDM in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "shared/BGSTypedItem.h"
#include "shared/IProcedureTreeExecState.h"
#include "shared/IProcedureTreeItem.h"
#include "BSTArray_inst.h"
#include "types/TESConditionItem.h"
#include "types/BGSPackageFlagOverrides.h"
#include "types/BGSTopicSubtypeUnion.h"

// @f4 0x1406b8720  shared/ai/BGSProcedureTree.h:526
namespace ns_BGSProcedureTreeRandomExecState_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<unsigned int, BSTArrayHeapAllocator> with an initial reservation.
struct PermutationArray
{
    PermutationArray(uint32_t reserve)
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&base, functor, reserve, sizeof(uint32_t));
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BGSProcedureTreeOneChildExecState : public IProcedureTreeExecState
{
public:
    BGSProcedureTreeOneChildExecState() : pChildState(0) {}
    virtual ~BGSProcedureTreeOneChildExecState();

    IProcedureTreeExecState* pChildState;  // +0x08
};

class BGSProcedureTreeRandomExecState : public BGSTypedItem<BGSProcedureTreeRandomExecState, BGSProcedureTreeOneChildExecState>
{
public:
    BGSProcedureTreeRandomExecState();
    virtual ~BGSProcedureTreeRandomExecState();

    unsigned int iPermutationArrayIndex;  // +0x10
    PermutationArray iPermutationA;       // +0x18
};

// src: PC_PDB_2019 0x1406b8720
BGSProcedureTreeRandomExecState::BGSProcedureTreeRandomExecState() : iPermutationArrayIndex(0), iPermutationA(4)
{
}
}   // namespace ns_BGSProcedureTreeRandomExecState_ctor

// @f4 0x1406b8820  shared/ai/BGSProcedureTree.h:350
namespace ns_BGSProcedureTreeSimultaneous_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class TESCondition
{
public:
    TESCondition();

    TESConditionItem* pHead;
};

class BGSProcedureTreeConditionalItem : public IProcedureTreeItem
{
public:
    virtual ~BGSProcedureTreeConditionalItem();

    TESCondition Conditions;
};

class BGSProcedureTreeBranch : public BGSProcedureTreeConditionalItem
{
public:
    BGSProcedureTreeBranch() : uiFlags(0) {}
    virtual ~BGSProcedureTreeBranch();

    BSTArray<IProcedureTreeItem*> ChildrenA;
    unsigned int uiFlags;
};


class BGSProcedureTreeSimultaneous : public BGSTypedItem<BGSProcedureTreeSimultaneous, BGSProcedureTreeBranch>
{
public:
    BGSProcedureTreeSimultaneous();
    virtual ~BGSProcedureTreeSimultaneous();

    BGSPackageFlagOverrides* pFlagOverrides;
    bool bRequireAllChildrenToComplete;
};

// src: PC_PDB_2019 0x1406b8820
BGSProcedureTreeSimultaneous::BGSProcedureTreeSimultaneous() : pFlagOverrides(0), bRequireAllChildrenToComplete(false)
{
}
}   // namespace ns_BGSProcedureTreeSimultaneous_ctor

// @f4 0x1406b9760  shared/ai/BGSProcedureTree.h:394
namespace ns_BGSProcedureTreeSimultaneousExecState_dtor {
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState() {}
};

extern void BSTArrayBase_dtor(BSTArrayBase* elements);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct ChildArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;
    ~ChildArray() {
        if (allocator.data) {
            allocator.Deallocate();
            elements.size = 0;
        }
        BSTArrayBase_dtor(&elements);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

class BGSProcedureTreeSimultaneousExecState : public IProcedureTreeExecState {
public:
    virtual ~BGSProcedureTreeSimultaneousExecState();
    virtual void RecycleChildren();

    ChildArray children;
};

// src: PC_PDB_2019 0x1406b9760
BGSProcedureTreeSimultaneousExecState::~BGSProcedureTreeSimultaneousExecState()
{
    BGSProcedureTreeSimultaneousExecState::RecycleChildren();
}
}   // namespace ns_BGSProcedureTreeSimultaneousExecState_dtor

// @f4 0x1406bd610  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_BGSProcedureDialogueExecState {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);


// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// The handle value that points at nothing.  src: reasoned (.data)
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// A handle to a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct ObjectRefHandle {
    ObjectRefHandle() : handle(BSUntypedPointerHandle_21_5_hNull) {}

    uint32_t handle;
};


// Clears a record.  src: reasoned
BGSTopicSubtypeUnion* ClearRecordFields(BGSTopicSubtypeUnion* record);

// What the dialogue procedure keeps while it runs.  src: RTTI (vtable name); layout src: reasoned
class BGSProcedureDialogueExecState : public IProcedureTreeExecState {
public:
    BGSProcedureDialogueExecState() : state(0)
    {
        ClearRecordFields(&topic);
        done = false;
    }
    ~BGSProcedureDialogueExecState();

    uint32_t state;
    ObjectRefHandle speaker;
    ObjectRefHandle target;
    BGSTopicSubtypeUnion topic;
    bool done;
};

// Allocates and constructs a new BGSProcedureDialogueExecState.  src: modding community (Buffout 4 PDB)
template <>
IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureDialogueExecState, IProcedureTreeExecState>::Create()
{
    void* memory = GetMemoryManager().Allocate(0x20, 0, false);  // sizeof(BGSProcedureDialogueExecState)
    return memory ? new (memory) BGSProcedureDialogueExecState : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_BGSProcedureDialogueExecState

// @f4 0x1406bdfe0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_Create_BGSProcedureTreeSimultaneousExecState {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void UpdateInitState(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// Runs the procedures of a group at the same time.  src: RTTI (vtable name); layout src: reasoned
class BGSProcedureTreeSimultaneousExecState : public IProcedureTreeExecState {
public:
    BGSProcedureTreeSimultaneousExecState()
    {
    }
    ~BGSProcedureTreeSimultaneousExecState();

    BSTArray states;
};

// Allocates and constructs a new BGSProcedureTreeSimultaneousExecState.  src: modding community (Buffout 4 PDB)
template <>
IProcedureTreeExecState* BSTDerivedCreator<BGSProcedureTreeSimultaneousExecState, IProcedureTreeExecState>::Create()
{
    void* memory = GetMemoryManager().Allocate(0x20, 0, false);  // sizeof(BGSProcedureTreeSimultaneousExecState)
    return memory ? new (memory) BGSProcedureTreeSimultaneousExecState : 0;
}
}   // namespace ns_BSTDerivedCreator_Create_BGSProcedureTreeSimultaneousExecState
