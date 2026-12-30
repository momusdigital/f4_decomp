// Functions of game/ai/combat/CombatBehaviorActionTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stddef.h>
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <windows.h>
#include <emmintrin.h>
#include "shared/BSFixedString_dtor_.h"
#include "shared/BehaviorFrame.h"
#include "shared/BehaviorFrames.h"
#include "shared/BehaviorThread.h"
#include "shared/Blob.h"
#include "shared/ChildLink.h"
#include "shared/CombatBehaviorExpression.h"
#include "shared/CombatBehaviorStack.h"
#include "shared/DispatchObject.h"
#include "shared/FixedString.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OpNot.h"
#include "shared/CombatBehaviorContextBase.h"
#include "shared/CombatBehaviorStaticBlackboardBase.h"
#include "BSTSingletonImplicit.h"
#include "NiPointer.h"
#include "fields/CombatBehaviorThread.h"
#include "fields/CombatBehaviorTreeNode.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatBehaviorContextFlee.h"
#include "types/CombatBehaviorEquipContext.h"
#include "types/CombatBehaviorSpawnParallel.h"
#include "types/CombatBehaviorTreeCreateContextNodeBase.h"

// @f4 0x1410d9590  bsmain/BSModelDB.h:365
namespace ns_CombatBehaviorActionTree_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* CombatBehaviorActionTree_lambda_3763db3e_ctor(PairB220* self, void* _ArHandle, void* _Pres)
{
    self->first = _ArHandle;
    self->second = _Pres;
    return self;
}
}   // namespace ns_CombatBehaviorActionTree_lambda_3763db3e_ctor

// @f4 0x1410d95b0  bsmain/BSModelDB.h:365
namespace ns_CombatBehaviorActionTree_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool CombatBehaviorActionTree_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::CombatBehaviorActionTree_lambda_3763db3e_operator_call(void **arEntry)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*arEntry == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = arEntry;

    return *this->slot == 0;
}
}   // namespace ns_CombatBehaviorActionTree_lambda_3763db3e_operator_call

// @f4 0x1410d95f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorActionTree_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* CombatBehaviorActionTree_lambda_3917b636_ctor(unsigned int* self, const unsigned int* _AeNewPriority)
{
    *self = *_AeNewPriority;
    return self;
}
}   // namespace ns_CombatBehaviorActionTree_lambda_3917b636_ctor

// @f4 0x1410d9600  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorActionTree_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorActionTree_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorActionTree_lambda_3917b636_operator_call

// @f4 0x1410d9650  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorActionTree_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorActionTree_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorActionTree_lambda_4b841932_operator_call

// @f4 0x1410d96a0  game/ai/combat/CombatBehaviorActionTree.cpp:31
namespace ns_CombatBehaviorTreeAction_Initialize {
struct BehaviorHeap {
  void MemoryManager_UpdateInitState(unsigned *);
  void *MemoryManager_Allocate(size_t, unsigned, bool);
  void *allocate(size_t bytes);
};
extern unsigned MemoryManager_Instance_uiinitFence;
extern BehaviorHeap MemoryManager_Instance_cbuffer;
inline void *BehaviorHeap::allocate(size_t bytes) {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
  return MemoryManager_Allocate(bytes, 0, false);
}
struct BehaviorNodeMethods;
extern BehaviorNodeMethods CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorThread, CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorSpawnParallel, CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorAcquireResource,
    CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_vftable;
struct BehaviorThread;
struct CombatInventory;
unsigned CombatBehaviorThread_GetChildIndex(const BehaviorThread *);
unsigned CombatInventory_GetEquipSlotCount(const CombatInventory *);
struct ResourceName {
  const char *name;
  void BSFixedString_ctor_2(const ResourceName *);
};
extern ResourceName CombatActionResource;
struct BehaviorNode {
  static void *operator new(size_t n) throw() {
    return MemoryManager_Instance_cbuffer.allocate(n);
  }
  BehaviorNodeMethods *methods;
  char nodeState[0x20];
  void CombatBehaviorTreeNode_ctor();
};
struct EquipContextNode : BehaviorNode {
  EquipContextNode() throw();
  unsigned (*slot)(const BehaviorThread *);
};
struct SpawnParallelNode : BehaviorNode {
  SpawnParallelNode() throw();
  unsigned (*equipment)(const CombatInventory *);
  unsigned flags;
};
struct ResourceNode : BehaviorNode {
  ResourceNode() throw();
  ResourceName resource;
  unsigned priority;
};
struct RepeatNode : BehaviorNode {
  RepeatNode() throw();
};
inline EquipContextNode::EquipContextNode() throw() {
  CombatBehaviorTreeNode_ctor();
  methods = &CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorThread;
  slot = CombatBehaviorThread_GetChildIndex;
}
inline SpawnParallelNode::SpawnParallelNode() throw() {
  CombatBehaviorTreeNode_ctor();
  methods = &CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorSpawnParallel;
  equipment = CombatInventory_GetEquipSlotCount;
  flags = 1;
}
inline ResourceNode::ResourceNode() throw() {
  CombatBehaviorTreeNode_ctor();
  methods = &CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorAcquireResource;
  resource.BSFixedString_ctor_2(&CombatActionResource);
  priority = 2;
}
inline RepeatNode::RepeatNode() throw() {
  CombatBehaviorTreeNode_ctor();
  methods = &CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_vftable;
}
struct NodeBuilder {
  BehaviorNode **children;
  unsigned capacity, allocatorState, count, iteration;
  NodeBuilder *CombatBehaviorTree_AddNode(const char *, BehaviorNode *);
  NodeBuilder *CombatBehaviorTree_TreeBuilder_operator_index(NodeBuilder *);
  BehaviorNode *CombatBehaviorTree_TreeBuilder_GetNode();
  void BSTArrayHeapAllocator_Deallocate();
  void BSTArrayHeapAllocator_dtor();
  void clear();
};
void BSTArrayBase_dtor(unsigned *);
inline void NodeBuilder::clear() {
  if (children) {
    BSTArrayHeapAllocator_Deallocate();
    count = 0;
  }
  BSTArrayBase_dtor(&count);
  BSTArrayHeapAllocator_dtor();
}
BehaviorNode *CombatBehaviorTree_CreateLink(const char *);
struct CombatBehaviorTreeAction {
  void CombatBehaviorTree_CreateTree(BehaviorNode *);
};
void CombatBehaviorTreeAction_Initialize(CombatBehaviorTreeAction *tree) {
  EquipContextNode *context = new EquipContextNode;
  SpawnParallelNode *parallel = new SpawnParallelNode;
  ResourceNode *resource = new ResourceNode;
  RepeatNode *repeat = new RepeatNode;
  NodeBuilder linkBuilder, contextBuilder, parallelBuilder, resourceBuilder,
      repeatBuilder;
  NodeBuilder *link = linkBuilder.CombatBehaviorTree_AddNode(
      "Equipment Slot Action Link", CombatBehaviorTree_CreateLink("ActionEquipmentSelector"));
  NodeBuilder *slot =
      contextBuilder.CombatBehaviorTree_AddNode("Equipment Slot Context", context)
          ->CombatBehaviorTree_TreeBuilder_operator_index(link);
  NodeBuilder *spawn =
      parallelBuilder.CombatBehaviorTree_AddNode("Use Equipment Parallel", parallel)
          ->CombatBehaviorTree_TreeBuilder_operator_index(slot);
  NodeBuilder *acquire =
      resourceBuilder.CombatBehaviorTree_AddNode("Acquire Action Resource", resource)
          ->CombatBehaviorTree_TreeBuilder_operator_index(spawn);
  tree->CombatBehaviorTree_CreateTree(repeatBuilder.CombatBehaviorTree_AddNode("Action Repeat", repeat)
                          ->CombatBehaviorTree_TreeBuilder_operator_index(acquire)
                          ->CombatBehaviorTree_TreeBuilder_GetNode());
  repeatBuilder.clear();
  resourceBuilder.clear();
  parallelBuilder.clear();
  contextBuilder.clear();
  linkBuilder.clear();
}
}   // namespace ns_CombatBehaviorTreeAction_Initialize

// @f4 0x1410d99e0  game/ai/combat/CombatBehaviorActionTree.cpp:53
struct InstanceData {
    virtual void Destroy(int flags);
    volatile long refCount;
};

struct TESObjectWEAP {
    char pad[0x1a];
    unsigned char cFormType;
};

struct BGSObjectInstance {
    TESObjectWEAP* pObject;
    InstanceData* spInstanceData;
};

struct CleanupFlags {
    volatile int value;
};

void BGSObjectInstance_ctor_TESForm(BGSObjectInstance* out, int node, int ref);
void BGSObjectInstance_ctor(BGSObjectInstance* out, const BGSObjectInstance* source);
int TESObjectWEAP_GetCombatWeaponType(TESObjectWEAP* node, InstanceData* ref);

static inline void Release(InstanceData* ref)
{
    if (ref && _InterlockedDecrement(&ref->refCount) == 0)
        ref->Destroy(1);
}

int GetWeaponType(char* owner)
{
    BGSObjectInstance result;
    BGSObjectInstance empty;
    BGSObjectInstance copy;
    BGSObjectInstance found;
    BGSObjectInstance current;
    CleanupFlags cleanup;
    const BGSObjectInstance* source = (const BGSObjectInstance*)(owner + 0x10);
    cleanup.value = 0;
    BGSObjectInstance_ctor(&current, source);
    const BGSObjectInstance* chosen;
    unsigned int live;
    if (current.pObject->cFormType == 43) {
        live = 3;
        BGSObjectInstance_ctor(&found, source);
        BGSObjectInstance_ctor(&copy, &found);
        chosen = &copy;
    } else {
        live = 4;
        BGSObjectInstance_ctor_TESForm(&empty, 0, 0);
        chosen = &empty;
    }
    BGSObjectInstance_ctor(&result, chosen);
    if (live & 4) {
        live &= ~4u;
        Release(empty.spInstanceData);
    }
    if (live & 2) {
        live &= ~2u;
        Release(copy.spInstanceData);
    }
    if (live & 1)
        Release(found.spInstanceData);
    Release(current.spInstanceData);
    int status = result.pObject ? TESObjectWEAP_GetCombatWeaponType(result.pObject, result.spInstanceData) : 7;
    Release(result.spInstanceData);
    return status;
}

// @f4 0x1410db8a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorActionTree_lambda_cec7658a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorActionTree_lambda_cec7658a_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorActionTree_lambda_cec7658a_operator_call

// @f4 0x1410db920  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorActionTree_lambda_1437afe8_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorActionTree_lambda_1437afe8_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorActionTree_lambda_1437afe8_operator_call

// @f4 0x1410db9b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorActionTree_lambda_13541926_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatBehaviorActionTree_lambda_13541926_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorActionTree_lambda_13541926_operator_call

// @f4 0x1410db9d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorActionTree_lambda_13541926_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatBehaviorActionTree_lambda_13541926_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorActionTree_lambda_13541926_helper_func_cdecl

// @f4 0x1410dba20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorActionTree_lambda_4f539579_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorActionTree_lambda_4f539579_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorActionTree_lambda_4f539579_operator_call

// @f4 0x1410dba70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorActionTree_lambda_4f539579_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorActionTree_lambda_4f539579_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorActionTree_lambda_4f539579_helper_func_cdecl

// @f4 0x1410dbad0  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_COMBAT_WEAPON_TYPE {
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
enum COMBAT_WEAPON_TYPE { kCOMBAT_WEAPON_TYPE };
class CombatInventoryItem;
template<class T> class NiPointer {
public:
    T* pObject;
    operator T*() const { return pObject; }
};
class CombatBehaviorEquipContext {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class U> operator U() const;
};
template<class F, class E> class CombatBehaviorFunc1 {
public:
    F Function;
    E Arg1;
    template<class U> operator U() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x1410dbad0
template<> template<>
CombatBehaviorExpression<CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(const CombatInventoryItem*), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const> > > >::operator unsigned int() const {
    return Expression.Function((CurrentBehaviorContext<CombatBehaviorEquipContext>()->*Expression.Arg1.Expression.Function)());
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_COMBAT_WEAPON_TYPE

// @f4 0x1410dbbb0  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_uint {
extern "C" {
    void* CombatBehaviorController_GetCurrentCombatInventory();
}

void CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_uint(void* self) {
    void* target_func = CombatBehaviorController_GetCurrentCombatInventory();
    void* vtable_entry = *(void**)self;

    typedef void (*FuncType)(void*);
    FuncType func = (FuncType)(*(void**)self);
    func(target_func);
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_uint

// @f4 0x1410dbbd0  game/ai/combat/CombatBehaviorExpression.h:63
namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorActionTree {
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
class CombatBehaviorEquipContext {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class E, class Op> class CombatBehaviorUnaryExpression {
public:
    E Operand;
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
// src: PC_PDB_2019 0x1410dbbd0
template<> template<>
CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot > >::operator unsigned int() const {
    return !(CurrentBehaviorContext<CombatBehaviorEquipContext>()->*Expression.Operand.Function)();
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorActionTree

// @f4 0x1410dbc30  game/ai/combat/CombatBehaviorExpression.h:99
namespace ns_CombatBehaviorFunc1_operator_cast_unsigned_int_unsigned_int_COMBAT_WEAPON_TYPE {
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
enum COMBAT_WEAPON_TYPE { kCOMBAT_WEAPON_TYPE };
class CombatInventoryItem;
template<class T> class NiPointer {
public:
    T* pObject;
    operator T*() const { return pObject; }
};
class CombatBehaviorEquipContext {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class U> operator U() const;
};
template<class F, class E> class CombatBehaviorFunc1 {
public:
    F Function;
    E Arg1;
    template<class U> operator U() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x1410dbc30
template<> template<>
CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(const CombatInventoryItem*), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const> > >::operator unsigned int() const {
    return Function((CurrentBehaviorContext<CombatBehaviorEquipContext>()->*Arg1.Expression.Function)());
}
}   // namespace ns_CombatBehaviorFunc1_operator_cast_unsigned_int_unsigned_int_COMBAT_WEAPON_TYPE

// @f4 0x1410dbc90  game/ai/combat/CombatBehaviorExpression.h:144
namespace ns_CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_CombatBehaviorEquipContext {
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
class CombatBehaviorEquipContext {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x1410dbc90
template<> template<>
CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>::operator unsigned int() const {
    return (CurrentBehaviorContext<CombatBehaviorEquipContext>()->*Function)();
}
}   // namespace ns_CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_CombatBehaviorEquipContext

// @f4 0x1410dbd70  game/ai/combat/CombatBehaviorExpression.h:144
namespace ns_CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_CombatInventory {
extern "C" {
    void* CombatBehaviorController_GetCurrentCombatInventory();
}

void CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_CombatInventory(void* self) {
    void* target_func = CombatBehaviorController_GetCurrentCombatInventory();
    void* vtable_entry = *(void**)self;

    typedef void (*FuncType)(void*);
    FuncType func = (FuncType)(*(void**)self);
    func(target_func);
}
}   // namespace ns_CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_CombatInventory

// @f4 0x1410dbd90  game/ai/combat/CombatBehaviorExpression.h:50
namespace ns_CombatBehaviorUnaryExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorEquipContext {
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
class CombatBehaviorEquipContext {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class E, class Op> class CombatBehaviorUnaryExpression {
public:
    E Operand;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
// src: PC_PDB_2019 0x1410dbd90
template<> template<>
CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot >::operator unsigned int() const {
    return !(CurrentBehaviorContext<CombatBehaviorEquipContext>()->*Operand.Function)();
}
}   // namespace ns_CombatBehaviorUnaryExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorEquipContext

// @f4 0x1410dbfe0  game/ai/combat/CombatBehaviorTree.h:72
namespace ns_CombatBehaviorTree_AddValueNode_COMBAT_WEAPON_TYPE_NiPointer {
void CombatBehaviorTree_AddValueNodeT_COMBAT_WEAPON_TYPE(void* apThis);

void* CombatBehaviorTree_AddValueNode_COMBAT_WEAPON_TYPE_NiPointer(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_COMBAT_WEAPON_TYPE(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorTree_AddValueNode_COMBAT_WEAPON_TYPE_NiPointer

// @f4 0x1410dc000  game/ai/combat/CombatBehaviorTree.h:72
namespace ns_CombatBehaviorTree_AddValueNode_TYPE {
void CombatBehaviorTree_AddValueNodeT_TYPE(void* apThis);

void* CombatBehaviorTree_AddValueNode_TYPE(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_TYPE(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorTree_AddValueNode_TYPE

// @f4 0x1410dc020  game/ai/combat/CombatBehaviorTree.h:72
namespace ns_CombatBehaviorTree_AddValueNode_CombatBehaviorUnaryExpression_CombatBehaviorEquipContext {
void CombatBehaviorTree_AddValueNodeT_CombatBehaviorUnaryExpression_CombatBehaviorEquipContext(void* apThis);

void* CombatBehaviorTree_AddValueNode_CombatBehaviorUnaryExpression_CombatBehaviorEquipContext(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_CombatBehaviorUnaryExpression_CombatBehaviorEquipContext(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorTree_AddValueNode_CombatBehaviorUnaryExpression_CombatBehaviorEquipContext

// @f4 0x1410dc040  game/ai/combat/CombatBehaviorTree.h:72
void CombatBehaviorTree_AddValueNodeT_unsigned_int_COMBAT_WEAPON_TYPE(void* apThis);

void* CombatBehaviorTree_AddValueNode_COMBAT_WEAPON_TYPE(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_unsigned_int_COMBAT_WEAPON_TYPE(apThis);
	return apThis;
}

// @f4 0x1410dc060  game/ai/combat/CombatBehaviorTree.h:72
namespace ns_CombatBehaviorTree_AddValueNode_CombatInventoryItem_TYPE {
struct BehaviorTreeValueBinding;
struct CombatInventoryItem;

void CombatBehaviorTree_AddValueNodeT_unsigned_int_CombatInventoryItem_TYPE(BehaviorTreeValueBinding* binding, const char* name,
                   const uint32_t* itemCategory, CombatInventoryItem* item);

BehaviorTreeValueBinding* CombatBehaviorTree_AddValueNode_CombatInventoryItem_TYPE(BehaviorTreeValueBinding* binding, const char* apName,
                                       const uint32_t* arValue, CombatInventoryItem* apNode)
{
    CombatBehaviorTree_AddValueNodeT_unsigned_int_CombatInventoryItem_TYPE(binding, apName, arValue, apNode);
    return binding;
}
}   // namespace ns_CombatBehaviorTree_AddValueNode_CombatInventoryItem_TYPE

// @f4 0x1410dc180  game/ai/combat/CombatBehaviorTree.inl:86
namespace ns_CombatBehaviorTree_AddValueNodeT_TYPE {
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
extern char CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorEquipContext_TYPE;

void MemoryManager_UpdateInitState(Allocator* allocator, int* guard);
void* MemoryManager_Allocate(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void CombatBehaviorTreeNode_ctor(Node* node);
FixedString* BSFixedString_ctor_char(FixedString* string, const char* text);
void BSFixedString_operator_assign_2(FixedString* target, FixedString* source);
void BSFixedString_dtor(FixedString* string);
int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
void CombatBehaviorTree_AddNode(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* CombatBehaviorTree_AddValueNodeT_TYPE(void* result, const char* apName, void** arValue, Owner* apNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Node* memory = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x38, 0, false));
    Node* node;
    if (memory) {
        CombatBehaviorTreeNode_ctor(memory);
        memory->vtable = &CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorEquipContext_TYPE;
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
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_TYPE

// @f4 0x1410dc270  game/ai/combat/CombatBehaviorTree.inl:86
namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorUnaryExpression_CombatBehaviorEquipContext {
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
extern char CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorUnaryExpression_CombatBehaviorEquipContext;

void MemoryManager_UpdateInitState(Allocator* allocator, int* guard);
void* MemoryManager_Allocate(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void CombatBehaviorTreeNode_ctor(Node* node);
FixedString* BSFixedString_ctor_char(FixedString* string, const char* text);
void BSFixedString_operator_assign_2(FixedString* target, FixedString* source);
void BSFixedString_dtor(FixedString* string);
int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
void CombatBehaviorTree_AddNode(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* CombatBehaviorTree_AddValueNodeT_CombatBehaviorUnaryExpression_CombatBehaviorEquipContext(void* result, const char* apName, void** arValue, Owner* apNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Node* memory = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x38, 0, false));
    Node* node;
    if (memory) {
        CombatBehaviorTreeNode_ctor(memory);
        memory->vtable = &CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorUnaryExpression_CombatBehaviorEquipContext;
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
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorUnaryExpression_CombatBehaviorEquipContext

// @f4 0x1410dc450  game/ai/combat/CombatBehaviorTree.inl:86
namespace ns_CombatBehaviorTree_AddValueNodeT_unsigned_int_CombatInventoryItem_TYPE {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

extern const char str_ValueNode_s[];     // "ValueNode - %s"

BSFixedString_dtor_* BSFixedString_ctor_char(BSFixedString_dtor_* self, const char* string) throw();

// A stored BSFixedString; its assignment is BSFixedString_operator_assign_2.
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString_dtor_& other) throw();

    const char* pData;
};

// Stand-in for CombatBehaviorTreeCreateContextNodeBase (src: RTTI); its default constructor is CombatBehaviorTreeNode_ctor.
class CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor
{
public:
    CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor() throw();
    virtual ~CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* memory);

    char pad08[0x28 - 0x8];
};

struct CombatInventoryItem
{
    enum TYPE
    {
    };
};

struct CombatBehaviorTreeNode
{
    void* pad00;
    BSFixedString Name;      // 0x08
};

// src: RTTI (vtable ??_7?$CombatBehaviorTreeValueNodeT@IW4TYPE@CombatInventoryItem@@@@6B@)
template <class T, class Value>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor
{
public:
    CombatBehaviorTreeValueNodeT(CombatBehaviorTreeNode* context, const Value& value) throw() : context(context), value(value) {}
    virtual ~CombatBehaviorTreeValueNodeT();

    CombatBehaviorTreeNode* context;    // 0x28
    Value value;                        // 0x30
};

// The registration entry for a named node; its constructor is CombatBehaviorTree_AddNode.
class NodeEntry_CombatBehaviorTree_AddNode
{
public:
    NodeEntry_CombatBehaviorTree_AddNode(const char* name, CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor* node);

    void* data[2];
};

// Creates a value node for the inventory item type, names the context, and returns its "ValueNode - <name>" entry.
NodeEntry_CombatBehaviorTree_AddNode CombatBehaviorTree_AddValueNodeT_unsigned_int_CombatInventoryItem_TYPE(const char* apName, const CombatInventoryItem::TYPE* arValue, CombatBehaviorTreeNode* apNode)
{
    CombatBehaviorTreeCreateContextNodeBase_CombatBehaviorTreeNode_ctor* node =
        new CombatBehaviorTreeValueNodeT<uint32_t, CombatInventoryItem::TYPE>(apNode, *arValue);
    {
        BSFixedString_dtor_ temporary;
        apNode->Name = *BSFixedString_ctor_char(&temporary, apName);
    }
    char pname[0x104];
    FormatTextBuffer(pname, sizeof(pname), str_ValueNode_s, apName);
    return NodeEntry_CombatBehaviorTree_AddNode(pname, node);
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_unsigned_int_CombatInventoryItem_TYPE

// @f4 0x1410dc540  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_ValueChildSelector {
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
Cursor* CombatBehaviorStack_Allocate_ValueChildSelector(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_ValueChildSelector

// @f4 0x1410dc5e0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorEquipContext {
uint64_t BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext();
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatStaticBlackboard_ctor_CombatBehaviorEquipContext(uint64_t);

uint64_t CombatBehaviorStack_Allocate_CombatBehaviorEquipContext(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x18);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (((((value2 + 3) & 0xfffffffcu) + 0x18) & 0xfffffffcu) + value3));
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (((((value2 + 3) & 0xfffffffcu) + 0x18) & 0xfffffffcu) + value3);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value5;
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value5) + value9) == 0) {
        return arg2;
    }
    CombatStaticBlackboard_ctor_CombatBehaviorEquipContext((static_cast<uint64_t>(value5) + value9));
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value5) + value9) + 0x8) = 0;
    return arg2;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorEquipContext

// @f4 0x1410dc650  game/ai/combat/CombatBehaviorStack.inl:86
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorThread {
struct SingletonArray {
    unsigned char pad[0x18];
    uint32_t elementSize;
};

struct Buffer {
    char* data;             // +0x00
    unsigned char pad[4];
    uint32_t used;          // +0x0c
};

struct BufferSlot {
    Buffer* buffer;
    uint32_t offset;
};

struct Context;
extern __declspec(thread) Context* CombatBehaviorController_pCurrentThread;

SingletonArray* BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext();
void CombatBehaviorStack_CheckBuffer(Buffer* buffer, uint32_t size);
void CombatBehaviorEquipContext_ctor_uint(void* element, uint32_t size);

BufferSlot* CombatBehaviorStack_Allocate_CombatBehaviorThread(Buffer* buffer, BufferSlot* slot, uint32_t (**arData1)(Context*))
{
    uint32_t size = ((BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext()->elementSize + 3) & ~3u) + 0x18;
    size = (size & ~3u) + buffer->used;
    CombatBehaviorStack_CheckBuffer(buffer, size);
    uint32_t offset = buffer->used;
    buffer->used = size;
    slot->buffer = buffer;
    slot->offset = offset;
    char* element = buffer->data + offset;
    if (element) {
        Context* ctx = CombatBehaviorController_pCurrentThread;
        uint32_t n = (*arData1)(ctx);
        CombatBehaviorEquipContext_ctor_uint(element, n);
    }
    return slot;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorThread

// @f4 0x1410dc6f0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorEquipObject {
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
Cursor* CombatBehaviorStack_Allocate_CombatBehaviorEquipObject(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorEquipObject

// @f4 0x1410dc740  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorEquipRangedWeapon {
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
Cursor* CombatBehaviorStack_Allocate_CombatBehaviorEquipRangedWeapon(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorEquipRangedWeapon

// @f4 0x1410dc790  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorEquipSpell {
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
Cursor* CombatBehaviorStack_Allocate_CombatBehaviorEquipSpell(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorEquipSpell

// @f4 0x1410dc7e0  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorPause {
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
Cursor* CombatBehaviorStack_Allocate_CombatBehaviorPause(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorPause

// @f4 0x1410dc830  game/ai/combat/CombatBehaviorStack.inl:74
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSpawnParallel {
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t BSTArrayHeapAllocator_ctor(uint64_t);
uint64_t BSTArrayBase_ctor(uint64_t);

uint64_t CombatBehaviorStack_Allocate_CombatBehaviorSpawnParallel(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (value1 + 0x28));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 0x28);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    BSTArrayHeapAllocator_ctor((static_cast<uint64_t>(value3) + value7));
    BSTArrayBase_ctor((static_cast<uint64_t>(value3) + value7) + 0x10);
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x18) = 0;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value3) + value7) + 0x20) = 2;
    return arg2;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSpawnParallel

// @f4 0x1410dc8a0  game/ai/combat/CombatBehaviorStack.inl:99
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSpawnParallel_CombatInventory {
struct Array
{
    void* data;
    uint32_t capacity;
    uint32_t size;
};

struct Element
{
    Array firstArray;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;

    void Init(uint32_t value, uint32_t callbackResult);
};

struct U32 { uint32_t v; };

typedef uint32_t (*CallbackFunc)(void*);

struct CombatBehaviorStack;

struct Result
{
    CombatBehaviorStack* builder;
    uint32_t used;
    Result(CombatBehaviorStack* b, uint32_t u) : builder(b), used(u) {}
};

struct CombatBehaviorStack
{
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    Result CombatBehaviorStack_Allocate_CombatBehaviorSpawnParallel_CombatInventory(CallbackFunc* callback, uint32_t* value);
};

extern "C" void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* builder, uint32_t count);
extern "C" void* CombatBehaviorController_GetCurrentCombatInventory();
extern "C" void BSTArrayHeapAllocator_ctor(void* array);
extern "C" void BSTArrayBase_ctor(void* array);

inline void Element::Init(uint32_t value, uint32_t callbackResult)
{
    BSTArrayHeapAllocator_ctor(&firstArray);
    BSTArrayBase_ctor(&unk10);
    unk18 = value;
    unk20 = callbackResult;
}

Result CombatBehaviorStack::CombatBehaviorStack_Allocate_CombatBehaviorSpawnParallel_CombatInventory(CallbackFunc* arData1, uint32_t* arData2)
{
    uint32_t grown = uiSize + 0x28;
    CombatBehaviorStack_CheckBuffer(this, grown);

    Result result(this, uiSize);
    uiSize = grown;

    Element* element = (Element*)(pBuffer + result.used);
    if (element != 0)
    {
        U32 flags;
        flags.v = *arData2;
        uint32_t callbackResult = (*arData1)(CombatBehaviorController_GetCurrentCombatInventory());
        element->Init(flags.v, callbackResult);
    }
    return result;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorSpawnParallel_CombatInventory

// @f4 0x1410dc940  game/ai/combat/CombatBehaviorTree.inl:178
namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorEquipContext {
// Heap that node allocations come from, and its initialisation flag.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorEquipContext;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool clear);
void CombatBehaviorTreeNode_ctor(void* node);

// Node with a vtable, a 64-bit value and a flag byte, 0x38 bytes.
struct TreeNode {
    void* vtable;
    void* RefCount;
    void* pNative;
    void* pRenderer;
    void* pParent;
    uint64_t value;
    bool flag;
};

static inline void* AllocateFromHeap(uint32_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Allocates a node, constructs its base, and stores the flag and a copy of the source value.
TreeNode* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorEquipContext(const uint64_t* arCondition, bool abFail)
{
    TreeNode* node = static_cast<TreeNode*>(AllocateFromHeap(0x38));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorEquipContext;
        node->value = *arCondition;
        node->flag = abFail;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorEquipContext

// @f4 0x1410dc9d0  game/ai/combat/CombatBehaviorTree.inl:195
namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorThread {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorThread;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_CreateContext_CombatBehaviorThread(uint64_t* arData1)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorThread;
        node->field_28 = *arData1;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorThread

// @f4 0x1410dcab0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_ValueChildSelector {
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

// src: RTTI
class ValueChildSelector;
// src: RTTI
template <class Selector>
class CombatBehaviorChildSelector;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ValueChildSelector> >::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_ValueChildSelector

// @f4 0x1410dcb20  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorDynamicConditionalNode {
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

class CombatBehaviorDynamicConditionalNode;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorDynamicConditionalNode>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorDynamicConditionalNode

// @f4 0x1410dcb90  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorEquipObject {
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

class CombatBehaviorEquipObject;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorEquipObject>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorEquipObject

// @f4 0x1410dcc00  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorEquipRangedWeapon {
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

class CombatBehaviorEquipRangedWeapon;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorEquipRangedWeapon>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorEquipRangedWeapon

// @f4 0x1410dcc70  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorEquipSpell {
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

class CombatBehaviorEquipSpell;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorEquipSpell>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorEquipSpell

// @f4 0x1410dcce0  game/ai/combat/CombatBehaviorTree.inl:100
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorPause {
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

class CombatBehaviorPause;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorPause>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorPause

// @f4 0x1410dcd50  game/ai/combat/CombatBehaviorTree.inl:119
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorSpawnParallel {
// Creates a combat behavior spawn-parallel tree node from the shared node pool.
// src: RTTI vftable of CombatBehaviorTreeNodeObject2 for CombatBehaviorSpawnParallel

extern "C" {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
extern char CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorSpawnParallel[];
void MemoryManager_UpdateInitState(void* pool, int* state);
void* MemoryManager_Allocate(void* pool, unsigned int size, unsigned int flags, unsigned int align);
void CombatBehaviorTreeNode_ctor(void* node);
}

struct CombatNode {
    void* vfptr;        // +0x00
    uint64_t unk08;     // +0x08
    uint64_t unk10;     // +0x10
    uint64_t unk18;     // +0x18
    uint64_t unk20;     // +0x20
    void* expression;   // +0x28
    uint32_t value;     // +0x30
};

CombatNode* CombatBehaviorTree_CreateObject_CombatBehaviorSpawnParallel(void* arData1, void* arData2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    CombatNode* node = (CombatNode*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x38, 0, 0);
    if (node) {
        CombatBehaviorTreeNode_ctor(node);
        node->vfptr = &CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorSpawnParallel;
        node->expression = *(void**)arData1;
        node->value = *(uint32_t*)arData2;
        return node;
    }
    return nullptr;
}
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorSpawnParallel

// @f4 0x1410dcdf0  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorDynamicConditionalNode {
extern "C" {
    void CombatBehaviorDynamicConditionalNode_dtor(void* param);
}

struct CombatBehaviorStack {
    void* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
    void Deallocate();
};

void CombatBehaviorStack::Deallocate() {
    uint32_t val = uiSize;
    val -= 0x10;

    void* base = pBuffer;
    void* param = (uint8_t*)base + val;

    CombatBehaviorDynamicConditionalNode_dtor(param);

    uiSize -= 0x10;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorDynamicConditionalNode

// @f4 0x1410dce20  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorEquipContext {
struct Block;

struct Header
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t size;
};

struct CombatBehaviorStack
{
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;
    void Deallocate();
};

Header* BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext(CombatBehaviorStack* arena);
void CombatBehaviorEquipContext_dtor(uint8_t* address);

void CombatBehaviorStack::Deallocate()
{
    Header* header = BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext(this);
    uint32_t aligned = (header->size + 3) & 0xfffffffc;
    uint32_t block = aligned + 0x18;
    CombatBehaviorEquipContext_dtor(pBuffer + (uiSize - block));
    uiSize -= (block + 3) & 0xfffffffc;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorEquipContext

// @f4 0x1410dcea0  game/ai/combat/CombatBehaviorStack.inl:138
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorSpawnParallel {
// A 0x28-byte record in the buffer.
struct Record
{
    void CombatBehaviorParallel_dtor(); // destructor

    uint8_t unk00[0x28];
};

// A growable byte buffer of records.
struct CombatBehaviorStack
{
    void CombatBehaviorStack_Deallocate_CombatBehaviorSpawnParallel();

    uint8_t* data;  // 0x00
    uint32_t uiBufferSize;
    uint32_t uiSize;  // 0x0C
};

// Removes the last record.
void CombatBehaviorStack::CombatBehaviorStack_Deallocate_CombatBehaviorSpawnParallel()
{
    uint32_t offset = uiSize - 0x28;
    reinterpret_cast<Record*>(data + offset)->CombatBehaviorParallel_dtor();
    uiSize -= sizeof(Record);
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorSpawnParallel

// @f4 0x1410dced0  game/ai/combat/CombatBehaviorTree.inl:160
namespace ns_CombatBehaviorTree_EvaluateFunction_CombatBehaviorEquipContext {
struct MemoryManager;
struct StringEntry;
struct BehaviorNode;

typedef bool (CombatBehaviorEquipContext::*EquipPredicate)();

struct EvaluateEquipNode
{
    const void* dispatch;
    StringEntry* name;
    BehaviorNode* parent;
    BehaviorNode** children;
    uint32_t childCount;
    EquipPredicate predicate;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorEquipContext[];

void CombatBehaviorTreeNode_ctor(EvaluateEquipNode* node);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

EvaluateEquipNode* CombatBehaviorTree_EvaluateFunction_CombatBehaviorEquipContext(const EquipPredicate& arFunction)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    EvaluateEquipNode* node = static_cast<EvaluateEquipNode*>(
        MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(EvaluateEquipNode), 0, false));
    if (node)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->dispatch = CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorEquipContext;
        node->predicate = arFunction;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_EvaluateFunction_CombatBehaviorEquipContext

// @f4 0x1410dd050  game/ai/combat/CombatBehaviorStack.h:97
namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorEquipContext {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext();

extern "C" uint32_t CombatBehaviorStack_GetObjectSize_CombatBehaviorEquipContext()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x18;
    return val;
}
}   // namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorEquipContext

// @f4 0x1410dd070  game/ai/combat/CombatBehaviorStack.h:50
namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorEquipContext {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext();

extern "C" uint32_t CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorEquipContext()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x18;
    return val;
}
}   // namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorEquipContext

// @f4 0x1410dd140
namespace ns_CombatBehaviorContext_CombatBehaviorEquipContext_ctor {
void CombatStaticBlackboard_ctor_CombatBehaviorEquipContext(void* apThis);

void* CombatBehaviorContext_CombatBehaviorEquipContext_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorEquipContext(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorEquipContext_ctor

// @f4 0x1410dd240
namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorEquipContext {
void CombatStaticBlackboard_ctor_CombatBehaviorEquipContext(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor_CombatBehaviorEquipContext(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorEquipContext(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorEquipContext

// @f4 0x1410dd260  game/ai/combat/CombatBehaviorTreeNode.h:224
namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorEquipContext {

// src: RTTI
template <class Context, class Function>
class CombatBehaviorMemberFunc
{
public:
    Function function; // 0x00
};


typedef CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const> >
    LocalExpression;

// src: RTTI
template <class Expression>
class CombatBehaviorTreeConditionalNode
{
public:
    CombatBehaviorTreeConditionalNode() {}
    virtual ~CombatBehaviorTreeConditionalNode() {}

    CombatBehaviorTreeConditionalNode* CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorEquipContext(const Expression& expression, bool expected);

    uint8_t    unk08[0x20];
    Expression expression; // 0x28
    bool       expected;   // 0x30
};

typedef CombatBehaviorTreeConditionalNode<LocalExpression> Node;

void CombatBehaviorTreeNode_ctor(Node* node); // base class constructor

// Constructor: builds the base, then stores the condition and the expected result.
template <>
Node* Node::CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorEquipContext(const LocalExpression& arCondition, bool abFail)
{
    CombatBehaviorTreeNode_ctor(this);
    this->Node::CombatBehaviorTreeConditionalNode();
    this->expression = arCondition;
    this->expected = abFail;
    return this;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorEquipContext

// @f4 0x1410dd2b0  game/ai/combat/CombatBehaviorTreeNode.h:351
namespace ns_CombatBehaviorTreeCreateContextNode1_ctor_CombatBehaviorThread {
extern void* CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorThread[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeCreateContextNode1_ctor_CombatBehaviorThread(void** apThis, void* const* arData1)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorThread;
	apThis[5] = *arData1;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode1_ctor_CombatBehaviorThread

// @f4 0x1410dd2f0
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorEquipContext_ctor {
extern const char CombatBehaviorTreeCreateContextNode_CombatBehaviorEquipContext_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeCreateContextNode_CombatBehaviorEquipContext_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeCreateContextNode_CombatBehaviorEquipContext_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorEquipContext_ctor

// @f4 0x1410dd320  game/ai/combat/CombatBehaviorTreeNode.h:194
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_ctor_CombatBehaviorEquipContext {
extern void* CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorEquipContext[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeNodeEvaluateFunction_ctor_CombatBehaviorEquipContext(void** apThis, void* const* arFunc)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = CombatBehaviorTreeNodeEvaluateFunction_vftable_CombatBehaviorEquipContext;
	apThis[5] = *arFunc;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_ctor_CombatBehaviorEquipContext

// @f4 0x1410dd360  game/ai/combat/CombatBehaviorTreeNode.h:122
namespace ns_CombatBehaviorTreeNodeObject2_ctor_CombatBehaviorSpawnParallel {
extern "C" void CombatBehaviorTreeNode_ctor(void* self);
extern "C" void* CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorSpawnParallel;

struct CombatBehaviorTreeNodeObject2_ctor_CombatBehaviorSpawnParallel_Struct
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
};

extern "C" CombatBehaviorTreeNodeObject2_ctor_CombatBehaviorSpawnParallel_Struct* CombatBehaviorTreeNodeObject2_ctor_CombatBehaviorSpawnParallel(CombatBehaviorTreeNodeObject2_ctor_CombatBehaviorSpawnParallel_Struct* self, void** arData1, uint32_t* arData2)
{
    CombatBehaviorTreeNode_ctor(self);
    self->vtable = &CombatBehaviorTreeNodeObject2_vftable_CombatBehaviorSpawnParallel;
    self->unk28 = *reinterpret_cast<uint64_t*>(arData1);
    self->unk30 = *arData2;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject2_ctor_CombatBehaviorSpawnParallel

// @f4 0x1410dd3b0
namespace ns_CombatBehaviorTreeNodeObject_ctor_ValueChildSelector {
extern const char CombatBehaviorTreeNodeObject_vftable_ValueChildSelector[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObject_ctor_ValueChildSelector(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObject_vftable_ValueChildSelector;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_ctor_ValueChildSelector

// @f4 0x1410dd3e0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorDynamicConditionalNode_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_vftable_CombatBehaviorDynamicConditionalNode[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorDynamicConditionalNode_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorDynamicConditionalNode_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_vftable_CombatBehaviorDynamicConditionalNode;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorDynamicConditionalNode_ctor

// @f4 0x1410dd410
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorEquipObject_ctor {
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorEquipObject_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObject_CombatBehaviorEquipObject_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObject_CombatBehaviorEquipObject_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorEquipObject_ctor

// @f4 0x1410dd440
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorEquipRangedWeapon_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorEquipRangedWeapon_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorEquipRangedWeapon_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorEquipRangedWeapon_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorEquipRangedWeapon_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorEquipRangedWeapon_ctor

// @f4 0x1410dd470
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorEquipSpell_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorEquipSpell_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorEquipSpell_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorEquipSpell_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorEquipSpell_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorEquipSpell_ctor

// @f4 0x1410dd4a0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorPause_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorPause_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorPause_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorPause_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorPause_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorPause_ctor

// @f4 0x1410dd4d0
namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_ValueChildSelector {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_vftable_ValueChildSelector[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_ValueChildSelector();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_ValueChildSelector()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_vftable_ValueChildSelector;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_ValueChildSelector

// @f4 0x1410dd500
namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorDynamicConditionalNode {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorDynamicConditionalNode[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorDynamicConditionalNode();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorDynamicConditionalNode()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorDynamicConditionalNode;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorDynamicConditionalNode

// @f4 0x1410dd530
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_ctor {
extern const char CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_ctor

// @f4 0x1410dd560
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipRangedWeapon_ctor {
extern const char CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipRangedWeapon_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipRangedWeapon_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipRangedWeapon_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipRangedWeapon_ctor

// @f4 0x1410dd590
extern const char CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_vftable;
    return self;
}

// @f4 0x1410dd5c0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_ctor

// @f4 0x1410dd5f0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_ctor

// @f4 0x1410dd620  game/ai/combat/CombatBehaviorTreeNode.h:281
namespace ns_CombatBehaviorTreeValueNodeT_ctor_COMBAT_WEAPON_TYPE {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc16 {
    void* function;
    uintptr_t adjustor;
};
struct LocalCombatBehaviorTreeValueNodeT {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc16 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const CombatBehaviorTreeValueNodeT_vftable_COMBAT_WEAPON_TYPE[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A?AW4COMBAT_WEAPON_TYPE@@PEBVCombatInventoryItem@@@ZV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorEquipContext@@P81@EBAAEBV?$NiPointer@VCombatInventoryItem@@@@XZ@@@@@@@@@@6B@
LocalCombatBehaviorTreeValueNodeT* ConstructCombatBehaviorTreeValueNodeT(LocalCombatBehaviorTreeValueNodeT* object, const CombatBehaviorExpressionMemberFunc16& arValue, void* apNode)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = apNode;
    object->vtable = CombatBehaviorTreeValueNodeT_vftable_COMBAT_WEAPON_TYPE;
    object->expression = arValue;
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_ctor_COMBAT_WEAPON_TYPE

// @f4 0x1410dd670  game/ai/combat/CombatBehaviorTreeNode.h:281
namespace ns_CombatBehaviorTreeValueNodeT_ctor_TYPE {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc8 {
    void* function;
};
struct LocalCombatBehaviorTreeValueNodeT {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc8 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorEquipContext_TYPE[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorEquipContext@@P81@EBA?AW4TYPE@CombatInventoryItem@@XZ@@@@@@6B@
LocalCombatBehaviorTreeValueNodeT* ConstructCombatBehaviorTreeValueNodeT(LocalCombatBehaviorTreeValueNodeT* object, const CombatBehaviorExpressionMemberFunc8& arValue, void* apNode)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = apNode;
    object->vtable = CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorEquipContext_TYPE;
    object->expression = arValue;
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_ctor_TYPE

// @f4 0x1410dd6c0  game/ai/combat/CombatBehaviorTreeNode.h:281
namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorUnaryExpression_CombatBehaviorEquipContext {
class CombatBehaviorTreeNode;
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* node);

// The base of the combat behavior tree nodes.  src: RTTI (base class name)
// Its own constructor is out of line in the game; here it is the one call.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }

    virtual void Unknown0();

    uint64_t Name_pData;
    uint64_t pParent;
    uint64_t pChildArray;
    uint64_t unk20;
};

class __single_inheritance CombatBehaviorEquipContext;


// A member function of a context, called to get a value.  src: RTTI
template <class Context, class Function>
class CombatBehaviorMemberFunc {
public:
    Function function;
};

// An expression with one operand.  src: RTTI
template <class Operand, class Operator>
class CombatBehaviorUnaryExpression {
public:
    Operand operand;
};

// A behavior tree node that takes its value from an expression.  src: RTTI
template <class Value, class Expression>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeValueNodeT(const Expression& expression, void* unk28);

    virtual void Unknown0();

    void* unk28;
    Expression expression;
};

// src: RTTI (the vtable this constructor installs)
template <class Value, class Expression>
CombatBehaviorTreeValueNodeT<Value, Expression>::CombatBehaviorTreeValueNodeT(const Expression& expression, void* unk28)
    : unk28(unk28), expression(expression)
{
}

typedef CombatBehaviorExpression<CombatBehaviorUnaryExpression<
    CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot> >
    NotEquipContextCheck;

template CombatBehaviorTreeValueNodeT<unsigned int, NotEquipContextCheck>::CombatBehaviorTreeValueNodeT(
    const NotEquipContextCheck& expression, void* unk28);
}   // namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorUnaryExpression_CombatBehaviorEquipContext

// @f4 0x1410dd710  game/ai/combat/CombatBehaviorTreeNode.h:281
namespace ns_CombatBehaviorTreeValueNodeT_unsigned_int_COMBAT_WEAPON_TYPE_ctor {
extern "C" void CombatBehaviorTreeNode_ctor(void* self);
extern "C" void* CombatBehaviorTreeValueNodeT_unsigned_int_COMBAT_WEAPON_TYPE_vftable;

struct Node {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
    uint32_t unk30;
};

extern "C" Node* CombatBehaviorTreeValueNodeT_unsigned_int_COMBAT_WEAPON_TYPE_ctor(Node* self, uint32_t* arValue, void* apNode)
{
    CombatBehaviorTreeNode_ctor(self);
    self->unk28 = apNode;
    self->vtable = &CombatBehaviorTreeValueNodeT_unsigned_int_COMBAT_WEAPON_TYPE_vftable;
    self->unk30 = *arValue;
    return self;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_unsigned_int_COMBAT_WEAPON_TYPE_ctor

// @f4 0x1410dd760  game/ai/combat/CombatBehaviorTreeNode.h:281
namespace ns_CombatBehaviorTreeValueNodeT_unsigned_int_CombatInventoryItem_TYPE_ctor {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned int u30;
};

struct Arg1
{
	unsigned int u0;
};

extern void* CombatBehaviorTreeValueNodeT_vftable_CombatInventoryItem_TYPE[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeValueNodeT_unsigned_int_CombatInventoryItem_TYPE_ctor(Object* apThis, Arg1* arValue, unsigned __int64 apNode)
{
	CombatBehaviorTreeNode_ctor();
	apThis->u28 = apNode;
	apThis->pVtable = CombatBehaviorTreeValueNodeT_vftable_CombatInventoryItem_TYPE;
	apThis->u30 = arValue->u0;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_unsigned_int_CombatInventoryItem_TYPE_ctor

// @f4 0x1410dd7c0  game/ai/combat/CombatBlackboard.inl:580
namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorEquipContext {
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

// src: reasoned name. An object whose data block at +0x18 is described by a layout.
struct LayoutData18 {
    char unk00[0x18];
    char block[1];  // 18
};

DataLayout* BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData18* CombatStaticBlackboard_ctor_CombatBehaviorEquipContext(LayoutData18* object)
{
    DataLayout* layout = BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorEquipContext

// @f4 0x1410dd840
namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorEquipContext {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// CombatStaticBlackboardMemberArray_ctor_CombatBehaviorEquipContext: construct the array allocator and base, then return it.
void* CombatStaticBlackboardMemberArray_ctor_CombatBehaviorEquipContext(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorEquipContext

// @f4 0x1410dd860  game/ai/combat/CombatBehaviorEquip.h:28
namespace ns_CombatBehaviorEquipContext_ctor_CombatBehaviorActionTree {
class CombatBehaviorEquipContext;
void CombatStaticBlackboard_ctor_CombatBehaviorEquipContext(void*);

void* CombatBehaviorEquipContext_ctor_CombatBehaviorActionTree(CombatBehaviorEquipContext* apArg1)
{
    CombatStaticBlackboard_ctor_CombatBehaviorEquipContext(apArg1);
    *reinterpret_cast<uintptr_t*>(reinterpret_cast<uint8_t*>(apArg1) + 8) = 0;
    return apArg1;
}
}   // namespace ns_CombatBehaviorEquipContext_ctor_CombatBehaviorActionTree

// @f4 0x1410dd880  game/ai/combat/CombatBehaviorFlowControl.h:271
namespace ns_CombatBehaviorSpawnParallel_ctor {
// The allocator constructor.  src: traced callee
extern "C" void BSTArrayHeapAllocator_ctor(void* pAllocator);

// The array base constructor.  src: traced callee
extern "C" void BSTArrayBase_ctor(void* pBase);

// The second constructor argument.  src: reasoned name
struct ArrayInit {
    uint32_t m_uValue;   // +0x00
};

// The array object.  src: reasoned name
struct CombatBehaviorSpawnParallel {
    BSTArrayHeapAllocator m_allocator;   // +0x00
    BSTArrayBase m_base;                 // +0x10
    uint8_t m_pad14[4];
    uint32_t Flags;                 // +0x18
    uint32_t m_pad1c;
    uint32_t uiCount;                 // +0x20
};

// Constructs the array and stores the two counts.  src: reasoned name
CombatBehaviorSpawnParallel* CombatBehaviorSpawnParallel_ctor(CombatBehaviorSpawnParallel* self, uint32_t auiCount,
                           ArrayInit aFlags)
{
    BSTArrayHeapAllocator_ctor(&self->m_allocator);
    BSTArrayBase_ctor(&self->m_base);

    self->uiCount = auiCount;
    self->Flags = aFlags.m_uValue;
    return self;
}
}   // namespace ns_CombatBehaviorSpawnParallel_ctor

// @f4 0x1410dd8c0  game/ai/combat/CombatBehaviorActionTree.cpp:25
namespace ns_CombatBehaviorTreeAction_ctor {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeAction {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeAction (src: RTTI)
extern const void* const CombatBehaviorTreeAction_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "Action": constructor of CombatBehaviorTreeAction
CombatBehaviorTreeAction* ConstructCombatBehaviorTreeAction(CombatBehaviorTreeAction* tree)
{
    CombatBehaviorTree_ctor(tree, "Action");
    tree->vtable = CombatBehaviorTreeAction_vftable;
    return tree;
}
}   // namespace ns_CombatBehaviorTreeAction_ctor

// @f4 0x1410dd8f0  game/ai/combat/CombatBehaviorActionTree.cpp:62
namespace ns_CombatBehaviorTreeActionEquipmentSelector_ctor {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeActionEquipmentSelector {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeActionEquipmentSelector (src: RTTI)
extern const void* const CombatBehaviorTreeActionEquipmentSelector_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "ActionEquipmentSelector": constructor of CombatBehaviorTreeActionEquipmentSelector
CombatBehaviorTreeActionEquipmentSelector* ConstructCombatBehaviorTreeActionEquipmentSelector(CombatBehaviorTreeActionEquipmentSelector* tree)
{
    CombatBehaviorTree_ctor(tree, "ActionEquipmentSelector");
    tree->vtable = CombatBehaviorTreeActionEquipmentSelector_vftable;
    return tree;
}
}   // namespace ns_CombatBehaviorTreeActionEquipmentSelector_ctor

// @f4 0x1410dd930
namespace ns_CombatBehaviorContext_CombatBehaviorEquipContext_dtor {
struct DescriptorArray { BSTArrayHeapAllocator allocator; BSTArrayBase base; };
extern DescriptorArray* BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext(void* object);
// src: reasoned name; invokes field descriptors on their corresponding object storage.
void VisitObjectFieldDescriptors(void* object)
{
    DescriptorArray* descriptors = BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext(object);
    if (descriptors->base.size) {
        for (unsigned int index = 0; index < descriptors->base.size; ++index) {
            void* descriptor = static_cast<void**>(descriptors->allocator.data)[index];
            unsigned int offset = *reinterpret_cast<unsigned int*>(static_cast<char*>(descriptor) + 0x10);
            void** vtable = *static_cast<void***>(descriptor);
            typedef void (*VisitField)(void*, void*);
            ((VisitField)vtable[4])(descriptor, static_cast<char*>(object) + offset);
        }
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorEquipContext_dtor

// @f4 0x1410dd990
namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorEquipContext {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext(void* object);

void CombatBehaviorStaticBlackboard_dtor_CombatBehaviorEquipContext(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorEquipContext

// @f4 0x1410ddb60  game/ai/combat/CombatBlackboard.inl:601
namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorEquipContext {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext(void* object);

void CombatStaticBlackboard_dtor_CombatBehaviorEquipContext(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorEquipContext

// @f4 0x1410ddbc0
namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorEquipContext {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void CombatStaticBlackboardMemberArray_dtor_CombatBehaviorEquipContext(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorEquipContext

// @f4 0x1410ddc00
namespace ns_CombatBehaviorEquipContext_dtor {
class CombatInventoryItem {
public:
    virtual ~CombatInventoryItem();
    virtual void DeleteThis();
    volatile long m_uiRefCount;

    long DecRefCount()
    {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        if (lCount == 0) {
            DeleteThis();
        }
        return lCount;
    }
};

struct BehaviorSink {
    virtual ~BehaviorSink();
    virtual void GetObjectSize();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Apply(void* apTarget);
    void* pUnk08;
    unsigned int uiOffset;
};

struct SingletonArray {
    BehaviorSink** m_pData;
    unsigned int m_uiCapacity;
    unsigned int m_uiPad;
    unsigned int m_uiSize;
};

SingletonArray* GetSingletonArray();

class CombatBehaviorEquipContext {
public:
    ~CombatBehaviorEquipContext();

    unsigned int uiSlot;
    CombatInventoryItem* spItem;
    bool bEquipped;
};

// src: PC_PDB_2019 0x1410ddc00
CombatBehaviorEquipContext::~CombatBehaviorEquipContext()
{
    if (spItem) {
        spItem->DecRefCount();
    }
    SingletonArray* pArray = GetSingletonArray();
    if (pArray->m_uiSize != 0) {
        for (unsigned int i = 0; i < pArray->m_uiSize; i++) {
            BehaviorSink* pSink = pArray->m_pData[i];
            pSink->Apply(&reinterpret_cast<unsigned char*>(this)[pSink->uiOffset]);
        }
    }
}
}   // namespace ns_CombatBehaviorEquipContext_dtor

// @f4 0x1410ddcb0
namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorEquipContext {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorEquipContext;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeConditionalNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const>>>* object);  // CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorEquipContext@@P81@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeConditionalNode<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)() const>>>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorEquipContext

// @f4 0x1410ddd10
namespace ns_CombatBehaviorTreeCreateContextNode1_scalar_deleting_dtor_CombatBehaviorThread {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeCreateContextNode1_scalar_deleting_dtor_CombatBehaviorThread(void* apArg1, int apArg2)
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
}   // namespace ns_CombatBehaviorTreeCreateContextNode1_scalar_deleting_dtor_CombatBehaviorThread

// @f4 0x1410ddd70
namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorEquipContext {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorEquipContext;

template <class T> class CombatBehaviorTreeCreateContextNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>* object);  // CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorEquipContext@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorEquipContext

// @f4 0x1410dddd0
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_scalar_deleting_dtor_CombatBehaviorEquipContext {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorEquipContext;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T> class CombatBehaviorTreeNodeEvaluateFunction;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>>>* object);  // CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>>>'s vtable, .?AV?$CombatBehaviorTreeNodeEvaluateFunction@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorEquipContext@@P81@EAA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>>>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_scalar_deleting_dtor_CombatBehaviorEquipContext

// @f4 0x1410dde30
namespace ns_CombatBehaviorTreeNodeObject2_scalar_deleting_dtor_CombatBehaviorSpawnParallel {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject2_scalar_deleting_dtor_CombatBehaviorSpawnParallel(void* apArg1, int apArg2)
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
}   // namespace ns_CombatBehaviorTreeNodeObject2_scalar_deleting_dtor_CombatBehaviorSpawnParallel

// @f4 0x1410dde90
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_ValueChildSelector {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class ValueChildSelector;

template <class T> class CombatBehaviorChildSelector;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ValueChildSelector>>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ValueChildSelector>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ValueChildSelector>>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@V?$CombatBehaviorChildSelector@VValueChildSelector@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<ValueChildSelector>>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_ValueChildSelector

// @f4 0x1410ddef0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorDynamicConditionalNode {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorDynamicConditionalNode;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorDynamicConditionalNode>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorDynamicConditionalNode>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorDynamicConditionalNode>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorDynamicConditionalNode@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorDynamicConditionalNode>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorDynamicConditionalNode

// @f4 0x1410ddf50
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorEquipObject {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorEquipObject;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorEquipObject>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorEquipObject>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorEquipObject>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorEquipObject@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorEquipObject>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorEquipObject

// @f4 0x1410ddfb0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorEquipRangedWeapon {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorEquipRangedWeapon;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorEquipRangedWeapon>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorEquipRangedWeapon>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorEquipRangedWeapon>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorEquipRangedWeapon@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorEquipRangedWeapon>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorEquipRangedWeapon

// @f4 0x1410de010
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorEquipSpell {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorEquipSpell;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorEquipSpell>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorEquipSpell>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorEquipSpell>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorEquipSpell@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorEquipSpell>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorEquipSpell

// @f4 0x1410de070
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorPause_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorPause;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorPause>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorPause>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorPause>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorPause@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorPause>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorPause_scalar_deleting_dtor

// @f4 0x1410de0d0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_ValueChildSelector {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class ValueChildSelector;

template <class T> class CombatBehaviorChildSelector;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector>>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector>>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@V?$CombatBehaviorChildSelector@VValueChildSelector@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector>>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_ValueChildSelector

// @f4 0x1410de130
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorDynamicConditionalNode {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorDynamicConditionalNode;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorDynamicConditionalNode@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorDynamicConditionalNode>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorDynamicConditionalNode

// @f4 0x1410de190
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorEquipObject {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorEquipObject;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorEquipObject@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorEquipObject

// @f4 0x1410de1f0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorEquipRangedWeapon {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorEquipRangedWeapon;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorEquipRangedWeapon@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorEquipRangedWeapon

// @f4 0x1410de250
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorEquipSpell {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorEquipSpell;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorEquipSpell@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorEquipSpell

// @f4 0x1410de2b0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorPause {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorPause;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorPause@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorPause

// @f4 0x1410de310
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSpawnParallel {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorSpawnParallel;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorSpawnParallel@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorSpawnParallel

// @f4 0x1410de370
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_NiPointer {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

enum COMBAT_WEAPON_TYPE : int;

class CombatBehaviorEquipContext;

class CombatInventoryItem;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorFunc1;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

template <class T> class NiPointer;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(const CombatInventoryItem*), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(const CombatInventoryItem*), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(const CombatInventoryItem*), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A?AW4COMBAT_WEAPON_TYPE@@PEBVCombatInventoryItem@@@ZV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorEquipContext@@P81@EBAAEBV?$NiPointer@VCombatInventoryItem@@@@XZ@@@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(const CombatInventoryItem*), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>>>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_NiPointer

// @f4 0x1410de3d0
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorEquipContext_TYPE {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorEquipContext(void* apArg1, int apArg2)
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
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorEquipContext_TYPE

// @f4 0x1410de430
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorActionTree {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorEquipContext;

struct OpNot;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

template <class T0, class T1> class CombatBehaviorUnaryExpression;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorUnaryExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorEquipContext@@P81@EAA_NXZ@@UOpNot@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot>>>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorActionTree

// @f4 0x1410de490
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_COMBAT_WEAPON_TYPE {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

enum COMBAT_WEAPON_TYPE : int;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, COMBAT_WEAPON_TYPE>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, COMBAT_WEAPON_TYPE>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, COMBAT_WEAPON_TYPE>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IW4COMBAT_WEAPON_TYPE@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, COMBAT_WEAPON_TYPE>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_COMBAT_WEAPON_TYPE

// @f4 0x1410de4f0
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatInventoryItem_TYPE {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatInventoryItem_TYPE(void* apArg1, int apArg2)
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
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatInventoryItem_TYPE

// @f4 0x1410de550
namespace ns_CombatBehaviorDynamicConditionalNode_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorDynamicConditionalNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorDynamicConditionalNode_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorDynamicConditionalNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorDynamicConditionalNode_scalar_deleting_dtor

// @f4 0x1410de5b0
namespace ns_CombatBehaviorEquipContext_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorEquipContext_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorEquipContext_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorEquipContext_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorEquipContext_scalar_deleting_dtor

// @f4 0x1410de610
namespace ns_CombatBehaviorSpawnParallel_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorParallel_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorSpawnParallel_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorParallel_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorSpawnParallel_scalar_deleting_dtor

// @f4 0x1410de670  game/ai/combat/CombatBehaviorContext.inl:23
namespace ns_CombatBehaviorContext_CombatBehaviorEquipContext_Abort {
class CombatBehaviorEquipContext;
template <class T> class CombatBehaviorContext {
public:
    void Abort();
    void Fail();
};

// Partial layout: only the three fields needed by Abort are known here.
class CombatBehaviorThread {
public:
    enum State { Normal = 0, Failed = 1, Aborted = 2 };
    struct Flags {
        uint32_t bits;
        bool abortDuringUpdate() const { return (bits >> 3) & 1; }
        void clearAbort() { bits &= ~(1u << 3); }
    };
    State& state() { return *reinterpret_cast<State*>(reinterpret_cast<char*>(this) + 0x148); }
    Flags& flags() { return *reinterpret_cast<Flags*>(reinterpret_cast<char*>(this) + 0x150); }
    CombatBehaviorThread* parent() {
        return *reinterpret_cast<CombatBehaviorThread**>(reinterpret_cast<char*>(this) + 0x160);
    }
};

// Current behavior thread; no published name for this TLS variable.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 0x1410de670
template <> void CombatBehaviorContext<CombatBehaviorEquipContext>::Abort() {
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    if (thread->state() == CombatBehaviorThread::Aborted && thread->flags().abortDuringUpdate() && (!thread->parent() || thread->parent()->state() != CombatBehaviorThread::Aborted)) {
            thread->state() = CombatBehaviorThread::Normal;
            thread->flags().clearAbort();
        }
    Fail();
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorEquipContext_Abort

// @f4 0x1410de6e0  game/ai/combat/CombatBehaviorTreeNode.inl:287
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorEquipContext_Abort {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorContext_CombatBehaviorEquipContext_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeCreateContextNode_CombatBehaviorEquipContext_Abort(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeCreateContextNode_CombatBehaviorEquipContext_Abort(BehaviorThread* apThread)
{
    CombatBehaviorContext_CombatBehaviorEquipContext_Abort(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorEquipContext_Abort

// @f4 0x1410de6f0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_ValueChildSelector {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class ValueChildSelector;

template <class T> class CombatBehaviorChildSelector;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector>>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<ValueChildSelector>>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_ValueChildSelector

// @f4 0x1410de720  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorDynamicConditionalNode {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorDynamicConditionalNode_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorDynamicConditionalNode(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorDynamicConditionalNode(BehaviorThread* apThread)
{
    CombatBehaviorDynamicConditionalNode_Abort(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorDynamicConditionalNode

// @f4 0x1410de730  game/ai/combat/CombatBehaviorTreeNode.inl:48
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorEquipObject;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}

// @f4 0x1410de760  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipRangedWeapon_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorEquipRangedWeapon;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipRangedWeapon_Abort

// @f4 0x1410de790  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorEquipSpell;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_Abort

// @f4 0x1410de7c0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorPause;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_Abort

// @f4 0x1410de7f0  game/ai/combat/CombatBehaviorTreeNode.inl:48
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_Abort {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorParallel_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_Abort(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_Abort(BehaviorThread* apThread)
{
    CombatBehaviorParallel_Abort(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_Abort

// @f4 0x1410de800  game/ai/combat/CombatBlackboard.inl:697
namespace ns_CombatBehaviorStaticBlackboardBase_AllocateBuffer_CombatBehaviorEquipContext {
struct Obj {
    char m_pad_0[0x18];
    char m_arr[1];
};

extern "C" void memset_2(void*, int, int);
void CombatBehaviorStaticBlackboardBase_AllocateBuffer_CombatBehaviorEquipContext(Obj* self, int auiSize) { memset_2(self->m_arr, 0, auiSize); }
}   // namespace ns_CombatBehaviorStaticBlackboardBase_AllocateBuffer_CombatBehaviorEquipContext

// @f4 0x1410de810  game/ai/combat/CombatBlackboard.inl:706
// Does nothing (an empty override or callback).
void CombatBehaviorStaticBlackboardBase_DeallocateBuffer_CombatBehaviorEquipContext()
{
}

// @f4 0x1410de820  game/ai/combat/CombatBehaviorFlowControl.inl:29
namespace ns_CombatBehaviorChildSelector_ValueChildSelector_Enter {
// Per-thread context whose name table lives at +0x138.
struct ThreadContext {
    uint8_t unknown000[0x138];
    void* nameTable;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread; // current thread's context

int ValueChildSelector_SelectChild(const char* name, void* table, int length);
void CombatBehaviorThread_Descend_uint(ThreadContext* context, int index);
void CombatBehaviorThread_SetFailed(ThreadContext* context, bool flag);
void CombatBehaviorThread_Ascend(ThreadContext* context);

// Looks up the name (skipping its one-character prefix) in the current context's table and selects it; an unknown
// name falls back to the default entry.
void CombatBehaviorChildSelector_ValueChildSelector_Enter(const char* prefixedName)
{
    void* table = CombatBehaviorController_pCurrentThread->nameTable;
    int index = ValueChildSelector_SelectChild(prefixedName + 1, table, -1);
    if (index != -1) {
        CombatBehaviorThread_Descend_uint(CombatBehaviorController_pCurrentThread, index);
        return;
    }
    CombatBehaviorThread_SetFailed(CombatBehaviorController_pCurrentThread, true);
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorChildSelector_ValueChildSelector_Enter

// @f4 0x1410de890  game/ai/combat/CombatBehaviorTreeNode.inl:214
namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorEquipContext {
typedef uint64_t code_t(...);


extern __declspec(thread) uint8_t CombatBehaviorController_pCurrentThread;
void CombatBehaviorThread_Ascend(int64_t a1);
void CombatBehaviorThread_Descend_uint(int64_t a1,uint32_t a2);

void CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorEquipContext(int64_t self,int64_t apThread)
{
  int64_t l1;
  int64_t *pl2;
  char c3;
  int64_t *pl4;

  l1 = *(int64_t *) ((int64_t)&CombatBehaviorController_pCurrentThread);
  pl2 = *(int64_t **)(l1 + 0x128);
  pl4 = pl2 + 3;
  if ((*(uint32_t *)(pl2 + 2) & 0x80000000) == 0) {
    pl4 = (int64_t *)(*(int64_t **)(l1 + 0x128))[3];
  }
  c3 = (char)((**(code_t **)(self + 0x28)) ((uint64_t)*(uint32_t *)(pl4 + (uint64_t)*(uint32_t *)(l1 + 0x130) * 2 + 1) + *(*(int64_t **)(l1 + 0x128))));
  if (c3 != '\0') {
    CombatBehaviorThread_Descend_uint(apThread,0);
    return;
  }
  if (*(char *)(self + 0x30) != '\0') {
    *(uint32_t *)&((fields::CombatBehaviorThread *)apThread)->eStatus = 1;
  }
  CombatBehaviorThread_Ascend(apThread);
  return;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorEquipContext

// @f4 0x1410dead0  game/ai/combat/CombatBehaviorTreeNode.inl:119
namespace ns_CombatBehaviorTreeNodeObject2_Enter_CombatBehaviorSpawnParallel {
void CombatBehaviorTreeNodeObject2_Enter_CombatBehaviorSpawnParallel(uint8_t *self,uint8_t *a1);

uint64_t CombatBehaviorController_GetCurrentCombatInventory();

uint8_t BSTArrayBase_ctor(uint8_t *);
uint8_t BSTArrayHeapAllocator_ctor(uint8_t *);

void CombatBehaviorTreeNodeObject2_Enter_CombatBehaviorSpawnParallel(uint8_t *self,uint8_t *apThread)
{
    int stack_uiSize;
    uint32_t stack_uiSize2;
    struct { uint32_t v; } w_v3;
    uint64_t currentCombatInventory;
    uint32_t v5;
    uint8_t *this_00;

    stack_uiSize = *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize;
    ((CombatBehaviorStack *)(apThread))->CheckBuffer(stack_uiSize + 0x28U);
    stack_uiSize2 = ((fields::CombatBehaviorThread *)apThread)->Stack_uiSize;
    ((fields::CombatBehaviorThread *)apThread)->Stack_uiSize = stack_uiSize + 0x28U;
    this_00 = (uint8_t *)((uint64_t)stack_uiSize2 + *(int64_t *)apThread);
    if (this_00 != (uint8_t *)0x0) {
        w_v3.v = *(uint32_t *)(self + 0x30);
        currentCombatInventory = CombatBehaviorController_GetCurrentCombatInventory();
        v5 = (*(uint32_t (**)(uint64_t))(self + 0x28))(currentCombatInventory);
        BSTArrayHeapAllocator_ctor(this_00);
        BSTArrayBase_ctor((uint8_t *)(this_00 + 0x10));
        *(uint32_t *)(this_00 + 0x18) = w_v3.v;
        *(uint32_t *)(this_00 + 0x20) = v5;
    }
    ((CombatBehaviorSpawnParallel *)((uint8_t *)((uint64_t)((fields::CombatBehaviorThread *)apThread)->uiStackPosition + *(int64_t *)apThread)))->Enter();
    return;
}
}   // namespace ns_CombatBehaviorTreeNodeObject2_Enter_CombatBehaviorSpawnParallel

// @f4 0x1410deb50  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_Enter_ValueChildSelector {

// src: PDB 1.10.155
class CombatBehaviorTreeNode;
struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;          // 0x000
    char pad010[0x110];                 // 0x010 - stack frame array
    unsigned int uiStackPosition;       // 0x120
    char pad124[0x14];                  // 0x124
    CombatBehaviorTreeNode* pCurrentNode;                 // 0x138
};

// The current combat behavior thread.  // src: PDB 1.10.155
extern __declspec(thread) struct CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// CheckBuffer (src: PDB 1.10.155)
extern "C" void __fastcall CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* stack, unsigned int newSize);

// IndexChildSelector::SelectChild (src: PDB 1.10.155)
extern "C" int __fastcall ValueChildSelector_SelectChild(void* selector, void* currentNode, unsigned int index);

// CombatBehaviorThread::SetFailed (src: PDB 1.10.155)
extern "C" void __fastcall CombatBehaviorThread_SetFailed(CombatBehaviorThread* thread, bool failed);

// CombatBehaviorThread::Ascend (src: PDB 1.10.155)
extern "C" void __fastcall CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// CombatBehaviorThread::Descend (src: PDB 1.10.155)
extern "C" void __fastcall CombatBehaviorThread_Descend_uint(CombatBehaviorThread* thread, int childIndex);

// CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<IndexChildSelector> >::Enter
// src: PDB 1.10.155 - RTTI virtual slot 2
void __fastcall CombatBehaviorTreeNodeObject_Enter_ValueChildSelector(void* /*this*/, CombatBehaviorThread* apThread)
{
    unsigned int newSize = apThread->Stack.uiSize + 4;
    CombatBehaviorStack_CheckBuffer(&apThread->Stack, newSize);
    apThread->Stack.uiSize = newSize;

    const unsigned int& stackPosition = apThread->uiStackPosition;
    unsigned __int64 stackAddress = (unsigned __int64)apThread->Stack.pBuffer + stackPosition;
    CombatBehaviorThread* nodeThread = CombatBehaviorController_pCurrentThread;
    void* currentNode = nodeThread->pCurrentNode;
    unsigned int childIndex = ValueChildSelector_SelectChild((void*)(stackAddress + 1), currentNode, 0xFFFFFFFFu);

    if (childIndex != -1)
    {
        CombatBehaviorThread_Descend_uint(CombatBehaviorController_pCurrentThread, childIndex);
    }
    else
    {
        CombatBehaviorThread_SetFailed(CombatBehaviorController_pCurrentThread, true);
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    }
}
}   // namespace ns_CombatBehaviorTreeNodeObject_Enter_ValueChildSelector

// @f4 0x1410debe0  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorDynamicConditionalNode_Enter {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

void CombatBehaviorStack_CheckBuffer(Arg1*, unsigned int);
void CombatBehaviorDynamicConditionalNode_ctor(unsigned __int64, float);
void CombatBehaviorDynamicConditionalNode_Enter(unsigned __int64);

void CombatBehaviorTreeNodeObject_CombatBehaviorDynamicConditionalNode_Enter(void*, Arg1* apThread)
{
	unsigned int v0 = apThread->uc + 0x10;
	CombatBehaviorStack_CheckBuffer(apThread, v0);
	unsigned int v1 = apThread->uc;
	apThread->uc = v0;
	unsigned __int64 v2 = (unsigned __int64)v1 + apThread->u0;
	if ((v2))
	{
	CombatBehaviorDynamicConditionalNode_ctor(v2, 0.0f);
	}
	CombatBehaviorDynamicConditionalNode_Enter((unsigned __int64)apThread->u120 + apThread->u0);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorDynamicConditionalNode_Enter

// @f4 0x1410dec70  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorEquipRangedWeapon_Enter {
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
void CombatBehaviorEquipRangedWeapon_Enter(void* frame);                        // works on the current frame

// src: the function's name is not known. Grows the stack by a 4-byte element, then runs CombatBehaviorEquipRangedWeapon_Enter on the current
// frame.
void CombatBehaviorTreeNodeObject_CombatBehaviorEquipRangedWeapon_Enter(void* owner, CombatBehaviorThread* apThread)
{
    uint32_t size = apThread->size + 4;
    CombatBehaviorStack_CheckBuffer(apThread, size);
    apThread->size = size;
    CombatBehaviorEquipRangedWeapon_Enter(apThread->Stack_pBuffer + apThread->frame);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorEquipRangedWeapon_Enter

// @f4 0x1410decb0  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorEquipSpell_Enter {
// The growing byte buffer.  src: reasoned name
struct CombatBehaviorThread {
    void* Stack_pBuffer;          // +0x00
    char pad08[0x04];
    uint32_t Stack_uiSize;       // +0x0c
    char pad10[0x110];
    uint32_t uiStackPosition;     // +0x120
};

extern "C" void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread* self, uint32_t size);
extern "C" void CombatBehaviorEquipSpell_Enter(void* cursor);

// Appends the four reserved bytes and moves the cursor past them.
void CombatBehaviorTreeNodeObject_CombatBehaviorEquipSpell_Enter(void* unused, CombatBehaviorThread* apThread)
{
    uint32_t& current = apThread->Stack_uiSize;
    uint32_t size = current + 4;

    CombatBehaviorStack_CheckBuffer(apThread, size);
    current = size;

    CombatBehaviorEquipSpell_Enter((char*)apThread->Stack_pBuffer + apThread->uiStackPosition);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorEquipSpell_Enter

// @f4 0x1410decf0  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorPause_Enter {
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
void CombatBehaviorPause_Enter(void* frame);                        // works on the current frame

// src: the function's name is not known. Grows the stack by a 4-byte element, then runs CombatBehaviorPause_Enter on the current
// frame.
void CombatBehaviorTreeNodeObject_CombatBehaviorPause_Enter(void* owner, CombatBehaviorThread* apThread)
{
    uint32_t size = apThread->size + 4;
    CombatBehaviorStack_CheckBuffer(apThread, size);
    apThread->size = size;
    CombatBehaviorPause_Enter(apThread->Stack_pBuffer + apThread->frame);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorPause_Enter

// @f4 0x1410ded30  game/ai/combat/CombatBehaviorTreeNode.inl:332
namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorEquipContext {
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

// The context CombatBehaviorEquipContext behaviors run in.  src: RTTI
class CombatBehaviorEquipContext {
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
void CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>::EnterContext(CombatBehaviorThread* apThread, CombatBehaviorStack::ObjectPtr apContextPtr)
{
    apThread->stack.Push(apThread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &apThread->stack, apThread->lastObjectOffset - 1 };
    apThread->context = newContext;
    void* node = apThread->activeNode;
    CombatBehaviorEquipContext* context = apContextPtr.Get<CombatBehaviorEquipContext>();
    context->Enter();
    if (node == apThread->activeNode) {
        context->Update();
        if (apThread->state != 1) {
            apThread->CombatBehaviorThread_Descend_uint(0);
        }
    }
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorEquipContext

// @f4 0x1410dedc0  game/ai/combat/CombatBehaviorTreeNode.inl:297
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorEquipContext_Exit {
template <class T> class CombatStaticBlackboardMemberArray;

class CombatBehaviorEquipContext
{
public:
    ~CombatBehaviorEquipContext();
};

template <class T>
class CombatStaticBlackboardMemberArray
{
public:
    char pad00[0x18];
    uint32_t uiSize;            // 0x18
};


class CombatBehaviorStack
{
public:
    template <class T>
    void Pop(T& arValue)
    {
        const T* p = (const T*)(pBuffer + (uint32_t)(uiSize - sizeof(T)));
        arValue = *p;
        uiSize -= sizeof(T);
    }

    template <class T>
    void Deallocate()
    {
        uint32_t size = ((BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> > >::QInstance().uiSize + 3) & ~3u) + 0x18;
        ((T*)(pBuffer + (uiSize - size)))->~T();
        uiSize -= (size + 3) & ~3u;
    }

    unsigned char* pBuffer;     // 0x00
    uint32_t uiBufferSize;      // 0x08
    uint32_t uiSize;            // 0x0c
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        CombatBehaviorThread* pThread;  // 0x00
        uint32_t uiFrame;               // 0x08
    };

    CombatBehaviorStack Stack;          // 0x000
    char pad010[0x128 - 0x10];
    ObjectPtr ContextPtr;               // 0x128
};


template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

// src: PC_PDB_2019 0x1410dedc0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorEquipContext>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorThread::ObjectPtr contextPtr;
    apThread->Stack.Pop(contextPtr);
    apThread->Stack.Deallocate<CombatBehaviorEquipContext>();
    apThread->ContextPtr = contextPtr;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorEquipContext_Exit

// @f4 0x1410dee40  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_ValueChildSelector {
// The child block a combat behavior tree node adjusts: element pointer,
// capacity and the signed child count at +0x0C.
struct CombatBehaviorThread
{
    void* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    int32_t Stack_uiSize;
};

// Virtual slot 3 of the node object base.  src: RTTI
class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void Exit(CombatBehaviorThread* block);
};

// Shrinks the child count of the block it is given by four.
void CombatBehaviorTreeNodeObjectBase::Exit(CombatBehaviorThread* apThread)
{
    apThread->Stack_uiSize -= 4;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_ValueChildSelector

// @f4 0x1410dee50  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorDynamicConditionalNode {
extern "C" {
    void CombatBehaviorDynamicConditionalNode_dtor(void* param);
}

struct TargetObject {
    void* vtable;
    uint32_t unk_field_1;
    uint32_t unk_field_0x0c;
};

void CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorDynamicConditionalNode(TargetObject* self, TargetObject* apThread) {
    uint32_t val = apThread->unk_field_0x0c;
    val -= 0x10;

    void* base = apThread->vtable;
    void* target_ptr = (uint8_t*)base + val;

    CombatBehaviorDynamicConditionalNode_dtor(target_ptr);

    apThread->unk_field_0x0c -= 0x10;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorDynamicConditionalNode

// @f4 0x1410dee80  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_Exit {
// Slot 3 of a behavior tree node's virtual table (RTTI): decreases the
// signed 32-bit value at +0x0C of the node it is given by 4.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_Exit(void* behavior, void* apThread)
{
    int* counter = static_cast<int*>(apThread);
    counter[3] += -4;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_Exit

// @f4 0x1410dee90  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipRangedWeapon_Exit {
// Virtual function slot 3 of CombatBehaviorTreeNodeObjectBase (RTTI):
// decrements the signed child counter at +0x0C of the node it is given by 4.
// src: RTTI

class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void Exit(void* node);
};

void CombatBehaviorTreeNodeObjectBase::Exit(void* apThread)
{
    int* counter = static_cast<int*>(apThread);
    counter[3] += -4;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipRangedWeapon_Exit

// @f4 0x1410deea0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_Exit {
class CombatBehaviorEquipSpell;

// Node state block the node object operates on.
struct CombatBehaviorNodeState {
    int32_t unk00;
    int32_t unk04;
    int32_t unk08;
    int32_t unk0C;
};

// src: RTTI vftable ?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorEquipSpell
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    virtual void Exit(CombatBehaviorNodeState* state);
};

template class CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>;

// Virtual slot 3: drop the pending count at 0x0C by four.
template <class T>
void CombatBehaviorTreeNodeObjectBase<T>::Exit(CombatBehaviorNodeState* apThread) {
    apThread->unk0C -= 4;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_Exit

// @f4 0x1410deeb0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_Exit {
// Virtual function slot 3 of CombatBehaviorTreeNodeObjectBase (RTTI):
// subtracts 4 from the signed count at +0x0C of the node it is given.
// src: RTTI

class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void Exit(void* node);
};

void CombatBehaviorTreeNodeObjectBase::Exit(void* apThread)
{
    int* counter = static_cast<int*>(apThread);
    counter[3] += -4;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_Exit

// @f4 0x1410deec0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_Exit {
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
    T* GetObject() { return (stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorSpawnParallel {
public:
    // The data it keeps on the behavior stack (40 bytes).  src: reasoned
    struct Context {
        // CombatBehaviorParallel::~CombatBehaviorParallel  // src: modding community (Buffout 4 PDB)
        void CombatBehaviorParallel_dtor();

        uint8_t pad00[0x28];
    };
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void Exit(CombatBehaviorThread* thread);
};

// Leaves the current T and pops its data.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>::Exit(CombatBehaviorThread* apThread)
{
    CombatBehaviorStack& stack = apThread->stack;
    const uint32_t popped = (sizeof(CombatBehaviorSpawnParallel::Context) + 3) & ~3u;
    CombatBehaviorSpawnParallel::Context* context = reinterpret_cast<CombatBehaviorSpawnParallel::Context*>(stack.buffer + (stack.size - popped));
    context->CombatBehaviorParallel_dtor();
    stack.size -= popped;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_Exit

// @f4 0x1410deef0  game/ai/combat/CombatBehaviorContext.inl:35
namespace ns_CombatBehaviorContext_CombatBehaviorEquipContext_Fail {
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

void CombatBehaviorContext_CombatBehaviorEquipContext_Fail(void* address)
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
}   // namespace ns_CombatBehaviorContext_CombatBehaviorEquipContext_Fail

// @f4 0x1410def70  game/ai/combat/CombatBehaviorThread.h:103
namespace ns_CombatBehaviorThread_GetChildIndex {
class CombatBehaviorThread;
struct ThreadArray
{
    unsigned int capacity : 31;             // 0x00
    unsigned int isLocal : 1;
    uint32_t unk04;
    union                                   // 0x08
    {
        CombatBehaviorThread* const* heapEntries;
        CombatBehaviorThread* localEntries[4];
    };
    unsigned int count;                     // 0x28

    __forceinline int Find(const CombatBehaviorThread* thread) const
    {
        int found = -1;
        for (unsigned int index = 0; index < count && found == -1; ++index)
        {
            if ((isLocal ? localEntries : heapEntries)[index] == thread)
                found = index;
        }
        return found;
    }
};
struct ParentBehavior
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160;
    ThreadArray childThreads;               // 0x168
};
class CombatBehaviorThread
{
public:
    unsigned int GetChildIndex() const;

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158;
    ParentBehavior* parent;                 // 0x160
};

// Returns the place of this thread in the list of its parent, or -1.
unsigned int CombatBehaviorThread::GetChildIndex() const
{
    if (parent)
        return parent->childThreads.Find(this);
    return -1;
}
}   // namespace ns_CombatBehaviorThread_GetChildIndex

// @f4 0x1410defd0  game/ai/combat/CombatBehaviorTreeNode.h:231
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorEquipContext {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorEquipContext;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorEquipContext[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorEquipContext();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorEquipContext()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorEquipContext & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorEquipContext = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorEquipContext | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorEquipContext, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorEquipContext);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorEquipContext;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorEquipContext

// @f4 0x1410df030  game/ai/combat/CombatBehaviorTreeNode.h:199
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetClassType_CombatBehaviorEquipContext {
extern int CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorEquipContext;
extern unsigned char CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorEquipContext[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorEquipContext();

void* CombatBehaviorTreeNodeEvaluateFunction_GetClassType_CombatBehaviorEquipContext()
{
    if ((CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorEquipContext & 1) == 0)
    {
        CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorEquipContext = CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorEquipContext | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorEquipContext, "CombatBehaviorTreeNodeEvaluateFunction");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorEquipContext);
    }
    return CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorEquipContext;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetClassType_CombatBehaviorEquipContext

// @f4 0x1410df090  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_ValueChildSelector {
// CombatBehaviorTreeNodeObjectBase_GetClassType_ValueChildSelector: returns the type name string "CombatBehaviorTreeNodeObject", building the
// shared string on first use and scheduling its release at exit.

extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_ValueChildSelector;
extern BSFixedString CombatBehaviorTreeNodeObjectBase_type_ValueChildSelector;

BSFixedString* BSFixedString_ctor_char(BSFixedString* a_string, const char* a_text);
void atexit_CombatBehaviorTreeNodeObjectBase_type_ValueChildSelector_address();
int atexit_atonexit(void (*a_function)());

const BSFixedString* CombatBehaviorTreeNodeObjectBase_GetClassType_ValueChildSelector()
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_ValueChildSelector & 1)) {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_ValueChildSelector |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_type_ValueChildSelector, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_ValueChildSelector_address);
    }
    return &CombatBehaviorTreeNodeObjectBase_type_ValueChildSelector;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_ValueChildSelector

// @f4 0x1410df0f0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorDynamicConditionalNode {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDynamicConditionalNode;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDynamicConditionalNode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDynamicConditionalNode();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorDynamicConditionalNode()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDynamicConditionalNode & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDynamicConditionalNode = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDynamicConditionalNode | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDynamicConditionalNode, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDynamicConditionalNode);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDynamicConditionalNode;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorDynamicConditionalNode

// @f4 0x1410df150  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEquipObject;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipObject[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipObject();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEquipObject & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEquipObject = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEquipObject | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipObject, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipObject);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipObject;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_GetClassType

// @f4 0x1410df1b0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorEquipRangedWeapon {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEquipRangedWeapon;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipRangedWeapon[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipRangedWeapon();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorEquipRangedWeapon()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEquipRangedWeapon & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEquipRangedWeapon = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEquipRangedWeapon | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipRangedWeapon, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipRangedWeapon);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipRangedWeapon;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorEquipRangedWeapon

// @f4 0x1410df210  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEquipSpell;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipSpell[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipSpell();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEquipSpell & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEquipSpell = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEquipSpell | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipSpell, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipSpell);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipSpell;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_GetClassType

// @f4 0x1410df270  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorPause;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPause();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorPause & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorPause = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorPause | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPause);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_GetClassType

// @f4 0x1410df2d0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorSpawnParallel {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSpawnParallel;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSpawnParallel[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSpawnParallel();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorSpawnParallel()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSpawnParallel & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSpawnParallel = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSpawnParallel | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSpawnParallel, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSpawnParallel);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSpawnParallel;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorSpawnParallel

// @f4 0x1410df330  game/ai/combat/CombatInventory.h:146
namespace ns_CombatInventory_GetEquipSlotCount {
struct CombatInventorySlots
{
    uint64_t unk00, unk08;
    unsigned int slotCount;         // 0x10
};
class CombatInventory
{
public:
    unsigned int GetEquipSlotCount() const;

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8;
    CombatInventorySlots* slots;    // 0xe0
};

// Number of child branches the equip part of the combat behavior tree starts: one without slot data.
unsigned int CombatInventory::GetEquipSlotCount() const
{
    return slots ? slots->slotCount : 1;
}
}   // namespace ns_CombatInventory_GetEquipSlotCount

// @f4 0x1410df350  game/ai/combat/CombatBlackboard.inl:733
namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorEquipContext {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext();

int CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorEquipContext()
{
    Object* obj = BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext();
    return obj->field;
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorEquipContext

// @f4 0x1410df370  game/ai/combat/CombatBehaviorContext.inl:67
namespace ns_CombatBehaviorContext_CombatBehaviorEquipContext_GetObjectExtraSize {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext();

extern "C" uint32_t CombatBehaviorContext_CombatBehaviorEquipContext_GetObjectExtraSize()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    return val;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorEquipContext_GetObjectExtraSize

// @f4 0x1410df390  game/ai/combat/CombatBehaviorTreeNode.h:230
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorEquipContext {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorEquipContext;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorEquipContext[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorEquipContext();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorEquipContext()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorEquipContext & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorEquipContext = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorEquipContext | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorEquipContext, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorEquipContext);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorEquipContext;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorEquipContext

// @f4 0x1410df3f0  game/ai/combat/CombatBehaviorTreeNode.h:198
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatBehaviorEquipContext {
extern int CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorEquipContext;
extern unsigned char CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorEquipContext[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorEquipContext();

void* CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatBehaviorEquipContext()
{
    if ((CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorEquipContext & 1) == 0)
    {
        CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorEquipContext = CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorEquipContext | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorEquipContext, "CombatBehaviorTreeNodeEvaluateFunction");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorEquipContext);
    }
    return CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorEquipContext;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatBehaviorEquipContext

// @f4 0x1410df450  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_ValueChildSelector {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_ValueChildSelector;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_ValueChildSelector[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_ValueChildSelector();

void* CombatBehaviorTreeNodeObjectBase_GetType_ValueChildSelector()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_ValueChildSelector & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_ValueChildSelector = CombatBehaviorTreeNodeObjectBase_local_static_guard_ValueChildSelector | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_ValueChildSelector, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_ValueChildSelector);
    }
    return CombatBehaviorTreeNodeObjectBase_type_ValueChildSelector;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_ValueChildSelector

// @f4 0x1410df4b0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorDynamicConditionalNode {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDynamicConditionalNode;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDynamicConditionalNode[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDynamicConditionalNode();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorDynamicConditionalNode()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDynamicConditionalNode & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDynamicConditionalNode = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDynamicConditionalNode | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDynamicConditionalNode, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDynamicConditionalNode);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDynamicConditionalNode;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorDynamicConditionalNode

// @f4 0x1410df510  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEquipObject;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipObject[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipObject();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEquipObject & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEquipObject = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEquipObject | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipObject, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipObject);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipObject;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_GetType

// @f4 0x1410df570  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipRangedWeapon_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEquipRangedWeapon;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipRangedWeapon[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipRangedWeapon();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipRangedWeapon_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEquipRangedWeapon & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEquipRangedWeapon = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEquipRangedWeapon | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipRangedWeapon, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipRangedWeapon);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipRangedWeapon;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipRangedWeapon_GetType

// @f4 0x1410df5d0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEquipSpell;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipSpell[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipSpell();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEquipSpell & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEquipSpell = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorEquipSpell | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipSpell, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipSpell);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipSpell;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_GetType

// @f4 0x1410df630  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_GetType {
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorPause;
extern BSFixedString CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_GetClassType_type;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPause_address();
int atexit_atonexit(void (*func)());

// src: STRING "CombatBehaviorTreeNodeObject" (function-local static type name)
BSFixedString* GetCombatBehaviorTreeNodeObjectString()
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorPause & 1)) {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorPause |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPause_address);
    }
    return &CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_GetType

// @f4 0x1410df690  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_GetType {

extern FixedString CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSpawnParallel;
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSpawnParallel;

void BSFixedString_ctor_char(FixedString* destination, const char* text);
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSpawnParallel();
int atexit_atonexit(void (*cleanup)());

FixedString* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_GetType()
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSpawnParallel & 1))
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSpawnParallel |= 1;
        FixedString* name = &CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSpawnParallel;
        BSFixedString_ctor_char(name, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSpawnParallel);
    }
    return &CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSpawnParallel;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_GetType

// @f4 0x1410df6f0  game/ai/combat/CombatBehaviorTreeNode.h:283
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_COMBAT_WEAPON_TYPE {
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
enum COMBAT_WEAPON_TYPE { kCOMBAT_WEAPON_TYPE };
class CombatInventoryItem;
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class U> operator U() const;
};
template<class F, class E> class CombatBehaviorFunc1 {
public:
    F Function;
    E Arg1;
    template<class U> operator U() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
struct CombatBehaviorTreeNode {
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x28];
};
template<class R, class E> class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual R GetValue() const;
};
// src: PC_PDB_2019 0x1410df6f0
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(const CombatInventoryItem*), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const> > > > >::GetValue() const {
    return Value.Expression.Function((CurrentBehaviorContext<CombatBehaviorEquipContext>()->*Value.Expression.Arg1.Expression.Function)());
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_COMBAT_WEAPON_TYPE

// @f4 0x1410df750  game/ai/combat/CombatBehaviorTreeNode.h:283
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorEquipContext_TYPE {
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
struct CombatInventoryItem { public: enum TYPE { kTYPE }; };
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
// src: PC_PDB_2019 0x1410df750
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, CombatInventoryItem::TYPE (CombatBehaviorEquipContext::*)() const> > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorEquipContext>()->*Value.Expression.Function)();
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorEquipContext_TYPE

// @f4 0x1410df7a0  game/ai/combat/CombatBehaviorTreeNode.h:283
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorUnaryExpression_CombatBehaviorEquipContext {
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
template<class E, class Op> class CombatBehaviorUnaryExpression {
public:
    E Operand;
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
// src: PC_PDB_2019 0x1410df7a0
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot > > >::GetValue() const {
    return !(CurrentBehaviorContext<CombatBehaviorEquipContext>()->*Value.Expression.Operand.Function)();
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorUnaryExpression_CombatBehaviorEquipContext

// @f4 0x1410df800  game/ai/combat/CombatBehaviorTreeNode.h:283
namespace ns_CombatBehaviorTreeValueNodeT_unsigned_int_COMBAT_WEAPON_TYPE_GetValue {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int CombatBehaviorTreeValueNodeT_unsigned_int_COMBAT_WEAPON_TYPE_GetValue(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_unsigned_int_COMBAT_WEAPON_TYPE_GetValue

// @f4 0x1410df810  game/ai/combat/CombatBehaviorTreeNode.h:283
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatInventoryItem_TYPE {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int CombatBehaviorTreeValueNodeT_GetValue_CombatInventoryItem(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatInventoryItem_TYPE

// @f4 0x1410df820  game/ai/combat/CombatBehaviorFlowControl.inl:55
// Does nothing (an empty override or callback).
void CombatBehaviorChildSelector_ValueChildSelector_LoadGame()
{
}

// @f4 0x1410df900  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_ValueChildSelector {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame_ValueChildSelector(void* apArg1, void* apThread)
{
    int offset = *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize;
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apThread, offset);
    *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_ValueChildSelector

// @f4 0x1410df930  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorDynamicConditionalNode {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

void CombatBehaviorStack_CheckBuffer(Arg1*, unsigned int);
void CombatBehaviorDynamicConditionalNode_ctor(unsigned __int64, float);
void CombatBehaviorDynamicConditionalNode_LoadGame(unsigned __int64, unsigned __int64);

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorDynamicConditionalNode(void*, Arg1* apThread, unsigned __int64 apLoadGameBuffer)
{
	unsigned int v0 = apThread->uc + 0x10;
	CombatBehaviorStack_CheckBuffer(apThread, v0);
	unsigned int v1 = apThread->uc;
	apThread->uc = v0;
	unsigned __int64 v2 = (unsigned __int64)v1 + apThread->u0;
	if ((v2))
	{
	CombatBehaviorDynamicConditionalNode_ctor(v2, 0.0f);
	}
	CombatBehaviorDynamicConditionalNode_LoadGame((unsigned __int64)apThread->u120 + apThread->u0, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorDynamicConditionalNode

// @f4 0x1410df990  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_LoadGame {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_LoadGame(void* apArg1, void* apThread)
{
    int offset = *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize;
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apThread, offset);
    *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_LoadGame

// @f4 0x1410df9c0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorEquipRangedWeapon {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorEquipRangedWeapon(void* apArg1, void* apThread)
{
    int offset = *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize;
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apThread, offset);
    *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorEquipRangedWeapon

// @f4 0x1410df9f0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_LoadGame {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_LoadGame(void* apArg1, void* apThread)
{
    int offset = *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize;
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apThread, offset);
    *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_LoadGame

// @f4 0x1410dfa20  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_LoadGame {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_LoadGame(void* apArg1, void* apThread)
{
    int offset = *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize;
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apThread, offset);
    *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_LoadGame

// @f4 0x1410dfa50  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_LoadGame {
struct Arg1;
struct Blob1;
struct Blob2;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

struct Member10_Blob1
{
	char data[0x8];
};

struct Blob1
{
	char pad00[0x10];
	Member10_Blob1 k10;
	unsigned int u18;
	char pad1c[0x4];
	unsigned int u20;
};

void CombatBehaviorStack_CheckBuffer(Arg1*, unsigned int);
void BSTArrayHeapAllocator_ctor(Blob1*);
void BSTArrayBase_ctor(void*);
void CombatBehaviorSpawnParallel_LoadGame(Blob2*, unsigned __int64);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_LoadGame(void*, Arg1* apThread, unsigned __int64 apLoadGameBuffer)
{
	unsigned int v0 = apThread->uc + 0x28;
	CombatBehaviorStack_CheckBuffer(apThread, v0);
	unsigned int v1 = apThread->uc;
	apThread->uc = v0;
	Blob1* v2 = (Blob1*)(apThread->u0 + (unsigned __int64)v1);
	if (v2)
	{
	BSTArrayHeapAllocator_ctor(v2);
	BSTArrayBase_ctor(&v2->k10);
	v2->u18 = 0;
	v2->u20 = 2;
	}
	CombatBehaviorSpawnParallel_LoadGame((Blob2*)(apThread->u0 + (unsigned __int64)apThread->u120), apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_LoadGame

// @f4 0x1410dfad0  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSTSingletonImplicit_instance_CombatBehaviorEquipContext();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray {
    SingletonArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long BSTSingletonImplicit_initBarrier_CombatBehaviorEquipContext;
extern uint32_t BSTSingletonImplicit_local_static_guard_CombatBehaviorEquipContext;
extern SingletonArray BSTSingletonImplicit_instance_CombatBehaviorEquipContext;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray* GetSingletonArray()
{
    long state = BSTSingletonImplicit_initBarrier_CombatBehaviorEquipContext;
    if (state != 2) {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_initBarrier_CombatBehaviorEquipContext, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = BSTSingletonImplicit_initBarrier_CombatBehaviorEquipContext;
            } while (state == 1);
        }
    }
    if (!(BSTSingletonImplicit_local_static_guard_CombatBehaviorEquipContext & 1)) {
        BSTSingletonImplicit_local_static_guard_CombatBehaviorEquipContext |= 1;
        BSTSingletonImplicit_instance_CombatBehaviorEquipContext.SingletonArray::SingletonArray();
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorEquipContext);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_CombatBehaviorEquipContext = 2;
    }
    return &BSTSingletonImplicit_instance_CombatBehaviorEquipContext;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorEquipContext

// @f4 0x1410dfbc0  game/ai/combat/CombatBehaviorTreeNode.inl:357
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorEquipContext_SaveGame {
struct Context;
struct Arg;

void CombatBehaviorEquipContext_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeCreateContextNode_CombatBehaviorEquipContext_SaveGame(Context* context, Blob* apThread, Arg* apSaveGameBuffer)
{
    CombatBehaviorEquipContext_SaveGame(apThread->base + apThread->offset, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorEquipContext_SaveGame

// @f4 0x1410dfbe0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_ValueChildSelector {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_ValueChildSelector()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_ValueChildSelector

// @f4 0x1410dfbf0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorDynamicConditionalNode {
struct Context;
struct Arg;

void CombatBehaviorDynamicConditionalNode_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorDynamicConditionalNode(Context* context, Blob* apThread, Arg* apSaveGameBuffer)
{
    CombatBehaviorDynamicConditionalNode_SaveGame(apThread->base + apThread->offset, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorDynamicConditionalNode

// @f4 0x1410dfc10  game/ai/combat/CombatBehaviorTreeNode.inl:59
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_SaveGame()
{
}

// @f4 0x1410dfc20  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorEquipRangedWeapon {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorEquipRangedWeapon()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorEquipRangedWeapon

// @f4 0x1410dfc30  game/ai/combat/CombatBehaviorTreeNode.inl:59
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_SaveGame()
{
}

// @f4 0x1410dfc40  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_SaveGame {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_SaveGame()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_SaveGame

// @f4 0x1410dfc50  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_SaveGame {
struct Context;
struct Arg;

void CombatBehaviorSpawnParallel_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_SaveGame(Context* context, Blob* apThread, Arg* apSaveGameBuffer)
{
    CombatBehaviorSpawnParallel_SaveGame(apThread->base + apThread->offset, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_SaveGame

// @f4 0x1410dfc70  game/ai/combat/CombatBehaviorContext.h:55
namespace ns_CombatBehaviorContext_CombatBehaviorEquipContext_Update {
// Does nothing (an empty override or callback).
void CombatBehaviorContext_CombatBehaviorEquipContext_Update()
{
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorEquipContext_Update

// @f4 0x1410dfc80  game/ai/combat/CombatBehaviorTreeNode.inl:181
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_Update_CombatBehaviorEquipContext {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: PC_PDB_2019 0x1410dfc80
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee,
// bool (CombatBehaviorContextFlee::*)() const> > >::Update

// The game keeps the active behavior context holder in a thread-local pointer (its .tls offset is 0x8f0).
extern "C" __declspec(thread) void* CombatBehaviorController_pCurrentThread_global;

class CombatBehaviorThread;


// One entry of the context table: the low dword pair is unused here, the offset at +8 locates the context.
struct ContextEntry {
    uint64_t unk00;
    uint32_t offset;
    uint32_t unk0C;
};

// The context table: a base address the entry offsets are relative to, a flag word and the entry storage, which is
// either inline at +0x18 or a heap block whose pointer sits there.
struct ContextTable {
    uint8_t* base;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t flags;
    uint32_t unk14;
    union {
        ContextEntry* pHeap;
        ContextEntry inlineEntries[1];
    };
};

// The thread-local holder: the table pointer and the index of the context in use.
struct ContextHolder {
    uint8_t unk00[0x128];
    ContextTable* pTable;
    uint32_t index;
};

// The stored evaluation target of the expression.
template <class TContext, class TFunc>
class CombatBehaviorMemberFunc {
public:
    bool Evaluate(TContext* apContext) const { return (apContext->*pFunc)(); }

    TFunc pFunc;
};

// The expression wrapping the member function call.
template <class TMemberFunc>
class CombatBehaviorExpression {
public:
    template <class TContext>
    bool Evaluate(TContext* apContext) const { return m_MemberFunc.Evaluate(apContext); }

    TMemberFunc m_MemberFunc;
};

class CombatBehaviorThread {
public:
    void Ascend();

    uint8_t unk00[0x138];
    const CombatBehaviorTreeNode* pCurrentNode;   // 0x138
    const CombatBehaviorTreeNode* pPreviousNode;  // 0x140
    uint32_t eStatus;                             // 0x148
};


template <class TExpression>
class CombatBehaviorTreeNodeEvaluateFunction : public CombatBehaviorTreeNode {
public:
    virtual void Update(CombatBehaviorThread* apThread) const;

    TExpression Expression;
};

template <class TExpression>
void CombatBehaviorTreeNodeEvaluateFunction<TExpression>::Update(CombatBehaviorThread* apThread) const
{
    const CombatBehaviorTreeNode* pCurrentNode = apThread->pCurrentNode;
    ContextHolder* pHolder = static_cast<ContextHolder*>(CombatBehaviorController_pCurrentThread_global);
    uint32_t uiIndex = pHolder->index;
    ContextTable* pTable = pHolder->pTable;
    ContextEntry* pEntries = (pTable->flags & 0x80000000u) ? pTable->inlineEntries : pTable->pHeap;
    CombatBehaviorContextFlee* pContext = reinterpret_cast<CombatBehaviorContextFlee*>(pTable->base + pEntries[uiIndex].offset);
    if (!Expression.Evaluate(pContext))
        apThread->eStatus = 1;
    if (pCurrentNode == apThread->pCurrentNode)
        apThread->Ascend();
}

template class CombatBehaviorTreeNodeEvaluateFunction<
    CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee, bool (CombatBehaviorContextFlee::*)() const> > >;
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_Update_CombatBehaviorEquipContext

// @f4 0x1410dfd10  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_ValueChildSelector {
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Update_ValueChildSelector()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_ValueChildSelector

// @f4 0x1410dfd40  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorDynamicConditionalNode {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorDynamicConditionalNode_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorDynamicConditionalNode(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorDynamicConditionalNode(BehaviorThread* apThread)
{
    CombatBehaviorDynamicConditionalNode_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorDynamicConditionalNode

// @f4 0x1410dfd50  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorEquipObject_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_Update(BehaviorThread* apThread)
{
    CombatBehaviorEquipObject_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_Update

// @f4 0x1410dfd60  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipRangedWeapon_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorEquipObject_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipRangedWeapon_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipRangedWeapon_Update(BehaviorThread* apThread)
{
    CombatBehaviorEquipObject_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipRangedWeapon_Update

// @f4 0x1410dfd70  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorEquipSpell_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_Update(BehaviorThread* apThread)
{
    CombatBehaviorEquipSpell_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_Update

// @f4 0x1410dfd80  game/ai/combat/CombatBehaviorTreeNode.inl:38
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_Update()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}

// @f4 0x1410dfdb0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorParallel_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_Update(BehaviorThread* apThread)
{
    CombatBehaviorParallel_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_Update

// @f4 0x1410dfdc0  game/ai/combat/CombatBehaviorTreeNode.inl:271
namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorEquipContext {
// Thread-local slot that caches the current equip context node.
// src: reasoned name from the behavior-tree context-node role
extern "C" __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;

// CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorEquipContext: behavior-tree equip-context node hook (virtual slot 10).
// src: RTTI (?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorEquipContext)
void CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorEquipContext()
{
    void* context = CombatBehaviorController_pCurrentThread;
    CombatBehaviorController_pCurrentThread = context;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorEquipContext

// @f4 0x1410dfdf0  game/ai/combat/CombatBehaviorFlowControl.inl:65
namespace ns_CombatBehaviorChildSelector_ValueChildSelector_Validate {
bool CombatBehaviorNode_Validate(void* apThis);
bool ValueChildSelector_Validate(void* apThis);

bool CombatBehaviorChildSelector_ValueChildSelector_Validate(void* apNode)
{
	bool bA = CombatBehaviorNode_Validate(apNode);
	if (!ValueChildSelector_Validate(apNode))
		bA = false;
	return bA;
}
}   // namespace ns_CombatBehaviorChildSelector_ValueChildSelector_Validate

// @f4 0x1410dfe30  game/ai/combat/CombatBehaviorTreeNode.inl:231
// CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorEquipContext: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorEquipContext(void* self, void* other) { return *(int *)&((fields::CombatBehaviorTreeNode *)other)->uiChildCount == 1; }

// @f4 0x1410dfe40  game/ai/combat/CombatBehaviorTreeNode.inl:319
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorEquipContext_Validate {
// CombatBehaviorTreeCreateContextNode_CombatBehaviorEquipContext_Validate: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeCreateContextNode_CombatBehaviorEquipContext_Validate(void* self, void* apNode) { return *(int *)&((fields::CombatBehaviorTreeNode *)apNode)->uiChildCount == 1; }
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorEquipContext_Validate

// @f4 0x1410dfe50  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_ValueChildSelector {
// CombatBehaviorTreeNodeObjectBase_Validate_ValueChildSelector: a filter's test of an object: true when both CombatBehaviorNode_Validate and ValueChildSelector_Validate accept it (both are
// always asked). The filter's own fields are not used. The filter and the object are private stand-ins in own words.

struct TestedObject;

bool CombatBehaviorNode_Validate(TestedObject* object);
bool ValueChildSelector_Validate(TestedObject* object);

struct ObjectFilter
{
    bool CombatBehaviorTreeNodeObjectBase_Validate_ValueChildSelector(TestedObject* object);
};

bool ObjectFilter::CombatBehaviorTreeNodeObjectBase_Validate_ValueChildSelector(TestedObject* apNode)
{
    bool accepted = CombatBehaviorNode_Validate(apNode);
    if (!ValueChildSelector_Validate(apNode))
        accepted = false;
    return accepted;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_ValueChildSelector

// @f4 0x1410dfe90  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorDynamicConditionalNode {
extern void CombatBehaviorDynamicConditionalNode_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorDynamicConditionalNode(void*, void* apNode)
{
    CombatBehaviorDynamicConditionalNode_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorDynamicConditionalNode

// @f4 0x1410dfea0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_Validate {
class CombatBehaviorEquipObject;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_Validate

// @f4 0x1410dfeb0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorEquipRangedWeapon {
class CombatBehaviorEquipRangedWeapon;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorEquipRangedWeapon(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorEquipRangedWeapon

// @f4 0x1410dfec0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_Validate {
class CombatBehaviorEquipSpell;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_Validate

// @f4 0x1410dfed0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_Validate {
class CombatBehaviorPause;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_Validate

// @f4 0x1410dfee0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_Validate {
class CombatBehaviorSpawnParallel;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorNode_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is above 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is above 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorNode_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_Validate

// @f4 0x142abc800  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorActionTree {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorActionTree();
void atexit_atonexit(void (*function)());

struct Entry
{
    uint64_t value;
    uint8_t unknown008[0x8];
};

extern Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorActionTree()
{
    int count = 0x1fffff;
    Entry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject;
    do
    {
        --count;
        entry->value = 0;
        ++entry;
    } while (count >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorActionTree);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorActionTree

// @f4 0x142abc830  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorActionTree {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorActionTree()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorActionTree

// @f4 0x142abc840  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorActionTree {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorActionTree();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorActionTree()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorActionTree);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorActionTree

// @f4 0x142abc850  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorActionTree {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorActionTree();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorActionTree()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorActionTree);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorActionTree

// @f4 0x142abc860  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorActionTree {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorActionTree();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorActionTree()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorActionTree);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorActionTree

// @f4 0x142abc870  game/ai/combat/CombatBehaviorActionTree.cpp:132
namespace ns_init_ActionEquipmentSelectorTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeActionEquipmentSelector {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeActionEquipmentSelector ActionEquipmentSelectorTree;
// vtable of CombatBehaviorTreeActionEquipmentSelector (src: RTTI)
extern const void* const CombatBehaviorTreeActionEquipmentSelector_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_ActionEquipmentSelectorTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "ActionEquipmentSelector": dynamic initializer of the global CombatBehaviorTreeActionEquipmentSelector
void InitCombatBehaviorTreeActionEquipmentSelector()
{
    CombatBehaviorTree_ctor(&ActionEquipmentSelectorTree, "ActionEquipmentSelector");
    ActionEquipmentSelectorTree.vtable = CombatBehaviorTreeActionEquipmentSelector_vftable;
    atexit_atonexit(atexit_ActionEquipmentSelectorTree);
}
}   // namespace ns_init_ActionEquipmentSelectorTree

// @f4 0x142abc8b0  game/ai/combat/CombatBehaviorActionTree.cpp:47
namespace ns_init_ActionTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeAction {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeAction ActionTree;
// vtable of CombatBehaviorTreeAction (src: RTTI)
extern const void* const CombatBehaviorTreeAction_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_ActionTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "Action": dynamic initializer of the global CombatBehaviorTreeAction
void InitCombatBehaviorTreeAction()
{
    CombatBehaviorTree_ctor(&ActionTree, "Action");
    ActionTree.vtable = CombatBehaviorTreeAction_vftable;
    atexit_atonexit(atexit_ActionTree);
}
}   // namespace ns_init_ActionTree

// @f4 0x142abc8f0  game/ai/combat/CombatBehaviorActionTree.cpp:19
namespace ns_init_CombatActionResource {
class BSFixedString;

extern BSFixedString CombatActionResource;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_CombatActionResource();

// src: The initializer's string literal supplies the name.
void InitializeActionFixedString()
{
    BSFixedString_ctor_char(&CombatActionResource, "Action");
    atexit_atonexit(atexit_CombatActionResource);
}
}   // namespace ns_init_CombatActionResource

// @f4 0x142abc920  bscore/bscoremath.h:47
extern float DEG_1_CombatBehaviorActionTree;
extern float DEG_15_CombatBehaviorActionTree;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorActionTree()
{
    DEG_15_CombatBehaviorActionTree = DEG_1_CombatBehaviorActionTree * 15.0f;
}

// @f4 0x142abc940  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatBehaviorActionTree {
extern float DEG_TO_RAD_CombatBehaviorActionTree;
extern float DEG_1_CombatBehaviorActionTree;

void init_DEG_1_CombatBehaviorActionTree()
{
    DEG_1_CombatBehaviorActionTree = DEG_TO_RAD_CombatBehaviorActionTree;
}
}   // namespace ns_init_DEG_1_CombatBehaviorActionTree

// @f4 0x142abc960  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatBehaviorActionTree[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorActionTree()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorActionTree, 0);
}

// @f4 0x142abc970  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorActionTree {
extern float fHk2BSScaleSC_CombatBehaviorActionTree;
extern float fBS2HkScaleSC_CombatBehaviorActionTree;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorActionTree()
{
    fBS2HkScaleSC_CombatBehaviorActionTree = 1.0f / fHk2BSScaleSC_CombatBehaviorActionTree;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorActionTree

// @f4 0x142abc990  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorActionTree {
extern float DEG_15_CombatBehaviorActionTree;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorActionTree;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorActionTree()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorActionTree = DEG_15_CombatBehaviorActionTree;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorActionTree

// @f4 0x142abc9b0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorActionTree {
extern float DEG_1_CombatBehaviorActionTree;
extern float fSmallAngleS_CombatBehaviorActionTree;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorActionTree()
{
    fSmallAngleS_CombatBehaviorActionTree = DEG_1_CombatBehaviorActionTree;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorActionTree

// @f4 0x142abc9d0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorActionTree {
extern float DEG_1_CombatBehaviorActionTree;
extern float fSmallAngleSpeedS_CombatBehaviorActionTree;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorActionTree()
{
    fSmallAngleSpeedS_CombatBehaviorActionTree = DEG_1_CombatBehaviorActionTree;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorActionTree

// @f4 0x142abc9f0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorActionTree {
extern float fBS2HkScaleSC_CombatBehaviorActionTree;
extern float vBS2HkScaleSC_CombatBehaviorActionTree;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorActionTree;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorActionTree;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorActionTree()
{
	vBS2HkScaleSC_CombatBehaviorActionTree = fBS2HkScaleSC_CombatBehaviorActionTree;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorActionTree = fBS2HkScaleSC_CombatBehaviorActionTree;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorActionTree = fBS2HkScaleSC_CombatBehaviorActionTree;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorActionTree

// @f4 0x142abca20  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorActionTree {
extern float fHk2BSScaleSC_CombatBehaviorActionTree;
extern float vHk2BSScaleSC_CombatBehaviorActionTree;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorActionTree;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorActionTree;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorActionTree()
{
	vHk2BSScaleSC_CombatBehaviorActionTree = fHk2BSScaleSC_CombatBehaviorActionTree;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorActionTree = fHk2BSScaleSC_CombatBehaviorActionTree;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorActionTree = fHk2BSScaleSC_CombatBehaviorActionTree;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorActionTree

// @f4 0x142beb940
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorActionTree {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorActionTree

// @f4 0x142beb9a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorActionTree {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorActionTree()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorActionTree

// @f4 0x142beb9b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorActionTree {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorActionTree()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorActionTree

// @f4 0x142beb9c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorActionTree {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorActionTree()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorActionTree

// @f4 0x142beb9d0
namespace ns_atexit_ActionEquipmentSelectorTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionEquipmentSelectorTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_ActionEquipmentSelectorTree() { CombatBehaviorTree_dtor(&ActionEquipmentSelectorTree); }
}   // namespace ns_atexit_ActionEquipmentSelectorTree

// @f4 0x142beb9e0
namespace ns_atexit_ActionTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ActionTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_ActionTree() { CombatBehaviorTree_dtor(&ActionTree); }
}   // namespace ns_atexit_ActionTree

// @f4 0x142beb9f0
namespace ns_atexit_CombatActionResource {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatActionResource;
void BSFixedString_dtor(void *object);

void atexit_CombatActionResource() { BSFixedString_dtor(&CombatActionResource); }
}   // namespace ns_atexit_CombatActionResource

// @f4 0x142beba00
namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorEquipContext {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSTSingletonImplicit_instance_CombatBehaviorEquipContext;
void BSTArray_DestructItems_CombatStaticBlackboardMemberBase(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BSTSingletonImplicit_instance_CombatBehaviorEquipContext()
{
    if (BSTSingletonImplicit_instance_CombatBehaviorEquipContext.heap.data) {
        BSTArray_DestructItems_CombatStaticBlackboardMemberBase(&BSTSingletonImplicit_instance_CombatBehaviorEquipContext, 0, BSTSingletonImplicit_instance_CombatBehaviorEquipContext.base.size);
        BSTSingletonImplicit_instance_CombatBehaviorEquipContext.heap.Deallocate();
        BSTSingletonImplicit_instance_CombatBehaviorEquipContext.base.size = 0;
    }
    BSTArrayBase_dtor(&BSTSingletonImplicit_instance_CombatBehaviorEquipContext.base);
    BSTArrayHeapAllocator_dtor(&BSTSingletonImplicit_instance_CombatBehaviorEquipContext.heap);
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorEquipContext

// @f4 0x142beba60
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_CombatBehaviorEquipContext;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorEquipContext() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_CombatBehaviorEquipContext); }

// @f4 0x142beba70
namespace ns_atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorEquipContext {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorEquipContext;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorEquipContext() { BSFixedString_dtor(&CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorEquipContext); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorEquipContext

// @f4 0x142beba80
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_ValueChildSelector {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_ValueChildSelector;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_ValueChildSelector() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_ValueChildSelector); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_ValueChildSelector

// @f4 0x142beba90
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDynamicConditionalNode {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDynamicConditionalNode;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDynamicConditionalNode() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDynamicConditionalNode); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDynamicConditionalNode

// @f4 0x142bebaa0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipObject {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipObject;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipObject() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipObject); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipObject

// @f4 0x142bebab0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipRangedWeapon {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipRangedWeapon;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipRangedWeapon() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipRangedWeapon); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipRangedWeapon

// @f4 0x142bebac0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipSpell {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipSpell;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipSpell() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipSpell); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEquipSpell

// @f4 0x142bebad0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPause {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPause() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorPause

// @f4 0x142bebae0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSpawnParallel {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSpawnParallel;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSpawnParallel() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSpawnParallel); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSpawnParallel
