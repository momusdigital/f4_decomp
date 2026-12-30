// Functions of game/ai/combat/CombatBehaviorTreeNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <atomic>
#include <new>
#include <intrin.h>
#include "BSTArray.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/FixedString.h"
#include "types/CombatBehaviorTreeNode.h"

// @f4 0x1410cb7f0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* CombatBehaviorTreeNode_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1410cb810  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool CombatBehaviorTreeNode_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::CombatBehaviorTreeNode_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x1410cb850  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* CombatBehaviorTreeNode_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1410cb860  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorTreeNode_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorTreeNode_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorTreeNode_lambda_3917b636_operator_call

// @f4 0x1410cb8b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorTreeNode_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorTreeNode_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorTreeNode_lambda_4b841932_operator_call

// @f4 0x1410cb900  game/ai/combat/CombatBehaviorTreeNode.cpp:17
namespace ns_CombatBehaviorTreeNode_ctor {
void BSFixedString_ctor(FixedString *);

// src: RTTI identifies the CombatBehaviorTreeNode vtable installed by this constructor.
class CombatBehaviorTreeNode {
public:
  CombatBehaviorTreeNode();
  virtual ~CombatBehaviorTreeNode();

  FixedString name;
  CombatBehaviorTreeNode *parent;
  CombatBehaviorTreeNode **children;
  uint32_t count;
};

CombatBehaviorTreeNode::CombatBehaviorTreeNode() {
  BSFixedString_ctor(&name);
  parent = 0;
  children = 0;
  count = 0;
}
}   // namespace ns_CombatBehaviorTreeNode_ctor

// @f4 0x1410cb940  game/ai/combat/CombatBehaviorTreeNode.cpp:23
namespace ns_CombatBehaviorTreeNode_dtor {
extern "C" void* CombatBehaviorTreeNode_vftable;
extern "C" void BSFixedString_dtor(void* self);

struct CombatBehaviorTreeNode {
    void* vtable;
    uint8_t unk08[0x10];
    void** items;
    uint32_t count;
};

extern "C" void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNode* self)
{
    self->vtable = &CombatBehaviorTreeNode_vftable;
    uint32_t i = 0;
    if (self->count > 0) {
        do {
            void* item = self->items[i];
            if (item != nullptr) {
                void** vt = *reinterpret_cast<void***>(item);
                reinterpret_cast<void(*)(void*, int)>(vt[0])(item, 1);
            }
            ++i;
        } while (i < self->count);
    }
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 8);
}
}   // namespace ns_CombatBehaviorTreeNode_dtor

// @f4 0x1410cb9a0  game/ai/combat/CombatBehaviorTreeNode.cpp:28
namespace ns_CombatBehaviorTreeNode_GetName {
struct CombatBehaviorTreeNode {
    uint64_t unk00;
    uint8_t unk08;
};

void* CombatBehaviorTreeNode_GetName(CombatBehaviorTreeNode* self) {
    return &self->unk08;
}
}   // namespace ns_CombatBehaviorTreeNode_GetName

// @f4 0x1410cb9b0  game/ai/combat/CombatBehaviorTreeNode.cpp:29
class DispatchInterface_7 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t BSFixedString_QString(uint64_t);

uint64_t CombatBehaviorTreeNode_GetDisplayName(uint64_t self)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_7*>(self)->Invoke();
    const uint64_t callResult2 = BSFixedString_QString(callResult1);
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(callResult2);
    if (value4 != 0x21) {
        return callResult2;
    }
    return (callResult2 + 1);
}

// @f4 0x1410cbb40  game/ai/combat/CombatBehaviorTreeNode.cpp:86
struct CombatBehaviorTreeNode_FindChild_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t* unk18;
    uint32_t unk20;
    uint32_t unk24;
};

extern "C" void* CombatBehaviorTreeNode_FindChild(CombatBehaviorTreeNode_FindChild_Struct* self, uint64_t* keyPtr)
{
    uint32_t count = self->unk20;
    uint32_t index = 0;
    if (count != 0) {
        uint64_t* items = self->unk18;
        uint64_t key = *keyPtr;
        uint64_t* item = items;
        do {
            if (*(uint64_t*)(*item + 8) == key) {
                if (index != 0xFFFFFFFF) {
                    return (void*)items[index];
                }
                return nullptr;
            }
            ++index;
            ++item;
        } while (index < count);
    }
    return nullptr;
}

// @f4 0x1410cbb80  game/ai/combat/CombatBehaviorTreeNode.cpp:95
struct Cls {
    uint8_t unk00[0x18];
    void** unk18;
    uint32_t unk20;
};

extern "C" int CombatBehaviorTreeNode_FindChildIndex(Cls* self, void** key)
{
    uint32_t count = self->unk20;
    uint32_t idx = 0;
    if (count != 0) {
        void* k = *key;
        void** p = self->unk18;
        do {
            void* entry = *p;
            if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(entry) + 8) == k) {
                return static_cast<int>(idx);
            }
            ++idx;
            ++p;
        } while (idx < count);
    }
    return -1;
}

// @f4 0x1410cbbc0  game/ai/combat/CombatBehaviorTreeNode.cpp:30
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNode_Enter()
{
}

// @f4 0x1410cbbd0  game/ai/combat/CombatBehaviorTreeNode.cpp:31
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNode_Exit()
{
}

// @f4 0x1410cbbe0  game/ai/combat/CombatBehaviorTreeNode.cpp:32
namespace ns_CombatBehaviorTreeNode_Update {
class CombatBehaviorTreeCreateContextNodeBase;

struct CombatBehaviorThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 4 of CombatBehaviorTreeCreateContextNodeBase's vtable) and a reasoned name: the node is done, so the behavior thread it
// was given goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeCreateContextNodeBase* node, CombatBehaviorThread* apThread)
{
    CombatBehaviorThread_Ascend(apThread);
}
}   // namespace ns_CombatBehaviorTreeNode_Update

// @f4 0x1410cbbf0  game/ai/combat/CombatBehaviorTreeNode.cpp:33
namespace ns_CombatBehaviorTreeNode_Abort {
class CombatBehaviorTreeCreateContextNodeBase;

struct CombatBehaviorThread;

// Moves a behavior thread to the current node's parent node.
void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// Ends this node: the behavior thread it was given goes back to the parent node.
void CombatBehaviorTreeNode_Abort(CombatBehaviorTreeCreateContextNodeBase* node, CombatBehaviorThread* apThread)
{
    CombatBehaviorThread_Ascend(apThread);
}
}   // namespace ns_CombatBehaviorTreeNode_Abort

// @f4 0x1410cbc00  game/ai/combat/CombatBehaviorTreeNode.cpp:34
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNode_SaveGame()
{
}

// @f4 0x1410cbc10  game/ai/combat/CombatBehaviorTreeNode.cpp:35
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNode_LoadGame()
{
}

// @f4 0x1410cbc20  game/ai/combat/CombatBehaviorTreeNode.cpp:36
namespace ns_CombatBehaviorTreeNode_Validate {
class CombatBehaviorTreeCreateContextNodeBase;

bool CombatBehaviorTreeNode_Validate(const CombatBehaviorTreeCreateContextNodeBase*)
{
    return true;
}
}   // namespace ns_CombatBehaviorTreeNode_Validate

// @f4 0x1410cbc30  game/ai/combat/CombatBehaviorTreeNode.cpp:77
namespace ns_CombatBehaviorTreeNode_SetParent {
struct CombatBehaviorTreeNode {
    uint64_t unk00;
    uint64_t Name;
    void* pParent;
    void SetParent(CombatBehaviorTreeNode* value);
};

void CombatBehaviorTreeNode::SetParent(CombatBehaviorTreeNode* apParent) {
    pParent = apParent;
}
}   // namespace ns_CombatBehaviorTreeNode_SetParent

// @f4 0x1410cbc40  game/ai/combat/CombatBehaviorTreeNode.cpp:220
namespace ns_CombatBehaviorTreeWrapperNode_GetName {
// CombatBehaviorTreeWrapperNode_GetName: calls virtual function 1 of the object held at +0x28.
// src: reasoned (name unknown)
class CombatBehaviorTreeNode {
public:
    virtual void Unk00();
    virtual void GetName();  // 08
};

struct CombatBehaviorTreeWrapperNode {
    uint64_t unk00;  // 00
    uint64_t Name;  // 08
    uint64_t pParent;  // 10
    uint64_t pChildArray;  // 18
    uint64_t unk20;  // 20
    CombatBehaviorTreeNode* inner;  // 28

    void CombatBehaviorTreeWrapperNode_GetName();
};

void CombatBehaviorTreeWrapperNode::CombatBehaviorTreeWrapperNode_GetName()
{
    inner->GetName();
}
}   // namespace ns_CombatBehaviorTreeWrapperNode_GetName

// @f4 0x1410cbc60  game/ai/combat/CombatBehaviorTreeNode.cpp:221
namespace ns_CombatBehaviorTreeWrapperNode_Enter {
// CombatBehaviorTreeWrapperNode_Enter: calls virtual function 2 of the object held at +0x28.
// src: reasoned (name unknown)
class CombatBehaviorTreeNode {
public:
    virtual void Unk00();
    virtual void GetName();
    virtual void Enter();  // 10
};

struct CombatBehaviorTreeWrapperNode {
    uint64_t unk00;  // 00
    uint64_t Name;  // 08
    uint64_t pParent;  // 10
    uint64_t pChildArray;  // 18
    uint64_t unk20;  // 20
    CombatBehaviorTreeNode* inner;  // 28

    void CombatBehaviorTreeWrapperNode_Enter();
};

void CombatBehaviorTreeWrapperNode::CombatBehaviorTreeWrapperNode_Enter()
{
    inner->Enter();
}
}   // namespace ns_CombatBehaviorTreeWrapperNode_Enter

// @f4 0x1410cbc80  game/ai/combat/CombatBehaviorTreeNode.cpp:222
namespace ns_CombatBehaviorTreeWrapperNode_Exit {
// CombatBehaviorTreeWrapperNode_Exit: calls virtual function 3 of the object held at +0x28.
// src: reasoned (name unknown)
class CombatBehaviorTreeNode {
public:
    virtual void Unk00();
    virtual void GetName();
    virtual void Enter();
    virtual void Exit();  // 18
};

struct CombatBehaviorTreeWrapperNode {
    uint64_t unk00;  // 00
    uint64_t Name;  // 08
    uint64_t pParent;  // 10
    uint64_t pChildArray;  // 18
    uint64_t unk20;  // 20
    CombatBehaviorTreeNode* inner;  // 28

    void CombatBehaviorTreeWrapperNode_Exit();
};

void CombatBehaviorTreeWrapperNode::CombatBehaviorTreeWrapperNode_Exit()
{
    inner->Exit();
}
}   // namespace ns_CombatBehaviorTreeWrapperNode_Exit

// @f4 0x1410cbca0  game/ai/combat/CombatBehaviorTreeNode.cpp:223
namespace ns_CombatBehaviorTreeWrapperNode_Update {
// CombatBehaviorTreeWrapperNode_Update: calls virtual function 4 of the object held at +0x28.
// src: reasoned (name unknown)
class CombatBehaviorTreeNode {
public:
    virtual void Unk00();
    virtual void GetName();
    virtual void Enter();
    virtual void Exit();
    virtual void Update();  // 20
};

struct CombatBehaviorTreeWrapperNode {
    uint64_t unk00;  // 00
    uint64_t Name;  // 08
    uint64_t pParent;  // 10
    uint64_t pChildArray;  // 18
    uint64_t unk20;  // 20
    CombatBehaviorTreeNode* inner;  // 28

    void CombatBehaviorTreeWrapperNode_Update();
};

void CombatBehaviorTreeWrapperNode::CombatBehaviorTreeWrapperNode_Update()
{
    inner->Update();
}
}   // namespace ns_CombatBehaviorTreeWrapperNode_Update

// @f4 0x1410cbcc0  game/ai/combat/CombatBehaviorTreeNode.cpp:224
namespace ns_CombatBehaviorTreeWrapperNode_Abort {
// CombatBehaviorTreeWrapperNode_Abort: calls virtual function 5 of the object held at +0x28.
// src: reasoned (name unknown)
class CombatBehaviorTreeNode {
public:
    virtual void Unk00();
    virtual void GetName();
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Abort();  // 28
};

struct CombatBehaviorTreeWrapperNode {
    uint64_t unk00;  // 00
    uint64_t Name;  // 08
    uint64_t pParent;  // 10
    uint64_t pChildArray;  // 18
    uint64_t unk20;  // 20
    CombatBehaviorTreeNode* inner;  // 28

    void CombatBehaviorTreeWrapperNode_Abort();
};

void CombatBehaviorTreeWrapperNode::CombatBehaviorTreeWrapperNode_Abort()
{
    inner->Abort();
}
}   // namespace ns_CombatBehaviorTreeWrapperNode_Abort

// @f4 0x1410cbce0  game/ai/combat/CombatBehaviorTreeNode.cpp:226
namespace ns_CombatBehaviorTreeWrapperNode_SaveGame {
// CombatBehaviorTreeWrapperNode_SaveGame: calls virtual function 6 of the object held at +0x28.
// src: reasoned (name unknown)
class CombatBehaviorTreeNode {
public:
    virtual void Unk00();
    virtual void GetName();
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Abort();
    virtual void SaveGame();  // 30
};

struct CombatBehaviorTreeWrapperNode {
    uint64_t unk00;  // 00
    uint64_t Name;  // 08
    uint64_t pParent;  // 10
    uint64_t pChildArray;  // 18
    uint64_t unk20;  // 20
    CombatBehaviorTreeNode* inner;  // 28

    void CombatBehaviorTreeWrapperNode_SaveGame();
};

void CombatBehaviorTreeWrapperNode::CombatBehaviorTreeWrapperNode_SaveGame()
{
    inner->SaveGame();
}
}   // namespace ns_CombatBehaviorTreeWrapperNode_SaveGame

// @f4 0x1410cbd00  game/ai/combat/CombatBehaviorTreeNode.cpp:227
namespace ns_CombatBehaviorTreeWrapperNode_LoadGame {
// CombatBehaviorTreeWrapperNode_LoadGame: calls virtual function 7 of the object held at +0x28.
// src: reasoned (name unknown)
class CombatBehaviorTreeNode {
public:
    virtual void Unk00();
    virtual void GetName();
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Abort();
    virtual void SaveGame();
    virtual void LoadGame();  // 38
};

struct CombatBehaviorTreeWrapperNode {
    uint64_t unk00;  // 00
    uint64_t Name;  // 08
    uint64_t pParent;  // 10
    uint64_t pChildArray;  // 18
    uint64_t unk20;  // 20
    CombatBehaviorTreeNode* inner;  // 28

    void CombatBehaviorTreeWrapperNode_LoadGame();
};

void CombatBehaviorTreeWrapperNode::CombatBehaviorTreeWrapperNode_LoadGame()
{
    inner->LoadGame();
}
}   // namespace ns_CombatBehaviorTreeWrapperNode_LoadGame

// @f4 0x1410cbd20  game/ai/combat/CombatBehaviorTreeNode.cpp:233
namespace ns_CombatBehaviorTreeWrapperNode_Validate {
// CombatBehaviorTreeWrapperNode_Validate: calls virtual function 8 of the object held at +0x28.
// src: reasoned (name unknown)
class CombatBehaviorTreeNode {
public:
    virtual void Unk00();
    virtual void GetName();
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Abort();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Validate();  // 40
};

struct CombatBehaviorTreeWrapperNode {
    uint64_t unk00;  // 00
    uint64_t Name;  // 08
    uint64_t pParent;  // 10
    uint64_t pChildArray;  // 18
    uint64_t unk20;  // 20
    CombatBehaviorTreeNode* inner;  // 28

    void CombatBehaviorTreeWrapperNode_Validate();
};

void CombatBehaviorTreeWrapperNode::CombatBehaviorTreeWrapperNode_Validate()
{
    inner->Validate();
}
}   // namespace ns_CombatBehaviorTreeWrapperNode_Validate

// @f4 0x1410cbd40  game/ai/combat/CombatBehaviorTreeNode.cpp:126
namespace ns_CombatBehaviorTreeRootNode_Enter {
class CombatBehaviorTreeRootNode;
struct CombatBehaviorThread;
struct Object2;

struct CombatBehaviorThread
{
    void* Stack_pBuffer; // +0x0
    uint8_t pad8[0x4];
    int32_t Stack_uiSize; // +0xc
    uint8_t pad10[0x130];
    CombatBehaviorTreeNode* pPreviousNode; // +0x140
};

struct Object2
{
    void* __restrict m0; // +0x0
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread*, unsigned int);
void CombatBehaviorThread_Descend_uint(CombatBehaviorThread*, unsigned int);

void CombatBehaviorTreeRootNode_Enter(const CombatBehaviorTreeRootNode* apArg1, CombatBehaviorThread* apThread)
{
    int value = apThread->Stack_uiSize + 8;
    void* __restrict value2 = apThread->pPreviousNode;
    CombatBehaviorStack_CheckBuffer(apThread, 8 + (&apThread->Stack_uiSize)[0]);
    int value3;
    value3 = (&apThread->Stack_uiSize)[0];
    apThread->Stack_uiSize = value;
    Object2* __restrict sub = (Object2*)((uint8_t*)apThread->Stack_pBuffer + ((unsigned __int64)(unsigned int)value3));
    sub->m0 = value2;
    CombatBehaviorThread_Descend_uint(apThread, 0);
}
}   // namespace ns_CombatBehaviorTreeRootNode_Enter

// @f4 0x1410cbda0  game/ai/combat/CombatBehaviorTreeNode.cpp:136
uint64_t CombatBehaviorThread_Ascend_CombatBehaviorTreeNode(uint64_t, uint64_t);

uint64_t CombatBehaviorTreeRootNode_Update(uint64_t self, uint64_t apThread)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(apThread + 0xc);
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(apThread);
    const uint64_t value171 = *reinterpret_cast<const uint64_t*>(static_cast<uint64_t>((value1 + 0xfffffff8u)) + value41);
    *reinterpret_cast<uint32_t*>(apThread + 0xc) = (value1 + 0xfffffff8u);
    return CombatBehaviorThread_Ascend_CombatBehaviorTreeNode(apThread, value171);
}

// @f4 0x1410cbdd0  game/ai/combat/CombatBehaviorTreeNode.cpp:236
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
};


void CombatBehaviorTreeRootNode_Abort(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s4();
    return;
}

// @f4 0x1410cbde0  game/ai/combat/CombatBehaviorTreeNode.cpp:146
namespace ns_CombatBehaviorTreeRootNode_Validate {
// Whether a node can be the root of a combat behavior tree: it has exactly one child (the count at +0x20) and no parent (+0x10).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.


// src: RTTI (CombatBehaviorTreeRootNode)
class CombatBehaviorTreeRootNode : public CombatBehaviorTreeNode
{
public:
    bool Validate(const CombatBehaviorTreeNode* node);
};

bool CombatBehaviorTreeRootNode::Validate(const CombatBehaviorTreeNode* apNode)
{
    return apNode->uiChildCount == 1 && !apNode->pParent;
}
}   // namespace ns_CombatBehaviorTreeRootNode_Validate

// @f4 0x1410cbe00  game/ai/combat/CombatBehaviorTreeNode.cpp:164
// Does nothing (an empty override or callback).
void CombatBehaviorTreeRootNode_SaveGame()
{
}

// @f4 0x1410cbe10  game/ai/combat/CombatBehaviorTreeNode.cpp:174
namespace ns_CombatBehaviorTreeRootNode_LoadGame {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);

struct CombatBehaviorTreeRootNode_LoadGame_Struct {
    uint8_t* data;
    uint32_t unk08;
    uint32_t offset;
    uint8_t unk10[0x130];
    uint64_t value;
};

extern "C" void CombatBehaviorTreeRootNode_LoadGame(CombatBehaviorTreeRootNode_LoadGame_Struct* self, CombatBehaviorTreeRootNode_LoadGame_Struct* apThread)
{
    uint32_t newOffset = apThread->offset + 8;
    uint64_t value = apThread->value;
    CombatBehaviorStack_CheckBuffer(apThread, newOffset);
    uint32_t oldOffset = apThread->offset;
    apThread->offset = newOffset;
    uint64_t* slot = reinterpret_cast<uint64_t*>(apThread->data + oldOffset);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    *slot = value;
}
}   // namespace ns_CombatBehaviorTreeRootNode_LoadGame

// @f4 0x1410cbe60  game/ai/combat/CombatBehaviorTreeNode.cpp:237
namespace ns_CombatBehaviorTreeRootNode_GetType {
struct BSFixedString;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);

struct BSFixedString
{
    const char* pData;

    explicit BSFixedString(const char* name) throw()
    {
        BSFixedString_ctor_char(this, name);
    }
};

extern BSFixedString CombatBehaviorTreeRootNode_GetClassType_type;
extern uint32_t CombatBehaviorTreeRootNode_GetClassType_local_static_guard;
void atexit_CombatBehaviorTreeRootNode_GetClassType_type();

int atexit_atonexit(void (*cleanup)());

BSFixedString* CombatBehaviorTreeRootNode_GetType()
{
    const uint32_t initialized = 1;
    if (!(CombatBehaviorTreeRootNode_GetClassType_local_static_guard & initialized))
    {
        CombatBehaviorTreeRootNode_GetClassType_local_static_guard |= initialized;
        BSFixedString* name = new (&CombatBehaviorTreeRootNode_GetClassType_type) BSFixedString("CombatBehaviorTreeRootNode");
        atexit_atonexit(atexit_CombatBehaviorTreeRootNode_GetClassType_type);
    }
    return &CombatBehaviorTreeRootNode_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeRootNode_GetType

// @f4 0x1410cbec0  game/ai/combat/CombatBehaviorTreeNode.cpp:183
namespace ns_CombatBehaviorTreeLinkNode_Enter {
extern uint8_t *CombatController_GetBehaviorTree(void *table, const void *key);
extern uint32_t CombatBehaviorThread_Descend_CombatBehaviorTreeNode(void *state, void *linkedNode);
extern uint32_t CombatBehaviorThread_Ascend(void *state);

// src: RTTI CombatBehaviorTreeLinkNode; reasoned resolution of a linked node.
uint32_t ResolveCombatBehaviorLink(const void *node, void *apThread) {
  uint8_t *data = static_cast<uint8_t *>(apThread);
  uint8_t *context = *reinterpret_cast<uint8_t **>(data + 0x158);
  void *table = *reinterpret_cast<void **>(context + 0x68);
  uint8_t *entry = CombatController_GetBehaviorTree(
      table, static_cast<const uint8_t *>(node) + 0x28);
  if (entry) {
    void *linkedNode = *reinterpret_cast<void **>(entry + 0x10);
    if (linkedNode)
      return CombatBehaviorThread_Descend_CombatBehaviorTreeNode(apThread, linkedNode);
  }
  *reinterpret_cast<uint32_t *>(data + 0x148) = 1;
  return CombatBehaviorThread_Ascend(apThread);
}
}   // namespace ns_CombatBehaviorTreeLinkNode_Enter

// @f4 0x1410cbf20  game/ai/combat/CombatBehaviorTreeNode.cpp:199
namespace ns_CombatBehaviorTreeLinkNode_Validate {
// src: RTTI (CombatBehaviorTreeLinkNode). Virtual slot 8: valid when the argument has no pending entries (+0x20)
// and the linked tree named at +0x28 exists in the tree registry (BSTSingletonImplicit_CombatBehaviorTreeManager_QInstance, looked up by CombatBehaviorTreeManager_FindTree).
// Real names unknown.

struct TreeRegistry;
TreeRegistry* BSTSingletonImplicit_CombatBehaviorTreeManager_QInstance();
void* CombatBehaviorTreeManager_FindTree(TreeRegistry* registry, const void* name);


// src: RTTI (CombatBehaviorTreeLinkNode)
class CombatBehaviorTreeLinkNode
{
public:
    virtual void Unk00();
    virtual void GetName();
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Abort();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual bool Validate(const CombatBehaviorTreeNode* argument);   // slot 8

    char unk08[0x28 - 0x08];
    char treeName[8];   // 28
};

bool CombatBehaviorTreeLinkNode::Validate(const CombatBehaviorTreeNode* apNode)
{
    bool valid = true;
    if (apNode->uiChildCount != 0)
        valid = false;
    if (!CombatBehaviorTreeManager_FindTree(BSTSingletonImplicit_CombatBehaviorTreeManager_QInstance(), treeName))
        valid = false;
    return valid;
}
}   // namespace ns_CombatBehaviorTreeLinkNode_Validate

// @f4 0x1410cbf80  game/ai/combat/CombatBehaviorTreeNode.cpp:238
namespace ns_CombatBehaviorTreeLinkNode_GetType {
extern int CombatBehaviorTreeLinkNode_GetClassType_local_static_guard;
extern unsigned char CombatBehaviorTreeLinkNode_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeLinkNode_GetClassType_type();

void* CombatBehaviorTreeLinkNode_GetType()
{
    if ((CombatBehaviorTreeLinkNode_GetClassType_local_static_guard & 1) == 0)
    {
        CombatBehaviorTreeLinkNode_GetClassType_local_static_guard = CombatBehaviorTreeLinkNode_GetClassType_local_static_guard | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeLinkNode_GetClassType_type, "CombatBehaviorTreeLinkNode");
        atexit_atonexit(atexit_CombatBehaviorTreeLinkNode_GetClassType_type);
    }
    return CombatBehaviorTreeLinkNode_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeLinkNode_GetType

// @f4 0x1410cbff0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorTreeNode_lambda_2660f225_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorTreeNode_lambda_2660f225_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorTreeNode_lambda_2660f225_operator_call

// @f4 0x1410cc070  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorTreeNode_lambda_aad59316_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x1410cc100  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorTreeNode_lambda_c8794a27_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatBehaviorTreeNode_lambda_c8794a27_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorTreeNode_lambda_c8794a27_operator_call

// @f4 0x1410cc120  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorTreeNode_lambda_c8794a27_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatBehaviorTreeNode_lambda_c8794a27_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorTreeNode_lambda_c8794a27_helper_func_cdecl

// @f4 0x1410cc170  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorTreeNode_lambda_96a1ecbf_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatBehaviorTreeNode_lambda_96a1ecbf_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_CombatBehaviorTreeNode_lambda_96a1ecbf_operator_call

// @f4 0x1410cc1c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorTreeNode_lambda_96a1ecbf_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorTreeNode_lambda_96a1ecbf_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorTreeNode_lambda_96a1ecbf_helper_func_cdecl

// @f4 0x1410cc2c0  game/ai/combat/CombatBehaviorStack.inl:150
namespace ns_CombatBehaviorStack_StoreData_CombatBehaviorTreeNode {
struct CombatBehaviorTreeNode;

typedef const CombatBehaviorTreeNode* NodePtr;

class CombatBehaviorStack {
public:
    void CheckBuffer(uint32_t size);
    void StoreData(const NodePtr* data);

    void* m_buffer;
    uint32_t m_capacity;
    uint32_t m_size;
};

void CombatBehaviorStack::StoreData(const NodePtr* arData)
{
    uint32_t newSize = m_size + sizeof(NodePtr);
    CheckBuffer(newSize);
    uint32_t pos = m_size;
    m_size = newSize;
    NodePtr* __restrict dest = (NodePtr*)((char*)m_buffer + pos);
    *dest = *arData;
}
}   // namespace ns_CombatBehaviorStack_StoreData_CombatBehaviorTreeNode

// @f4 0x1410cc310
namespace ns_CombatBehaviorTreeNode_scalar_deleting_dtor {
extern "C" const void* const CombatBehaviorTreeNode_vftable[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

struct DeletingMember
{
    virtual ~DeletingMember();
};

// src: RTTI
class BSFixedString
{
public:
    uint64_t pData;
    ~BSFixedString();
};

struct CombatBehaviorTreeNode
{
    const void* const* vtable;
    BSFixedString Name;
    uint64_t pParent;
    DeletingMember** pChildArray;
    uint32_t uiChildCount;
};
void MemoryManager_UpdateInitState(void*,int*);
void MemoryManager_Deallocate(uint64_t* heap, CombatBehaviorTreeNode* object, int mode);

CombatBehaviorTreeNode* CombatBehaviorTreeNode_scalar_deleting_dtor(CombatBehaviorTreeNode* object, uint32_t flags)
{
    object->vtable = CombatBehaviorTreeNode_vftable;

    for (uint32_t index = 0; index < object->uiChildCount; ++index)
    {
        DeletingMember* child = object->pChildArray[index];
        if (child)
            delete child;
    }

    object->Name.~BSFixedString();

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(reinterpret_cast<uint64_t*>(&MemoryManager_Instance_cbuffer), object, 0);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNode_scalar_deleting_dtor

// @f4 0x1410cc3b0  game/ai/combat/CombatBehaviorTreeNode.h:314
extern int CombatBehaviorTreeLinkNode_GetClassType_local_static_guard;
extern unsigned char CombatBehaviorTreeLinkNode_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeLinkNode_GetClassType_type();

void* CombatBehaviorTreeLinkNode_GetClassType()
{
    if ((CombatBehaviorTreeLinkNode_GetClassType_local_static_guard & 1) == 0)
    {
        CombatBehaviorTreeLinkNode_GetClassType_local_static_guard = CombatBehaviorTreeLinkNode_GetClassType_local_static_guard | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeLinkNode_GetClassType_type, "CombatBehaviorTreeLinkNode");
        atexit_atonexit(atexit_CombatBehaviorTreeLinkNode_GetClassType_type);
    }
    return CombatBehaviorTreeLinkNode_GetClassType_type;
}

// @f4 0x1410cc410  game/ai/combat/CombatBehaviorTreeNode.h:301
namespace ns_CombatBehaviorTreeRootNode_GetClassType {
extern int CombatBehaviorTreeRootNode_GetClassType_local_static_guard;
extern unsigned char CombatBehaviorTreeRootNode_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeRootNode_GetClassType_type();

void* CombatBehaviorTreeRootNode_GetClassType()
{
    if ((CombatBehaviorTreeRootNode_GetClassType_local_static_guard & 1) == 0)
    {
        CombatBehaviorTreeRootNode_GetClassType_local_static_guard = CombatBehaviorTreeRootNode_GetClassType_local_static_guard | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeRootNode_GetClassType_type, "CombatBehaviorTreeRootNode");
        atexit_atonexit(atexit_CombatBehaviorTreeRootNode_GetClassType_type);
    }
    return CombatBehaviorTreeRootNode_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeRootNode_GetClassType

// @f4 0x142abc3b0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorTreeNode {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorTreeNode();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorTreeNode() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorTreeNode);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorTreeNode

// @f4 0x142abc3e0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorTreeNode()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142abc3f0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorTreeNode();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorTreeNode()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorTreeNode);
}

// @f4 0x142abc400  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorTreeNode {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorTreeNode();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorTreeNode()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorTreeNode);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorTreeNode

// @f4 0x142abc410  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorTreeNode {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorTreeNode();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorTreeNode()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorTreeNode);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorTreeNode

// @f4 0x142abc420  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatBehaviorTreeNode {
extern float DEG_1_CombatBehaviorTreeNode;
extern float DEG_15_CombatBehaviorTreeNode;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorTreeNode()
{
    DEG_15_CombatBehaviorTreeNode = DEG_1_CombatBehaviorTreeNode * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorTreeNode

// @f4 0x142abc440  bscore/bscoremath.h:44
extern float DEG_TO_RAD_CombatBehaviorTreeNode;
extern float DEG_1_CombatBehaviorTreeNode;

void init_DEG_1_CombatBehaviorTreeNode()
{
    DEG_1_CombatBehaviorTreeNode = DEG_TO_RAD_CombatBehaviorTreeNode;
}

// @f4 0x142abc460  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatBehaviorTreeNode[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorTreeNode()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorTreeNode, 0);
}

// @f4 0x142abc470  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorTreeNode {
extern float fHk2BSScaleSC_CombatBehaviorTreeNode;
extern float fBS2HkScaleSC_CombatBehaviorTreeNode;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorTreeNode()
{
    fBS2HkScaleSC_CombatBehaviorTreeNode = 1.0f / fHk2BSScaleSC_CombatBehaviorTreeNode;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorTreeNode

// @f4 0x142abc490  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorTreeNode {
extern float DEG_15_CombatBehaviorTreeNode;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorTreeNode;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorTreeNode()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorTreeNode = DEG_15_CombatBehaviorTreeNode;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorTreeNode

// @f4 0x142abc4b0  bspathfinding/MovementDefines.h:205
extern float DEG_1_CombatBehaviorTreeNode;
extern float fSmallAngleS_CombatBehaviorTreeNode;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorTreeNode()
{
    fSmallAngleS_CombatBehaviorTreeNode = DEG_1_CombatBehaviorTreeNode;
}

// @f4 0x142abc4d0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorTreeNode {
extern float DEG_1_CombatBehaviorTreeNode;
extern float fSmallAngleSpeedS_CombatBehaviorTreeNode;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorTreeNode()
{
    fSmallAngleSpeedS_CombatBehaviorTreeNode = DEG_1_CombatBehaviorTreeNode;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorTreeNode

// @f4 0x142abc4f0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorTreeNode {
extern float fBS2HkScaleSC_CombatBehaviorTreeNode;
extern float vBS2HkScaleSC_CombatBehaviorTreeNode;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorTreeNode;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorTreeNode;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorTreeNode()
{
	vBS2HkScaleSC_CombatBehaviorTreeNode = fBS2HkScaleSC_CombatBehaviorTreeNode;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorTreeNode = fBS2HkScaleSC_CombatBehaviorTreeNode;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorTreeNode = fBS2HkScaleSC_CombatBehaviorTreeNode;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorTreeNode

// @f4 0x142abc520  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorTreeNode {
extern float fHk2BSScaleSC_CombatBehaviorTreeNode;
extern float vHk2BSScaleSC_CombatBehaviorTreeNode;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorTreeNode;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorTreeNode;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorTreeNode()
{
	vHk2BSScaleSC_CombatBehaviorTreeNode = fHk2BSScaleSC_CombatBehaviorTreeNode;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorTreeNode = fHk2BSScaleSC_CombatBehaviorTreeNode;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorTreeNode = fHk2BSScaleSC_CombatBehaviorTreeNode;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorTreeNode

// @f4 0x142beb6e0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorTreeNode {
// Handle-referenced object: the low 10 bits of the count are the reference count; slot 1 deletes it.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 0x08
};

// One slot of the global handle table: the object and its handle bookkeeping.
struct HandleEntry
{
    NiRefObject* object;
    uint64_t bits;  // 0x08

    ~HandleEntry()
    {
        NiRefObject* held = object;
        if (held && (_InterlockedDecrement(&held->handleRefCount) & 0x3ff) == 0)
            held->DeleteThis();
    }
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// Exit-time destructor of the global handle table, last entry first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorTreeNode()
{
    int remaining = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; remaining >= 0; --remaining)
    {
        --entry;
        entry->~HandleEntry();
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorTreeNode

// @f4 0x142beb740
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorTreeNode()
{
}

// @f4 0x142beb750
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorTreeNode {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorTreeNode()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorTreeNode

// @f4 0x142beb760
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorTreeNode {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorTreeNode()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorTreeNode

// @f4 0x142beb770
namespace ns_atexit_CombatBehaviorTreeLinkNode_GetClassType_type {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeLinkNode_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeLinkNode_GetClassType_type() { BSFixedString_dtor(&CombatBehaviorTreeLinkNode_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeLinkNode_GetClassType_type

// @f4 0x142beb780
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeRootNode_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeRootNode_GetClassType_type() { BSFixedString_dtor(&CombatBehaviorTreeRootNode_GetClassType_type); }
