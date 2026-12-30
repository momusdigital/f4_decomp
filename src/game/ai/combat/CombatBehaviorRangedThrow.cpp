// Functions of game/ai/combat/CombatBehaviorRangedThrow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <string.h>
#include "BSFixedString.h"
#include "shared/BehaviorThread.h"
#include "shared/ChildLink.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RegistryHost.h"
#include "shared/RegistryKey.h"
#include "shared/VtableObject.h"
#include "Actor.h"
#include "shared/BGSSaveGameBuffer.h"
#include "NiPointer.h"
#include "shared/TESObjectWEAP.h"
#include "shared/CombatBehaviorContextBase.h"
#include "shared/CombatBehaviorStaticBlackboardBase.h"
#include "shared/FixedString.h"
#include "shared/CombatBehaviorStackFrame.h"
#include "shared/CombatBehaviorStack.h"
#include "BSTSingletonImplicit.h"
#include "shared/HandleTarget.h"
#include "fields/CombatBehaviorThread.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "TESForm.h"
#include "types/TBO_InstanceData.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatBehaviorTreeCreateContextNodeBase.h"
#include "types/CombatBehaviorThread.h"
#include "AITimeStamp.h"

// @f4 0x1408996f0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* CombatBehaviorRangedThrow_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x140899710  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool CombatBehaviorRangedThrow_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::CombatBehaviorRangedThrow_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140899750  bsmain/BSQueuedResourceCollection.h:216
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& CombatBehaviorRangedThrow_lambda_3917b636_ctor(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::CombatBehaviorRangedThrow_lambda_3917b636_ctor(const Handle32& other)
{
    value = other.value;
    return *this;
}

// @f4 0x140899760  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorRangedThrow_lambda_3917b636_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatBehaviorRangedThrow_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatBehaviorRangedThrow_lambda_3917b636_operator_call

// @f4 0x1408997b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorRangedThrow_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatBehaviorRangedThrow_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_CombatBehaviorRangedThrow_lambda_4b841932_operator_call

// @f4 0x140899800  game/ai/combat/CombatBehaviorRangedThrow.cpp:63
namespace ns_CombatBehaviorContextThrow_ctor_CombatBehaviorRangedThrow {
struct CombatBehaviorContextThrow;

struct Member8_Object
{
	char data[0x10];
};

struct CombatBehaviorContextThrow
{
	unsigned __int64 spAimController;
	Member8_Object Weapon;
	unsigned int EquipIndex;
	unsigned int fLastThrowTimeStamp;
};

void CombatStaticBlackboard_ctor_CombatBehaviorContextThrow();
void BGSObjectInstance_ctor_TESForm(void*, unsigned int, unsigned int);

CombatBehaviorContextThrow* CombatBehaviorContextThrow_ctor_CombatBehaviorRangedThrow(CombatBehaviorContextThrow* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextThrow();
	apThis->spAimController = 0;
	BGSObjectInstance_ctor_TESForm(&apThis->Weapon, 0, 0);
	apThis->EquipIndex = 0xffffffff;
	apThis->fLastThrowTimeStamp = 0xff7fffff;
	return apThis;
}
}   // namespace ns_CombatBehaviorContextThrow_ctor_CombatBehaviorRangedThrow

// @f4 0x140899cc0  game/ai/combat/CombatBehaviorRangedThrow.cpp:117
namespace ns_CombatBehaviorContextThrow_CheckShouldThrow {
// addr: 0x140899cc0
// src: reasoned from PC_PDB_2019 0x140899cc0 (CombatBehaviorContextThrow::CheckShouldThrow)


class CombatState {
public:
    float CombatState_GetUnreachableTargetDistance(Actor* target) const;
};

struct AITimeStamp {
    float fTime;
};

struct CombatController {
    char pad0[0x48];
    CombatState* pState;
};

struct CombatBehaviorThread {
    char pad0[0x68];
    CombatController* pController;
};

struct CombatBehaviorTls {
    char pad0[0x158];
    CombatBehaviorThread* pThread;
};

extern __declspec(thread) CombatBehaviorTls* CombatBehaviorController_pCurrentThread;
extern "C" float fCombatRangedThrowUnreachableDelay_uValue_str;
extern "C" float fCombatRangedThrowDelay_uValue_str;
extern "C" float AITimer_fTimer;

static inline float GetElapsed(AITimeStamp stamp) {
    return AITimer_fTimer - stamp.fTime;
}

class CombatProjectileAimController;
struct CombatBehaviorContextThrow {
    CombatProjectileAimController* spAimController;
    char Weapon[0x10];
    unsigned int EquipIndex;
    AITimeStamp fLastThrowTimeStamp;

    bool CombatBehaviorContextThrow_CheckShouldThrow();
};

bool CombatBehaviorContextThrow::CombatBehaviorContextThrow_CheckShouldThrow() {
    CombatState* pState = CombatBehaviorController_pCurrentThread->pThread->pController->pState;
    float delay;
    if (pState->CombatState_GetUnreachableTargetDistance(0) > 0.0f) {
        delay = fCombatRangedThrowUnreachableDelay_uValue_str;
    } else {
        delay = fCombatRangedThrowDelay_uValue_str;
    }
    return GetElapsed(fLastThrowTimeStamp) >= delay;
}
}   // namespace ns_CombatBehaviorContextThrow_CheckShouldThrow

// @f4 0x140899f20  game/ai/combat/CombatBehaviorRangedThrow.cpp:163
namespace ns_CombatBehaviorContextThrow_SaveGame {
struct CombatBehaviorContextThrow;

struct Member8_Object
{
	char data[0x10];
};

struct BGSEquipIndex
{
	char data[0x4];
};


struct CombatBehaviorContextThrow
{
	unsigned __int64 spAimController;
	Member8_Object Weapon;
	BGSEquipIndex EquipIndex;
	AITimeStamp fLastThrowTimeStamp;
    void SaveGame(unsigned __int64 auiArg1);
};

void CombatStaticBlackboard_SaveGame_CombatBehaviorContextThrow();
void CombatObjectT_Save_CombatObject(unsigned __int64, unsigned __int64);
void BGSObjectInstance_SaveGame_BGSSaveFormBuffer(void*, unsigned __int64);
void BGSEquipIndex_SaveGame(void*, unsigned __int64);
void AITimeStamp_SaveGame(void*, unsigned __int64);

void CombatBehaviorContextThrow::SaveGame(unsigned __int64 apSaveGameBuffer)
{
	CombatStaticBlackboard_SaveGame_CombatBehaviorContextThrow();
	CombatObjectT_Save_CombatObject(apSaveGameBuffer, spAimController);
	BGSObjectInstance_SaveGame_BGSSaveFormBuffer(&Weapon, apSaveGameBuffer);
	BGSEquipIndex_SaveGame(&EquipIndex, apSaveGameBuffer);
	AITimeStamp_SaveGame(&fLastThrowTimeStamp, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorContextThrow_SaveGame

// @f4 0x140899f80  game/ai/combat/CombatBehaviorRangedThrow.cpp:175
namespace ns_CombatBehaviorContextThrow_LoadGame {
// src: PC_PDB_2019 0x140899f80 (CombatBehaviorContextThrow::LoadGame, Game/AI/Combat/CombatBehaviorRangedThrow.cpp)

class BGSLoadGameBuffer;

class BGSLoadFormBuffer
{
public:
    operator BGSLoadGameBuffer*() { return (BGSLoadGameBuffer*)this; }
};

void LoadFourByteField(unsigned int& field, BGSLoadGameBuffer* buffer);



class CombatObject : public NiRefObject
{
};


template <class Base, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT
{
public:
    static Base* Load(LoadBuffer* buffer);
};

class CombatProjectileAimController : public CombatObject
{
};

class BGSObjectInstance
{
public:
    void LoadGame(BGSLoadFormBuffer* buffer);

    TESForm* pObject;          // 00
    TBO_InstanceData* spInstanceData;   // 08
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};


class BGSEquipIndex
{
public:
    void LoadGame(BGSLoadGameBuffer* buffer) { LoadFourByteField(uiIndex, buffer); }

    unsigned int uiIndex;
};

class AITimeStamp
{
public:
    void LoadGame(BGSLoadGameBuffer* buffer);

    float fTime;
};



template <class T>
class CombatStaticBlackboard
{
public:
    void LoadGame(BGSLoadGameBuffer* buffer);
};

template <class Context>
class CombatBehaviorContext
    : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<Context, CombatBehaviorContextBase> >
{
};

class CombatBehaviorContextThrow : public CombatBehaviorContext<CombatBehaviorContextThrow>
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiPointer<CombatProjectileAimController> spAimController;  // 00
    BGSObjectInstanceT<TESObjectWEAP> Weapon;                   // 08
    BGSEquipIndex EquipIndex;                                   // 18
    AITimeStamp fLastThrowTimeStamp;                            // 1c
};

void CombatBehaviorContextThrow::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatBehaviorContext<CombatBehaviorContextThrow>::LoadGame(*apLoadGameBuffer);
    spAimController = static_cast<CombatProjectileAimController*>(
        CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(*apLoadGameBuffer));
    Weapon.LoadGame(apLoadGameBuffer);
    EquipIndex.LoadGame(*apLoadGameBuffer);
    fLastThrowTimeStamp.LoadGame(*apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorContextThrow_LoadGame

// @f4 0x14089a310  game/ai/combat/CombatBehaviorRangedThrow.cpp:45
namespace ns_CombatBehaviorTreeThrow_Initialize {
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
void CombatBehaviorTreeNode_ctor(TreeNode*);
TreeBranch* CombatBehaviorTree_AddNode(TreeBranch*, const char*, TreeNode*);
TreeBranch* CombatBehaviorTree_TreeBuilder_operator_comma(TreeBranch*, TreeBranch*);
TreeBranch* CombatBehaviorTree_TreeBuilder_operator_index(TreeBranch*, TreeBranch*);
TreeNode* CombatBehaviorTree_TreeBuilder_GetNode(TreeBranch*);
void CombatBehaviorTreeNode_AddChild(TreeNode*, TreeNode*);
void CombatBehaviorTree_CreateTree(BehaviorTree*, TreeNode*);
FixedString* BSFixedString_ctor_char(FixedString*, const char*);
void BSFixedString_operator_assign_2(FixedString*, const FixedString*);
void BSFixedString_dtor(FixedString*);
int FormatTextBuffer(char*, size_t, const char*, ...);

template<class T>
inline T* AllocateNode() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return static_cast<T*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(T), 0, false));
}


class EquipContext;
struct InventoryItem;
struct Attacker {};
struct ChanceExpression { float (*evaluate)(const Actor*);  };
struct RandomExpression { bool (*test)(float); ChanceExpression input; };
struct RandomNode : TreeNode { RandomExpression chance; bool enabled; };
struct IdleNode : TreeNode { float duration; };
struct ContextNode : TreeNode { const InventoryItem* (*item)(EquipContext*); };
bool RandomBoolChance(float chance);
const InventoryItem* CombatBehaviorEquipContext_QEquippedItem(EquipContext*);
float CombatBehaviorContextThrow_CalcThrowChance(const Actor*);
extern const char CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float_vftable;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorThrow_vftable;
extern const char CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextThrow;
extern const char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_NextChildSelector;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_vftable;
extern const char CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextThrow;

void CombatBehaviorTreeThrow_Initialize(BehaviorTree* tree)
{
    IdleNode* idle;
    if (IdleNode* storage = AllocateNode<IdleNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float_vftable;
        storage->duration = 0.5f;
        idle = storage;
    } else {
        idle = 0;
    }
    TreeNode* attack;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorThrow_vftable;
        attack = storage;
    } else {
        attack = 0;
    }
    ChanceExpression chance;
    chance.evaluate = CombatBehaviorContextThrow_CalcThrowChance;
    RandomExpression condition = { RandomBoolChance, chance };
    RandomNode* random;
    if (RandomNode* storage = AllocateNode<RandomNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextThrow;
        storage->chance = condition;
        storage->enabled = true;
        random = storage;
    } else {
        random = 0;
    }
    char label[260];
    FormatTextBuffer(label, sizeof(label), "RandomNode - %s", "Throw");
    FixedString labelText;
    BSFixedString_operator_assign_2(&random->name, BSFixedString_ctor_char(&labelText, label));
    BSFixedString_dtor(&labelText);
    CombatBehaviorTreeNode_AddChild(random, attack);
    TreeBranch attackBranch;
    CombatBehaviorTree_AddNode(&attackBranch, "Throw", attack);
    TreeNode* selector;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_NextChildSelector;
        selector = storage;
    } else {
        selector = 0;
    }
    TreeNode* repeat;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_vftable;
        repeat = storage;
    } else {
        repeat = 0;
    }
    ContextNode* context;
    if (ContextNode* storage = AllocateNode<ContextNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextThrow;
        storage->item = CombatBehaviorEquipContext_QEquippedItem;
        context = storage;
    } else {
        context = 0;
    }
    TreeBranch idleBranch;
    TreeBranch* children = CombatBehaviorTree_TreeBuilder_operator_comma(&attackBranch, CombatBehaviorTree_AddNode(&idleBranch, "Throw Idle", idle));
    TreeBranch selectorBranch;
    children = CombatBehaviorTree_TreeBuilder_operator_index(CombatBehaviorTree_AddNode(&selectorBranch, "Throw Attack Selector", selector), children);
    TreeBranch repeatBranch;
    children = CombatBehaviorTree_TreeBuilder_operator_index(CombatBehaviorTree_AddNode(&repeatBranch, "Throw Repeat", repeat), children);
    TreeBranch contextBranch;
    children = CombatBehaviorTree_TreeBuilder_operator_index(CombatBehaviorTree_AddNode(&contextBranch, "Throw Context", context), children);
    CombatBehaviorTree_CreateTree(tree, CombatBehaviorTree_TreeBuilder_GetNode(children));
    contextBranch.Release();
    repeatBranch.Release();
    selectorBranch.Release();
    attackBranch.Release();
    idleBranch.Release();
}
}   // namespace ns_CombatBehaviorTreeThrow_Initialize

// @f4 0x14089a750  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorRangedThrow_lambda_9de72888_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatBehaviorRangedThrow_lambda_9de72888_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatBehaviorRangedThrow_lambda_9de72888_operator_call

// @f4 0x14089a7d0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorRangedThrow_lambda_d0bf5137_operator_call {
class RegistryItem;

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatBehaviorRangedThrow_lambda_d0bf5137_operator_call(const RegistryKey* key, RegistryItem* const& aHandle)
{
    RegistryItem* entry = aHandle;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatBehaviorRangedThrow_lambda_d0bf5137_operator_call

// @f4 0x14089a860  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorRangedThrow_lambda_f6182313_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool CombatBehaviorRangedThrow_lambda_f6182313_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorRangedThrow_lambda_f6182313_operator_call

// @f4 0x14089a880  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorRangedThrow_lambda_f6182313_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool CombatBehaviorRangedThrow_lambda_f6182313_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorRangedThrow_lambda_f6182313_helper_func_cdecl

// @f4 0x14089a8d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorRangedThrow_lambda_8b042b5d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorRangedThrow_lambda_8b042b5d_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorRangedThrow_lambda_8b042b5d_operator_call

// @f4 0x14089a920  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorRangedThrow_lambda_8b042b5d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorRangedThrow_lambda_8b042b5d_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorRangedThrow_lambda_8b042b5d_helper_func_cdecl

// @f4 0x14089aa20  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorContextThrow {
// The heap or in-place block of a small array.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const { return bLocal ? (void*)&acLocal : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char acLocal[N];
    };
};

// The objects a combat behavior thread creates, packed into one buffer.
class CombatBehaviorStack {
public:
    struct ObjectEntry {
        uint64_t uiTypeData;
        uint32_t uiOffset;
    };

    // Names one object on a stack by its index.
    class ObjectPtr {
    public:
        template <class T>
        T* GetObject() const {
            const ObjectEntry* pEntries = static_cast<const ObjectEntry*>(pStack->kObjects.GetBuffer());
            return reinterpret_cast<T*>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
        }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    char* pBuffer;
    uint64_t uiBufferSize;
    BSTSmallArrayHeapAllocator<0x100> kObjects;
};

class CombatBehaviorThread {
public:
    uint8_t aUnknown[0x128];
    CombatBehaviorStack::ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorContextThrow {
public:
    float GetFloat() const;
};

// Calls a member function of the current thread's context object of type T.
template <class T, class F>
class CombatBehaviorMemberFunc {
public:
    F pFunction;
};

template <class E>
class CombatBehaviorExpression;

template <class T, class F>
class CombatBehaviorExpression<CombatBehaviorMemberFunc<T, F> > {
public:
    template <class R>
    operator R() const {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
        T* pContext = kObject.GetObject<T>();
        return (pContext->*kFunction.pFunction)();
    }

    CombatBehaviorMemberFunc<T, F> kFunction;
};

// Calls a function with the value of one expression.
template <class F, class A>
class CombatBehaviorFunc1 {
public:
    template <class R>
    operator R() const {
        return pFunction(kArgument);
    }

    F pFunction;
    A kArgument;
};

template <class F, class A>
class CombatBehaviorExpression<CombatBehaviorFunc1<F, A> > {
public:
    template <class R>
    operator R() const {
        return kFunction.pFunction(kFunction.kArgument);
    }

    CombatBehaviorFunc1<F, A> kFunction;
};

typedef CombatBehaviorMemberFunc<CombatBehaviorContextThrow, float (CombatBehaviorContextThrow::*)() const> ThrowFloatFunc;

typedef CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<ThrowFloatFunc> > Func1Type;

// src: PC_PDB_2019 0x14089aa20
template CombatBehaviorExpression<Func1Type>::operator bool() const;
}   // namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorContextThrow

// @f4 0x14089aa80  game/ai/combat/CombatBehaviorExpression.h:99
namespace ns_CombatBehaviorFunc1_operator_cast_bool_bool_CombatBehaviorContextThrow {
// The heap or in-place block of a small array.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetBuffer() const { return bLocal ? (void*)&acLocal : pHeap; }

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeap;
        char acLocal[N];
    };
};

// The objects a combat behavior thread creates, packed into one buffer.
class CombatBehaviorStack {
public:
    struct ObjectEntry {
        uint64_t uiTypeData;
        uint32_t uiOffset;
    };

    // Names one object on a stack by its index.
    class ObjectPtr {
    public:
        template <class T>
        T* GetObject() const {
            const ObjectEntry* pEntries = static_cast<const ObjectEntry*>(pStack->kObjects.GetBuffer());
            return reinterpret_cast<T*>(pStack->pBuffer + pEntries[uiIndex].uiOffset);
        }

        CombatBehaviorStack* pStack;
        uint32_t uiIndex;
    };

    char* pBuffer;
    uint64_t uiBufferSize;
    BSTSmallArrayHeapAllocator<0x100> kObjects;
};

class CombatBehaviorThread {
public:
    uint8_t aUnknown[0x128];
    CombatBehaviorStack::ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorContextThrow {
public:
    float GetFloat() const;
};

// Calls a member function of the current thread's context object of type T.
template <class T, class F>
class CombatBehaviorMemberFunc {
public:
    F pFunction;
};

template <class E>
class CombatBehaviorExpression;

template <class T, class F>
class CombatBehaviorExpression<CombatBehaviorMemberFunc<T, F> > {
public:
    template <class R>
    operator R() const {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorStack::ObjectPtr kObject = pThread->kCurrentObject;
        T* pContext = kObject.GetObject<T>();
        return (pContext->*kFunction.pFunction)();
    }

    CombatBehaviorMemberFunc<T, F> kFunction;
};

// Calls a function with the value of one expression.
template <class F, class A>
class CombatBehaviorFunc1 {
public:
    template <class R>
    operator R() const {
        return pFunction(kArgument);
    }

    F pFunction;
    A kArgument;
};

typedef CombatBehaviorMemberFunc<CombatBehaviorContextThrow, float (CombatBehaviorContextThrow::*)() const> ThrowFloatFunc;

// src: PC_PDB_2019 0x14089aa80
template CombatBehaviorFunc1<bool (*)(float), CombatBehaviorExpression<ThrowFloatFunc> >::operator bool() const;
}   // namespace ns_CombatBehaviorFunc1_operator_cast_bool_bool_CombatBehaviorContextThrow

// @f4 0x14089abf0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextThrow {
uint64_t BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow();
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatStaticBlackboard_ctor_CombatBehaviorContextThrow(uint64_t);
uint64_t BGSObjectInstance_ctor_TESForm(uint64_t, uint32_t, uint32_t);

uint64_t CombatBehaviorStack_Allocate_CombatBehaviorContextThrow(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x18);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (((((value2 + 3) & 0xfffffffcu) + 0x20) & 0xfffffffcu) + value3));
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (((((value2 + 3) & 0xfffffffcu) + 0x20) & 0xfffffffcu) + value3);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value5;
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value5) + value9) == 0) {
        return arg2;
    }
    CombatStaticBlackboard_ctor_CombatBehaviorContextThrow((static_cast<uint64_t>(value5) + value9));
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value5) + value9)) = 0;
    BGSObjectInstance_ctor_TESForm((static_cast<uint64_t>(value5) + value9) + 0x8, 0, 0);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value5) + value9) + 0x18) = 0xffffffffu;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value5) + value9) + 0x1c) = 0xff7fffffu;
    return arg2;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextThrow

// @f4 0x14089ac80  game/ai/combat/CombatBehaviorStack.inl:86
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextThrow_CombatInventoryItem {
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

    Ret CombatBehaviorStack_Allocate_CombatBehaviorContextThrow_NiPointer(Callback* cb);
};

Info* BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow(CombatBehaviorStack* b) throw();
void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* b, uint32_t size) throw();
void CombatBehaviorContextThrow_ctor_CombatInventoryItem(void* p, void* val) throw();

static inline uint32_t Align4(uint32_t v)
{
    return (v + 3) & 0xfffffffc;
}

Ret CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorContextThrow_NiPointer(Callback* arData1)
{
    Info* info = BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow(this);
    uint32_t newUsed = Align4(Align4(info->size) + 0x20) + this->uiSize;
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
        uint32_t idx = (uint32_t)td->index;
        Entry* entries = (table->flags & 0x80000000) ? (Entry*)&table->ptr : table->ptr;
        void* item = table->base + entries[idx].offset;
        void** res = arData1->fn(item);
        CombatBehaviorContextThrow_ctor_CombatInventoryItem(ptr, *res);
    }
    return r;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextThrow_CombatInventoryItem

// @f4 0x14089ad40  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorThrow {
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
Cursor* CombatBehaviorStack_Allocate_CombatBehaviorThrow(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorThrow

// @f4 0x14089ad90  game/ai/combat/CombatBehaviorTree.inl:178
namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextThrow {
// The engine's heap.  src: reasoned name
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// The condition a node tests: a function and its target.  src: reasoned name
struct NodeExpression {
    void* function;
    void* target;
};

// The behaviour tree's node base.  src: reasoned name
struct NodeBase {
    void** vtable;
    char unknown008[0x20];
};

void CombatBehaviorTreeNode_ctor(NodeBase* node) throw();

// The conditional node's vtable.  src: RTTI CombatBehaviorTreeConditionalNode
extern void* CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextThrow[];

// A node that runs when its expression holds (or fails, when negated).  src: RTTI CombatBehaviorTreeConditionalNode
struct ConditionalNode : NodeBase {
    ConditionalNode(const NodeExpression& condition, bool negated)
    {
        CombatBehaviorTreeNode_ctor(this);
        vtable = CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextThrow;
        expression = condition;
        negate = negated;
    }

    NodeExpression expression;
    bool negate;
};

// Creates a conditional node for the expression.
ConditionalNode* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextThrow(const NodeExpression* arCondition, bool abFail)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ConditionalNode), 0, false);
    return memory ? new (memory) ConditionalNode(*arCondition, abFail) : nullptr;
}
}   // namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextThrow

// @f4 0x14089ae30  game/ai/combat/CombatBehaviorTree.inl:195
namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextThrow {
struct BehaviorNode
{
    const void* dispatchTable;
    void* configuration;
    BehaviorNode* parent;
    const char* name;
    uint32_t flags;
};

struct ThrowContextNode
{
    BehaviorNode node;
    const void* equipmentExpression;
};

struct ThrowContextFactory
{
    const void* equipmentExpression;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextThrow[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
BehaviorNode* CombatBehaviorTreeNode_ctor(BehaviorNode* node);

ThrowContextNode* CombatBehaviorTree_CreateContext_CombatBehaviorContextThrow(const ThrowContextFactory* arData1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ThrowContextNode* result = static_cast<ThrowContextNode*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ThrowContextNode), 0, false));
    if (result)
    {
        CombatBehaviorTreeNode_ctor(&result->node);
        result->node.dispatchTable = CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextThrow;
        result->equipmentExpression = arData1->equipmentExpression;
        return result;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextThrow

// @f4 0x14089aed0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorThrow {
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

class CombatBehaviorThrow;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorThrow>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorThrow

// @f4 0x14089af40  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextThrow {
struct CombatBehaviorStack
{
    uint8_t* pBuffer;
    uint8_t unknown008[4];
    uint32_t uiSize;
    void Deallocate();
};

struct Info
{
    uint8_t unknown000[0x18];
    uint32_t length;
};

Info* BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow();

void CombatBehaviorContextThrow_dtor(void* buffer);

void CombatBehaviorStack::Deallocate()
{
    Info* info = BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow();
    uint32_t blockSize = (info->length + 3) & 0xfffffffc;
    blockSize += 0x20;
    void* buffer = pBuffer + (uiSize - blockSize);
    CombatBehaviorContextThrow_dtor(buffer);
    uiSize -= (blockSize + 3) & 0xfffffffc;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextThrow

// @f4 0x14089b050  game/ai/combat/CombatBehaviorStack.h:97
namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextThrow {
class SizedSource;

// src: reasoned name. A description whose 32-bit size is at +0x18.
struct SizedInfo {
    char unk00[0x18];
    uint32_t size;  // 18
};

SizedInfo* BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow(SizedSource* source);  // the description of the source

// src: reasoned name. Returns the source's size rounded up to a multiple of 4, plus a 0x20-byte header.
uint32_t CombatBehaviorStack_GetObjectSize_CombatBehaviorContextThrow(SizedSource* source)
{
    return ((BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow(source)->size + 3) & ~3u) + 0x20;
}
}   // namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextThrow

// @f4 0x14089b070  game/ai/combat/CombatBehaviorStack.h:50
namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextThrow {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow();

extern "C" uint32_t CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextThrow()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x20;
    return val;
}
}   // namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextThrow

// @f4 0x14089b0c0
namespace ns_CombatBehaviorContext_CombatBehaviorContextThrow_ctor {
void CombatStaticBlackboard_ctor_CombatBehaviorContextThrow(void* apThis);

void* CombatBehaviorContext_CombatBehaviorContextThrow_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextThrow(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextThrow_ctor

// @f4 0x14089b130
namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextThrow {
void CombatStaticBlackboard_ctor_CombatBehaviorContextThrow(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextThrow(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextThrow(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextThrow

// @f4 0x14089b150  game/ai/combat/CombatBehaviorTreeNode.h:224
namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorContextThrow {
extern void* CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextThrow[];  // the vtable of CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextThrow@@P81@EBAMXZ@@@@@@@@@@) (src: RTTI)

// src: reasoned name. The 2 words copied into the object.
struct CopiedWords2 {
    void* words[2];
};

// src: RTTI (CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextThrow@@P81@EBAMXZ@@@@@@@@@@)), seen as its vtable, the copied words and the flag.
struct CombatBehaviorTreeConditionalNodeView {
    void** vtable;  // 00
    char unk08[0x20];
    void* copied0;  // 28
    void* copied1;  // 30
    bool flag;  // 38
};

void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeConditionalNodeView* object);  // the base part's constructor

// src: RTTI (CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextThrow@@P81@EBAMXZ@@@@@@@@@@)'s constructor, written out as a free function). Builds the base part, sets the vtable,
// copies the 2 words and stores the flag; returns the object.
CombatBehaviorTreeConditionalNodeView* CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorContextThrow(CombatBehaviorTreeConditionalNodeView* object, const CopiedWords2* arCondition, bool abFail)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextThrow;
    object->copied0 = arCondition->words[0];
    object->copied1 = arCondition->words[1];
    object->flag = abFail;
    return object;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorContextThrow

// @f4 0x14089b1a0  game/ai/combat/CombatBehaviorTreeNode.h:351
namespace ns_CombatBehaviorTreeCreateContextNode1_ctor_CombatBehaviorContextThrow {
extern void* CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextThrow[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeCreateContextNode1_ctor_CombatBehaviorContextThrow(void** apThis, void* const* arData1)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextThrow;
	apThis[5] = *arData1;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode1_ctor_CombatBehaviorContextThrow

// @f4 0x14089b1e0
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextThrow_ctor {
extern char CombatBehaviorTreeCreateContextNode_CombatBehaviorContextThrow_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeCreateContextNode_CombatBehaviorContextThrow_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeCreateContextNode_CombatBehaviorContextThrow_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextThrow_ctor

// @f4 0x14089b210
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorThrow_ctor {
extern char CombatBehaviorTreeNodeObject_CombatBehaviorThrow_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_CombatBehaviorThrow_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_CombatBehaviorThrow_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorThrow_ctor

// @f4 0x14089b240
extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorThrow_vftable;

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorThrow_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_CombatBehaviorThrow_vftable;
    return object;
}

// @f4 0x14089b270  game/ai/combat/CombatBlackboard.inl:580
namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorContextThrow {
// src: reasoned name. One field of a data layout: it constructs its part of the block (virtual slot 3).
class LayoutField {
public:
    virtual void Unk00();
    virtual void GetObjectSize();
    virtual void Unk02();
    virtual void Construct(void* part);  // 03 (reasoned name)

    char unk08[8];
    uint32_t offset;  // 10
};

// src: reasoned name. A data layout: its fields and the size of the block they describe.
struct DataLayout {
    LayoutField** fields;  // 00
    uint32_t capacity;     // 08
    char unk0C[4];
    uint32_t count;        // 10
    char unk14[4];
    uint32_t size;         // 18
};

// src: reasoned name. An object whose data block at +0x20 is described by a layout.
struct LayoutData20 {
    char unk00[0x20];
    char block[1];  // 20
};

DataLayout* BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData20* CombatStaticBlackboard_ctor_CombatBehaviorContextThrow(LayoutData20* object)
{
    DataLayout* layout = BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorContextThrow

// @f4 0x14089b2f0
namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextThrow {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextThrow(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextThrow

// @f4 0x14089b310  game/ai/combat/CombatBehaviorRangedThrow.cpp:39
namespace ns_CombatBehaviorTreeThrow_ctor {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeThrow {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeThrow (src: RTTI)
extern const void* const CombatBehaviorTreeThrow_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "Throw": constructor of CombatBehaviorTreeThrow
CombatBehaviorTreeThrow* ConstructCombatBehaviorTreeThrow(CombatBehaviorTreeThrow* tree)
{
    CombatBehaviorTree_ctor(tree, "Throw");
    tree->vtable = CombatBehaviorTreeThrow_vftable;
    return tree;
}
}   // namespace ns_CombatBehaviorTreeThrow_ctor

// @f4 0x14089b350
namespace ns_CombatBehaviorContext_CombatBehaviorContextThrow_dtor {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow(void* object);

void CombatBehaviorContext_CombatBehaviorContextThrow_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextThrow_dtor

// @f4 0x14089b3b0
namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextThrow {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow(void* object);

void CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextThrow(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextThrow

// @f4 0x14089b460  game/ai/combat/CombatBlackboard.inl:601
namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorContextThrow {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow(void* object);

void CombatStaticBlackboard_dtor_CombatBehaviorContextThrow(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorContextThrow

// @f4 0x14089b4c0
namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextThrow {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextThrow(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextThrow

// @f4 0x14089b5a0
namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorContextThrow {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorContextThrow(void* apArg1, int apArg2)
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
}   // namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorContextThrow

// @f4 0x14089b600
namespace ns_CombatBehaviorTreeCreateContextNode1_scalar_deleting_dtor_CombatBehaviorContextThrow {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeCreateContextNode1_scalar_deleting_dtor_CombatBehaviorContextThrow(void* apArg1, int apArg2)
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
}   // namespace ns_CombatBehaviorTreeCreateContextNode1_scalar_deleting_dtor_CombatBehaviorContextThrow

// @f4 0x14089b660
namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextThrow {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextThrow(void* apArg1, int apArg2)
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
}   // namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextThrow

// @f4 0x14089b6c0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorThrow_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_CombatBehaviorThrow_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorThrow_scalar_deleting_dtor

// @f4 0x14089b720
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorThrow {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorThrow(void* apArg1, int apArg2)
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorThrow

// @f4 0x14089b780
namespace ns_CombatBehaviorContextThrow_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorContextThrow_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextThrow_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorContextThrow_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorContextThrow_scalar_deleting_dtor

// @f4 0x14089b7e0  game/ai/combat/CombatBehaviorContext.inl:23
namespace ns_CombatBehaviorContext_CombatBehaviorContextThrow_Abort {
// Per-thread state with a pending mode and its parent's state.  src: reasoned name
struct ThreadState {
    char unknown000[0x148];
    int32_t mode;
    char unknown14c[4];
    uint32_t flags;
    char unknown154[0xc];
    ThreadState* parent;

    bool IsPending() const { return (flags >> 3) & 1; }
};

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;

// src: reasoned name
struct Worker {
    char unknown000[1];

    void CombatBehaviorContext_CombatBehaviorContextThrow_Abort();
    void CombatBehaviorContext_CombatBehaviorContextThrow_Fail();
};

// Drops the thread's pending mode unless its parent is in the same mode, then carries on.
void Worker::CombatBehaviorContext_CombatBehaviorContextThrow_Abort()
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    if (state->mode == 2 && state->IsPending() && (!state->parent || state->parent->mode != 2)) {
        state->mode = 0;
        state->flags &= ~8u;
    }
    CombatBehaviorContext_CombatBehaviorContextThrow_Fail();
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextThrow_Abort

// @f4 0x14089b850  game/ai/combat/CombatBehaviorTreeNode.inl:287
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextThrow_Abort {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorContext_CombatBehaviorContextThrow_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextThrow_Abort(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextThrow_Abort(BehaviorThread* apThread)
{
    CombatBehaviorContext_CombatBehaviorContextThrow_Abort(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextThrow_Abort

// @f4 0x14089b860  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorThrow_Abort {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorThrow_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorThrow_Abort

// @f4 0x14089b890  game/ai/combat/CombatBlackboard.inl:697
namespace ns_CombatBehaviorStaticBlackboardBase_AllocateBuffer_CombatBehaviorContextThrow {
struct Obj {
    char m_pad_0[0x20];
    char m_arr[1];
};

extern "C" void memset_2(void*, int, int);
void CombatBehaviorStaticBlackboardBase_AllocateBuffer_CombatBehaviorContextThrow(Obj* self, int auiSize) { memset_2(self->m_arr, 0, auiSize); }
}   // namespace ns_CombatBehaviorStaticBlackboardBase_AllocateBuffer_CombatBehaviorContextThrow

// @f4 0x14089b8a0  game/ai/combat/CombatBlackboard.inl:706
// Does nothing (an empty override or callback).
void CombatBehaviorStaticBlackboardBase_DeallocateBuffer_CombatBehaviorContextThrow()
{
}

// @f4 0x14089b8b0  game/ai/combat/CombatBehaviorContext.h:54
// Does nothing (an empty override or callback).
void CombatBehaviorContext_CombatBehaviorContextThrow_Enter()
{
}

// @f4 0x14089b8c0  game/ai/combat/CombatBehaviorTreeNode.inl:214
namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextThrow {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct RecordEntry
{
    uint64_t key;
    uint32_t offset;
    uint32_t size;
};

struct RecordStorage
{
    uint8_t* data;
    uint64_t dataSize;
    uint32_t flags;
    union
    {
        RecordEntry inlineEntries[1];
        RecordEntry* heapEntries;
    };

    RecordEntry* Entries()
    {
        return (flags & 0x80000000u) ? inlineEntries : heapEntries;
    }
};

struct RecordCursor
{
    uint8_t cursorData[0x128];
    RecordStorage* storage;
    uint32_t index;
};

extern __declspec(thread) RecordCursor* CombatBehaviorController_pCurrentThread;

struct CombatBehaviorThread
{
    uint8_t traversalData[0x148];
    uint32_t eStatus;
};

void CombatBehaviorThread_Ascend(CombatBehaviorThread* traversal);
void CombatBehaviorThread_Descend_uint(CombatBehaviorThread* traversal, uint32_t childIndex);

struct TraversalVisitor
{
    uint8_t visitorData[0x28];
    bool (*ShouldVisitChild)();
    void (*VisitRecord)(void* record);
    bool skipChildren;

    void CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextThrow(CombatBehaviorThread* traversal);
};

// CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBe in the 2019 PC symbols; placeholder name kept (template: CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorFunc1<bool (__cdecl*)(float),CombatBe)
void TraversalVisitor::CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextThrow(CombatBehaviorThread* apThread)
{
    RecordCursor* cursor = CombatBehaviorController_pCurrentThread;
    RecordStorage* storage = cursor->storage;
    VisitRecord(storage->data + storage->Entries()[cursor->index].offset);
    if (ShouldVisitChild())
        return CombatBehaviorThread_Descend_uint(apThread, 0);

    if (skipChildren)
        apThread->eStatus = ::CombatBehaviorThread::FAILED;
    return CombatBehaviorThread_Ascend(apThread);
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextThrow

// @f4 0x14089b960  game/ai/combat/CombatBehaviorTreeNode.inl:379
namespace ns_CombatBehaviorTreeCreateContextNode1_Enter_CombatBehaviorContextThrow {
struct Source
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct Local
{
    uint64_t header;
    union {
        uint64_t whole;
        uint32_t half;
    } payload;
};

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
    uint64_t unk10;
    uint64_t StackFrameArray_ExtendedBuffer_Core_Buffer;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint32_t StackFrameArray_iSize;
    uint32_t unk11c;
    uint32_t uiStackPosition;
    uint32_t unk124;
    CombatBehaviorThread* ContextPtr_pThread;
    uint64_t unk130;
    uint64_t pCurrentNode;
    uint64_t pPreviousNode;
    uint32_t eStatus;
};

void CombatBehaviorStack_Allocate_CombatBehaviorContextThrow_NiPointer(CombatBehaviorThread* context, Local* local, uint64_t* data);
void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread* context, uint32_t newIndex);
void CombatBehaviorThread_Descend_uint(CombatBehaviorThread* context, uint32_t flags);

void CombatBehaviorTreeCreateContextNode1_Enter_CombatBehaviorContextThrow(Source* source, CombatBehaviorThread* apThread)
{
    CombatBehaviorThread* ctx = apThread;
    Local pcontextPtr;
    CombatBehaviorStack_Allocate_CombatBehaviorContextThrow_NiPointer(ctx, &pcontextPtr, &source->unk28);

    uint32_t newIndex = ctx->Stack_uiSize + 0x10;
    CombatBehaviorStack_CheckBuffer(ctx, newIndex);

    uint32_t* indexSlot = &ctx->Stack_uiSize;
    uint32_t oldIndex = *indexSlot;
    *indexSlot = newIndex;
    void** slot = (void**)((&ctx->Stack_pBuffer)[0] + oldIndex);
    slot[0] = ctx->ContextPtr_pThread;
    slot[1] = (void*)ctx->unk130;

    uint32_t tailValue = ctx->StackFrameArray_iSize;
    ctx->ContextPtr_pThread = ctx;
    --tailValue;
    pcontextPtr.payload.half = tailValue;
    ctx->unk130 = pcontextPtr.payload.whole;

    if (ctx->eStatus != ::CombatBehaviorThread::FAILED)
        CombatBehaviorThread_Descend_uint(ctx, 0);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode1_Enter_CombatBehaviorContextThrow

// @f4 0x14089bb10  game/ai/combat/CombatBehaviorTreeNode.inl:332
namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextThrow {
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

// The context CombatBehaviorContextThrow behaviors run in.  src: RTTI
class CombatBehaviorContextThrow {
public:
    // Nothing to do here for this context.  src: reasoned
    void Enter() {}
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
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextThrow>::EnterContext(CombatBehaviorThread* apThread, CombatBehaviorStack::ObjectPtr apContextPtr)
{
    apThread->stack.Push(apThread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &apThread->stack, apThread->lastObjectOffset - 1 };
    apThread->context = newContext;
    void* node = apThread->activeNode;
    CombatBehaviorContextThrow* context = apContextPtr.Get<CombatBehaviorContextThrow>();
    context->Enter();
    if (node == apThread->activeNode) {
        context->Update();
        if (apThread->state != 1) {
            apThread->CombatBehaviorThread_Descend_uint(0);
        }
    }
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextThrow

// @f4 0x14089bba0  game/ai/combat/CombatBehaviorTreeNode.inl:297
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextThrow_Exit {
class CombatBehaviorThread;

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};


struct CombatBehaviorStackFrameArray : BSTSmallArrayHeapAllocator<16 * sizeof(CombatBehaviorStackFrame)>, BSTArrayBase
{
};


class CombatBehaviorThread
{
public:
    // Reference to an object living on a thread's stack.
    struct ObjectPtr
    {
        CombatBehaviorThread* pThread;   // 0x00
        uint64_t uiStackIndex;           // 0x08
    };

    CombatBehaviorStack Stack;           // 0x000
    CombatBehaviorStackFrameArray StackFrameArray;   // 0x010
    uint32_t uiStackPosition;            // 0x120
    ObjectPtr ContextPtr;                // 0x128
};

class CombatBehaviorContextThrow
{
public:
    ~CombatBehaviorContextThrow();
};


template <class Blackboard>
class CombatStaticBlackboardMemberArray
{
public:
    void* pMemberAllocator;      // 0x00
    void* pMemberData;           // 0x08
    uint32_t uiMemberCapacity;   // 0x10
    uint32_t uiMemberCount;      // 0x14
    uint32_t uiMemberSize;       // 0x18
};


typedef CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow, CombatBehaviorContextBase> > ThrowBlackboardMembers;


template <class T>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

// Pops the saved context pointer, destroys the throw context below it and releases its stack space.
// src: PC_PDB_2019 0x14089bba0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextThrow>::Exit(CombatBehaviorThread* apThread) const
{
    uint8_t* pFrame = apThread->Stack.pBuffer + (apThread->Stack.uiSize - static_cast<uint32_t>(sizeof(CombatBehaviorThread::ObjectPtr)));
    CombatBehaviorThread::ObjectPtr savedContext = *reinterpret_cast<CombatBehaviorThread::ObjectPtr*>(pFrame);
    apThread->Stack.uiSize -= static_cast<uint32_t>(sizeof(CombatBehaviorThread::ObjectPtr));

    uint32_t uiContextSize = ((BSTSingletonImplicit<ThrowBlackboardMembers>::QInstance().uiMemberSize + 3) & ~3u) + 0x20;
    reinterpret_cast<CombatBehaviorContextThrow*>(apThread->Stack.pBuffer + (apThread->Stack.uiSize - uiContextSize))->~CombatBehaviorContextThrow();

    uint32_t* pStackSize = &apThread->Stack.uiSize;
    *pStackSize -= (uiContextSize + 3) & ~3u;

    apThread->ContextPtr = savedContext;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextThrow_Exit

// @f4 0x14089bc20  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorThrow_Exit {
extern unsigned tls_index;  // _tls_index // src: PDB 1.10.155

// src: PDB 1.10.155
struct CombatTimerEntry
{
    unsigned pad0;
    unsigned pad4;
    unsigned offset;
    unsigned padC;
};

// src: PDB 1.10.155
union EntryStorage
{
    CombatTimerEntry* external;
    CombatTimerEntry inlineEntries[1];
};

// src: PDB 1.10.155
struct CombatTimerArray
{
    void* base;
    char pad8[8];
    unsigned flags;
    char pad14[4];
    EntryStorage storage;
};

// src: PDB 1.10.155
struct ThreadCombatState
{
    char pad0[0x128];
    CombatTimerArray* timerArray;
    __int64 timerIndex;
    char pad138[0x20];
};

// The per-thread combat state pointer slot.
extern __declspec(thread) unsigned int CombatBehaviorController_pCurrentThread;

// src: PDB 1.10.155 (CombatProjectileAimController::StopFiring)
struct CombatProjectileAimController;
extern void __fastcall CombatProjectileAimController_StopFiring(CombatProjectileAimController* controller);



// src: PDB 1.10.155 (CombatBehaviorTreeNodeObjectBase<CombatBehaviorThrow>::Exit)
void __fastcall CombatBehaviorTreeNodeObjectBase_CombatBehaviorThrow_Exit(void* self, CombatBehaviorThread* apThread)
{
    ThreadCombatState* state = *(ThreadCombatState**)(unsigned long long*)&CombatBehaviorController_pCurrentThread;
    CombatTimerArray* timers = state->timerArray;
    __int64 timerIndex = state->timerIndex;

    CombatTimerEntry* entries;
    if (timers->flags & 0x80000000u)
        entries = timers->storage.inlineEntries;
    else
        entries = timers->storage.external;

    unsigned targetOffset = entries[(unsigned int)timerIndex].offset;
    unsigned long long address = targetOffset;
    address += *(unsigned long long*)timers;
    CombatProjectileAimController*& controller = *(CombatProjectileAimController**)address;
    if (controller)
        CombatProjectileAimController_StopFiring(controller);

    apThread->Stack.uiSize -= 4;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorThrow_Exit

// @f4 0x14089bc90  game/ai/combat/CombatBehaviorContext.inl:35
namespace ns_CombatBehaviorContext_CombatBehaviorContextThrow_Fail {
struct ScrapStackEntry
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry* heap;
        ScrapStackEntry local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry& operator[](unsigned int i) { return GetData()[i]; }
};

struct CombatBehaviorThread
{
    char* Stack_pBuffer;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray StackFrameArray; // 010
};

__declspec(thread) extern CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(CombatBehaviorThread* stack, bool flag);
void CombatBehaviorThread_Ascend(CombatBehaviorThread* stack);
void CombatBehaviorThread_Abort(CombatBehaviorThread* stack);

void CombatBehaviorContext_CombatBehaviorContextThrow_Fail(void* address)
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
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextThrow_Fail

// @f4 0x14089bd00  game/ai/combat/CombatBlackboard.inl:568
namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextThrow {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FindCombatBlackboardMember(Entry* entry, void* key);

Entry* CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextThrow(EntryArray* array, void* arName)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        Entry** entries = static_cast<Entry**>(array->storage.data);
        if (FindCombatBlackboardMember(entries[i], arName)) {
            found = i;
        }
    }
    return found != 0xFFFFFFFF ? static_cast<Entry**>(array->storage.data)[found] : 0;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextThrow

// @f4 0x14089bdc0  game/ai/combat/CombatBehaviorTreeNode.h:231
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorContextThrow {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextThrow;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextThrow[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextThrow();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorContextThrow()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextThrow & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextThrow = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextThrow | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextThrow, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextThrow);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextThrow;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorContextThrow

// @f4 0x14089be20  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorThrow_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorThrow;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorThrow_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorThrow();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorThrow_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorThrow & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorThrow = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorThrow | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorThrow_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorThrow);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorThrow_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorThrow_GetClassType

// @f4 0x14089bf20  game/ai/combat/CombatBlackboard.inl:733
namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextThrow {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow();

int CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextThrow()
{
    Object* obj = BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow();
    return obj->field;
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextThrow

// @f4 0x14089bf40  game/ai/combat/CombatBehaviorContext.inl:67
namespace ns_CombatBehaviorContext_CombatBehaviorContextThrow_GetObjectExtraSize {
class SizedSource;

// src: reasoned name. A description whose 32-bit size is at +0x18.
struct SizedInfo {
    char unk00[0x18];
    uint32_t size;  // 18
};

SizedInfo* BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow(SizedSource* source);  // the description of the source

// src: reasoned name (one instance of a size getter template). Returns the source's size rounded up to a multiple
// of 4.
uint32_t CombatBehaviorContext_CombatBehaviorContextThrow_GetObjectExtraSize(SizedSource* source)
{
    return (BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow(source)->size + 3) & ~3u;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextThrow_GetObjectExtraSize

// @f4 0x14089bf60  game/ai/combat/CombatBehaviorTreeNode.h:230
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorContextThrow {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextThrow;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextThrow[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextThrow();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorContextThrow()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextThrow & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextThrow = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextThrow | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextThrow, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextThrow);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextThrow;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorContextThrow

// @f4 0x14089bfc0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorThrow_GetType {
// src: RTTI (?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorThrow), virtual slot 9:
// returns the lazily built name shared by the behaviour-tree node objects.
extern BSFixedString CombatBehaviorTreeNodeObjectBase_CombatBehaviorThrow_GetClassType_type;
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorThrow;

void BSFixedString_ctor_char(BSFixedString* text, const char* chars);
void atexit_atonexit(void (*release)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorThrow_address();

BSFixedString* CombatBehaviorTreeNodeObjectBase_CombatBehaviorThrow_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorThrow & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorThrow |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorThrow_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorThrow_address);
    }
    return &CombatBehaviorTreeNodeObjectBase_CombatBehaviorThrow_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorThrow_GetType

// @f4 0x14089c120  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorThrow_LoadGame {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorThrow_LoadGame(void* apArg1, void* apThread)
{
    int offset = *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize;
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apThread, offset);
    *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorThrow_LoadGame

// @f4 0x14089c150  game/ai/combat/CombatBlackboard.inl:644
namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorContextThrow {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor(void*);
void BGSLoadGameBuffer_LoadStringA_BSFixedString(void*, void*);
bool FindCombatBlackboardMember(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember(*(void**)((char*)data+off), local); }
struct ShapeList {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner {
    char pad[0x24];
    uint32_t value;
};

struct Context {
    void CombatStaticBlackboard_LoadGame_CombatBehaviorContextThrow(void* arg2);
};

void Context::CombatStaticBlackboard_LoadGame_CombatBehaviorContextThrow(void* apLoadGameBuffer)
{
    void* arg1 = this;
    uint64_t memberName;
    ShapeList* list = (ShapeList*)BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor(&memberName);
        BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, &memberName);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &memberName))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
        uint32_t oldVal = ((ShapeOwner*)apLoadGameBuffer)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, apLoadGameBuffer, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner*)apLoadGameBuffer)->value < total)
            ((ShapeOwner*)apLoadGameBuffer)->value = total;

        BSFixedString_dtor(&memberName);
    } while (--count != 0);
}
}   // namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorContextThrow

// @f4 0x14089c270  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow {
// The static blackboard member array: a BSTArray of member pointers plus its size.
// src: PDB 1.10.155 CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow,CombatBehaviorContextBase> >
struct CombatStaticBlackboardMemberArray {
    BSTArrayHeapAllocator memberArrayAllocator;  // src: PDB 1.10.155 BSTArray<CombatStaticBlackboardMemberBase const *,BSTArrayHeapAllocator>
    BSTArrayBase memberArrayBase;                // src: PDB 1.10.155 BSTArray<CombatStaticBlackboardMemberBase const *,BSTArrayHeapAllocator>
    unsigned int uiMemberSize;                   // src: PDB 1.10.155
};

extern "C" {
    // src: PDB 1.10.155 BSTArrayHeapAllocator::BSTArrayHeapAllocator
    void __fastcall BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
    // src: PDB 1.10.155 BSTArrayBase::BSTArrayBase
    void __fastcall BSTArrayBase_ctor(BSTArrayBase* base);
    // Register a cleanup callback to run at process exit.
    int __cdecl atexit_atonexit(void (__cdecl* cleanup)());
    // src: PDB 1.10.155 `dynamic atexit destructor for 'instance'`
    void __cdecl atexit_BSTSingletonImplicit_instance_CombatBehaviorContextThrow();
    __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
}

// Thread-safe initialization state of the function-local static.
extern "C" volatile long BSTSingletonImplicit_initBarrier_CombatBehaviorContextThrow;                     // init barrier: 0 idle, 1 initializing, 2 ready
extern "C" int BSTSingletonImplicit_local_static_guard_CombatBehaviorContextThrow;                               // local static guard
extern "C" CombatStaticBlackboardMemberArray BSTSingletonImplicit_instance_CombatBehaviorContextThrow; // the singleton instance

// src: PDB 1.10.155 BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<CombatBehaviorContextThrow,CombatBehaviorContextBase> > >::QInstance
extern "C" CombatStaticBlackboardMemberArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow()
{
    long state = BSTSingletonImplicit_initBarrier_CombatBehaviorContextThrow;
    if (state != 2)
    {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_initBarrier_CombatBehaviorContextThrow, 1, 0);
        if (state == 1)
        {
            unsigned int spin = 0;
            do
            {
                Sleep(spin < 10000 ? (++spin, 0u) : 1u);
                state = BSTSingletonImplicit_initBarrier_CombatBehaviorContextThrow;
            } while (state == 1);
        }
    }

    int guard = BSTSingletonImplicit_local_static_guard_CombatBehaviorContextThrow;
    if ((guard & 1) == 0)
    {
        BSTSingletonImplicit_local_static_guard_CombatBehaviorContextThrow = guard | 1;
        BSTArrayHeapAllocator_ctor(&BSTSingletonImplicit_instance_CombatBehaviorContextThrow.memberArrayAllocator);
        BSTArrayBase_ctor(&BSTSingletonImplicit_instance_CombatBehaviorContextThrow.memberArrayBase);
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorContextThrow);
    }

    CombatStaticBlackboardMemberArray* instance = &BSTSingletonImplicit_instance_CombatBehaviorContextThrow;
    if (state == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_CombatBehaviorContextThrow = 2;
    }
    return instance;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow

// @f4 0x14089c370  game/ai/combat/CombatBehaviorTreeNode.inl:357
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextThrow_SaveGame {
extern "C" void CombatStaticBlackboard_SaveGame_CombatBehaviorContextThrow(void* self, void* arg);
extern "C" void CombatObjectT_Save_CombatObject(void* self, void* arg);
extern "C" void BGSObjectInstance_SaveGame_BGSSaveFormBuffer(void* self, void* arg);
extern "C" void BGSEquipIndex_SaveGame(void* self, void* arg);
extern "C" void AITimeStamp_SaveGame(void* self, void* arg);

struct Cls {
    void* base;
    uint8_t unk08[0x118];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextThrow_SaveGame(Cls* self, Cls* apThread, void* apSaveGameBuffer)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(apThread->base) + apThread->offset120;
    CombatStaticBlackboard_SaveGame_CombatBehaviorContextThrow(base, apSaveGameBuffer);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(base));
    BGSObjectInstance_SaveGame_BGSSaveFormBuffer(base + 8, apSaveGameBuffer);
    BGSEquipIndex_SaveGame(base + 0x18, apSaveGameBuffer);
    AITimeStamp_SaveGame(base + 0x1c, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextThrow_SaveGame

// @f4 0x14089c3d0  game/ai/combat/CombatBehaviorTreeNode.inl:59
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorThrow_SaveGame()
{
}

// @f4 0x14089c3e0  game/ai/combat/CombatBlackboard.inl:623
namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextThrow {
struct BGSSaveGameBuffer {
    uint8_t field_00[0x14];
    uint32_t iBufferPosition;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, BGSSaveGameBuffer* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(BGSSaveGameBuffer* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(BGSSaveGameBuffer* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(BGSSaveGameBuffer* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame_CombatBehaviorContextThrow(Owner* owner, BGSSaveGameBuffer* apSaveGameBuffer)
{
    EntryList* list = BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow(owner);
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        BGSSaveGameBuffer_SaveString(apSaveGameBuffer, BSFixedString_QString(&entry->field_08), 0);
        uint32_t mark = BGSSaveGameBuffer_StartVariableSizedValue(apSaveGameBuffer);
        uint32_t start = apSaveGameBuffer->iBufferPosition;
        entry->vtable->write(entry, apSaveGameBuffer, entry->offset + reinterpret_cast<uintptr_t>(owner));
        BGSSaveGameBuffer_SaveVariableSizedValue_2(apSaveGameBuffer, apSaveGameBuffer->iBufferPosition - start, mark);
    }
}
}   // namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextThrow

// @f4 0x14089c4b0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorThrow_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorThrow_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorThrow_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorThrow_Update(BehaviorThread* apThread)
{
    CombatBehaviorThrow_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorThrow_Update

// @f4 0x14089c4c0  game/ai/combat/CombatBehaviorTreeNode.inl:271
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CreateContextNode_Throw_SyncThreadSlot() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }

// @f4 0x14089c4f0  game/ai/combat/CombatBehaviorTreeNode.inl:231
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextThrow {

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextThrow(const CombatBehaviorTreeNode* record) const;
};

bool StateIsOneFilter::CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextThrow(const CombatBehaviorTreeNode* apNode) const
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextThrow

// @f4 0x14089c500  game/ai/combat/CombatBehaviorTreeNode.inl:319
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextThrow_Validate {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct CombatBehaviorTreeNode {
    char unk00[0x20];
    uint32_t uiChildCount;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool CombatBehaviorTreeCreateContextNode_CombatBehaviorContextThrow_Validate(const CombatBehaviorTreeNode* record) const;
};

bool StateIsOneFilter::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextThrow_Validate(const CombatBehaviorTreeNode* apNode) const
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextThrow_Validate

// @f4 0x14089c510  game/ai/combat/CombatBehaviorTreeNode.h:89
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorThrow_Validate(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}

// @f4 0x142a71a70  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedThrow {

struct HandleEntry
{
    HandleTarget* target;
    uint32_t generation;
    uint32_t state;
};

enum { kHandleCount = 0x200000 };
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[kHandleCount];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedThrow();
void atexit_atonexit(void (*cleanup)());

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedThrow()
{
    int remaining = kHandleCount - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject;
    do
    {
        --remaining;
        entry->target = 0;
        ++entry;
    } while (remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedThrow);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedThrow

// @f4 0x142a71aa0  bsmain/bspointerhandlemanager.h:614
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorRangedThrow()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a71ab0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedThrow {
__int64 __fastcall atexit_atonexit(__int64);
__int64 __fastcall atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedThrow(void);

__int64 __fastcall init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedThrow()
{
  return atexit_atonexit((__int64)atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedThrow);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedThrow

// @f4 0x142a71ac0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedThrow {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedThrow();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedThrow()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedThrow);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedThrow

// @f4 0x142a71ad0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedThrow {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedThrow();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedThrow()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedThrow);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedThrow

// @f4 0x142a71ae0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatBehaviorRangedThrow {
extern float DEG_1_CombatBehaviorRangedThrow;
extern float real_41700000;
extern float DEG_15_CombatBehaviorRangedThrow;

void init_DEG_15_CombatBehaviorRangedThrow()
{
	DEG_15_CombatBehaviorRangedThrow = real_41700000 * DEG_1_CombatBehaviorRangedThrow;
}
}   // namespace ns_init_DEG_15_CombatBehaviorRangedThrow

// @f4 0x142a71b00  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatBehaviorRangedThrow {
extern float DEG_TO_RAD_CombatBehaviorRangedThrow;
extern float DEG_1_CombatBehaviorRangedThrow;

void init_DEG_1_CombatBehaviorRangedThrow()
{
    DEG_1_CombatBehaviorRangedThrow = DEG_TO_RAD_CombatBehaviorRangedThrow;
}
}   // namespace ns_init_DEG_1_CombatBehaviorRangedThrow

// @f4 0x142a71b20  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatBehaviorRangedThrow[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorRangedThrow()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorRangedThrow, 0);
}

// @f4 0x142a71b30  game/ai/combat/CombatBehaviorRangedThrow.cpp:59
namespace ns_init_ThrowTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeThrow {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeThrow ThrowTree;
// vtable of CombatBehaviorTreeThrow (src: RTTI)
extern const void* const CombatBehaviorTreeThrow_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_ThrowTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "Throw": dynamic initializer of the global CombatBehaviorTreeThrow
void InitCombatBehaviorTreeThrow()
{
    CombatBehaviorTree_ctor(&ThrowTree, "Throw");
    ThrowTree.vtable = CombatBehaviorTreeThrow_vftable;
    atexit_atonexit(atexit_ThrowTree);
}
}   // namespace ns_init_ThrowTree

// @f4 0x142a71b70  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorRangedThrow {
extern float fHk2BSScaleSC_CombatBehaviorRangedThrow;
extern float fBS2HkScaleSC_CombatBehaviorRangedThrow;

// Cache the reciprocal of the current scale.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorRangedThrow()
{
    fBS2HkScaleSC_CombatBehaviorRangedThrow = 1.0f / fHk2BSScaleSC_CombatBehaviorRangedThrow;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorRangedThrow

// @f4 0x142a71b90  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorRangedThrow {
extern float DEG_15_CombatBehaviorRangedThrow;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorRangedThrow;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorRangedThrow()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorRangedThrow = DEG_15_CombatBehaviorRangedThrow;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorRangedThrow

// @f4 0x142a71bb0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorRangedThrow {
extern float DEG_1_CombatBehaviorRangedThrow;
extern float fSmallAngleS_CombatBehaviorRangedThrow;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorRangedThrow()
{
    fSmallAngleS_CombatBehaviorRangedThrow = DEG_1_CombatBehaviorRangedThrow;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorRangedThrow

// @f4 0x142a71bd0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorRangedThrow {
extern float DEG_1_CombatBehaviorRangedThrow;
extern float fSmallAngleSpeedS_CombatBehaviorRangedThrow;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorRangedThrow()
{
    fSmallAngleSpeedS_CombatBehaviorRangedThrow = DEG_1_CombatBehaviorRangedThrow;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorRangedThrow

// @f4 0x142a71bf0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorRangedThrow {
extern float fBS2HkScaleSC_CombatBehaviorRangedThrow;
extern float vBS2HkScaleSC_CombatBehaviorRangedThrow;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorRangedThrow;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorRangedThrow;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorRangedThrow()
{
	vBS2HkScaleSC_CombatBehaviorRangedThrow = fBS2HkScaleSC_CombatBehaviorRangedThrow;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorRangedThrow = fBS2HkScaleSC_CombatBehaviorRangedThrow;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorRangedThrow = fBS2HkScaleSC_CombatBehaviorRangedThrow;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorRangedThrow

// @f4 0x142a71c20  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorRangedThrow {
extern float fHk2BSScaleSC_CombatBehaviorRangedThrow;
extern float vHk2BSScaleSC_CombatBehaviorRangedThrow;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorRangedThrow;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorRangedThrow;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorRangedThrow()
{
	vHk2BSScaleSC_CombatBehaviorRangedThrow = fHk2BSScaleSC_CombatBehaviorRangedThrow;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorRangedThrow = fHk2BSScaleSC_CombatBehaviorRangedThrow;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorRangedThrow = fHk2BSScaleSC_CombatBehaviorRangedThrow;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorRangedThrow

// @f4 0x142bc5590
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

// @f4 0x142bc55f0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedThrow()
{
}

// @f4 0x142bc5600
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedThrow {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedThrow()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedThrow

// @f4 0x142bc5610
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedThrow {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedThrow()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedThrow

// @f4 0x142bc5620
namespace ns_atexit_ThrowTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ThrowTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_ThrowTree() { CombatBehaviorTree_dtor(&ThrowTree); }
}   // namespace ns_atexit_ThrowTree

// @f4 0x142bc5630
namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorContextThrow {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSTSingletonImplicit_instance_CombatBehaviorContextThrow;
void BSTArray_DestructItems_CombatStaticBlackboardMemberBase(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextThrow()
{
    if (BSTSingletonImplicit_instance_CombatBehaviorContextThrow.heap.data) {
        BSTArray_DestructItems_CombatStaticBlackboardMemberBase(&BSTSingletonImplicit_instance_CombatBehaviorContextThrow, 0, BSTSingletonImplicit_instance_CombatBehaviorContextThrow.base.size);
        BSTSingletonImplicit_instance_CombatBehaviorContextThrow.heap.Deallocate();
        BSTSingletonImplicit_instance_CombatBehaviorContextThrow.base.size = 0;
    }
    BSTArrayBase_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextThrow.base);
    BSTArrayHeapAllocator_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextThrow.heap);
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorContextThrow

// @f4 0x142bc5690
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextThrow {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextThrow;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextThrow() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextThrow); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextThrow

// @f4 0x142bc56a0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorThrow {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorThrow_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorThrow() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorThrow_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorThrow
