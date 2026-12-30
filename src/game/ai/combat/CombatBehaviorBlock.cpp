// Functions of game/ai/combat/CombatBehaviorBlock in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "TESForm.h"
#include "NiObject.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include <stdint.h>
#include <float.h>
#include "MemoryManager.h"
#include <emmintrin.h>
#include <type_traits>
#include "shared/BGSSaveGameBuffer.h"
#include "shared/BehaviorFrame.h"
#include "shared/BehaviorFrames.h"
#include "shared/BehaviorThread.h"
#include "shared/Blob.h"
#include "shared/CombatBehaviorStack.h"
#include "shared/DispatchObject.h"
#include "shared/EntryManager.h"
#include "shared/FixedString.h"
#include "shared/HandleEntry.h"
#include "shared/HandleOwner.h"
#include "shared/HandleRefObject.h"
#include "shared/InstancePool.h"
#include "shared/ManagedObject.h"
#include "shared/ObjectPtr.h"
#include "shared/PoolState.h"
#include "shared/HandleManager.h"
#include "shared/BGSEquipIndex.h"
#include "Actor.h"
#include "AITimer.h"
#include "fields/CombatBehaviorThread.h"
#include "fields/CombatBehaviorTreeNode.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatBehaviorContextBlock.h"
#include "types/BGSLoadGameBuffer.h"
#include "shared/CombatBehaviorAttacker.h"
#include "types/CombatBehaviorThread.h"

// @f4 0x1410f1750  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* CombatBehaviorBlock_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1410f1770  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool CombatBehaviorBlock_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::CombatBehaviorBlock_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x1410f17b0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* CombatBehaviorBlock_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1410f17c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorBlock_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool CombatBehaviorBlock_lambda_3917b636_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_CombatBehaviorBlock_lambda_3917b636_operator_call

// @f4 0x1410f1810  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorBlock_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatBehaviorBlock_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_CombatBehaviorBlock_lambda_4b841932_operator_call

// @f4 0x1410f1ae0  game/ai/combat/CombatBehaviorBlock.cpp:113
namespace ns_CombatBehaviorContextBlock_CheckShouldParry {
class CombatBehaviorContextBlock
{
public:
    bool CheckShouldParry() const;

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48;
    TESForm* blockingItem;      // 0x50
};

// Selector of the "Block/Parry Selector" node: no item, or an item of the form type 0x2b.
bool CombatBehaviorContextBlock::CheckShouldParry() const
{
    return !blockingItem || blockingItem->cFormType == 0x2b;
}
}   // namespace ns_CombatBehaviorContextBlock_CheckShouldParry

// @f4 0x1410f2100  game/ai/combat/CombatBehaviorBlock.cpp:199
namespace ns_CombatBehaviorBlockAttack_SaveGame {
class BGSSaveFormBuffer;
void AITimer_SaveGame(NiObject* object, void* arg);

void CombatBehaviorBlockAttack_SaveGame(NiObject* object, BGSSaveFormBuffer* apSaveGameBuffer)
{
    AITimer_SaveGame(object, apSaveGameBuffer);
    AITimer_SaveGame(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object) + 8), apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorBlockAttack_SaveGame

// @f4 0x1410f2140  game/ai/combat/CombatBehaviorBlock.cpp:209
namespace ns_CombatBehaviorBlockAttack_LoadGame {
class BGSLoadFormBuffer;
void AITimer_LoadGame(NiObject* object, void* arg);

void CombatBehaviorBlockAttack_LoadGame(NiObject* object, BGSLoadFormBuffer* apLoadGameBuffer)
{
    AITimer_LoadGame(object, apLoadGameBuffer);
    AITimer_LoadGame(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object) + 8), apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorBlockAttack_LoadGame

// @f4 0x1410f2510  game/ai/combat/CombatBehaviorBlock.cpp:276
namespace ns_CombatBehaviorBlockThreat_SaveGame {
class BGSSaveFormBuffer;
void AITimer_SaveGame(NiObject* object, void* arg);

void CombatBehaviorBlockThreat_SaveGame(NiObject* object, BGSSaveFormBuffer* apSaveGameBuffer)
{
    AITimer_SaveGame(object, apSaveGameBuffer);
    AITimer_SaveGame(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object) + 8), apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorBlockThreat_SaveGame

// @f4 0x1410f2550  game/ai/combat/CombatBehaviorBlock.cpp:286
namespace ns_CombatBehaviorBlockThreat_LoadGame {
class BGSLoadFormBuffer;
void AITimer_LoadGame(NiObject* object, void* arg);

void CombatBehaviorBlockThreat_LoadGame(NiObject* object, BGSLoadFormBuffer* apLoadGameBuffer)
{
    AITimer_LoadGame(object, apLoadGameBuffer);
    AITimer_LoadGame(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object) + 8), apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorBlockThreat_LoadGame

// @f4 0x1410f2bc0  game/ai/combat/CombatBehaviorBlock.cpp:395
namespace ns_CombatBehaviorBlock_SaveGame {
class BGSSaveFormBuffer;
class CombatBehaviorBlock;
extern "C" void AITimer_SaveGame(void* self, void* arg);

extern "C" void CombatBehaviorBlock_SaveGame(void* self, void* apSaveGameBuffer)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    AITimer_SaveGame(p, apSaveGameBuffer);
    AITimer_SaveGame(p + 8, apSaveGameBuffer);
    AITimer_SaveGame(p + 0x10, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorBlock_SaveGame

// @f4 0x1410f2c00  game/ai/combat/CombatBehaviorBlock.cpp:406
namespace ns_CombatBehaviorBlock_LoadGame {
class BGSLoadFormBuffer;
class CombatBehaviorBlock;
extern "C" void AITimer_LoadGame(void* self, void* arg);

extern "C" void CombatBehaviorBlock_LoadGame(CombatBehaviorBlock* self, BGSLoadFormBuffer* apLoadGameBuffer)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    AITimer_LoadGame(p, apLoadGameBuffer);
    AITimer_LoadGame(p + 8, apLoadGameBuffer);
    AITimer_LoadGame(p + 0x10, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorBlock_LoadGame

// @f4 0x1410f2e50  game/ai/combat/CombatBehaviorBlock.cpp:450
namespace ns_CombatBehaviorBash_Update {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class Actor;
template <int A, int B> class BSUntypedPointerHandle;
template <class T> class NiPointer;


template <class T, class H>
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : iBits(arHandle.iBits) {}
    uint32_t iBits;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class BSHandleRefObject
{
public:
    virtual void Slot0();
    virtual void DeleteThis() throw();

    void DecRefHandle() throw()
    {
        if ((AtomicDecrement(&iRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long iRefCount;
};

class Actor
{
public:
    uint32_t GetAttackState() const { return (uiActorStateFlags >> 25) & 7; }

    char pad00[0x20];
    BSHandleRefObject handleRef;    // 0x20
    char pad30[0x130 - 0x30];
    uint32_t uiActorStateFlags;     // 0x130 (ActorState)
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointerOut);
};

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;    // the null handle

// Actor source as held by the combat controller: the cached actor wins over the handle.
struct CombatActorSource
{
    Actor* pCached;
    ActorHandle hActor;

    CombatActorSource(Actor* apCached, ActorHandle ahActor)
        : pCached(apCached), hActor(apCached ? BSUntypedPointerHandle_21_5_hNull : ahActor) {}
};

struct CombatActorResolver
{
    NiPointer<Actor> spActor;
    Actor* pActor;

    void Resolve(const CombatActorSource& arSource)
    {
        if (arSource.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arSource.hActor, spActor);
            pActor = spActor.m_pObject;
        }
        else
        {
            pActor = arSource.pCached;
        }
    }
};

class CombatController
{
public:
    char pad000[0x68];
    ActorHandle hAttacker;      // 0x68
    char pad06c[0x178 - 0x6c];
    Actor* pCachedAttacker;     // 0x178
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};


// BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
struct LocalStackFrameArray
{
    typedef BSTTuple<const CombatBehaviorTreeNode*, unsigned int> Frame;

    Frame* GetData() const { return (uiCapacity & 0x80000000) ? (Frame*)&pHeap : pHeap; }

    uint32_t uiCapacity;        // 0x00 (flag 0x80000000: local storage)
    uint32_t pad04;
    Frame* pHeap;               // 0x08 (or the first local element)
};

struct CombatBlackboard
{
    char pad00[0x68];
    CombatController* pCombatController;    // 0x68
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        template <class T>
        T* Get() const
        {
            return (T*)(pThread->Stack.pBuffer + pThread->StackFrameArray.GetData()[uiFrame].second);
        }

        CombatBehaviorThread* pThread;  // 0x00
        uint32_t uiFrame;               // 0x08
    };

    void SetFailed(bool abFailed);
    void Ascend();

    CombatBehaviorStack Stack;                      // 0x000
    LocalStackFrameArray StackFrameArray;      // 0x010
    char pad020[0x128 - 0x20];
    ObjectPtr ContextPtr;                           // 0x128
    char pad138[0x158 - 0x138];
    CombatBlackboard* pBlackboard;        // 0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorBash
{
public:
    void Update();
};

// src: PC_PDB_2019 0x1410f2e50
void CombatBehaviorBash::Update()
{
    CombatController* controller = CombatBehaviorController_pCurrentThread->pBlackboard->pCombatController;
    CombatActorSource source(controller->pCachedAttacker, controller->hAttacker);
    CombatActorResolver spattacker;
    spattacker.Resolve(source);
    Actor* held = spattacker.spActor.m_pObject;
    Actor* attacker = spattacker.pActor;
    if (attacker->GetAttackState() == 0)
        CombatBehaviorController_pCurrentThread->Ascend();
    if (held)
        held->handleRef.DecRefHandle();
}
}   // namespace ns_CombatBehaviorBash_Update

// @f4 0x1410f31f0  game/ai/combat/CombatBehaviorBlock.cpp:43
namespace ns_CombatBehaviorTreeBlock_Initialize {

struct BehaviorTree;
struct TreeNode {
    const void* dispatch;
    FixedString name;
    TreeNode* parent;
    TreeNode** children;
    uint32_t count, capacity;
};
struct TreeBranch : BSTArrayHeapAllocator, BSTArrayBase {
    void Release();
};
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
void BSTArrayBase_dtor(BSTArrayBase*);
inline void TreeBranch::Release() {
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void* MemoryManager_Allocate(MemoryManager*, size_t, uint32_t, bool);
TreeNode* CombatBehaviorTreeNode_ctor(TreeNode*);
TreeBranch* CombatBehaviorTree_AddNode(TreeBranch*, const char*, TreeNode*);
TreeBranch* CombatBehaviorTree_TreeBuilder_operator_comma(TreeBranch*, TreeBranch*);
TreeBranch* CombatBehaviorTree_TreeBuilder_operator_index(TreeBranch*, TreeBranch*);
TreeNode* CombatBehaviorTree_TreeBuilder_GetNode(TreeBranch*);
void CombatBehaviorTreeNode_AddChild(TreeNode*, TreeNode*);
void CombatBehaviorTree_CreateTree(BehaviorTree*, TreeNode*);
FixedString* BSFixedString_ctor_char(FixedString*, const char*);
FixedString* BSFixedString_operator_assign_2(FixedString*, FixedString*);
void BSFixedString_dtor(FixedString*);
int FormatTextBuffer(char*, size_t, const char*, ...);

template<class T>
inline T* AllocateNode() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return static_cast<T*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(T), 0, false));
}


extern const char CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float_vftable;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorParry_vftable;
extern const char CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float_Actor;
extern const char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_NextChildSelector;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_vftable;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorBlockThreat_vftable;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorBash_vftable;
extern const char CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc2_CombatBehaviorTarget;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorBlock_vftable;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorBlockAttack_vftable;
extern const char CombatBehaviorTreeNodeObject_vftable_IndexChildSelector;
extern const char CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextBlock;
extern const char CombatBehaviorTreeCreateContextNode2_vftable_CombatBehaviorContextBlock;

struct EquipContext;
struct InventoryItem;
struct BlockContext;
struct Attacker {};
struct ChanceExpression { float (*evaluate)(Actor*); Attacker subject; };
struct RandomExpression { bool (*test)(float); ChanceExpression chance; };
struct Target {};
struct ActorPair { Attacker attacker; Target target; };
struct PairChanceExpression { float (*evaluate)(Actor*, Actor*); ActorPair subjects; };
struct PairRandomExpression { bool (*test)(float); PairChanceExpression chance; };
struct PairRandomNode : TreeNode { PairRandomExpression expression; bool enabled; };
struct RandomNode : TreeNode { RandomExpression expression; bool enabled; };
struct IdleNode : TreeNode { float duration; };
struct ValueNode : TreeNode { TreeNode* child; bool (*select)(BlockContext*); };
struct ContextNode : TreeNode { const InventoryItem* (*item)(EquipContext*); unsigned attackType; };
bool RandomBoolChance(float);
const InventoryItem* CombatBehaviorEquipContext_QEquippedItem(EquipContext*);
bool CombatBehaviorContextBlock_CheckShouldParry(BlockContext*);
float CombatAIFormulas_CalcParryChance(Actor*);
float CombatAIFormulas_CalcBlockThreatChance(Actor*);
float CombatAIFormulas_CalcBashChance(Actor*,Actor*);
float CombatAIFormulas_CalcBlockChance(Actor*);
float CombatAIFormulas_CalcOffensiveBashChance(Actor*,Actor*);
float CombatAIFormulas_CalcBlockAttackChance(Actor*);

class CombatBehaviorTree {
public:
    class CombatBehaviorAttacker {};
};
template<class F, class A> class CombatBehaviorFunc1 {
public:
    F evaluate;
    A argument;
};
template<class F> class CombatBehaviorExpression {
public:
    F function;
};
typedef CombatBehaviorExpression<CombatBehaviorFunc1<float (*)(Actor*), CombatBehaviorTree::CombatBehaviorAttacker>> Chance;
typedef CombatBehaviorExpression<CombatBehaviorFunc1<bool (*)(float), Chance>> Predicate;
class BehaviorNode {
public:
    virtual ~BehaviorNode();
    FixedString name;
    TreeNode* parent;
    TreeNode** children;
    uint32_t count, capacity;
};
template<class E> class CombatBehaviorTreeConditionalNode : public BehaviorNode {
public:
    CombatBehaviorTreeConditionalNode(const E& value) : expression(value), enabled(true) {}
    E expression;
    bool enabled;
};
typedef CombatBehaviorTreeConditionalNode<Predicate> ParryCondition;

inline ParryCondition* MakeParryCondition(const Predicate& predicate) {
    ParryCondition* node;
    if (ParryCondition* storage = AllocateNode<ParryCondition>()) {
        CombatBehaviorTreeNode_ctor(reinterpret_cast<TreeNode*>(storage));
        node = new (storage) ParryCondition(predicate);
    } else {
        node = nullptr;
    }
    return node;
}
// src: branch names identify the parry and block behavior tree.
void BuildBlockBehaviorTree(BehaviorTree* tree) {
    IdleNode* parryIdle;
    if (IdleNode* storage=AllocateNode<IdleNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float_vftable;
        storage->duration=0.1f;
        parryIdle=storage;
    } else {
        parryIdle=0;
    }
    TreeNode* parry;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorParry_vftable;
        parry=storage;
    } else {
        parry=0;
    }
    Chance randomParryChance;
    randomParryChance.function.evaluate = CombatAIFormulas_CalcParryChance;
    Predicate randomParryPredicate;
    randomParryPredicate.function.argument = randomParryChance;
    randomParryPredicate.function.evaluate = RandomBoolChance;
    ParryCondition* randomParry = MakeParryCondition(randomParryPredicate);
    char randomParryLabel[260];
    FormatTextBuffer(randomParryLabel,sizeof(randomParryLabel),"RandomNode - %s","Parry");
    FixedString randomParryName;
    BSFixedString_operator_assign_2(&randomParry->name,BSFixedString_ctor_char(&randomParryName,randomParryLabel));
    BSFixedString_dtor(&randomParryName);
    CombatBehaviorTreeNode_AddChild(reinterpret_cast<TreeNode*>(randomParry), parry);
    TreeBranch parryBranch;
    CombatBehaviorTree_AddNode(&parryBranch,"Parry",parry);
    TreeNode* parrySelector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_NextChildSelector;
        parrySelector=storage;
    } else {
        parrySelector=0;
    }
    TreeNode* parryRepeat;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_vftable;
        parryRepeat=storage;
    } else {
        parryRepeat=0;
    }
    IdleNode* blockIdle;
    if (IdleNode* storage=AllocateNode<IdleNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float_vftable;
        storage->duration=0.25f;
        blockIdle=storage;
    } else {
        blockIdle=0;
    }
    TreeNode* threat;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorBlockThreat_vftable;
        threat=storage;
    } else {
        threat=0;
    }
    ChanceExpression randomThreatChance;
    randomThreatChance.evaluate=CombatAIFormulas_CalcBlockThreatChance;
    RandomExpression randomThreatPredicate={RandomBoolChance,randomThreatChance};
    RandomNode* randomThreat;
    if (RandomNode* storage=AllocateNode<RandomNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float_Actor;
        storage->expression=randomThreatPredicate;
        storage->enabled=true;
        randomThreat=storage;
    } else {
        randomThreat=0;
    }
    char randomThreatLabel[260];
    FormatTextBuffer(randomThreatLabel,sizeof(randomThreatLabel),"RandomNode - %s","Block Threat");
    FixedString randomThreatName;
    BSFixedString_operator_assign_2(&randomThreat->name,BSFixedString_ctor_char(&randomThreatName,randomThreatLabel));
    BSFixedString_dtor(&randomThreatName);
    CombatBehaviorTreeNode_AddChild(randomThreat,threat);
    TreeBranch threatBranch;
    CombatBehaviorTree_AddNode(&threatBranch,"Block Threat",threat);
    TreeNode* bash;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorBash_vftable;
        bash=storage;
    } else {
        bash=0;
    }
    PairChanceExpression randomBashChance;
    randomBashChance.evaluate=CombatAIFormulas_CalcBashChance;
    PairRandomExpression randomBashPredicate={RandomBoolChance,randomBashChance};
    PairRandomNode* randomBash;
    if (PairRandomNode* storage=AllocateNode<PairRandomNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc2_CombatBehaviorTarget;
        storage->expression=randomBashPredicate;
        storage->enabled=true;
        randomBash=storage;
    } else {
        randomBash=0;
    }
    char randomBashLabel[260];
    FormatTextBuffer(randomBashLabel,sizeof(randomBashLabel),"RandomNode - %s","Bash");
    FixedString randomBashName;
    BSFixedString_operator_assign_2(&randomBash->name,BSFixedString_ctor_char(&randomBashName,randomBashLabel));
    BSFixedString_dtor(&randomBashName);
    CombatBehaviorTreeNode_AddChild(randomBash,bash);
    TreeBranch bashBranch;
    CombatBehaviorTree_AddNode(&bashBranch,"Bash",bash);
    TreeNode* block;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorBlock_vftable;
        block=storage;
    } else {
        block=0;
    }
    ChanceExpression randomBlockChance;
    randomBlockChance.evaluate=CombatAIFormulas_CalcBlockChance;
    RandomExpression randomBlockPredicate={RandomBoolChance,randomBlockChance};
    RandomNode* randomBlock;
    if (RandomNode* storage=AllocateNode<RandomNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float_Actor;
        storage->expression=randomBlockPredicate;
        storage->enabled=true;
        randomBlock=storage;
    } else {
        randomBlock=0;
    }
    char randomBlockLabel[260];
    FormatTextBuffer(randomBlockLabel,sizeof(randomBlockLabel),"RandomNode - %s","Block");
    FixedString randomBlockName;
    BSFixedString_operator_assign_2(&randomBlock->name,BSFixedString_ctor_char(&randomBlockName,randomBlockLabel));
    BSFixedString_dtor(&randomBlockName);
    CombatBehaviorTreeNode_AddChild(randomBlock,block);
    TreeBranch blockBranch;
    CombatBehaviorTree_AddNode(&blockBranch,"Block",block);
    TreeNode* offensive;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorBash_vftable;
        offensive=storage;
    } else {
        offensive=0;
    }
    PairChanceExpression randomOffensiveChance;
    randomOffensiveChance.evaluate=CombatAIFormulas_CalcOffensiveBashChance;
    PairRandomExpression randomOffensivePredicate={RandomBoolChance,randomOffensiveChance};
    PairRandomNode* randomOffensive;
    if (PairRandomNode* storage=AllocateNode<PairRandomNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc2_CombatBehaviorTarget;
        storage->expression=randomOffensivePredicate;
        storage->enabled=true;
        randomOffensive=storage;
    } else {
        randomOffensive=0;
    }
    char randomOffensiveLabel[260];
    FormatTextBuffer(randomOffensiveLabel,sizeof(randomOffensiveLabel),"RandomNode - %s","Offensive Bash");
    FixedString randomOffensiveName;
    BSFixedString_operator_assign_2(&randomOffensive->name,BSFixedString_ctor_char(&randomOffensiveName,randomOffensiveLabel));
    BSFixedString_dtor(&randomOffensiveName);
    CombatBehaviorTreeNode_AddChild(randomOffensive,offensive);
    TreeBranch offensiveBranch;
    CombatBehaviorTree_AddNode(&offensiveBranch,"Offensive Bash",offensive);
    TreeNode* defensive;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorBash_vftable;
        defensive=storage;
    } else {
        defensive=0;
    }
    PairChanceExpression randomDefensiveChance;
    randomDefensiveChance.evaluate=CombatAIFormulas_CalcBashChance;
    PairRandomExpression randomDefensivePredicate={RandomBoolChance,randomDefensiveChance};
    PairRandomNode* randomDefensive;
    if (PairRandomNode* storage=AllocateNode<PairRandomNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc2_CombatBehaviorTarget;
        storage->expression=randomDefensivePredicate;
        storage->enabled=true;
        randomDefensive=storage;
    } else {
        randomDefensive=0;
    }
    char randomDefensiveLabel[260];
    FormatTextBuffer(randomDefensiveLabel,sizeof(randomDefensiveLabel),"RandomNode - %s","Bash");
    FixedString randomDefensiveName;
    BSFixedString_operator_assign_2(&randomDefensive->name,BSFixedString_ctor_char(&randomDefensiveName,randomDefensiveLabel));
    BSFixedString_dtor(&randomDefensiveName);
    CombatBehaviorTreeNode_AddChild(randomDefensive,defensive);
    TreeBranch defensiveBranch;
    CombatBehaviorTree_AddNode(&defensiveBranch,"Bash",defensive);
    TreeNode* attack;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorBlockAttack_vftable;
        attack=storage;
    } else {
        attack=0;
    }
    ChanceExpression randomAttackChance;
    randomAttackChance.evaluate=CombatAIFormulas_CalcBlockAttackChance;
    RandomExpression randomAttackPredicate={RandomBoolChance,randomAttackChance};
    RandomNode* randomAttack;
    if (RandomNode* storage=AllocateNode<RandomNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float_Actor;
        storage->expression=randomAttackPredicate;
        storage->enabled=true;
        randomAttack=storage;
    } else {
        randomAttack=0;
    }
    char randomAttackLabel[260];
    FormatTextBuffer(randomAttackLabel,sizeof(randomAttackLabel),"RandomNode - %s","Block Attack");
    FixedString randomAttackName;
    BSFixedString_operator_assign_2(&randomAttack->name,BSFixedString_ctor_char(&randomAttackName,randomAttackLabel));
    BSFixedString_dtor(&randomAttackName);
    CombatBehaviorTreeNode_AddChild(randomAttack,attack);
    TreeBranch attackBranch;
    CombatBehaviorTree_AddNode(&attackBranch,"Block Attack",attack);
    TreeNode* blockSelector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_NextChildSelector;
        blockSelector=storage;
    } else {
        blockSelector=0;
    }
    TreeNode* blockRepeat;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_vftable;
        blockRepeat=storage;
    } else {
        blockRepeat=0;
    }
    TreeNode* selector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_vftable_IndexChildSelector;
        selector=storage;
    } else {
        selector=0;
    }
    ValueNode* mode;
    if (ValueNode* storage=AllocateNode<ValueNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextBlock;
        storage->child=selector;
        storage->select=CombatBehaviorContextBlock_CheckShouldParry;
        mode=storage;
    } else {
        mode=0;
    }
    FixedString modeName;
    BSFixedString_operator_assign_2(&selector->name,BSFixedString_ctor_char(&modeName,"Block/Parry Selector"));
    BSFixedString_dtor(&modeName);
    char modeLabel[260];
    FormatTextBuffer(modeLabel,sizeof(modeLabel),"ValueNode - %s","Block/Parry Selector");
    TreeBranch modeBranch;
    CombatBehaviorTree_AddNode(&modeBranch,modeLabel,mode);
    ContextNode* context;
    if (ContextNode* storage=AllocateNode<ContextNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeCreateContextNode2_vftable_CombatBehaviorContextBlock;
        storage->item=CombatBehaviorEquipContext_QEquippedItem;
        storage->attackType=1;
        context=storage;
    } else {
        context=0;
    }
    TreeBranch parryIdleBranch;
    TreeBranch* parryIdleBranchLink=CombatBehaviorTree_AddNode(&parryIdleBranch,"Parry Idle",parryIdle);
    TreeBranch* parryChildren=CombatBehaviorTree_TreeBuilder_operator_comma(&parryBranch,parryIdleBranchLink);
    TreeBranch parrySelectorBranch;
    TreeBranch* parrySelectorBranchLink=CombatBehaviorTree_AddNode(&parrySelectorBranch,"Parry Selector",parrySelector);
    TreeBranch* parrySelectorChildren=CombatBehaviorTree_TreeBuilder_operator_index(parrySelectorBranchLink,parryChildren);
    TreeBranch parryRepeatBranch;
    TreeBranch* parryRepeatBranchLink=CombatBehaviorTree_AddNode(&parryRepeatBranch,"Parry Repeat",parryRepeat);
    TreeBranch* parryRepeatChildren=CombatBehaviorTree_TreeBuilder_operator_index(parryRepeatBranchLink,parrySelectorChildren);
    TreeBranch blockIdleBranch;
    TreeBranch* blockIdleBranchLink=CombatBehaviorTree_AddNode(&blockIdleBranch,"Block Idle",blockIdle);
    TreeBranch* blockChildren=CombatBehaviorTree_TreeBuilder_operator_index(&blockBranch,&bashBranch);
    TreeBranch* attackChildren=CombatBehaviorTree_TreeBuilder_operator_index(&attackBranch,&defensiveBranch);
    attackChildren=CombatBehaviorTree_TreeBuilder_operator_comma(attackChildren,&offensiveBranch);
    attackChildren=CombatBehaviorTree_TreeBuilder_operator_comma(attackChildren,blockChildren);
    attackChildren=CombatBehaviorTree_TreeBuilder_operator_comma(attackChildren,&threatBranch);
    attackChildren=CombatBehaviorTree_TreeBuilder_operator_comma(attackChildren,blockIdleBranchLink);
    TreeBranch blockSelectorBranch;
    TreeBranch* blockSelectorBranchLink=CombatBehaviorTree_AddNode(&blockSelectorBranch,"Block Selector",blockSelector);
    TreeBranch* blockSelectorChildren=CombatBehaviorTree_TreeBuilder_operator_index(blockSelectorBranchLink,attackChildren);
    TreeBranch blockRepeatBranch;
    TreeBranch* blockRepeatBranchLink=CombatBehaviorTree_AddNode(&blockRepeatBranch,"Block Repeat",blockRepeat);
    TreeBranch* blockRepeatChildren=CombatBehaviorTree_TreeBuilder_operator_index(blockRepeatBranchLink,blockSelectorChildren);
    blockRepeatChildren=CombatBehaviorTree_TreeBuilder_operator_comma(blockRepeatChildren,parryRepeatChildren);
    TreeBranch* modeChildren=CombatBehaviorTree_TreeBuilder_operator_index(&modeBranch,blockRepeatChildren);
    TreeBranch contextBranch;
    TreeBranch* contextBranchLink=CombatBehaviorTree_AddNode(&contextBranch,"Block Context",context);
    TreeBranch* contextChildren=CombatBehaviorTree_TreeBuilder_operator_index(contextBranchLink,modeChildren);
    CombatBehaviorTree_CreateTree(tree,CombatBehaviorTree_TreeBuilder_GetNode(contextChildren));
    contextBranch.Release();
    modeBranch.Release();
    blockRepeatBranch.Release();
    blockSelectorBranch.Release();
    attackBranch.Release();
    defensiveBranch.Release();
    offensiveBranch.Release();
    blockBranch.Release();
    bashBranch.Release();
    threatBranch.Release();
    blockIdleBranch.Release();
    parryRepeatBranch.Release();
    parrySelectorBranch.Release();
    parryBranch.Release();
    parryIdleBranch.Release();
}

}   // namespace ns_CombatBehaviorTreeBlock_Initialize

// @f4 0x1410f4190  game/ai/combat/CombatBehaviorBlock.cpp:122
namespace ns_CombatBehaviorBlock_lambda_2de2799d_operator_call {
// The object whose field is tested.  src: reasoned name
struct Object {
    uint8_t m_pad00[0x08];
    void* m_pField08;   // +0x08
};

// The holder of the object pointer.  src: reasoned name
struct Self {
    Object* m_pObject;   // +0x00
};

// The comparison scale.  src: data in the executable
extern "C" float DEG_90_CombatBehaviorBlock;

// Reports whether the point is within the scaled limit.  src: traced callee
extern "C" bool Actor_IsPointInAimCone(void* pObject, void* pPoint, float fLimit);

// Tells whether the point is closer than the limit.  src: reasoned name
int CombatBehaviorBlock_lambda_2de2799d_operator_call(Self* self, void* apThreat)
{
    Object* pObject = *(Object**)self;
    void* pField = pObject->m_pField08;
    return !Actor_IsPointInAimCone(pField, (char*)apThreat + 0x18, DEG_90_CombatBehaviorBlock);
}
}   // namespace ns_CombatBehaviorBlock_lambda_2de2799d_operator_call

// @f4 0x1410f41d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorBlock_lambda_70dcb42e_operator_call {
struct Manager {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
// Register (id, object) in the manager's handle table.
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct LocalVisitor {
    uint32_t id;

    bool CombatBehaviorBlock_lambda_70dcb42e_operator_call(void* const* object);
};

bool LocalVisitor::CombatBehaviorBlock_lambda_70dcb42e_operator_call(void* const* aHandle)
{
    if (*aHandle != NULL)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->handles, *aHandle, id);
    }
    return false;
}
}   // namespace ns_CombatBehaviorBlock_lambda_70dcb42e_operator_call

// @f4 0x1410f4250  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorBlock_lambda_d6089f21_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorBlock_lambda_d6089f21_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorBlock_lambda_d6089f21_operator_call

// @f4 0x1410f42e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorBlock_lambda_18fbf93b_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatBehaviorBlock_lambda_18fbf93b_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorBlock_lambda_18fbf93b_operator_call

// @f4 0x1410f4300  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorBlock_lambda_18fbf93b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatBehaviorBlock_lambda_18fbf93b_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorBlock_lambda_18fbf93b_helper_func_cdecl

// @f4 0x1410f4350  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorBlock_lambda_6de60942_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorBlock_lambda_6de60942_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorBlock_lambda_6de60942_operator_call

// @f4 0x1410f43a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorBlock_lambda_6de60942_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorBlock_lambda_6de60942_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorBlock_lambda_6de60942_helper_func_cdecl

// @f4 0x1410f4400  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextBlock {
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class CombatBehaviorContextBlock {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc { public: FunctionType Function; };
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x1410f4400
template<> template<>
CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const> >::operator unsigned int() const {
    return (CurrentBehaviorContext<CombatBehaviorContextBlock>()->*Expression.Function)();
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextBlock

// @f4 0x1410f4460  game/ai/combat/CombatBehaviorExpression.h:144
namespace ns_CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextBlock {
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class CombatBehaviorContextBlock {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x1410f4460
template<> template<>
CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const>::operator unsigned int() const {
    return (CurrentBehaviorContext<CombatBehaviorContextBlock>()->*Function)();
}
}   // namespace ns_CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_CombatBehaviorContextBlock

// @f4 0x1410f44c0  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_float_float_CombatBehaviorFunc2 {
extern "C" void* CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(void* self);
extern "C" void* CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(void* self);

extern "C" void CombatBehaviorExpression_operator_cast_float_float_CombatBehaviorFunc2(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* a = CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(p + 9);
    void* b = CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(p + 8);
    void (*fn)(void*, void*) = reinterpret_cast<void (*)(void*, void*)>(*reinterpret_cast<void**>(self));
    fn(b, a);
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_float_float_CombatBehaviorFunc2

// @f4 0x1410f4500  game/ai/combat/CombatBehaviorExpression.h:113
namespace ns_CombatBehaviorFunc2_operator_cast_float_float_Actor {
extern "C" void* CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(void* self);
extern "C" void* CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(void* self);

extern "C" void CombatBehaviorFunc2_operator_cast_float_float_Actor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* a = CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(p + 9);
    void* b = CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(p + 8);
    void (*fn)(void*, void*) = reinterpret_cast<void (*)(void*, void*)>(*reinterpret_cast<void**>(self));
    fn(b, a);
}
}   // namespace ns_CombatBehaviorFunc2_operator_cast_float_float_Actor

// @f4 0x1410f4540  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorFunc1_float_CombatBehaviorFunc2 {
extern "C" void* CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(void* self);
extern "C" void* CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(void* self);

struct CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorFunc2_CombatBehaviorTarget_Struct {
    void* unk00;
    void* unk08;
    uint8_t unk10[0x11];
};

extern "C" void CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorFunc2_CombatBehaviorTarget(CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorFunc2_CombatBehaviorTarget_Struct* self)
{
    void* a = CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(reinterpret_cast<uint8_t*>(self) + 0x11);
    void* b = CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(reinterpret_cast<uint8_t*>(self) + 0x10);
    typedef void (*Fn)(void*, void*);
    Fn fn = reinterpret_cast<Fn>(self->unk08);
    fn(b, a);
    typedef void (*Fn0)();
    Fn0 tail = reinterpret_cast<Fn0>(self->unk00);
    tail();
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorFunc1_float_CombatBehaviorFunc2

// @f4 0x1410f4580  game/ai/combat/CombatBehaviorExpression.h:99
namespace ns_CombatBehaviorFunc1_operator_cast_bool_bool_CombatBehaviorFunc2 {
extern "C" void* CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(void* self);
extern "C" void* CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(void* self);

struct CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorFunc2_CombatBehaviorTarget_Struct {
    void* unk00;
    void* unk08;
    uint8_t unk10[0x11];
};

extern "C" void CombatBehaviorFunc1_operator_cast_bool_bool_CombatBehaviorFunc2(CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorFunc2_CombatBehaviorTarget_Struct* self)
{
    void* a = CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(reinterpret_cast<uint8_t*>(self) + 0x11);
    void* b = CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(reinterpret_cast<uint8_t*>(self) + 0x10);
    typedef void (*Fn)(void*, void*);
    Fn fn = reinterpret_cast<Fn>(self->unk08);
    fn(b, a);
    typedef void (*Fn0)();
    Fn0 tail = reinterpret_cast<Fn0>(self->unk00);
    tail();
}
}   // namespace ns_CombatBehaviorFunc1_operator_cast_bool_bool_CombatBehaviorFunc2

// @f4 0x1410f46d0  game/ai/combat/CombatBehaviorTree.h:72
void CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextBlock(void* apThis);

void* CombatBehaviorTree_AddValueNode_CombatBehaviorContextBlock(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextBlock(apThis);
	return apThis;
}

// @f4 0x1410f46f0  game/ai/combat/CombatBehaviorTree.inl:86
namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextBlock {
struct Allocator {
    uint32_t state;
};

struct Node {
    void* vtable;
    char field_08[0x20];
    void* field_28;
    void* field_30;
};

struct Owner {
    char field_00[8];
    FixedString field_08;
};

extern Allocator MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextBlock;

void MemoryManager_UpdateInitState(Allocator* allocator, int* guard);
void* MemoryManager_Allocate(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void CombatBehaviorTreeNode_ctor(Node* node);
FixedString* BSFixedString_ctor_char(FixedString* string, const char* text);
void BSFixedString_operator_assign_2(FixedString* target, FixedString* source);
void BSFixedString_dtor(FixedString* string);
int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
void CombatBehaviorTree_AddNode(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextBlock(void* result, const char* apName, void** arValue, Owner* apNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Node* memory = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x38, 0, false));
    Node* node;
    if (memory) {
        CombatBehaviorTreeNode_ctor(memory);
        memory->vtable = &CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextBlock;
        memory->field_28 = apNode;
        memory->field_30 = *arValue;
        node = memory;
    } else {
        node = 0;
    }
    FixedString string;
    BSFixedString_operator_assign_2(&apNode->field_08, BSFixedString_ctor_char(&string, apName));
    BSFixedString_dtor(&string);
    char pname[0x104];
    BSsprintf_char_uint64(pname, 0x104, "ValueNode - %s", apName);
    CombatBehaviorTree_AddNode(result, pname, node);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextBlock

// @f4 0x1410f47e0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorBash {
// A growable buffer with its used size at +0x0c.  src: reasoned name
struct Buffer {
    char unknown000[0xc];
    uint32_t size;
};

// Where a reserved field lives.  src: reasoned name
struct Cursor {
    Buffer* buffer;
    uint32_t offset;
};

void CombatBehaviorStack_CheckBuffer(Buffer* buffer, uint32_t size);

// Reserves four bytes at the end and returns where they are.
Cursor* CombatBehaviorStack_Allocate_CombatBehaviorBash(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorBash

// @f4 0x1410f4830  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorBlock {
// An append-only byte buffer.
struct Buffer {
    uint8_t* data;      // 0x00
    uint32_t capacity;  // 0x08
    uint32_t size;      // 0x0C
};

// A position inside a buffer: the buffer and a byte offset.
struct Cursor {
    Buffer* buffer;   // 0x00
    uint32_t offset;  // 0x08
};

void CombatBehaviorStack_CheckBuffer(Buffer* buffer, uint32_t newSize);

Cursor* CombatBehaviorStack_Allocate_CombatBehaviorBlock(Buffer* __restrict buffer, Cursor* __restrict result)
{
    uint32_t newSize = buffer->size + 24;

    CombatBehaviorStack_CheckBuffer(buffer, newSize);

    uint32_t offset = buffer->size;
    result->buffer = buffer;
    result->offset = offset;
    buffer->size = newSize;

    float* values = (float*)(buffer->data + offset);
    if (values) {
        values[0] = -3.402823466e+38f;
        values[1] = -3.402823466e+38f;
        values[2] = -3.402823466e+38f;
        values[3] = -3.402823466e+38f;
        values[4] = -3.402823466e+38f;
        values[5] = -3.402823466e+38f;
    }

    return result;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorBlock

// @f4 0x1410f48b0  game/ai/combat/CombatBehaviorStack.inl:74
// CombatBehaviorStack_Allocate_CombatBehaviorBlockAttack: appends a new 16-byte record to a byte buffer: makes room for it (CombatBehaviorStack_CheckBuffer), builds it in place
// (four floats at the lowest finite value) and returns a handle of the buffer and the record's offset. The buffer, the record and the handle are private stand-ins in own words; the record's fields are named by
// their offsets.

struct Record
{
    Record() : unknown00(-FLT_MAX), unknown04(-FLT_MAX), unknown08(-FLT_MAX), unknown0c(-FLT_MAX) {}

    float unknown00;
    float unknown04;
    float unknown08;
    float unknown0c;
};

struct ByteBuffer;

struct RecordHandle
{
    ByteBuffer* buffer;
    uint32_t offset;
};

struct ByteBuffer
{
    RecordHandle CombatBehaviorStack_Allocate_CombatBehaviorBlockAttack();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // makes room for the given size

    uint8_t* data;
    uint32_t unknown008;
    uint32_t size;
};

RecordHandle ByteBuffer::CombatBehaviorStack_Allocate_CombatBehaviorBlockAttack()
{
    uint32_t newSize = size + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordHandle handle = { this, size };
    size = newSize;
    new (data + handle.offset) Record;
    return handle;
}

// @f4 0x1410f4920  game/ai/combat/CombatBehaviorStack.inl:74
// Appends a 16-byte slot initialized to four -FLT_MAX values and returns a handle (buffer, offset) to it.

struct SlotBuffer;

struct LowestFloats
{
	LowestFloats() : a(-3.402823466e+38f), b(-3.402823466e+38f), c(-3.402823466e+38f), d(-3.402823466e+38f) {}

	float a;  // 00
	float b;  // 04
	float c;  // 08
	float d;  // 0C
};

struct SlotHandle
{
	SlotBuffer* buffer;  // 00
	uint32_t offset;     // 08
};

struct SlotBuffer
{
	void CombatBehaviorStack_CheckBuffer(uint32_t a_size) throw();
	SlotHandle CombatBehaviorStack_Allocate_CombatBehaviorBlockThreat();

	char* data;      // 00
	uint32_t unk08;  // 08
	uint32_t size;   // 0C
};

SlotHandle SlotBuffer::CombatBehaviorStack_Allocate_CombatBehaviorBlockThreat()
{
	uint32_t newSize = size + 16;
	CombatBehaviorStack_CheckBuffer(newSize);
	uint32_t offset = size;
	SlotHandle handle;
	handle.buffer = this;
	handle.offset = offset;
	size = newSize;
	new (data + offset) LowestFloats();
	return handle;
}

// @f4 0x1410f4a00  game/ai/combat/CombatBehaviorStack.inl:99
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextBlock_CombatBehaviorContextMelee {
struct Info {
    uint8_t pad0[0x18];
    uint32_t size;
};

struct Entry {
    uint64_t a;
    uint32_t offset;
    uint32_t pad;
};

struct Table {
    uint8_t* base;
    uint64_t pad8;
    uint32_t flags;
    uint32_t pad14;
    Entry* ptr;
};

struct ThreadData {
    uint8_t pad0[0x128];
    Table* table;
    volatile uint64_t index;
};

extern __declspec(thread) ThreadData* CombatBehaviorController_pCurrentThread;

struct Ret {
    void* buf;
    uint32_t offset;
};

struct Callback {
    void** (*fn)(void*);
};

struct CombatBehaviorStack {
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    Ret CombatBehaviorStack_Allocate_CombatBehaviorContextBlock(Callback* cb, uint32_t* arg);
};

Info* BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee(CombatBehaviorStack* b) throw();
void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* b, uint32_t size) throw();
void CombatBehaviorContextMelee_ctor_CombatInventoryItem(void* p, void* val, uint32_t type) throw();

static inline uint32_t Align4(uint32_t v)
{
    return (v + 3) & 0xfffffffc;
}

Ret CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorContextBlock(Callback* arData1, uint32_t* arData2)
{
    Info* info = BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee(this);
    uint32_t newUsed = Align4(Align4(info->size) + 0x70) + this->uiSize;
    CombatBehaviorStack_CheckBuffer(this, newUsed);
    uint32_t oldUsed = this->uiSize;
    this->uiSize = newUsed;
    Ret r;
    r.buf = this;
    r.offset = oldUsed;
    uint8_t* ptr = this->pBuffer + oldUsed;
    if (ptr) {
        ThreadData* td = CombatBehaviorController_pCurrentThread;
        Table* table = td->table;
        uint64_t idx64 = td->index;
        uint32_t idx = (uint32_t)idx64;
        Entry* entries = (table->flags & 0x80000000) ? (Entry*)&table->ptr : table->ptr;
        void* item = table->base + entries[idx].offset;
        void** res = arData1->fn(item);
        CombatBehaviorContextMelee_ctor_CombatInventoryItem(ptr, *res, *arData2);
    }
    return r;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextBlock_CombatBehaviorContextMelee

// @f4 0x1410f4ad0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorParry {
// A growable buffer with its used size at +0x0c.  src: reasoned name
struct Buffer {
    char unknown000[0xc];
    uint32_t size;
};

// Where a reserved field lives.  src: reasoned name
struct Cursor {
    Buffer* buffer;
    uint32_t offset;
};

void CombatBehaviorStack_CheckBuffer(Buffer* buffer, uint32_t size);

// Reserves four bytes at the end and returns where they are.
Cursor* CombatBehaviorStack_Allocate_CombatBehaviorParry(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorParry

// @f4 0x1410f4b20  game/ai/combat/CombatBehaviorTree.inl:178
namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorFunc2_CombatBehaviorTarget {
struct BehaviorNode;
struct StringEntry;
struct MemoryManager;

typedef bool (*ThresholdPredicate)(float value);
typedef float (*ActorComparison)(Actor* attacker, Actor* target);


struct PredicateExpression
{
    ThresholdPredicate predicate;
    ActorComparison comparison;
    CombatBehaviorAttacker operands;
};

struct ConditionalNode
{
    const void* dispatch;
    StringEntry* name;
    BehaviorNode* parent;
    BehaviorNode** children;
    uint32_t childCount;
    PredicateExpression expression;
    bool inverted;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const char CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc2_CombatBehaviorTarget;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void CombatBehaviorTreeNode_ctor(ConditionalNode* node);

ConditionalNode* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorFunc2_CombatBehaviorAttacker(const PredicateExpression& arCondition, bool abFail)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    ConditionalNode* node = static_cast<ConditionalNode*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ConditionalNode), 0, false));
    if (node)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->dispatch = &CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc2_CombatBehaviorTarget;
        node->expression = arCondition;
        node->inverted = abFail;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorFunc2_CombatBehaviorTarget

// @f4 0x1410f4bc0  game/ai/combat/CombatBehaviorTree.inl:205
namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextBlock {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern char CombatBehaviorTreeCreateContextNode2_vftable_CombatBehaviorContextBlock[];
void CombatBehaviorTreeNode_ctor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_Allocate(void*, size_t, int, bool);

void* CombatBehaviorTree_CreateContext_CombatBehaviorContextBlock(void* arData1, void* arData2, int apArg3)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* rbx = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x38, 0, false);
    if (rbx)
    {
        CombatBehaviorTreeNode_ctor(rbx);
        *(void**)rbx = CombatBehaviorTreeCreateContextNode2_vftable_CombatBehaviorContextBlock;
        *(void**)((char*)rbx + 0x28) = *(void**)arData1;
        *(int*)((char*)rbx + 0x30) = *(int*)arData2;
        return rbx;
    }
    return rbx;
}
}   // namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextBlock

// @f4 0x1410f4c50  game/ai/combat/CombatBehaviorTree.inl:287
struct Pair {
    void* first;
    uint64_t second;
};

// CombatBehaviorTree_CreateExpression_float_CombatBehaviorTarget: returns a pair holding the given pointer, copied from a local.  src: reasoned name (placeholder kept)
Pair* CombatBehaviorTree_CreateExpression_float_CombatBehaviorTarget(Pair* result, void* first)
{
    Pair local;
    local.first = first;
    *result = local;
    return result;
}

// @f4 0x1410f4ca0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorBash {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorBash;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorBash>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorBash

// @f4 0x1410f4d10  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorBlock {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorBlock;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorBlock>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorBlock

// @f4 0x1410f4d80  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorBlockAttack {
struct MemoryManager;

struct CombatBehaviorTreeNode {
    const void* dispatch;
    void* Name;
    CombatBehaviorTreeNode* pParent;
    const char* pChildArray;
    uint32_t uiChildCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorBlockAttack_vftable[];

extern void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
extern CombatBehaviorTreeNode* CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* node);

CombatBehaviorTreeNode* CombatBehaviorTree_CreateObject_CombatBehaviorBlockAttack() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    CombatBehaviorTreeNode* node = static_cast<CombatBehaviorTreeNode*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(CombatBehaviorTreeNode), 0, false));
    if (node) {
        CombatBehaviorTreeNode_ctor(node);
        node->dispatch = CombatBehaviorTreeNodeObject_CombatBehaviorBlockAttack_vftable;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorBlockAttack

// @f4 0x1410f4df0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorBlockThreat {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorBlockThreat;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorBlockThreat>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorBlockThreat

// @f4 0x1410f4e60  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorParry {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorParry;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorParry>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorParry

// @f4 0x1410f4f10  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextBlock {
// src: reasoned (an entry header; its name length at 0x18)
struct EntryInfo
{
    uint8_t  unk00[0x18];
    uint32_t nameLength; // 0x18
};

void CombatBehaviorContextMelee_dtor(void* entry); // destroys an entry in place

// src: reasoned (a stack of variable-size entries)
struct CombatBehaviorStack
{
    void                 CombatBehaviorStack_Deallocate_CombatBehaviorContextBlock();
    EntryInfo* BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee();

    uint8_t* pBuffer; // 0x00
    uint32_t uiBufferSize;
    uint32_t uiSize;  // 0x0C, offset of the end of the last entry
};

// Pops the top entry: destroys it and moves the top back by its padded size.
void CombatBehaviorStack::CombatBehaviorStack_Deallocate_CombatBehaviorContextBlock()
{
    uint32_t size = ((BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee()->nameLength + 3) & ~3u) + 0x70;
    CombatBehaviorContextMelee_dtor(pBuffer + (uiSize - size));
    uiSize -= (size + 3) & ~3u;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextBlock

// @f4 0x1410f4f60  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_2de2799d {
extern float DEG_90_CombatBehaviorBlock;

struct Element
{
    uint8_t unk00[0x18];
    float position[3];
};

struct Actor
{
    bool Actor_IsPointInAimCone(const float* position, float radius);
};

struct TestContext
{
    void* unk00;
    Actor* tester;

    Actor* GetTester() const { return tester; }
};

struct TestVisitor
{
    TestContext* context;
    int operator()(Element* element) const
    {
        return !context->GetTester()->Actor_IsPointInAimCone(element->position, DEG_90_CombatBehaviorBlock);
    }
};

struct ElementArray : BSTArrayHeapAllocator, BSTArrayBase
{
    Element** begin() { return size == 0 ? 0 : static_cast<Element**>(data); }
    Element** end() { return size == 0 ? 0 : static_cast<Element**>(data) + size; }

    int BSTArray_ForEach_lambda_2de2799d(const TestVisitor& visitor);
};

int ElementArray::BSTArray_ForEach_lambda_2de2799d(const TestVisitor& functor)
{
    int result = 1;
    for (Element* element : *this)
    {
        result = functor(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_2de2799d

// @f4 0x1410f51c0  game/ai/combat/CombatBehaviorStack.h:97
namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextBlock {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee();

extern "C" uint32_t CombatBehaviorStack_GetObjectSize_CombatBehaviorContextBlock()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x70;
    return val;
}
}   // namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextBlock

// @f4 0x1410f51e0  game/ai/combat/CombatBehaviorStack.h:50
namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextBlock {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee();

extern "C" uint32_t CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextBlock()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x70;
    return val;
}
}   // namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextBlock

// @f4 0x1410f52c0  game/ai/combat/CombatBehaviorTreeNode.h:224
namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorFunc2_CombatBehaviorTarget {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned char u40;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
};

extern void* CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc2_CombatBehaviorTarget[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorFunc2_CombatBehaviorAttacker(Object* apThis, Arg1* arCondition, unsigned char abFail)
{
	CombatBehaviorTreeNode_ctor();
	apThis->pVtable = CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc2_CombatBehaviorTarget;
	apThis->u28 = arCondition->u0;
	apThis->u30 = arCondition->u8;
	apThis->u38 = arCondition->u10;
	apThis->u40 = (unsigned char)((unsigned char)abFail);
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorFunc2_CombatBehaviorTarget

// @f4 0x1410f5320  game/ai/combat/CombatBehaviorTreeNode.h:363
namespace ns_CombatBehaviorTreeCreateContextNode2_ctor_CombatBehaviorContextBlock {
extern "C" void CombatBehaviorTreeNode_ctor(void* self);
extern "C" void* CombatBehaviorTreeCreateContextNode2_vftable_CombatBehaviorContextBlock;

struct CombatBehaviorTreeCreateContextNode2_ctor_CombatBehaviorContextBlock_Struct
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
};

extern "C" CombatBehaviorTreeCreateContextNode2_ctor_CombatBehaviorContextBlock_Struct* CombatBehaviorTreeCreateContextNode2_ctor_CombatBehaviorContextBlock(CombatBehaviorTreeCreateContextNode2_ctor_CombatBehaviorContextBlock_Struct* self, uint64_t* arData1, uint32_t* arData2)
{
    CombatBehaviorTreeNode_ctor(self);
    self->vtable = &CombatBehaviorTreeCreateContextNode2_vftable_CombatBehaviorContextBlock;
    self->unk28 = *arData1;
    self->unk30 = *arData2;
    return self;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode2_ctor_CombatBehaviorContextBlock

// @f4 0x1410f5370
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBlock_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBlock_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBlock_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBlock_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBlock_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBlock_ctor

// @f4 0x1410f53a0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBash_ctor {
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorBash_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObject_CombatBehaviorBash_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObject_CombatBehaviorBash_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBash_ctor

// @f4 0x1410f53d0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBlock_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorBlock_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorBlock_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorBlock_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorBlock_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBlock_ctor

// @f4 0x1410f5400
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBlockAttack_ctor {
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorBlockAttack_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObject_CombatBehaviorBlockAttack_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObject_CombatBehaviorBlockAttack_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBlockAttack_ctor

// @f4 0x1410f5430
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBlockThreat_ctor {
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorBlockThreat_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObject_CombatBehaviorBlockThreat_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObject_CombatBehaviorBlockThreat_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBlockThreat_ctor

// @f4 0x1410f5460
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorParry_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorParry_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorParry_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorParry_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorParry_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorParry_ctor

// @f4 0x1410f5490
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_ctor

// @f4 0x1410f54c0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_ctor

// @f4 0x1410f54f0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockAttack_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockAttack_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockAttack_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockAttack_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockAttack_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockAttack_ctor

// @f4 0x1410f5520
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockThreat_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockThreat_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockThreat_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockThreat_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockThreat_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockThreat_ctor

// @f4 0x1410f5550
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorParry_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorParry_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorParry_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorParry_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorParry_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorParry_ctor

// @f4 0x1410f5580  game/ai/combat/CombatBehaviorTreeNode.h:281
namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorContextBlock {
struct BehaviorNode;
struct ContextBlock {};
struct StringEntry;

typedef bool (ContextBlock::*ContextPredicate)() const;

struct BehaviorValueNode
{
    const void* dispatch;
    StringEntry* name;
    BehaviorNode* parent;
    BehaviorNode** children;
    uint32_t childCount;
    uint64_t value;
    ContextPredicate predicate;
};

extern const char CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextBlock;

void CombatBehaviorTreeNode_ctor(BehaviorValueNode* node);

BehaviorValueNode* CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorContextBlock(BehaviorValueNode* node, const ContextPredicate* arValue, uint64_t apNode)
{
    CombatBehaviorTreeNode_ctor(node);
    node->value = apNode;
    node->dispatch = &CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextBlock;
    node->predicate = *arValue;
    return node;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorContextBlock

// @f4 0x1410f55d0
// Stand-ins for the array halves; their default constructors are BSTArrayHeapAllocator_ctor and BSTArrayBase_ctor
// (constructors listed in BSTArray.h, not declared there yet).
class ArrayAllocator_BSTArrayHeapAllocator_ctor
{
public:
    ArrayAllocator_BSTArrayHeapAllocator_ctor();

    void* data;
    uint32_t capacity;
};

class ArrayBase_BSTArrayBase_ctor
{
public:
    ArrayBase_BSTArrayBase_ctor();

    uint32_t size;
};

class Array
{
public:
    Array();

    ArrayAllocator_BSTArrayHeapAllocator_ctor allocator;   // 0x00
    ArrayBase_BSTArrayBase_ctor base;             // 0x10
};

Array::Array()
{
}

// @f4 0x1410f5660  game/ai/combat/CombatBehaviorBlock.h:29
namespace ns_CombatBehaviorContextBlock_ctor_CombatInventoryItem {
void CombatBehaviorContextMelee_ctor_CombatInventoryItem(void* apThis);

void* CombatBehaviorContextBlock_ctor_CombatInventoryItem(void* apThis)
{
	CombatBehaviorContextMelee_ctor_CombatInventoryItem(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorContextBlock_ctor_CombatInventoryItem

// @f4 0x1410f5680  game/ai/combat/CombatBehaviorBlock.h:28
void CombatBehaviorContextMelee_ctor_CombatBehaviorMelee(void* apThis);

void* CombatBehaviorContextBlock_ctor_CombatBehaviorBlock(void* apThis)
{
	CombatBehaviorContextMelee_ctor_CombatBehaviorMelee(apThis);
	return apThis;
}

// @f4 0x1410f56a0  game/ai/combat/CombatBehaviorBlock.cpp:37
namespace ns_CombatBehaviorTreeBlock_ctor {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeBlock {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeBlock (src: RTTI)
extern const void* const CombatBehaviorTreeBlock_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "Block": constructor of CombatBehaviorTreeBlock
CombatBehaviorTreeBlock* ConstructCombatBehaviorTreeBlock(CombatBehaviorTreeBlock* tree)
{
    CombatBehaviorTree_ctor(tree, "Block");
    tree->vtable = CombatBehaviorTreeBlock_vftable;
    return tree;
}
}   // namespace ns_CombatBehaviorTreeBlock_ctor

// @f4 0x1410f57c0
namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextMelee {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextMelee(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextMelee

// @f4 0x1410f5820
namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorFunc2_CombatBehaviorTarget {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorFunc2_CombatBehaviorTarget(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorFunc2_CombatBehaviorTarget

// @f4 0x1410f5880
namespace ns_CombatBehaviorTreeCreateContextNode2_scalar_deleting_dtor_CombatBehaviorContextBlock {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeCreateContextNode2_scalar_deleting_dtor_CombatBehaviorContextBlock(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeCreateContextNode2_scalar_deleting_dtor_CombatBehaviorContextBlock

// @f4 0x1410f58e0
namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextBlock {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextBlock;

template <class T> class CombatBehaviorTreeCreateContextNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>* object);  // CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorContextBlock@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextBlock

// @f4 0x1410f5940
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBash_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorBash;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorBash>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorBash>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorBash>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorBash@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorBash>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBash_scalar_deleting_dtor

// @f4 0x1410f59a0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBlock_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorBlock;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorBlock>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorBlock>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorBlock>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorBlock@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorBlock>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBlock_scalar_deleting_dtor

// @f4 0x1410f5a00
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorBlockAttack {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorBlockAttack;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorBlockAttack>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorBlockAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorBlockAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorBlockAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorBlockAttack>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorBlockAttack

// @f4 0x1410f5a60
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorBlockThreat {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorBlockThreat;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorBlockThreat>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorBlockThreat>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorBlockThreat>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorBlockThreat@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorBlockThreat>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorBlockThreat

// @f4 0x1410f5ac0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorParry_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorParry;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorParry>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorParry>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorParry>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorParry@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorParry>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorParry_scalar_deleting_dtor

// @f4 0x1410f5b20
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_scalar_deleting_dtor {
// CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_scalar_deleting_dtor: deleting destructor. Runs the destructor body, then returns the object to its pool when bit 0 of
// a_flags asks for it, setting the pool up first if that has not happened yet.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class CombatBashNode
{
public:
    virtual CombatBashNode* CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_scalar_deleting_dtor(unsigned int a_flags);

    void CombatBehaviorTreeNode_dtor();
};

CombatBashNode* CombatBashNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_scalar_deleting_dtor(unsigned int a_flags)
{
    CombatBehaviorTreeNode_dtor();
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_scalar_deleting_dtor

// @f4 0x1410f5b80
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorBlock {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorBlock;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorBlock@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorBlock

// @f4 0x1410f5be0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorBlockAttack {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorBlockAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorBlockAttack@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorBlockAttack

// @f4 0x1410f5c40
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorBlockThreat {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorBlockThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorBlockThreat@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorBlockThreat

// @f4 0x1410f5ca0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorParry {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorParry;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorParry@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorParry

// @f4 0x1410f5d00
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorContextBlock {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextBlock;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextBlock@@P81@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorContextBlock

// @f4 0x1410f5d60
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorContextMelee_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextBlock_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorContextMelee_dtor(apArg1, apArg2);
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

// @f4 0x1410f5dc0  game/ai/combat/CombatBehaviorContext.inl:23
namespace ns_CombatBehaviorContext_CombatBehaviorContextMelee_Abort {
struct CombatBehaviorThreadState {
    uint8_t pad000[0x148];
    int32_t status;
    uint32_t pad14c;
    uint32_t flags;
    uint32_t pad154;
    uint64_t pad158;
    CombatBehaviorThreadState* parent;

    bool IsAborting() const { return ((flags >> 3) & 1) != 0; }
};

extern __declspec(thread) CombatBehaviorThreadState* CombatBehaviorController_pCurrentThread;

class CombatBehaviorContextMelee;

template <class T>
class CombatBehaviorContext {
public:
    void Fail();
};

// src: PC_PDB_2019 0x1410f5dc0
void CombatBehaviorContext_CombatBehaviorContextMelee_Abort(CombatBehaviorContext<CombatBehaviorContextMelee>* context) {
    CombatBehaviorThreadState* thread = CombatBehaviorController_pCurrentThread;
    if (thread->status == 2 && thread->IsAborting()) {
        CombatBehaviorThreadState* parent = thread->parent;
        if (!parent || parent->status != 2) {
            thread->status = 0;
            thread->flags &= ~8u;
        }
    }
    context->Fail();
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextMelee_Abort

// @f4 0x1410f5e30  game/ai/combat/CombatBehaviorTreeNode.inl:287
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBlock_Abort {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorContext_CombatBehaviorContextMelee_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBlock_Abort(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBlock_Abort(BehaviorThread* apThread)
{
    CombatBehaviorContext_CombatBehaviorContextMelee_Abort(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBlock_Abort

// @f4 0x1410f5e40  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorBash;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_Abort

// @f4 0x1410f5e70  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorBlock;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_Abort

// @f4 0x1410f5ea0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockAttack_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorBlockAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockAttack_Abort

// @f4 0x1410f5ed0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockThreat_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorBlockThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockThreat_Abort

// @f4 0x1410f5f00  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorParry_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorParry;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorParry_Abort

// @f4 0x1410f5f30  game/ai/combat/CombatBehaviorTreeNode.inl:214
namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorFunc2_CombatBehaviorTarget {
class Actor;
namespace CombatBehaviorTree {
// Picks the attacking actor of a behavior.  src: RTTI
class CombatBehaviorAttacker {
public:
    Actor* CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor();
};
// Picks the target actor of a behavior.  src: RTTI
class CombatBehaviorTarget {
public:
    Actor* CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor();
};
}

struct CombatBehaviorContext;
void CombatBehaviorThread_Ascend(CombatBehaviorContext* context);
void CombatBehaviorThread_Descend_uint(CombatBehaviorContext* context, uint32_t child);

// A node that runs its child when a predicate of a two-actor value holds.
struct ConditionalNode {
    void CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorFunc2_CombatBehaviorTarget(CombatBehaviorContext* context);

    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    bool (*predicate)(float value);
    float (*value)(Actor* attacker, Actor* target);
    CombatBehaviorTree::CombatBehaviorAttacker attacker;
    CombatBehaviorTree::CombatBehaviorTarget target;
    uint8_t unk3A;
    uint8_t unk3B;
    uint32_t unk3C;
    bool failIsFinal;
};

inline uint32_t& NodeStatus(CombatBehaviorContext* context) {
    return *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(context) + 0x148);
}

// Runs the child when the predicate holds; otherwise finishes, marking failure when configured to.
void ConditionalNode::CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorFunc2_CombatBehaviorTarget(CombatBehaviorContext* apThread) {
    if (predicate(value(attacker.CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(), target.CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor()))) {
        CombatBehaviorThread_Descend_uint(apThread, 0);
        return;
    }
    if (failIsFinal) {
        NodeStatus(apThread) = 1;
    }
    CombatBehaviorThread_Ascend(apThread);
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorFunc2_CombatBehaviorTarget

// @f4 0x1410f5fb0  game/ai/combat/CombatBehaviorTreeNode.inl:389
namespace ns_CombatBehaviorTreeCreateContextNode2_Enter_CombatBehaviorContextBlock {
// Context block built on the context's stack buffer.  src: RTTI (CombatBehaviorContextBlock)
struct ContextBlock {
    void CombatBehaviorContextBlock_Enter();
};

struct ObjectPtr;

// Growable byte stack holding context blocks.
struct CombatBehaviorStack {
    uint8_t* pBuffer;       // 0x00
    uint32_t uiBufferSize;   // 0x08
    uint32_t uiSize;       // 0x0C

    void CombatBehaviorStack_CheckBuffer(uint32_t required);   // Reserve
    inline ObjectPtr Allocate(uint32_t bytes);
};

// Reference into a stack buffer by offset.
struct ObjectPtr {
    CombatBehaviorStack* buffer;   // 0x00
    uint32_t offset;       // 0x08

    ObjectPtr() {}
    ObjectPtr(CombatBehaviorStack* b, uint32_t o) : buffer(b), offset(o) {}
    void* Get() const { return buffer ? buffer->pBuffer + offset : 0; }
};

inline ObjectPtr CombatBehaviorStack::Allocate(uint32_t bytes)
{
    uint32_t required = uiSize + bytes;
    CombatBehaviorStack_CheckBuffer(required);
    uint32_t start = uiSize;
    uiSize = required;
    return ObjectPtr(this, start);
}

struct CombatBehaviorExpression {
    void* function;   // 0x00
};

struct BehaviorTreeNode;

// Behavior tree execution context.
struct CombatBehaviorThread {
    CombatBehaviorStack Stack;            // 0x000
    void* unk010;         // 0x010
    void* StackFrameArray_ExtendedBuffer_Core_Buffer;         // 0x018
    void* unk020;         // 0x020
    void* unk028;         // 0x028
    void* unk030;         // 0x030
    void* unk038;         // 0x038
    void* unk040;         // 0x040
    void* unk048;         // 0x048
    void* unk050;         // 0x050
    void* unk058;         // 0x058
    void* unk060;         // 0x060
    void* unk068;         // 0x068
    void* unk070;         // 0x070
    void* unk078;         // 0x078
    void* unk080;         // 0x080
    void* unk088;         // 0x088
    void* unk090;         // 0x090
    void* unk098;         // 0x098
    void* unk0A0;         // 0x0A0
    void* unk0A8;         // 0x0A8
    void* unk0B0;         // 0x0B0
    void* unk0B8;         // 0x0B8
    void* unk0C0;         // 0x0C0
    void* unk0C8;         // 0x0C8
    void* unk0D0;         // 0x0D0
    void* unk0D8;         // 0x0D8
    void* unk0E0;         // 0x0E0
    void* unk0E8;         // 0x0E8
    void* unk0F0;         // 0x0F0
    void* unk0F8;         // 0x0F8
    void* unk100;         // 0x100
    void* unk108;         // 0x108
    void* unk110;         // 0x110
    uint32_t StackFrameArray_iSize;          // 0x118
    uint32_t unk11C;              // 0x11C
    void* unk120;                 // 0x120
    ObjectPtr ContextPtr;               // 0x128
    BehaviorTreeNode* pCurrentNode;       // 0x138
    BehaviorTreeNode* pPreviousNode;     // 0x140
    uint32_t eStatus;               // 0x148
    uint32_t eState;              // 0x14C

    ObjectPtr CombatBehaviorStack_Allocate_CombatBehaviorContextBlock(const CombatBehaviorExpression& expression, const int32_t& value);
    void CombatBehaviorThread_Descend_uint(uint32_t child);
};

// Behavior tree node creating a context block from an expression and a value.
struct CreateContextNode {
    const void* const* vtable;              // 0x00
    void* unk08;                            // 0x08
    void* unk10;                            // 0x10
    void* unk18;                            // 0x18
    void* unk20;                            // 0x20
    CombatBehaviorExpression expression;    // 0x28
    int32_t attackType;                     // 0x30

    void CombatBehaviorTreeCreateContextNode2_Enter_CombatBehaviorContextBlock(CombatBehaviorThread& context);
};

// Creates the node's context block, saves the current frame on the context stack and enters the block.
void CreateContextNode::CombatBehaviorTreeCreateContextNode2_Enter_CombatBehaviorContextBlock(CombatBehaviorThread& apThread)
{
    ObjectPtr pcontextPtr = apThread.CombatBehaviorStack_Allocate_CombatBehaviorContextBlock(expression, attackType);
    ObjectPtr slot = apThread.Stack.Allocate(sizeof(ObjectPtr));
    ObjectPtr* saved = static_cast<ObjectPtr*>(slot.Get());
    *saved = apThread.ContextPtr;
    BehaviorTreeNode* current = apThread.pCurrentNode;
    apThread.ContextPtr = ObjectPtr(&apThread.Stack, apThread.StackFrameArray_iSize - 1);
    static_cast<ContextBlock*>(pcontextPtr.Get())->CombatBehaviorContextBlock_Enter();
    if (current == apThread.pCurrentNode && apThread.eStatus != ::CombatBehaviorThread::FAILED)
        apThread.CombatBehaviorThread_Descend_uint(0);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode2_Enter_CombatBehaviorContextBlock

// @f4 0x1410f6190  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBlock_Enter {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorBlock_Enter(void* self);

struct CombatBehaviorTreeNodeObject_CombatBehaviorGunBurstFire_Enter_Struct
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[0x22];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_CombatBehaviorBlock_Enter(CombatBehaviorTreeNodeObject_CombatBehaviorGunBurstFire_Enter_Struct* self, CombatBehaviorTreeNodeObject_CombatBehaviorGunBurstFire_Enter_Struct* apThread)
{
    uint32_t newSize = apThread->unk0c + 0x18;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);
    uint32_t oldSize = apThread->unk0c;
    apThread->unk0c = newSize;
    uint32_t* p = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(apThread->unk00) + oldSize);
    if (p != nullptr)
    {
        p[0] = 0xff7fffff;
        p[1] = 0xff7fffff;
        p[2] = 0xff7fffff;
        p[3] = 0xff7fffff;
        p[4] = 0xff7fffff;
        p[5] = 0xff7fffff;
    }
    uint32_t offset = apThread->unk120;
    void* target = (reinterpret_cast<uint8_t*>(apThread->unk00) + offset);
    CombatBehaviorBlock_Enter(target);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBlock_Enter

// @f4 0x1410f6200  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBlockAttack_Enter {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorBlockAttack_Enter(void* self);

struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
    uint8_t unk10[0x110];
    uint32_t uiStackPosition;
};

extern "C" void CombatBehaviorTreeNodeObject_CombatBehaviorBlockAttack_Enter(void* unused_rcx, CombatBehaviorThread* apThread)
{
    uint32_t newSize = apThread->Stack_uiSize + 0x10;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);
    uint32_t oldSize = apThread->Stack_uiSize;
    apThread->Stack_uiSize = newSize;
    uint8_t* p = apThread->Stack_pBuffer + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 4) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 8) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0xc) = 0xff7fffff;
    }
    uint32_t off = apThread->uiStackPosition;
    CombatBehaviorBlockAttack_Enter(apThread->Stack_pBuffer + off);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBlockAttack_Enter

// @f4 0x1410f6260  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBlockThreat_Enter {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorBlockThreat_Enter(void* self);

struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
    uint8_t unk10[0x110];
    uint32_t uiStackPosition;
};

extern "C" void CombatBehaviorTreeNodeObject_CombatBehaviorBlockThreat_Enter(void* unused_rcx, CombatBehaviorThread* apThread)
{
    uint32_t newSize = apThread->Stack_uiSize + 0x10;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);
    uint32_t oldSize = apThread->Stack_uiSize;
    apThread->Stack_uiSize = newSize;
    uint8_t* p = apThread->Stack_pBuffer + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 4) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 8) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0xc) = 0xff7fffff;
    }
    uint32_t off = apThread->uiStackPosition;
    CombatBehaviorBlockThreat_Enter(apThread->Stack_pBuffer + off);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBlockThreat_Enter

// @f4 0x1410f62c0  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorParry_Enter {
// src: reasoned layout from this function: the behavior stack (byte data, capacity, used size; the frame offset at +0x120;
// both volatile: the size is stored before the frame offset is read)
struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;        // 00
    uint32_t Stack_uiBufferSize;    // 08
    volatile uint32_t size;    // 0C
    uint8_t unk10[0x110];
    volatile uint32_t frame;   // 120
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread* stack, uint32_t size);   // makes room for the new size
void CombatBehaviorParry_Enter(void* frame);                        // works on the current frame

// src: the function's name is not known. Grows the stack by a 4-byte element, then runs CombatBehaviorParry_Enter on the current
// frame.
void CombatBehaviorTreeNodeObject_CombatBehaviorParry_Enter(void* owner, CombatBehaviorThread* apThread)
{
    uint32_t size = apThread->size + 4;
    CombatBehaviorStack_CheckBuffer(apThread, size);
    apThread->size = size;
    CombatBehaviorParry_Enter(apThread->Stack_pBuffer + apThread->frame);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorParry_Enter

// @f4 0x1410f6300  game/ai/combat/CombatBehaviorTreeNode.inl:332
namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextBlock {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorTreeNode;
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    CombatBehaviorTreeNode* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
};

// The context CombatBehaviorContextBlock behaviors run in.  src: RTTI
class CombatBehaviorContextBlock {
public:
    // CombatBehaviorContextBlock::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorContextBlock_Enter();
    void Enter() { CombatBehaviorContextBlock_Enter(); }
    // Nothing to do here for this context.  src: reasoned
    void Update() {}
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object);
};

// Saves the thread's context and makes the newest stack object the context. The context starts; unless that changed
// the thread's node, it updates once and the thread enters the first child.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::EnterContext(CombatBehaviorThread* apThread, CombatBehaviorStack::ObjectPtr apContextPtr)
{
    apThread->stack.Push(apThread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &apThread->stack, apThread->lastObjectOffset - 1 };
    apThread->context = newContext;
    void* node = apThread->activeNode;
    CombatBehaviorContextBlock* context = apContextPtr.Get<CombatBehaviorContextBlock>();
    context->Enter();
    if (node == apThread->activeNode) {
        context->Update();
        if (apThread->state != 1) {
            apThread->CombatBehaviorThread_Descend_uint(0);
        }
    }
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextBlock

// @f4 0x1410f63c0  game/ai/combat/CombatBehaviorTreeNode.inl:297
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBlock_Exit {
// src: PC_PDB_2019 0x1410f63c0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::Exit(CombatBehaviorThread* apThread)

extern "C" void* BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee();
extern "C" void CombatBehaviorContextMelee_dtor(void* apObject);

struct CombatBehaviorStackLayout {
    char*    pBase;     // +0
    char     gap08[4];  // +8
    uint32_t uiPos;     // +0xC
};

struct CombatBehaviorThreadLayout {
    CombatBehaviorStackLayout Stack;   // +0  (16 bytes)
    char  gap10[0x128 - 0x10];
    ObjectPtr ContextPtr;              // +0x128
};

void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBlock_Exit(void* /*aThis*/, CombatBehaviorThreadLayout* apThread)
{
    CombatBehaviorStackLayout* stack = &apThread->Stack;

    uint32_t uiPos = stack->uiPos;
    uint32_t uiNewPos = uiPos - 0x10u;
    char* pEntry = stack->pBase + (uiPos - 0x10u);
    void* pFirst = *reinterpret_cast<void**>(pEntry);
    void* pSecond = *reinterpret_cast<void**>(pEntry + 8);
    stack->uiPos = uiNewPos;

    void* pMembers = BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee();
    uint32_t uiCount = *reinterpret_cast<uint32_t*>(static_cast<char*>(pMembers) + 0x18);
    uint32_t uiObjectSize = ((uiCount + 3u) & ~3u) + 0x70u;

    uint32_t uiTargetPos = stack->uiPos - uiObjectSize;
    void* pObject = stack->pBase + uiTargetPos;
    CombatBehaviorContextMelee_dtor(pObject);

    uint32_t uiAlign = (uiObjectSize + 3u) & ~3u;
    stack->uiPos -= uiAlign;

    ObjectPtr ctx;
    ctx.p0 = pFirst;
    ctx.p1 = pSecond;
    apThread->ContextPtr = ctx;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBlock_Exit

// @f4 0x1410f6440  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_Exit {
// Runtime data a combat behavior tree node hands to its child-count virtuals:
// the base of the child record buffer and the signed count they adjust.
struct CombatBehaviorThread
{
    void* Stack_pBuffer;  // 0x00
    int   Stack_uiBufferSize;         // 0x08
    int   Stack_uiSize;    // 0x0C
};

static_assert(offsetof(CombatBehaviorThread, Stack_uiSize) == 0x0C, "");

// Stand-in for the behavior tree node object base; only the virtual slots
// around slot 3 are declared here.
class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_Exit(CombatBehaviorThread* nodeData);
};

// Virtual slot 3 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>
// (src: RTTI): shrinks the child count of the given node data by 4.
void CombatBehaviorTreeNodeObjectBase::CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_Exit(CombatBehaviorThread* apThread)
{
    apThread->Stack_uiSize -= 4;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_Exit

// @f4 0x1410f6450  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_Exit {
// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorBlock {
public:
    // The data it keeps on the behavior stack (24 bytes).  src: reasoned
    struct Context {
        uint8_t pad00[0x18];
    };

    // CombatBehaviorBlock::Exit  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorBlock_Exit();
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::Exit(CombatBehaviorThread* apThread)
{
    apThread->GetObject<CombatBehaviorBlock>()->CombatBehaviorBlock_Exit();
    CombatBehaviorStack& stack = apThread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorBlock::Context) + 3) & ~3u;
    CombatBehaviorBlock::Context* context = reinterpret_cast<CombatBehaviorBlock::Context*>(stack.buffer + (stack.size - popped));
    (void)context;
    stack.size -= popped;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_Exit

// @f4 0x1410f6480  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockAttack_Exit {
struct CombatBehaviorThread
{
    uint64_t Stack_pBuffer;
    uint8_t unknown008[0x4];
    uint32_t Stack_uiSize;
    uint8_t unknown010[0x110];
    uint32_t uiStackPosition;
};

void CombatBehaviorBlockAttack_Exit(uint64_t value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockAttack_Exit(uint64_t context, CombatBehaviorThread* apThread)
{
    CombatBehaviorBlockAttack_Exit(apThread->uiStackPosition + apThread->Stack_pBuffer);
    apThread->Stack_uiSize -= 0x10;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockAttack_Exit

// @f4 0x1410f64b0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockThreat_Exit {
struct CombatBehaviorThread
{
    uint64_t Stack_pBuffer;
    uint8_t unknown008[0x4];
    uint32_t Stack_uiSize;
    uint8_t unknown010[0x110];
    uint32_t uiStackPosition;
};

void CombatBehaviorBlockThreat_Exit(uint64_t value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockThreat_Exit(uint64_t context, CombatBehaviorThread* apThread)
{
    CombatBehaviorBlockThreat_Exit(apThread->uiStackPosition + apThread->Stack_pBuffer);
    apThread->Stack_uiSize -= 0x10;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockThreat_Exit

// @f4 0x1410f64e0  game/ai/combat/CombatBehaviorTreeNode.inl:25
// src: RTTI: virtual function slot 3 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>.
// Shrinks the signed child counter at +0x0C of the tree node it is given by 4.

class CbParryTreeNodeSlot3
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void CombatBehaviorTreeNodeObjectBase_CombatBehaviorParry_Exit(void* node);
};

void CbParryTreeNodeSlot3::CombatBehaviorTreeNodeObjectBase_CombatBehaviorParry_Exit(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -4;
}

// @f4 0x1410f64f0  game/ai/combat/CombatBehaviorContext.inl:35
namespace ns_CombatBehaviorContext_CombatBehaviorContextMelee_Fail {
struct ScrapStackEntry_1410f64f0
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray_1410f64f0
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry_1410f64f0* heap;
        ScrapStackEntry_1410f64f0 local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry_1410f64f0* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry_1410f64f0& operator[](unsigned int i) { return GetData()[i]; }
};

struct CombatBehaviorThread
{
    char* Stack_pBuffer;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray_1410f64f0 StackFrameArray; // 010
};

__declspec(thread) extern CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(CombatBehaviorThread* stack, bool flag);
void CombatBehaviorThread_Ascend(CombatBehaviorThread* stack);
void CombatBehaviorThread_Abort(CombatBehaviorThread* stack);

void CombatBehaviorContext_CombatBehaviorContextMelee_Fail(void* address)
{
    CombatBehaviorThread* stack = CombatBehaviorController_pCurrentThread;
    unsigned int index = stack->StackFrameArray.size - 1;
    if (stack->Stack_pBuffer + stack->StackFrameArray[index].offset == address)
    {
        CombatBehaviorThread_SetFailed(stack, true);
        CombatBehaviorThread_Ascend(stack);
    }
    else
    {
        CombatBehaviorThread_Abort(stack);
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextMelee_Fail

// @f4 0x1410f65f0  game/ai/combat/CombatBehaviorTreeNode.h:231
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorFunc2_CombatBehaviorTarget {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc2_CombatBehaviorTarget;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc2_CombatBehaviorTarget[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc2_CombatBehaviorTarget();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorFunc2_CombatBehaviorTarget()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc2_CombatBehaviorTarget & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc2_CombatBehaviorTarget = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc2_CombatBehaviorTarget | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc2_CombatBehaviorTarget, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc2_CombatBehaviorTarget);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc2_CombatBehaviorTarget;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorFunc2_CombatBehaviorTarget

// @f4 0x1410f6650  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBash;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBash();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBash & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBash = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBash | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBash);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_GetClassType

// @f4 0x1410f66b0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_GetClassType {
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBlock;
extern FixedString CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_GetClassType_type;

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*function)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlock_address();

// The node type name, built on first use and released at exit.
const FixedString* CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_GetClassType()
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBlock & 1))
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBlock |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlock_address);
    }
    return &CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_GetClassType

// @f4 0x1410f6710  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockAttack_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBlockAttack;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlockAttack[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlockAttack();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockAttack_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBlockAttack & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBlockAttack = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBlockAttack | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlockAttack, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlockAttack);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlockAttack;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockAttack_GetClassType

// @f4 0x1410f6770  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockThreat_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBlockThreat;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlockThreat[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlockThreat();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockThreat_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBlockThreat & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBlockThreat = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBlockThreat | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlockThreat, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlockThreat);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlockThreat;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockThreat_GetClassType

// @f4 0x1410f67d0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorParry_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorParry;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorParry_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorParry();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorParry_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorParry & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorParry = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorParry | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorParry_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorParry);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorParry_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorParry_GetClassType

// @f4 0x1410f6880  game/ai/combat/CombatBehaviorContext.inl:16
namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorContextBlock_CombatBehaviorAction {
struct Element_1410f6880
{
    uint64_t pad;
    uint32_t offset;    // 0x08
    uint32_t pad2;
};

struct Table_1410f6880
{
    uint64_t base;          // 0x00
    uint64_t pad;
    uint32_t flags;         // 0x10: high bit = inline storage
    uint32_t pad2;
    union {
        Element_1410f6880* heap;
        Element_1410f6880 local[1];
    };                      // 0x18
};

struct ThreadCtx_1410f6880
{
    char pad[0x128];
    Table_1410f6880* table;     // 0x128
    uint64_t index;             // 0x130
};

extern __declspec(thread) ThreadCtx_1410f6880* CombatBehaviorController_pCurrentThread;

uint64_t CombatBehaviorContextChild_GetContext_CombatBehaviorContextBlock()
{
    ThreadCtx_1410f6880* ctx = CombatBehaviorController_pCurrentThread;
    Table_1410f6880* table = ctx->table;
    uint64_t index = ctx->index;
    Element_1410f6880* elements = (table->flags & 0x80000000) ? table->local : table->heap;
    return table->base + elements[(uint32_t)index].offset;
}
}   // namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorContextBlock_CombatBehaviorAction

// @f4 0x1410f68d0  game/ai/combat/CombatBehaviorContext.inl:16
namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorBranch {
struct ScopedOffsetEntry
{
    void* owner;
    uint32_t offset;
};

struct ScopedOffsetTable
{
    char* base;
    uint64_t unk08;
    uint32_t sizeAndFlags;
    uint32_t unk14;
    ScopedOffsetEntry* entries;
};

struct ScopedOffsetContext
{
    char unk000[0x128];
    ScopedOffsetTable* table;
    uint64_t index;
};

extern __declspec(thread) ScopedOffsetContext* CombatBehaviorController_pCurrentThread;

// src: reasoned name (returns the current thread's entry address within its offset table)
char* GetThreadScopedEntryAddress_1410f68d0()
{
    ScopedOffsetContext* context = CombatBehaviorController_pCurrentThread;
    ScopedOffsetTable* table = context->table;
    uint64_t index = context->index;
    ScopedOffsetEntry* entries;
    if (table->sizeAndFlags & 0x80000000)
        entries = (ScopedOffsetEntry*)&table->entries;
    else
        entries = table->entries;
    return table->base + entries[(uint32_t)index].offset;
}
}   // namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorBranch

// @f4 0x1410f6920  game/ai/combat/CombatBlackboard.inl:733
namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextMelee {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee();

int CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextMelee()
{
    Object* obj = BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee();
    return obj->field;
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextMelee

// @f4 0x1410f6940  game/ai/combat/CombatBehaviorContext.inl:67
namespace ns_CombatBehaviorContext_CombatBehaviorContextMelee_GetObjectExtraSize {
struct UnkStruct_1410d8d10 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct_1410d8d10* BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee();

extern "C" uint32_t CombatBehaviorContext_CombatBehaviorContextMelee_GetObjectExtraSize()
{
    UnkStruct_1410d8d10* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    return val;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextMelee_GetObjectExtraSize

// @f4 0x1410f6960  game/ai/combat/CombatBehaviorTreeNode.h:230
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorFunc2_CombatBehaviorTarget {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc2_CombatBehaviorTarget;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc2_CombatBehaviorTarget[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc2_CombatBehaviorTarget();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorFunc2_CombatBehaviorTarget()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc2_CombatBehaviorTarget & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc2_CombatBehaviorTarget = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc2_CombatBehaviorTarget | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc2_CombatBehaviorTarget, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc2_CombatBehaviorTarget);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc2_CombatBehaviorTarget;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorFunc2_CombatBehaviorTarget

// @f4 0x1410f69c0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_GetType {
class BSFixedString;
class CombatBehaviorBash;
template <class Behavior>
class CombatBehaviorTreeNodeObjectBase {
public:
    const BSFixedString& GetTypeName() const;
};

extern BSFixedString CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_GetClassType_type;
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBash;
extern void BSFixedString_ctor_char(BSFixedString* string, const char* value);
extern void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBash();
extern int atexit_atonexit(void (*callback)());

// src: RTTI for CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>; string identifies the node type.
template <>
const BSFixedString& CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>::GetTypeName() const
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBash & 1)) {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBash |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBash);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_GetType

// @f4 0x1410f6a20  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBlock;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlock();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBlock & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBlock = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBlock | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlock);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_GetType

// @f4 0x1410f6a80  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockAttack_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBlockAttack;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlockAttack[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlockAttack();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockAttack_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBlockAttack & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBlockAttack = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBlockAttack | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlockAttack, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlockAttack);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlockAttack;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockAttack_GetType

// @f4 0x1410f6ae0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockThreat_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBlockThreat;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlockThreat[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlockThreat();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockThreat_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBlockThreat & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBlockThreat = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBlockThreat | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlockThreat, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlockThreat);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlockThreat;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockThreat_GetType

// @f4 0x1410f6b40  game/ai/combat/CombatBehaviorTreeNode.h:91
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorParry;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorParry_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorParry();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorParry_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorParry & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorParry = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorParry | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorParry_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorParry);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorParry_GetClassType_type;
}

// @f4 0x1410f6ba0  game/ai/combat/CombatBehaviorTreeNode.h:283
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorContextBlock {
struct CombatBehaviorTreeNode;
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
template<class Context, class FunctionType> template<class T> inline CombatBehaviorMemberFunc<Context,FunctionType>::operator T() const {
    return (CurrentBehaviorContext<Context>()->*Function)();
}
struct CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x28];
};
template<class T, class E> class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual T GetValue() const;
};
// src: PC_PDB_2019 0x1410f6ba0
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextBlock, bool (CombatBehaviorContextBlock::*)() const> > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorContextBlock>()->*Value.Expression.Function)();
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorContextBlock

// @f4 0x1410f6cc0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_LoadGame {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_LoadGame(void* apArg1, void* apThread)
{
    int offset = *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize;
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apThread, offset);
    *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_LoadGame

// @f4 0x1410f6cf0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_LoadGame {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void AITimer_LoadGame(void* dst, void* src);

struct Cls_1408988d0 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_LoadGame(Cls_1408988d0* self, Cls_1408988d0* apThread, void* apLoadGameBuffer)
{
    uint32_t newSize = apThread->size + 0x18;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);
    uint32_t oldSize = apThread->size;
    apThread->size = newSize;
    uint8_t* p = apThread->data + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p + 0x00) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x04) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x08) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x0c) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x10) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x14) = 0xff7fffff;
    }
    uint8_t* q = apThread->data + apThread->offset120;
    AITimer_LoadGame(q, apLoadGameBuffer);
    AITimer_LoadGame(q + 8, apLoadGameBuffer);
    AITimer_LoadGame(q + 0x10, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_LoadGame

// @f4 0x1410f6d90  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockAttack_LoadGame {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void AITimer_LoadGame(uint8_t* destination, void* source);

struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
};

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint8_t unknown008[4];
    uint32_t Stack_uiSize;
    uint8_t unknown010[0x110];
    uint32_t uiStackPosition;
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockAttack_LoadGame(void* context, CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    uint32_t nextOffset = apThread->Stack_uiSize + 0x10;
    CombatBehaviorStack_CheckBuffer(apThread, nextOffset);
    uint32_t currentOffset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = nextOffset;
    Element* element = (Element*)(apThread->Stack_pBuffer + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0xff7fffff;
        element->unknown004 = 0xff7fffff;
        element->unknown008 = 0xff7fffff;
        element->unknown00c = 0xff7fffff;
    }
    uint32_t finalOffset = apThread->uiStackPosition;
    uint8_t* destination = apThread->Stack_pBuffer + finalOffset;
    AITimer_LoadGame(destination, apLoadGameBuffer);
    AITimer_LoadGame(destination + 8, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockAttack_LoadGame

// @f4 0x1410f6e10  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockThreat_LoadGame {


// src: PDB 1.10.155
struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;
    unsigned char StackFrameArray[0x110];
    unsigned int uiStackPosition;
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* stack, unsigned int newSize);
void AITimer_LoadGame(AITimer* timer, void* buffer);

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>::LoadGame  // src: PDB 1.10.155
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockThreat_LoadGame(void* aThis, CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    unsigned int v5 = apThread->Stack.uiSize + 16;
    CombatBehaviorStack_CheckBuffer(&apThread->Stack, v5);
    unsigned int uiSize = apThread->Stack.uiSize;
    apThread->Stack.uiSize = v5;
    unsigned char* v7 = apThread->Stack.pBuffer + uiSize;
    if (v7 != nullptr)
    {
        AITimer* timers = (AITimer*)v7;
        timers[0].fStartTime = -FLT_MAX;
        timers[0].fTargetTime = -FLT_MAX;
        timers[1].fStartTime = -FLT_MAX;
        timers[1].fTargetTime = -FLT_MAX;
    }
    AITimer* uiStackPosition2 = (AITimer*)(apThread->Stack.pBuffer + apThread->uiStackPosition);
    AITimer_LoadGame(uiStackPosition2, apLoadGameBuffer);
    AITimer_LoadGame(uiStackPosition2 + 1, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockThreat_LoadGame

// @f4 0x1410f6e90  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorParry_LoadGame {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorParry_LoadGame(void* apArg1, void* apThread)
{
    int offset = *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize;
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apThread, offset);
    *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorParry_LoadGame

// @f4 0x1410f6ed0  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);



struct TransferList
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase state;
};

extern volatile long BSTSingletonImplicit_initBarrier_CombatBehaviorContextMelee;
extern TransferList BSTSingletonImplicit_instance_CombatBehaviorContextMelee;
extern uint32_t BSTSingletonImplicit_local_static_guard_CombatBehaviorContextMelee;

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* storage);
void BSTArrayBase_ctor(BSTArrayBase* state);
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextMelee();
int atexit_atonexit(void (*cleanup)());

struct InitializationWait
{
    uint32_t attempts;

    void Pause()
    {
        if (attempts < 10000)
        {
            ++attempts;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
};

TransferList* BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee()
{
    long state = BSTSingletonImplicit_initBarrier_CombatBehaviorContextMelee;
    if (state != 2)
    {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_initBarrier_CombatBehaviorContextMelee, 1, 0);
        if (state == 1)
        {
            InitializationWait wait = { 0 };
            do
            {
                wait.Pause();
                state = BSTSingletonImplicit_initBarrier_CombatBehaviorContextMelee;
            } while (state == 1);
        }
    }

    if (!(BSTSingletonImplicit_local_static_guard_CombatBehaviorContextMelee & 1))
    {
        BSTSingletonImplicit_local_static_guard_CombatBehaviorContextMelee |= 1;
        BSTArrayHeapAllocator_ctor(&BSTSingletonImplicit_instance_CombatBehaviorContextMelee.storage);
        BSTArrayBase_ctor(&BSTSingletonImplicit_instance_CombatBehaviorContextMelee.state);
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorContextMelee);
    }

    if (state == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_CombatBehaviorContextMelee = 2;
    }
    return &BSTSingletonImplicit_instance_CombatBehaviorContextMelee;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextMelee

// @f4 0x1410f6f90  game/ai/combat/CombatBehaviorTreeNode.inl:357
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBlock_SaveGame {
struct Context;
struct Arg;

void CombatBehaviorContextMelee_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBlock_SaveGame(Context* context, Blob* apThread, Arg* apSaveGameBuffer)
{
    CombatBehaviorContextMelee_SaveGame(apThread->base + apThread->offset, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBlock_SaveGame

// @f4 0x1410f6fb0  game/ai/combat/CombatBehaviorTreeNode.inl:59
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_SaveGame()
{
}

// @f4 0x1410f6fc0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_SaveGame {
// A save buffer for one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: RTTI (class key)

// class key unknown (no RTTI)
class AITimer {
public:
    // AITimer::SaveGame  // src: modding community (Buffout 4 PDB)
    void AITimer_SaveGame(BGSSaveGameBuffer* buffer);

    uint8_t data[0x8];  // src: reasoned (the gap to the next field)
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorBlock {
public:
    AITimer aiTimer00;
    AITimer aiTimer08;
    AITimer aiTimer10;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorBlock's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>::SaveGame(CombatBehaviorThread* apThread, BGSSaveFormBuffer* apSaveGameBuffer)
{
    CombatBehaviorBlock* object = apThread->GetObject<CombatBehaviorBlock>();
    object->aiTimer00.AITimer_SaveGame(apSaveGameBuffer);
    object->aiTimer08.AITimer_SaveGame(apSaveGameBuffer);
    object->aiTimer10.AITimer_SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_SaveGame

// @f4 0x1410f7010  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockAttack_SaveGame {
void AITimer_SaveGame(void* apThis, void* apArg);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockAttack_SaveGame(void* apThis, char* apThread, void* apSaveGameBuffer)
{
	char* pValue = *reinterpret_cast<char**>(apThread) + *reinterpret_cast<unsigned int*>(apThread + 0x120);
	AITimer_SaveGame(pValue, apSaveGameBuffer);
	AITimer_SaveGame(pValue + 8, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockAttack_SaveGame

// @f4 0x1410f7050  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockThreat_SaveGame {
void AITimer_SaveGame(void* apThis, void* apArg);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockThreat_SaveGame(void* apThis, char* apThread, void* apSaveGameBuffer)
{
	char* pValue = *reinterpret_cast<char**>(apThread) + *reinterpret_cast<unsigned int*>(apThread + 0x120);
	AITimer_SaveGame(pValue, apSaveGameBuffer);
	AITimer_SaveGame(pValue + 8, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockThreat_SaveGame

// @f4 0x1410f7090  game/ai/combat/CombatBehaviorTreeNode.inl:59
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorParry_SaveGame()
{
}

// @f4 0x1410f70a0  game/ai/combat/CombatBehaviorContext.h:55
// Does nothing (an empty override or callback).
void CombatBehaviorContext_CombatBehaviorContextMelee_Update()
{
}

// @f4 0x1410f70b0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorBash_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_Update(BehaviorThread* apThread)
{
    CombatBehaviorBash_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_Update

// @f4 0x1410f70c0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorBlock_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_Update(BehaviorThread* apThread)
{
    CombatBehaviorBlock_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_Update

// @f4 0x1410f70d0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockAttack_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorBlockAttack_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockAttack_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockAttack_Update(BehaviorThread* apThread)
{
    CombatBehaviorBlockAttack_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockAttack_Update

// @f4 0x1410f70e0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockThreat_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorBlockThreat_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockThreat_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockThreat_Update(BehaviorThread* apThread)
{
    CombatBehaviorBlockThreat_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockThreat_Update

// @f4 0x1410f70f0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorParry_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorParry_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorParry_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorParry_Update(BehaviorThread* apThread)
{
    CombatBehaviorParry_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorParry_Update

// @f4 0x1410f7100  game/ai/combat/CombatBehaviorTreeNode.inl:271
namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextBlock {
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CreateContextNode_Block_SyncThreadSlot() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }
}   // namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextBlock

// @f4 0x1410f7130  game/ai/combat/CombatBehaviorTreeNode.inl:231
// CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFunc2_CombatBehaviorTarget: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFunc2_CombatBehaviorTarget(void* self, void* other) { return *(int *)&((fields::CombatBehaviorTreeNode *)other)->uiChildCount == 1; }

// @f4 0x1410f7140  game/ai/combat/CombatBehaviorTreeNode.inl:319
// CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBlock_Validate: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBlock_Validate(void* self, void* other) { return *(int *)&((fields::CombatBehaviorTreeNode *)other)->uiChildCount == 1; }

// @f4 0x1410f7150  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_Validate {
class CombatBehaviorBash;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBash>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_Validate

// @f4 0x1410f7160  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_Validate {
class CombatBehaviorBlock;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorBranch_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 1

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 1.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlock>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorBranch_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_Validate

// @f4 0x1410f7170  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockAttack_Validate {
class CombatBehaviorBlockAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorBranch_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 1

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 1.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockAttack_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockAttack>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorBranch_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockAttack_Validate

// @f4 0x1410f7180  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockThreat_Validate {
class CombatBehaviorBlockThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockThreat_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlockThreat>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlockThreat_Validate

// @f4 0x1410f7190  game/ai/combat/CombatBehaviorTreeNode.h:89
class CombatBehaviorParry;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorParry_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorParry>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}

// @f4 0x142abccf0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorBlock {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorBlock();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorBlock() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorBlock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorBlock

// @f4 0x142abcd20  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorBlock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142abcd30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorBlock {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorBlock();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorBlock()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorBlock);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorBlock

// @f4 0x142abcd40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorBlock {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorBlock();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorBlock()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorBlock);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorBlock

// @f4 0x142abcd50  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorBlock {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorBlock();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorBlock()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorBlock);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorBlock

// @f4 0x142abcd60  game/ai/combat/CombatBehaviorBlock.cpp:78
namespace ns_init_BlockTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeBlock {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeBlock BlockTree;
// vtable of CombatBehaviorTreeBlock (src: RTTI)
extern const void* const CombatBehaviorTreeBlock_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_BlockTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "Block": dynamic initializer of the global CombatBehaviorTreeBlock
void InitCombatBehaviorTreeBlock()
{
    CombatBehaviorTree_ctor(&BlockTree, "Block");
    BlockTree.vtable = CombatBehaviorTreeBlock_vftable;
    atexit_atonexit(atexit_BlockTree);
}
}   // namespace ns_init_BlockTree

// @f4 0x142abcda0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatBehaviorBlock {
extern float DEG_1_CombatBehaviorBlock;
extern float DEG_15_CombatBehaviorBlock;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorBlock()
{
    DEG_15_CombatBehaviorBlock = DEG_1_CombatBehaviorBlock * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorBlock

// @f4 0x142abcdc0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatBehaviorBlock {
extern float DEG_TO_RAD_CombatBehaviorBlock;
extern float DEG_1_CombatBehaviorBlock;

void init_DEG_1_CombatBehaviorBlock()
{
    DEG_1_CombatBehaviorBlock = DEG_TO_RAD_CombatBehaviorBlock;
}
}   // namespace ns_init_DEG_1_CombatBehaviorBlock

// @f4 0x142abcde0  bscore/bscoremath.h:52
namespace ns_init_DEG_90_CombatBehaviorBlock {
extern float DEG_1_CombatBehaviorBlock;
extern float DEG_90_CombatBehaviorBlock;

// Derives one global setting from another at startup.
void init_DEG_90_CombatBehaviorBlock()
{
    DEG_90_CombatBehaviorBlock = DEG_1_CombatBehaviorBlock * 90.0f;
}
}   // namespace ns_init_DEG_90_CombatBehaviorBlock

// @f4 0x142abce00  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatBehaviorBlock[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorBlock()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorBlock, 0);
}

// @f4 0x142abce10  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorBlock {
extern float fHk2BSScaleSC_CombatBehaviorBlock;
extern float fBS2HkScaleSC_CombatBehaviorBlock;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorBlock()
{
    fBS2HkScaleSC_CombatBehaviorBlock = 1.0f / fHk2BSScaleSC_CombatBehaviorBlock;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorBlock

// @f4 0x142abce30  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorBlock {
extern float DEG_15_CombatBehaviorBlock;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorBlock;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorBlock()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorBlock = DEG_15_CombatBehaviorBlock;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorBlock

// @f4 0x142abce50  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorBlock {
extern float DEG_1_CombatBehaviorBlock;
extern float fSmallAngleS_CombatBehaviorBlock;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorBlock()
{
    fSmallAngleS_CombatBehaviorBlock = DEG_1_CombatBehaviorBlock;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorBlock

// @f4 0x142abce70  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorBlock {
extern float DEG_1_CombatBehaviorBlock;
extern float fSmallAngleSpeedS_CombatBehaviorBlock;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorBlock()
{
    fSmallAngleSpeedS_CombatBehaviorBlock = DEG_1_CombatBehaviorBlock;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorBlock

// @f4 0x142abce90  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorBlock {
extern float fBS2HkScaleSC_CombatBehaviorBlock;
extern float vBS2HkScaleSC_CombatBehaviorBlock;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorBlock;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorBlock;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorBlock()
{
	vBS2HkScaleSC_CombatBehaviorBlock = fBS2HkScaleSC_CombatBehaviorBlock;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorBlock = fBS2HkScaleSC_CombatBehaviorBlock;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorBlock = fBS2HkScaleSC_CombatBehaviorBlock;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorBlock

// @f4 0x142abcec0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorBlock {
extern float fHk2BSScaleSC_CombatBehaviorBlock;
extern float vHk2BSScaleSC_CombatBehaviorBlock;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorBlock;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorBlock;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorBlock()
{
	vHk2BSScaleSC_CombatBehaviorBlock = fHk2BSScaleSC_CombatBehaviorBlock;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorBlock = fHk2BSScaleSC_CombatBehaviorBlock;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorBlock = fHk2BSScaleSC_CombatBehaviorBlock;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorBlock

// @f4 0x142bebce0
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorBlock()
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

// @f4 0x142bebd40
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorBlock {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorBlock()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorBlock

// @f4 0x142bebd50
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorBlock {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorBlock()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorBlock

// @f4 0x142bebd60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorBlock {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorBlock()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorBlock

// @f4 0x142bebd70
namespace ns_atexit_BlockTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BlockTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_BlockTree() { CombatBehaviorTree_dtor(&BlockTree); }
}   // namespace ns_atexit_BlockTree

// @f4 0x142bebd80
namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorContextMelee {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSTSingletonImplicit_instance_CombatBehaviorContextMelee;
void BSTArray_DestructItems_CombatStaticBlackboardMemberBase(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextMelee()
{
    if (BSTSingletonImplicit_instance_CombatBehaviorContextMelee.heap.data) {
        BSTArray_DestructItems_CombatStaticBlackboardMemberBase(&BSTSingletonImplicit_instance_CombatBehaviorContextMelee, 0, BSTSingletonImplicit_instance_CombatBehaviorContextMelee.base.size);
        BSTSingletonImplicit_instance_CombatBehaviorContextMelee.heap.Deallocate();
        BSTSingletonImplicit_instance_CombatBehaviorContextMelee.base.size = 0;
    }
    BSTArrayBase_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextMelee.base);
    BSTArrayHeapAllocator_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextMelee.heap);
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorContextMelee

// @f4 0x142bebde0
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc2_CombatBehaviorTarget {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc2_CombatBehaviorTarget;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc2_CombatBehaviorTarget() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc2_CombatBehaviorTarget); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc2_CombatBehaviorTarget

// @f4 0x142bebdf0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBash {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBash() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorBash_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBash

// @f4 0x142bebe00
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlock {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlock() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlock_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlock

// @f4 0x142bebe10
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlockAttack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlockAttack;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlockAttack() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlockAttack); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlockAttack

// @f4 0x142bebe20
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlockThreat {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlockThreat;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlockThreat() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlockThreat); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlockThreat

// @f4 0x142bebe30
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorParry {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorParry_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorParry() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorParry_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorParry
