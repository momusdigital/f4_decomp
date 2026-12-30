// Functions of game/ai/combat/CombatBehaviorTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include "shared/ConstructedObject.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatBehaviorTreeLinkNode.h"

// @f4 0x1410c9390  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorTree_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorTree_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorTree_lambda_3917b636_operator_call

// @f4 0x1410c93e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorTree_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorTree_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorTree_lambda_4b841932_operator_call

// @f4 0x1410c9430  game/ai/combat/CombatBehaviorTree.cpp:44
namespace ns_CombatBehaviorTree_TreeBuilder_operator_comma {
struct Node
{
    Node* first;
    uint64_t unk08;
    Node* next;
};

struct NodeHolder
{
    Node* head;
};

struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

ItemArray* CombatBehaviorTree_TreeBuilder_operator_comma(ItemArray* array, NodeHolder* const& arBuilder)
{
    Node* node = arBuilder->head;
    while (node->next != 0)
        node = node->next;

    uint32_t index = array->AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(array), array->capacity,
                                             sizeof(Node*));
    if (index != UINT32_MAX)
    {
        Node** slot = static_cast<Node**>(array->data) + index;
        if (slot)
            *slot = node;
    }
    return array;
}
}   // namespace ns_CombatBehaviorTree_TreeBuilder_operator_comma

// @f4 0x1410c94c0  game/ai/combat/CombatBehaviorTree.cpp:58
namespace ns_CombatBehaviorTree_TreeBuilder_operator_index {
struct Object;
struct Type1_0;

struct Object
{
	Type1_0* p0;
};

struct Type1_0
{
	unsigned __int64 u0;
};

void CombatBehaviorTreeNode_AddChildren(unsigned __int64);

Object* CombatBehaviorTree_TreeBuilder_operator_index(Object* apThis)
{
	CombatBehaviorTreeNode_AddChildren(apThis->p0->u0);
	return apThis;
}
}   // namespace ns_CombatBehaviorTree_TreeBuilder_operator_index

// @f4 0x1410c94f0  game/ai/combat/CombatBehaviorTree.cpp:35
// src: REASONED reads the value at the referenced address.
uintptr_t ReadIndirectValue(const uintptr_t* const* reference) {
    return **reference;
}

// @f4 0x1410c9500  game/ai/combat/CombatBehaviorTree.cpp:21
namespace ns_CombatBehaviorTree_ctor {
extern "C" void* CombatBehaviorTree_vftable;
extern "C" void BSFixedString_ctor_char(void* self);
extern "C" void* BSTSingletonImplicit_CombatBehaviorTreeManager_QInstance();
extern "C" void CombatBehaviorTreeManager_RegisterBehaviorTree(void* self, void* obj);

struct CombatBehaviorTree {
    void* vtable;
    uint64_t Name_pData;
    CombatBehaviorTreeNode* pRoot;
};

extern "C" CombatBehaviorTree* CombatBehaviorTree_ctor(CombatBehaviorTree* self)
{
    self->vtable = &CombatBehaviorTree_vftable;
    BSFixedString_ctor_char(&self->Name_pData);
    self->pRoot = nullptr;
    void* obj = BSTSingletonImplicit_CombatBehaviorTreeManager_QInstance();
    CombatBehaviorTreeManager_RegisterBehaviorTree(obj, self);
    return self;
}
}   // namespace ns_CombatBehaviorTree_ctor

// @f4 0x1410c9550  game/ai/combat/CombatBehaviorTree.cpp:27
namespace ns_CombatBehaviorTree_dtor {
extern "C" void* CombatBehaviorTree_vftable;
extern "C" void BSFixedString_dtor(void* self);

struct CombatBehaviorTree {
    void* vtable;
    uint64_t Name_pData;
    CombatBehaviorTreeNode* pRoot;
};

extern "C" void CombatBehaviorTree_dtor(CombatBehaviorTree* self)
{
    self->vtable = &CombatBehaviorTree_vftable;
    void* p = self->pRoot;
    if (p != nullptr) {
        delete reinterpret_cast<CombatBehaviorTreeNode*>(p);
    }
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 8);
}
}   // namespace ns_CombatBehaviorTree_dtor

// @f4 0x1410c9590  game/ai/combat/CombatBehaviorTree.cpp:129
// Always true (a trivial override).
bool CombatBehaviorTree_ValidateTree()
{
    return true;
}

// @f4 0x1410c95a0  game/ai/combat/CombatBehaviorTree.cpp:68
namespace ns_CombatBehaviorTree_AddNode {
uint64_t BSFixedString_ctor_char(uint64_t);
void BSFixedString_operator_assign_2(uint64_t, uint64_t);
void BSFixedString_dtor(uint64_t);
void CombatBehaviorTree_TreeBuilder_ctor(uint64_t, uint64_t);

uint64_t CombatBehaviorTree_AddNode(uint64_t argument1,uint64_t apName,int64_t apNode)

{
  uint64_t value1;
  uint8_t auStackX_8 [8];

  value1 = BSFixedString_ctor_char((uint64_t)(auStackX_8));
  BSFixedString_operator_assign_2((uint64_t)(apNode + 8),(uint64_t)(value1));
  BSFixedString_dtor((uint64_t)(auStackX_8));
  CombatBehaviorTree_TreeBuilder_ctor((uint64_t)(argument1),(uint64_t)(apNode));
  return argument1;
}
}   // namespace ns_CombatBehaviorTree_AddNode

// @f4 0x1410c96b0  game/ai/combat/CombatBehaviorTree.cpp:85
namespace ns_CombatBehaviorTree_CreateTree {
// src: RTTI (CombatBehaviorTree, CombatBehaviorTreeNode and CombatBehaviorTreeRootNode vtables)

class CombatBehaviorTreeRootNode;

// Interned, reference-counted string; the pointer names the shared string block.
class BSFixedString
{
public:
    void Set(const char* value);
    const char* c_str() const;

    void* data;  // 0x00
};

// One node of a combat behavior tree.
class CombatBehaviorTreeNode
{
public:
    void* vtable;                       // 0x00
    BSFixedString name;                 // 0x08
    CombatBehaviorTreeNode* parent;     // 0x10
    CombatBehaviorTreeNode** children;  // 0x18
    uint32_t childCount;                // 0x20
    uint32_t unk24;                     // 0x24
};

// The single root node of a behavior tree; it owns the tree's top-level node.
class CombatBehaviorTreeRootNode : public CombatBehaviorTreeNode
{
};

// A named combat behavior tree: a root node plus the tree's debug name.
class CombatBehaviorTree
{
public:
    void* vtable;                      // 0x00
    BSFixedString name;                // 0x08
    CombatBehaviorTreeRootNode* root;  // 0x10

    void CreateTree(CombatBehaviorTreeNode* child);
};

extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;
extern "C" char CombatBehaviorTreeRootNode_vftable;

extern "C" void MemoryManager_UpdateInitState(void* manager, int32_t* state);
extern "C" void* MemoryManager_Allocate(void* manager, size_t size, uint32_t flags, uint32_t align);
extern "C" void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* node);
extern "C" void CombatBehaviorTreeNode_AddChild(CombatBehaviorTreeNode* node, CombatBehaviorTreeNode* child);
extern "C" BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* value);
extern "C" BSFixedString* BSFixedString_operator_assign_2(BSFixedString* first, BSFixedString* second);
extern "C" void BSFixedString_dtor(BSFixedString* string);
extern "C" const char* BSFixedString_QString(const BSFixedString* string);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Take a block from the shared memory manager, starting it on first use.
inline void* AllocateNode(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, 0);
}

// A new root node with the root vtable, or null when the heap is out of memory.
inline CombatBehaviorTreeRootNode* CreateRootNode()
{
    CombatBehaviorTreeRootNode* node = (CombatBehaviorTreeRootNode*)AllocateNode(sizeof(CombatBehaviorTreeRootNode));
    if (node)
    {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeRootNode_vftable;
    }
    else
        node = 0;
    return node;
}

inline void BSFixedString::Set(const char* value)
{
    BSFixedString storage;
    BSFixedString* temp = BSFixedString_ctor_char(&storage, value);
    BSFixedString_operator_assign_2(this, temp);
    BSFixedString_dtor(&storage);
}

inline const char* BSFixedString::c_str() const
{
    return BSFixedString_QString(this);
}

// Build the root node of this tree and hang the tree's top-level node under it.
void CombatBehaviorTree::CreateTree(CombatBehaviorTreeNode* apNode)
{
    this->root = CreateRootNode();

    char pname[0x104];
    FormatTextBuffer(pname, 0x104, "Root - %s", this->name.c_str());
    this->root->name.Set(pname);

    CombatBehaviorTreeNode_AddChild(this->root, apNode);
}
}   // namespace ns_CombatBehaviorTree_CreateTree

// @f4 0x1410c9930  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorTree_lambda_c1d547cb_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorTree_lambda_c1d547cb_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorTree_lambda_c1d547cb_operator_call

// @f4 0x1410c99b0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorTree_lambda_94f6421f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorTree_lambda_94f6421f_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorTree_lambda_94f6421f_operator_call

// @f4 0x1410c9a40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorTree_lambda_5ad85081_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatBehaviorTree_lambda_5ad85081_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorTree_lambda_5ad85081_operator_call

// @f4 0x1410c9a60  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorTree_lambda_5ad85081_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatBehaviorTree_lambda_5ad85081_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorTree_lambda_5ad85081_helper_func_cdecl

// @f4 0x1410c9ab0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorTree_lambda_765e1562_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorTree_lambda_765e1562_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorTree_lambda_765e1562_operator_call

// @f4 0x1410c9b00  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorTree_lambda_765e1562_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorTree_lambda_765e1562_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorTree_lambda_765e1562_helper_func_cdecl

// @f4 0x1410c9b90  bscore/BSTArray.inl:43
namespace ns_BSTArray_CombatBehaviorTreeNode_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_CombatBehaviorTreeNode_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_CombatBehaviorTreeNode_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_CombatBehaviorTreeNode_BSTArrayHeapAllocator_ctor

// @f4 0x1410c9bb0  game/ai/combat/CombatBehaviorTreeNode.h:308
namespace ns_CombatBehaviorTreeLinkNode_ctor {
extern "C" void* CombatBehaviorTreeLinkNode_vftable;
extern "C" void CombatBehaviorTreeNode_ctor(void* self);
extern "C" void BSFixedString_ctor_2(void* self, void* src);

struct CombatBehaviorTreeLinkNode {
    void* vtable;
    uint8_t unk08[0x20];
    uint8_t unk28[0x20];
};

extern "C" CombatBehaviorTreeLinkNode* CombatBehaviorTreeLinkNode_ctor(CombatBehaviorTreeLinkNode* self, void* arLinkName)
{
    CombatBehaviorTreeNode_ctor(self);
    self->vtable = &CombatBehaviorTreeLinkNode_vftable;
    BSFixedString_ctor_2(&self->unk28, arLinkName);
    return self;
}
}   // namespace ns_CombatBehaviorTreeLinkNode_ctor

// @f4 0x1410c9bf0
namespace ns_CombatBehaviorTreeRootNode_ctor {
// Base constructor of the object.
void CombatBehaviorTreeNode_ctor(ConstructedObject* object);

extern const char CombatBehaviorTreeRootNode_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* CombatBehaviorTreeRootNode_ctor(ConstructedObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeRootNode_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeRootNode_ctor

// @f4 0x1410c9c20  game/ai/combat/CombatBehaviorTree.h:33
namespace ns_CombatBehaviorTree_TreeBuilder_ctor {
struct TreeBuilder;
struct Elem1_0;

struct TreeBuilder
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned __int64 u0;
};

void BSTArrayHeapAllocator_ctor();
void BSTArrayBase_ctor(void*);

TreeBuilder* CombatBehaviorTree_TreeBuilder_ctor(TreeBuilder* apThis, unsigned __int64 apNode)
{
	BSTArrayHeapAllocator_ctor();
	BSTArrayBase_ctor(&apThis->k10);
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r2 = apThis->k10.AddUninitialized(kLocalm18, capacity2, 8);
	if ((unsigned int)r2 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r2)];
	if (!v1)
	{
	return apThis;
	}
	v1->u0 = apNode;
	return apThis;
	}
	return apThis;
}
}   // namespace ns_CombatBehaviorTree_TreeBuilder_ctor

// @f4 0x1410c9cb0
namespace ns_CombatBehaviorTreeLinkNode_dtor {

void BSFixedString_dtor(CombatBehaviorTreeLinkNode* obj);
void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeLinkNode* obj);

void CombatBehaviorTreeLinkNode_dtor(CombatBehaviorTreeLinkNode* obj)
{
    BSFixedString_dtor(reinterpret_cast<CombatBehaviorTreeLinkNode*>(reinterpret_cast<uintptr_t>(obj) + 0x28));
    CombatBehaviorTreeNode_dtor(obj);
}
}   // namespace ns_CombatBehaviorTreeLinkNode_dtor

// @f4 0x1410c9cf0
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSFixedString_dtor(void* ptr);
void CombatBehaviorTreeNode_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* CombatBehaviorTreeLinkNode_scalar_deleting_dtor(uint8_t* self, uint32_t flags) {
    BSFixedString_dtor(self + 40);
    CombatBehaviorTreeNode_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x1410c9d60
namespace ns_CombatBehaviorTreeRootNode_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorTreeRootNode;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeRootNode* object);  // CombatBehaviorTreeRootNode's destructor

// src: RTTI (slot 0 of CombatBehaviorTreeRootNode's vtable, .?AVCombatBehaviorTreeRootNode@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeRootNode* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeRootNode_scalar_deleting_dtor

// @f4 0x1410c9dc0  bscore/BSTArray.inl:584
namespace ns_BSTArray_CombatBehaviorTreeNode_BSTArrayHeapAllocator_Add {
struct CombatBehaviorTreeNode;  // CombatBehaviorTreeNode

// BSTArray<CombatBehaviorTreeNode*, BSTArrayHeapAllocator>
struct CombatBehaviorTreeNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(CombatBehaviorTreeNode* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t CombatBehaviorTreeNodePtrArray::Add(CombatBehaviorTreeNode* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(CombatBehaviorTreeNode*));
    if (index != (uint32_t)-1) {
        new (&static_cast<CombatBehaviorTreeNode**>(data)[index]) CombatBehaviorTreeNode*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_CombatBehaviorTreeNode_BSTArrayHeapAllocator_Add

// @f4 0x1410c9e20  bscore/BSTArray.inl:731
namespace ns_BSTArray_CombatBehaviorTreeNode_BSTArrayHeapAllocator_AddUninitialized {
struct CombatBehaviorTreeNode;  // CombatBehaviorTreeNode

// BSTArray<CombatBehaviorTreeNode*, BSTArrayHeapAllocator>
struct CombatBehaviorTreeNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CombatBehaviorTreeNodePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(CombatBehaviorTreeNode*));
}
}   // namespace ns_BSTArray_CombatBehaviorTreeNode_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x142abc030  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorTree {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorTree();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorTree() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorTree);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorTree

// @f4 0x142abc060  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorTree()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142abc070  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorTree {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorTree();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorTree()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorTree);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorTree

// @f4 0x142abc080  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorTree {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorTree();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorTree()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorTree);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorTree

// @f4 0x142abc090  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorTree();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorTree()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorTree);
}

// @f4 0x142abc0a0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatBehaviorTree {
extern float DEG_1_CombatBehaviorTree;
extern float DEG_15_CombatBehaviorTree;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorTree()
{
    DEG_15_CombatBehaviorTree = DEG_1_CombatBehaviorTree * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorTree

// @f4 0x142abc0c0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatBehaviorTree {
extern float DEG_TO_RAD_CombatBehaviorTree;
extern float DEG_1_CombatBehaviorTree;

void init_DEG_1_CombatBehaviorTree()
{
    DEG_1_CombatBehaviorTree = DEG_TO_RAD_CombatBehaviorTree;
}
}   // namespace ns_init_DEG_1_CombatBehaviorTree

// @f4 0x142abc0e0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatBehaviorTree[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorTree()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorTree, 0);
}

// @f4 0x142abc0f0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorTree {
extern float fHk2BSScaleSC_CombatBehaviorTree;
extern float fBS2HkScaleSC_CombatBehaviorTree;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorTree()
{
    fBS2HkScaleSC_CombatBehaviorTree = 1.0f / fHk2BSScaleSC_CombatBehaviorTree;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorTree

// @f4 0x142abc110  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorTree {
extern float DEG_15_CombatBehaviorTree;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorTree;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorTree()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorTree = DEG_15_CombatBehaviorTree;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorTree

// @f4 0x142abc130  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorTree {
extern float DEG_1_CombatBehaviorTree;
extern float fSmallAngleS_CombatBehaviorTree;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorTree()
{
    fSmallAngleS_CombatBehaviorTree = DEG_1_CombatBehaviorTree;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorTree

// @f4 0x142abc150  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorTree {
extern float DEG_1_CombatBehaviorTree;
extern float fSmallAngleSpeedS_CombatBehaviorTree;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorTree()
{
    fSmallAngleSpeedS_CombatBehaviorTree = DEG_1_CombatBehaviorTree;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorTree

// @f4 0x142abc170  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorTree {
extern float fBS2HkScaleSC_CombatBehaviorTree;
extern float vBS2HkScaleSC_CombatBehaviorTree;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorTree;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorTree;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorTree()
{
	vBS2HkScaleSC_CombatBehaviorTree = fBS2HkScaleSC_CombatBehaviorTree;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorTree = fBS2HkScaleSC_CombatBehaviorTree;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorTree = fBS2HkScaleSC_CombatBehaviorTree;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorTree

// @f4 0x142abc1a0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorTree {
extern float fHk2BSScaleSC_CombatBehaviorTree;
extern float vHk2BSScaleSC_CombatBehaviorTree;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorTree;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorTree;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorTree()
{
	vHk2BSScaleSC_CombatBehaviorTree = fHk2BSScaleSC_CombatBehaviorTree;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorTree = fHk2BSScaleSC_CombatBehaviorTree;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorTree = fHk2BSScaleSC_CombatBehaviorTree;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorTree

// @f4 0x142beb5a0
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

// @f4 0x142beb600
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorTree {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorTree()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorTree

// @f4 0x142beb610
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorTree {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorTree()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorTree

// @f4 0x142beb620
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorTree {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorTree()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorTree
