// Functions of game/ai/combat/CombatBehaviorFlowControl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <type_traits>
#include <stdint.h>
#include <float.h>
#include "BSScrapArray.h"
#include <intrin.h>
#include <new>
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include "NiRefObject.h"
#include "shared/CombatBehaviorNode.h"
#include "shared/EntryManager.h"
#include "shared/ManagedObject.h"
#include "shared/Member20_Object.h"
#include "shared/Member8_Object.h"
#include "fields/CombatBehaviorParallel.h"
#include "types/CombatBehaviorController.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/CombatBehaviorSpawnParallel.h"

// @f4 0x1410c35e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorFlowControl_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorFlowControl_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorFlowControl_lambda_3917b636_operator_call

// @f4 0x1410c3630  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorFlowControl_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatBehaviorFlowControl_lambda_4b841932_operator_call(void* context, Entry** aHandle)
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
}   // namespace ns_CombatBehaviorFlowControl_lambda_4b841932_operator_call

// @f4 0x1410c3680  game/ai/combat/CombatBehaviorFlowControl.cpp:22
namespace ns_CombatBehaviorSequence_Enter {
// src: PDB 1.10.155 (CombatBehaviorSequence : CombatBehaviorNode)
struct CombatBehaviorSequence
{
    unsigned int uiCurrentChild;

    void Enter();
};

struct CombatBehaviorThread;

// Per-thread current combat behavior thread.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

extern void __fastcall CombatBehaviorThread_Descend_uint(CombatBehaviorThread* thread, unsigned int childIndex);

void __fastcall CombatBehaviorSequence::Enter() // src: PDB 1.10.155
{
    CombatBehaviorThread_Descend_uint(CombatBehaviorController_pCurrentThread, this->uiCurrentChild);
}
}   // namespace ns_CombatBehaviorSequence_Enter

// @f4 0x1410c36b0  game/ai/combat/CombatBehaviorFlowControl.cpp:28

// src: PC_PDB_2019 0x1410c7be0
struct CombatBehaviorThread {
    void Ascend();  // src: PC_PDB_2019 0x1410c7be0

    char unk000[0x138];
    CombatBehaviorTreeNode* currentNode;
    char unk140[0x8];
    int32_t status;
};

// src: PC_PDB_2019 class CombatBehaviorSequence
class CombatBehaviorSequence : public CombatBehaviorNode {
public:
    void Update();

    unsigned int uiCurrentChild;
};

void CombatBehaviorThread_Descend_uint(CombatBehaviorThread*, uint32_t);

// The behavior thread being updated on this thread.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// src: PC_PDB_2019 0x1410c36b0
void CombatBehaviorSequence::Update()
{
    CombatBehaviorTreeNode* node = CombatBehaviorController_pCurrentThread->currentNode;
    ++uiCurrentChild;
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    if (thread->status != 1 && uiCurrentChild < node->uiChildCount) {
        CombatBehaviorThread_Descend_uint(thread, uiCurrentChild);
    } else {
        thread->Ascend();
    }
}

// @f4 0x1410c37b0  game/ai/combat/CombatBehaviorFlowControl.cpp:54
namespace ns_CombatBehaviorSequence_LoadGame {
extern __declspec(thread) uint32_t CombatBehaviorController_pCurrentThread;
extern void BGSLoadGameBuffer_LoadStringA_BSFixedString(uint64_t, uint64_t);
extern uint32_t CombatBehaviorTreeNode_FindChildIndex(uint64_t, uint64_t);
extern void BSFixedString_ctor(uint64_t);
extern void BSFixedString_dtor(uint64_t);

void CombatBehaviorSequence_LoadGame(uint32_t *self,uint64_t apLoadGameBuffer)
{
  uint64_t value1;
  uint32_t childIndex;
  uint8_t buffer8 [8];

  value1 = *(uint64_t *)
           (*(int64_t *)
             &CombatBehaviorController_pCurrentThread + 0x138);
  BSFixedString_ctor((uint64_t)(buffer8));
  BGSLoadGameBuffer_LoadStringA_BSFixedString((uint64_t)(apLoadGameBuffer), (uint64_t)(buffer8));
  childIndex = CombatBehaviorTreeNode_FindChildIndex((uint64_t)(value1), (uint64_t)(buffer8));
  *self = childIndex;
  BSFixedString_dtor((uint64_t)(buffer8));
  return;
}
}   // namespace ns_CombatBehaviorSequence_LoadGame

// @f4 0x1410c3830  game/ai/combat/CombatBehaviorFlowControl.cpp:69
namespace ns_ChildSelectorBase_ValidateChildren {
class CombatBehaviorTreeNode
{
public:
    virtual void* v00();
    virtual void* GetName();
    virtual void* Enter();
    virtual void* Exit();
    virtual void* Update();
    virtual void* Abort();
    virtual void* SaveGame();
    virtual void* LoadGame();
    virtual void* Validate();
    virtual const uint64_t* GetKey();      // 0x48
};

class Owner
{
public:
    bool ChildSelectorBase_ValidateChildren(const uint64_t* key);

    char pad00[0x18];
    CombatBehaviorTreeNode** data;             // 0x18
    uint32_t size;                      // 0x20
};

bool Owner::ChildSelectorBase_ValidateChildren(const uint64_t* arChildType)
{
    bool result = true;
    for (uint32_t i = 0; i < size; ++i)
    {
        const uint64_t* p = data[i]->GetKey();
        if (*p != *arChildType)
            result = false;
    }
    return result;
}
}   // namespace ns_ChildSelectorBase_ValidateChildren

// @f4 0x1410c38b0  game/ai/combat/CombatBehaviorFlowControl.cpp:89
struct NextChildSelector_SelectChild_Array
{
    uint8_t  unk00[0x20];
    uint32_t size; // 0x20
};

// Reasoned: the index after i, or -1 at the end (the iterator itself is not used).
struct NextChildSelector_SelectChild_Iterator
{
    uint32_t NextChildSelector_SelectChild(const NextChildSelector_SelectChild_Array* array, uint32_t index) const;
};

uint32_t NextChildSelector_SelectChild_Iterator::NextChildSelector_SelectChild(const NextChildSelector_SelectChild_Array* array, uint32_t index) const
{
    uint32_t next = index + 1;
    return next >= array->size ? 0xFFFFFFFF : next;
}

// @f4 0x1410c38d0  game/ai/combat/CombatBehaviorFlowControl.cpp:102
// src: RTTI
class Candidate
{
public:
    virtual int Pad0() = 0;
    virtual int Pad1() = 0;
    virtual int Pad2() = 0;
    virtual int Pad3() = 0;
    virtual int Pad4() = 0;
    virtual int Pad5() = 0;
    virtual int Pad6() = 0;
    virtual int Pad7() = 0;
    virtual int Pad8() = 0;
    virtual int Pad9() = 0;
    virtual unsigned int GetScore() = 0;
};

struct CandidateList
{
    char pad[0x18];
    Candidate** items;
    unsigned int count;
};

int PriorityChildSelector_SelectChild(void* unused, CandidateList* list, unsigned int start)
{
    int best = 0;
    int bestIndex = -1;
    for (unsigned int i = start + 1; i < list->count; ++i)
    {
        Candidate* c = list->items[i];
        unsigned int score = c->GetScore();
        if (score > (unsigned int)best)
        {
            best = (int)score;
            bestIndex = (int)i;
            if (score == 100)
                break;
        }
    }
    return bestIndex;
}

// @f4 0x1410c3940  game/ai/combat/CombatBehaviorFlowControl.cpp:131
namespace ns_PriorityChildSelector_Validate {
class CombatBehaviorTreeNode;
extern "C" void* CombatBehaviorTreeValueNode_unsigned_int_GetClassType(void* param);
extern "C" void ChildSelectorBase_ValidateChildren(void* param, void* param2);

void PriorityChildSelector_Validate(void* apNode)
{
    void* result = CombatBehaviorTreeValueNode_unsigned_int_GetClassType(apNode);
    ChildSelectorBase_ValidateChildren(apNode, result);
}
}   // namespace ns_PriorityChildSelector_Validate

// @f4 0x1410c3af0  game/ai/combat/CombatBehaviorFlowControl.cpp:172
namespace ns_RandomChanceChildSelector_SaveGame {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t newCapacity);

struct BGSSaveFormBuffer {
    uint64_t unk00;
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

extern "C" void RandomChanceChildSelector_SaveGame(uint32_t* value, BGSSaveFormBuffer* apSaveGameBuffer)
{
    uint32_t newSize = apSaveGameBuffer->iBufferPosition + 4;
    uint32_t val = *value;
    if (newSize > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);
    }
    uint32_t size = apSaveGameBuffer->iBufferPosition;
    uint8_t* data = apSaveGameBuffer->Buffer;
    *reinterpret_cast<uint32_t*>(data + size) = val;
    apSaveGameBuffer->iBufferPosition = newSize;
}
}   // namespace ns_RandomChanceChildSelector_SaveGame

// @f4 0x1410c3b40  game/ai/combat/CombatBehaviorFlowControl.cpp:179
namespace ns_RandomChanceChildSelector_LoadGame {
class BGSLoadFormBuffer;
class RandomChanceChildSelector;
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, int, int);

void RandomChanceChildSelector_LoadGame(RandomChanceChildSelector* apArg1, BGSLoadFormBuffer* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, apArg1, 4, 4);
}
}   // namespace ns_RandomChanceChildSelector_LoadGame

// @f4 0x1410c3b60  game/ai/combat/CombatBehaviorFlowControl.cpp:187
namespace ns_RandomChanceChildSelector_Validate {
class CombatBehaviorTreeNode;
extern "C" void* CombatBehaviorTreeValueNode_float_GetClassType(void* param);
extern "C" void ChildSelectorBase_ValidateChildren(void* param, void* param2);

void RandomChanceChildSelector_Validate(void* apNode)
{
    void* result = CombatBehaviorTreeValueNode_float_GetClassType(apNode);
    ChildSelectorBase_ValidateChildren(apNode, result);
}
}   // namespace ns_RandomChanceChildSelector_Validate

// @f4 0x1410c3d70  game/ai/combat/CombatBehaviorFlowControl.cpp:242
namespace ns_WeightedRandomChildSelector_SaveGame {
class BGSSaveFormBuffer
{
public:
    char pad00[8];
    uint8_t* Buffer;              // 0x08
    uint32_t iBufferSize;          // 0x10
    uint32_t iBufferPosition;              // 0x14
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* writer, uint32_t newCapacity);

// Appends a 32-bit value, growing the buffer when it is full.
void WeightedRandomChildSelector_SaveGame(const uint32_t* value, BGSSaveFormBuffer* apSaveGameBuffer)
{
    uint32_t v = *value;
    uint32_t newSize = apSaveGameBuffer->iBufferPosition + 4;
    if (newSize > apSaveGameBuffer->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);
    *(uint32_t*)&apSaveGameBuffer->Buffer[apSaveGameBuffer->iBufferPosition] = v;
    apSaveGameBuffer->iBufferPosition = newSize;
}
}   // namespace ns_WeightedRandomChildSelector_SaveGame

// @f4 0x1410c3dc0  game/ai/combat/CombatBehaviorFlowControl.cpp:249
namespace ns_WeightedRandomChildSelector_LoadGame {
class BGSLoadFormBuffer;
class WeightedRandomChildSelector;
void BGSLoadGameBuffer_LoadDataEndian(void*, void*, int, int);

void WeightedRandomChildSelector_LoadGame(WeightedRandomChildSelector* apArg1, BGSLoadFormBuffer* apLoadGameBuffer)
{
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, apArg1, 4, 4);
}
}   // namespace ns_WeightedRandomChildSelector_LoadGame

// @f4 0x1410c3de0  game/ai/combat/CombatBehaviorFlowControl.cpp:257
namespace ns_WeightedRandomChildSelector_Validate {
class CombatBehaviorTreeNode;
extern "C" void* CombatBehaviorTreeValueNode_float_GetClassType(void* param);
extern "C" void ChildSelectorBase_ValidateChildren(void* param, void* param2);

void WeightedRandomChildSelector_Validate(void* apNode)
{
    void* result = CombatBehaviorTreeValueNode_float_GetClassType(apNode);
    ChildSelectorBase_ValidateChildren(apNode, result);
}
}   // namespace ns_WeightedRandomChildSelector_Validate

// @f4 0x1410c3e10  game/ai/combat/CombatBehaviorFlowControl.cpp:267
// An indexed entry whose compared value is exposed through its virtual table.
struct SearchEntry {
    virtual void slot0() {}
    virtual void slot1() {}
    virtual void slot2() {}
    virtual void slot3() {}
    virtual void slot4() {}
    virtual void slot5() {}
    virtual void slot6() {}
    virtual void slot7() {}
    virtual void slot8() {}
    virtual void slot9() {}
    virtual uint32_t getValue() = 0;
};

// The searched collection: a virtual table, a pointer to the entry array and a count.
struct SearchList {
    virtual void slot0() {}
    virtual void slot1() {}
    virtual void slot2() {}
    virtual void slot3() {}
    virtual void slot4() {}
    virtual void slot5() {}
    virtual void slot6() {}
    virtual void slot7() {}
    virtual void slot8() {}
    virtual void slot9() {}
    virtual uint32_t getTarget() = 0;

    char reserved[0x10];
    SearchEntry** entries;
    uint32_t count;
};

// Returns the first index after `start` whose entry matches the list's target value.
int ValueChildSelector_SelectChild(void*, SearchList* list, uint32_t start) {
    uint32_t target = list->getTarget();
    for (uint32_t i = start + 1; i < list->count; ++i) {
        if (list->entries[i]->getValue() == target)
            return i;
    }
    return -1;
}

// @f4 0x1410c3e90  game/ai/combat/CombatBehaviorFlowControl.cpp:292
namespace ns_ValueChildSelector_Validate {
extern "C" BSFixedString* CombatBehaviorTreeValueNode_unsigned_int_GetClassType();

struct CombatBehaviorTreeNode
{
    virtual void vf0() = 0;
    virtual void GetName() = 0;
    virtual void Enter() = 0;
    virtual void Exit() = 0;
    virtual void Update() = 0;
    virtual void Abort() = 0;
    virtual void SaveGame() = 0;
    virtual void LoadGame() = 0;
    virtual void Validate() = 0;
    virtual BSFixedString* GetType() = 0;

    unsigned char pad0[0x10];
    CombatBehaviorTreeNode** pChildArray;
    unsigned int uiChildCount;
};

// ValueChildSelector::Validate  // src: PDB 1.10.155
bool ValueChildSelector_Validate(CombatBehaviorTreeNode* apNode)
{
    bool bValid = true;
    bool bNodeTypeValid = bValid;
    const BSFixedString* pValueType = CombatBehaviorTreeValueNode_unsigned_int_GetClassType();
    if (apNode->GetType()->pData != pValueType->pData)
        bNodeTypeValid = false;

    const BSFixedString* pChildType = CombatBehaviorTreeValueNode_unsigned_int_GetClassType();
    bool bChildrenValid = bValid;
    unsigned int index = 0;

    if (apNode->uiChildCount > 0)
    {
        do
        {
            CombatBehaviorTreeNode* child = apNode->pChildArray[index];
            if (child->GetType()->pData != pChildType->pData)
                bChildrenValid = false;
            ++index;
        } while (index < apNode->uiChildCount);

        bool result = bNodeTypeValid;
        if (!bChildrenValid)
            result = false;
        return result;
    }
    return bNodeTypeValid;
}
}   // namespace ns_ValueChildSelector_Validate

// @f4 0x1410c3f50  game/ai/combat/CombatBehaviorFlowControl.cpp:314
namespace ns_ConditionalChildSelector_SelectChild {
// src: PC_PDB_2019 0x1410c3f50
class CombatBehaviorTreeNode {
public:
    virtual void vf00();
    virtual void GetName();
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Abort();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void vf08();
    virtual void GetType();
    virtual int Validate() const;

    const char* Name;
    CombatBehaviorTreeNode* pParent;
    CombatBehaviorTreeNode** pChildArray;
    unsigned int uiChildCount;
};
class ChildSelectorBase {};
class ConditionalChildSelector : public ChildSelectorBase {
public:
    unsigned int SelectChild(CombatBehaviorTreeNode const* apNode, unsigned int auiCurrentChild) const;
};

unsigned int ConditionalChildSelector::SelectChild(CombatBehaviorTreeNode const* apNode, unsigned int auiCurrentChild) const
{
    unsigned int uiResult = 0xFFFFFFFF;
    for (unsigned int i = auiCurrentChild + 1; i < apNode->uiChildCount; ++i) {
        if (apNode->pChildArray[i]->Validate()) {
            uiResult = i;
            break;
        }
    }
    return uiResult;
}
}   // namespace ns_ConditionalChildSelector_SelectChild

// @f4 0x1410c3fb0  game/ai/combat/CombatBehaviorFlowControl.cpp:336
struct BehaviorNodeGroup;
struct FixedString;

const FixedString* CombatBehaviorTreeValueNode_unsigned_int_GetClassType();
bool ChildSelectorBase_ValidateChildren(const BehaviorNodeGroup* group, const FixedString* nodeType);

bool ConditionalChildSelector_Validate(const BehaviorNodeGroup* group)
{
    return ChildSelectorBase_ValidateChildren(group, CombatBehaviorTreeValueNode_unsigned_int_GetClassType());
}

// @f4 0x1410c3fe0  game/ai/combat/CombatBehaviorFlowControl.cpp:345
namespace ns_IndexChildSelector_SelectChild {
// IndexChildSelector_SelectChild: calls virtual function 10 of the given object (this object is not used).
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
    virtual void Validate();
    virtual void GetType();
    virtual void GetValue();  // 50
};

struct IndexChildSelector {
    uint64_t unk00;  // 00

    void IndexChildSelector_SelectChild(CombatBehaviorTreeNode* a_object);
};

void IndexChildSelector::IndexChildSelector_SelectChild(CombatBehaviorTreeNode* apNode)
{
    apNode->GetValue();
}
}   // namespace ns_IndexChildSelector_SelectChild

// @f4 0x1410c3ff0  game/ai/combat/CombatBehaviorFlowControl.cpp:355
namespace ns_IndexChildSelector_Validate {
struct Value
{
    uint64_t unknown000;
};

struct CombatBehaviorTreeNode
{
    virtual void unknown000();
    virtual void GetName();
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Abort();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Validate();
    virtual Value* GetType();
};

Value* CombatBehaviorTreeValueNode_unsigned_int_GetClassType(CombatBehaviorTreeNode* object);

bool IndexChildSelector_Validate(CombatBehaviorTreeNode* apNode)
{
    bool result = true;
    Value* expected = CombatBehaviorTreeValueNode_unsigned_int_GetClassType(apNode);
    Value* actual = apNode->GetType();
    if (actual->unknown000 != expected->unknown000)
        result = false;
    return result;
}
}   // namespace ns_IndexChildSelector_Validate

// @f4 0x1410c4040  game/ai/combat/CombatBehaviorFlowControl.cpp:373
namespace ns_RandomChoiceChildSelector_SelectChild {
extern "C" float BSRandom_Float0To1();

// src: reasoned name
struct CombatBehaviorTreeNode
{
    void** m_pVtable;  // 0x00
};

// src: reasoned name
typedef float (*VFunc)(void* self);

// src: reasoned name
struct RandomChoiceChildSelector
{
    uint8_t m_auGap00[8];
    int SelectChild(CombatBehaviorTreeNode* object);
};

// src: reasoned name — compares the object's value with the global one.
int RandomChoiceChildSelector::SelectChild(CombatBehaviorTreeNode* apNode)
{
    float a = ((VFunc*)*(void***)apNode)[10](apNode);
    float b = BSRandom_Float0To1();
    return a >= b;
}
}   // namespace ns_RandomChoiceChildSelector_SelectChild

// @f4 0x1410c4080  game/ai/combat/CombatBehaviorFlowControl.cpp:384
namespace ns_RandomChoiceChildSelector_Validate {
struct Match
{
    uint64_t unknown000;
};

struct ObjectBase
{
    virtual void unknown000();
    virtual void GetName();
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Abort();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Validate();
    virtual Match* GetType();
};

struct CombatBehaviorTreeNode : ObjectBase
{
    uint8_t GetName[0x18];
    uint32_t uiChildCount;
};

Match* CombatBehaviorTreeValueNode_float_GetClassType(CombatBehaviorTreeNode* object);

bool RandomChoiceChildSelector_Validate(CombatBehaviorTreeNode* apNode)
{
    bool result = true;
    Match* other = CombatBehaviorTreeValueNode_float_GetClassType(apNode);
    Match* match = apNode->GetType();
    if (match->unknown000 != other->unknown000)
        result = false;
    if (apNode->uiChildCount != 2)
        result = false;
    return result;
}
}   // namespace ns_RandomChoiceChildSelector_Validate

// @f4 0x1410c40e0  game/ai/combat/CombatBehaviorFlowControl.cpp:407
namespace ns_CombatBehaviorLoop_Update {
// src: PC_PDB_2019 0x1410c40e0 (declaration types; members are read and written at byte offsets)

class CombatBehaviorTreeNode {
public:
    uint8_t unk00[0x10];
    BSTArrayHeapAllocator childAllocator;  // 10
    BSTArrayBase children;                 // 20: child count
};

class CombatBehaviorThread {
public:
    enum { kAscending = 1 };

    void Ascend();
    void Descend(uint32_t childIndex);

    uint8_t unk000[0x138];
    CombatBehaviorTreeNode* currentNode;  // 138
    uint8_t unk140[0x148 - 0x140];
    uint32_t state;  // 148
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;  // the combat behavior thread running on this thread

class CombatBehaviorLoop {
public:
    void Update();

    uint32_t childIndex;  // 00
};

void CombatBehaviorLoop::Update()
{
    if (CombatBehaviorController_pCurrentThread->state == CombatBehaviorThread::kAscending) {
        CombatBehaviorController_pCurrentThread->Ascend();
        return;
    }
    ++childIndex;
    uint32_t childCount = CombatBehaviorController_pCurrentThread->currentNode->children.size;
    if (childCount && childIndex >= childCount) {
        childIndex %= childCount;
    }
    CombatBehaviorController_pCurrentThread->Descend(childIndex);
}
}   // namespace ns_CombatBehaviorLoop_Update

// @f4 0x1410c4150  game/ai/combat/CombatBehaviorFlowControl.cpp:421
namespace ns_CombatBehaviorParallel_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, void* block, int mode);
void CombatBehaviorThread_dtor(void* item);
void BSTArrayBase_dtor(void* allocator);
void BSTArrayHeapAllocator_dtor(void* array);

struct CombatBehaviorParallel
{
    void** ChildThreadArray_pBuffer;
    uint32_t ChildThreadArray_iAllocSize;
    uint32_t unk0C;
    uint32_t ChildThreadArray_iSize;
    uint32_t unk14;
};

void CombatBehaviorParallel_dtor(CombatBehaviorParallel* array)
{
    for (uint32_t i = 0; i < array->ChildThreadArray_iSize; ++i)
    {
        void* item = array->ChildThreadArray_pBuffer[i];
        if (item)
        {
            CombatBehaviorThread_dtor(item);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, item, 0);
        }
    }

    if (array->ChildThreadArray_pBuffer)
    {
        ((BSTArrayHeapAllocator*)array)->Deallocate();
        array->ChildThreadArray_iSize = 0;
    }

    BSTArrayBase_dtor(&array->ChildThreadArray_iSize);
    BSTArrayHeapAllocator_dtor(array);
}
}   // namespace ns_CombatBehaviorParallel_dtor

// @f4 0x1410c4200  game/ai/combat/CombatBehaviorFlowControl.cpp:429
namespace ns_CombatBehaviorParallel_Enter {
class CombatBehavior;
class CombatBehaviorThread;
void CombatBehaviorParallel_Enter(uint8_t *self);
class CombatBehavior {
    friend void CombatBehaviorParallel_Enter(uint8_t *self);
protected:
    CombatBehaviorThread * CreateChildThread(unsigned int, bool) const;
};

extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable;
extern uint8_t BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern __declspec(thread) int64_t CombatBehaviorController_pCurrentThread;

void CombatBehaviorController_AddThreads(uint8_t *, uint8_t *);
uint32_t BSTArrayBase_AddUninitialized(uint8_t *, uint8_t *, uint32_t, uint32_t);
bool BSTArrayBase_SetAllocSize(uint8_t *, uint8_t *, uint32_t, uint32_t, uint32_t);

inline uint32_t acc_8_1(uint8_t *r) { return *(uint32_t *)(r + 8); }

void CombatBehaviorParallel_Enter(uint8_t *self)
{
    uint32_t *v1;
    uint64_t *v2;
    int64_t v3;
    uint32_t addUninitialized;
    uint8_t *v5;
    uint32_t v6;
    struct { uint8_t **f0; uint8_t *f1; } m_s38;

    v3 = *(int64_t *)(CombatBehaviorController_pCurrentThread + 0x138);
    v6 = *(int *)&((fields::CombatBehaviorParallel *)self)->ChildThreadArray_iSize + *(int *)(v3 + 0x20);
    if (v6 > ((fields::CombatBehaviorParallel *)self)->ChildThreadArray_iAllocSize) {
        m_s38.f0 = (uint8_t **)(&BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable);
        m_s38.f1 = self;
        BSTArrayBase_SetAllocSize((uint8_t *)(self + 0x10),(uint8_t *)&m_s38.f0,((fields::CombatBehaviorParallel *)self)->ChildThreadArray_iAllocSize, v6,8);
    }
    for (v6 = 0; v6 < *(uint32_t *)(v3 + 0x20); v6 = v6 + 1) {
        v5 = ((uint8_t *)(((CombatBehavior *)(self))->CreateChildThread(v6, false)));
        m_s38.f0 = (uint8_t **)(&BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable);
        m_s38.f1 = self;
        addUninitialized = BSTArrayBase_AddUninitialized((uint8_t *)(self + 0x10),(uint8_t *)&m_s38.f0, acc_8_1((uint8_t *)(self)),8);
        m_s38.f0 = (uint8_t **)(&BSTArrayBase_IAllocatorFunctor_vftable);
        if ((addUninitialized != 0xffffffff) && (v2 = (uint64_t *)(*(int64_t *)self + (uint64_t)addUninitialized * 8), v2 != (uint64_t *)0x0)) {
            *v2 = (uint64_t)(v5);
        }
    }
    v3 = CombatBehaviorController_pCurrentThread;
    CombatBehaviorController_AddThreads(*(uint8_t **)(v3 + 0x158), self);
    v1 = (uint32_t *)(v3 + 0x150);
    *v1 = *v1 | 1;
    return;
}
}   // namespace ns_CombatBehaviorParallel_Enter

// @f4 0x1410c4330  game/ai/combat/CombatBehaviorFlowControl.cpp:447
namespace ns_CombatBehaviorParallel_Update {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);

class CombatBehaviorTreeNode;
class CombatBehaviorThread {
public:
  ~CombatBehaviorThread();
  void SetFailed(bool abFailed);
  void Ascend();
  void Abort();
  static void operator delete(void *p) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), p, false);
  }
  char pad000[0x138];
  CombatBehaviorTreeNode* pCurrentNode;
  char pad140[0x8];
  int eStatus;
  char pad14c[0x4];
  unsigned uiFlags;
};

extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  bool empty() const { return size == 0; }
  T *entries() const { return static_cast<T *>(data); }
  T *begin() const { return empty() ? 0 : entries(); }
  T *end() const { return empty() ? 0 : entries() + size; }
  T &operator[](unsigned i) const { return entries()[i]; }
  T *erase(T *it) {
    unsigned index = static_cast<unsigned>(it - entries());
    if (size == 1) {
      if (data)
        size = 0;
    } else {
      MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
      --size;
    }
    if (!size)
      return 0;
    return entries() + index;
  }
};

template <class T> struct CombatFlagsT {
  T flags;
  void Set(T f) { flags |= f; }
};


class CombatBehaviorParallel : public CombatBehaviorNode {
public:
  void Update();
  BSTArray<CombatBehaviorThread *, BSTArrayHeapAllocator> ChildThreadArray;
  CombatFlagsT<int> Flags;
};

// src: PC_PDB_2019 0x1410c4330
void CombatBehaviorParallel::Update() {
  for (CombatBehaviorThread **it = ChildThreadArray.begin();
       it != ChildThreadArray.end();) {
    CombatBehaviorThread *pThread = *it;
    if (!pThread->pCurrentNode) {
      if (pThread->eStatus == 1)
        CombatBehaviorController_pCurrentThread->SetFailed(true);
      delete pThread;
      it = ChildThreadArray.erase(it);
    } else {
      ++it;
    }
  }
  if (ChildThreadArray.empty()) {
    CombatBehaviorController_pCurrentThread->Ascend();
  } else {
    if (Flags.flags >= 0 &&
        (CombatBehaviorController_pCurrentThread->eStatus == 1 || !(Flags.flags & 1))) {
      Flags.Set(0x80000000);
      for (int i = ChildThreadArray.size - 1; i >= 0; --i)
        ChildThreadArray[i]->Abort();
    }
    CombatBehaviorController_pCurrentThread->uiFlags |= 1;
  }
}
}   // namespace ns_CombatBehaviorParallel_Update

// @f4 0x1410c4520  game/ai/combat/CombatBehaviorFlowControl.cpp:490
namespace ns_CombatBehaviorParallel_Abort {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);

class CombatBehaviorTreeNode;
class CombatBehaviorThread {
public:
  ~CombatBehaviorThread();
  void Ascend();
  void Abort();
  static void operator delete(void *p) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), p, false);
  }
  char pad000[0x138];
  CombatBehaviorTreeNode* pCurrentNode;
  char pad140[0x8];
  int eStatus;
  char pad14c[0x4];
  unsigned uiFlags;
};

extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;

template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  bool empty() const { return size == 0; }
  T *entries() const { return static_cast<T *>(data); }
  T *begin() const { return empty() ? 0 : entries(); }
  T *end() const { return empty() ? 0 : entries() + size; }
  T &operator[](unsigned i) const { return entries()[i]; }
  T *erase(T *it) {
    unsigned index = static_cast<unsigned>(it - entries());
    if (size == 1) {
      if (data)
        size = 0;
    } else {
      MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
      --size;
    }
    if (!size)
      return 0;
    return entries() + index;
  }
};

template <class T> struct CombatFlagsT {
  T flags;
  void Set(T f) { flags |= f; }
};


class CombatBehaviorParallel : public CombatBehaviorNode {
public:
  void Abort();
  BSTArray<CombatBehaviorThread *, BSTArrayHeapAllocator> ChildThreadArray;
  CombatFlagsT<int> Flags;
};

// src: PC_PDB_2019 0x1410c4520
void CombatBehaviorParallel::Abort() {
  for (CombatBehaviorThread **it = ChildThreadArray.begin();
       it != ChildThreadArray.end();) {
    CombatBehaviorThread *pThread = *it;
    if (!pThread->pCurrentNode) {
      delete pThread;
      it = ChildThreadArray.erase(it);
    } else {
      ++it;
    }
  }
  if (ChildThreadArray.empty()) {
    CombatBehaviorController_pCurrentThread->Ascend();
  } else if (Flags.flags >= 0) {
    Flags.Set(0x80000000);
    for (int i = ChildThreadArray.size - 1; i >= 0; --i)
      ChildThreadArray[i]->Abort();
    CombatBehaviorController_pCurrentThread->uiFlags |= 1;
  }
}
}   // namespace ns_CombatBehaviorParallel_Abort

// @f4 0x1410c46d0  game/ai/combat/CombatBehaviorFlowControl.cpp:533
namespace ns_CombatBehaviorParallel_SaveGame {
// CombatBehaviorParallel::SaveGame — reconstructed from the target's layout.

class BGSSaveFormBuffer {
};

class BGSSaveGameBuffer : public BGSSaveFormBuffer {
public:
    void SaveVariableSizedValue(unsigned int value);
};

template <class T>
class CombatFlagsT {
public:
    void SaveGame(BGSSaveGameBuffer* buffer) const;
};

class CombatBehaviorThread {
public:
    static void Save(BGSSaveFormBuffer* buffer, CombatBehaviorThread* thread);
};

class CombatBehaviorParallel {
public:
    CombatBehaviorThread** threads;
    unsigned __int64 field08;
    unsigned int count;
    unsigned int field14;
    CombatFlagsT<int> flags;

    void CombatBehaviorParallel_SaveGame(BGSSaveGameBuffer* buffer);
};

void CombatBehaviorParallel::CombatBehaviorParallel_SaveGame(BGSSaveGameBuffer* apSaveGameBuffer) {
    flags.SaveGame(apSaveGameBuffer);
    unsigned int n = this ? count : 0;
    apSaveGameBuffer->SaveVariableSizedValue(n);
    for (unsigned int i = 0; i < n; ++i) {
        CombatBehaviorThread::Save(apSaveGameBuffer, threads[i]);
    }
}
}   // namespace ns_CombatBehaviorParallel_SaveGame

// @f4 0x1410c4750  game/ai/combat/CombatBehaviorFlowControl.cpp:546
namespace ns_CombatBehaviorParallel_LoadGame {



// src: PC_PDB_2019 0x1408ab020
template <class T>
class CombatFlagsT
{
public:
    void LoadGame(BGSLoadGameBuffer* buffer);

private:
    T flags;  // src: reasoned from the flag value type
};

// src: PC_PDB_2019 0x1410c7710
class CombatBehaviorThread
{
public:
    CombatBehaviorThread(CombatBehaviorController* controller, CombatBehaviorThread* parent) throw();  // Q14: The constructor runs without an exception cleanup.

    void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }
    void Descend(const CombatBehaviorTreeNode* node);
    static void Load(BGSLoadFormBuffer* buffer, CombatBehaviorThread* thread);

    // src: reasoned from the accessed members and the allocation size
    std::aligned_storage<0x138, 8>::type executionState;
    const CombatBehaviorTreeNode* currentNode;  // src: the node passed to Descend
    std::aligned_storage<0x18, 8>::type nodeState;
    CombatBehaviorController* controller;  // src: constructor parameter type
    std::aligned_storage<0x38, 8>::type threadState;
};

// src: PC_PDB_2019 0x1410c3480
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int count);

    T& operator[](size_t index)
    {
        return static_cast<T*>(this->data)[index];
    }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;  // src: reasoned from its use as the parent thread

class CombatBehaviorParallel
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

private:
    BSTArray<CombatBehaviorThread*, BSTArrayHeapAllocator> ChildThreadArray;
    CombatFlagsT<int> Flags;
};

// src: PC_PDB_2019 0x1410c4750
void CombatBehaviorParallel::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    Flags.LoadGame(apLoadGameBuffer);
    CombatBehaviorThread* parent = CombatBehaviorController_pCurrentThread;
    unsigned int childCount = apLoadGameBuffer->LoadVariableSizedValue();
    ChildThreadArray.SetSize(childCount);

    for (unsigned int childIndex = 0; childIndex < childCount; ++childIndex)
    {
        CombatBehaviorThread*& child = ChildThreadArray[childIndex];
        child = new CombatBehaviorThread(parent->controller, parent);
        child->Descend(parent->currentNode);
        CombatBehaviorThread::Load(apLoadGameBuffer, child);
    }
}
}   // namespace ns_CombatBehaviorParallel_LoadGame

// @f4 0x1410c4850  game/ai/combat/CombatBehaviorFlowControl.cpp:562
namespace ns_CombatBehaviorSpawnParallel_Enter {
class CombatBehavior;
class CombatBehaviorSpawnParallel;
class CombatBehaviorThread;
class CombatBehavior {
    friend class CombatBehaviorSpawnParallel;
protected:
    CombatBehaviorThread * CreateChildThread(unsigned int, bool) const;
};
class CombatBehaviorSpawnParallel {
public:
    void Enter();
};

extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable;
extern uint8_t BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern __declspec(thread) int64_t CombatBehaviorController_pCurrentThread;

void CombatBehaviorController_AddThreads(uint8_t *, uint8_t *);
uint32_t BSTArrayBase_AddUninitialized(uint8_t *, uint8_t *, uint32_t, uint32_t);

inline uint32_t acc_8_0(uint8_t *r) { return *(uint32_t *)(r + 8); }

// src: PC_PDB_2019 0x1410c4850
void CombatBehaviorSpawnParallel::Enter()
{
    uint8_t *self = (uint8_t *)this;
    uint32_t *v1;
    uint64_t *v2;
    int64_t v3;
    uint32_t addUninitialized;
    uint8_t *v5;
    uint32_t v6;
    uint32_t v8;
    struct { uint8_t **f0; uint8_t *f1; } m_s38;

    v3 = *(int64_t *)(CombatBehaviorController_pCurrentThread + 0x138);
    for (v8 = 0; v8 < *(uint32_t *)(self + 0x20); v8 = v8 + 1) {
        for (v6 = 0; v6 < *(uint32_t *)(v3 + 0x20); v6 = v6 + 1) {
            v5 = ((uint8_t *)(((CombatBehavior *)(self))->CreateChildThread(v6, false)));
            m_s38.f0 = (uint8_t **)(&BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable);
            m_s38.f1 = self;
            addUninitialized = BSTArrayBase_AddUninitialized((uint8_t *)(self + 0x10),(uint8_t *)&m_s38.f0, acc_8_0((uint8_t *)(self)),8);
            m_s38.f0 = (uint8_t **)(&BSTArrayBase_IAllocatorFunctor_vftable);
            if ((addUninitialized != 0xffffffff) && (v2 = (uint64_t *)(*(int64_t *)self + (uint64_t)addUninitialized * 8), v2 != (uint64_t *)0x0)) {
                *v2 = (uint64_t)(v5);
            }
        }
    }
    v3 = CombatBehaviorController_pCurrentThread;
    CombatBehaviorController_AddThreads(*(uint8_t **)(v3 + 0x158), self);
    v1 = (uint32_t *)(v3 + 0x150);
    *v1 = *v1 | 1;
    return;
}
}   // namespace ns_CombatBehaviorSpawnParallel_Enter

// @f4 0x1410c4960  game/ai/combat/CombatBehaviorFlowControl.cpp:583
namespace ns_CombatBehaviorSpawnParallel_SaveGame {
extern "C" void CombatBehaviorParallel_SaveGame(void* self);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t size);


struct BGSSaveFormBuffer {
    uint8_t unk00[8];
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

extern "C" void CombatBehaviorSpawnParallel_SaveGame(CombatBehaviorSpawnParallel* self, BGSSaveFormBuffer* apSaveGameBuffer)
{
    CombatBehaviorParallel_SaveGame(self);
    uint32_t value = self->uiCount;
    uint32_t newSize = apSaveGameBuffer->iBufferPosition + 4;
    if (newSize > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);
    }
    *reinterpret_cast<uint32_t*>(apSaveGameBuffer->Buffer + apSaveGameBuffer->iBufferPosition) = value;
    apSaveGameBuffer->iBufferPosition = newSize;
}
}   // namespace ns_CombatBehaviorSpawnParallel_SaveGame

// @f4 0x1410c49c0  game/ai/combat/CombatBehaviorFlowControl.cpp:592
namespace ns_CombatBehaviorSpawnParallel_LoadGame {
struct CombatBehaviorSpawnParallel;

struct CombatBehaviorSpawnParallel
{
	char pad00[0x20];
	Member20_Object k20;
    void LoadGame(unsigned __int64 auiArg1);
};

void CombatBehaviorParallel_LoadGame();
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);

void CombatBehaviorSpawnParallel::LoadGame(unsigned __int64 apLoadGameBuffer)
{
	CombatBehaviorParallel_LoadGame();
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &k20, 4, 4);
}
}   // namespace ns_CombatBehaviorSpawnParallel_LoadGame

// @f4 0x1410c4a00  game/ai/combat/CombatBehaviorFlowControl.cpp:602
namespace ns_CombatBehaviorDynamicConditionalNode_ctor {
struct CombatBehaviorDynamicConditionalNode;

struct CombatBehaviorDynamicConditionalNode
{
	unsigned __int64 pChildThread;
	float UpdateTimer_fStartTime;
	float UpdateTimer_fTargetTime;
};

extern float AITimer_fTimer;

CombatBehaviorDynamicConditionalNode* CombatBehaviorDynamicConditionalNode_ctor(CombatBehaviorDynamicConditionalNode* apThis, float afInterval)
{
	apThis->pChildThread = 0;
	float v0 = AITimer_fTimer;
	apThis->UpdateTimer_fStartTime = v0;
	apThis->UpdateTimer_fTargetTime = afInterval;
	return apThis;
}
}   // namespace ns_CombatBehaviorDynamicConditionalNode_ctor

// @f4 0x1410c4a30  game/ai/combat/CombatBehaviorFlowControl.cpp:607
namespace ns_CombatBehaviorDynamicConditionalNode_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];

void CombatBehaviorThread_dtor(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void CombatBehaviorDynamicConditionalNode_dtor(void* apArg1)
{
    void* arg1 = *(void**)apArg1;
    if (arg1 != 0)
    {
        CombatBehaviorThread_dtor(arg1);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, arg1, 0);
    }
}
}   // namespace ns_CombatBehaviorDynamicConditionalNode_dtor

// @f4 0x1410c4a90  game/ai/combat/CombatBehaviorFlowControl.cpp:613
namespace ns_CombatBehaviorDynamicConditionalNode_Enter {
// src: PDB 1.10.155
struct CombatBehaviorTreeNode;

// src: PDB 1.10.155
struct CombatBehaviorTreeNodeVTable
{
    char pad0[0x50];
    int (__fastcall* isActive)(const CombatBehaviorTreeNode* node);
};

// src: PDB 1.10.155
struct CombatBehaviorTreeNode
{
    CombatBehaviorTreeNodeVTable* vtable;
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    char pad0[0x138];
    CombatBehaviorTreeNode* pCurrentNode;
};

// src: PDB 1.10.155
struct CombatBehaviorDynamicConditionalNode
{
    CombatBehaviorThread* pChildThread;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

extern CombatBehaviorThread* __fastcall CombatBehavior_CreateChildThread(CombatBehaviorDynamicConditionalNode* self, int childType, bool immediate);
extern void __fastcall CombatBehaviorThread_SetFailed(CombatBehaviorThread* thread, bool failed);
extern void __fastcall CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

void __fastcall CombatBehaviorDynamicConditionalNode_Enter(CombatBehaviorDynamicConditionalNode* self) // src: PDB 1.10.155 (CombatBehaviorDynamicConditionalNode::Enter)
{
    if (CombatBehaviorController_pCurrentThread->pCurrentNode->vtable->isActive(CombatBehaviorController_pCurrentThread->pCurrentNode))
    {
        self->pChildThread = CombatBehavior_CreateChildThread(self, 0, true);
    }
    else
    {
        CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
        CombatBehaviorThread_SetFailed(thread, true);
        CombatBehaviorThread_Ascend(thread);
    }
}
}   // namespace ns_CombatBehaviorDynamicConditionalNode_Enter

// @f4 0x1410c4b10  game/ai/combat/CombatBehaviorFlowControl.cpp:624
namespace ns_CombatBehaviorDynamicConditionalNode_Update {
class CombatBehaviorTreeNode
{
public:
    virtual void Slot0();
    virtual void GetName();
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Abort();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Validate();
    virtual void GetType();
    virtual int Evaluate();
};

class CombatBehaviorThread
{
public:
    uint8_t m_kPad[0x138];
    CombatBehaviorTreeNode* pCondition;
    uint8_t m_kPad140[8];
    unsigned int uiState;
    unsigned int uiPad14C;
    unsigned int uiFlags;

    void Ascend();
    void Abort();
    void SetFailed(bool abFailed);
};

extern float AITimer_fTimer;
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

struct AITimer
{
    float fStart;
    float fDuration;

    bool HasElapsed() const { return AITimer_fTimer - fStart >= fDuration; }

    void Start(float afDuration)
    {
        fStart = AITimer_fTimer;
        fDuration = afDuration;
    }
};

class CombatBehaviorDynamicConditionalNode
{
public:
    CombatBehaviorThread* pChildThread;
    AITimer UpdateTimer;

    void Update();
};

// src: PC_PDB_2019 0x1410c4b10
void CombatBehaviorDynamicConditionalNode::Update()
{
    if (!pChildThread->pCondition)
    {
        unsigned int uiState = pChildThread->uiState;
        if (uiState - 1 > 1)
        {
            CombatBehaviorController_pCurrentThread->Ascend();
            return;
        }
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        pThread->SetFailed(true);
        pThread->Ascend();
        return;
    }

    if (UpdateTimer.HasElapsed())
    {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        if (!pThread->pCondition->Evaluate())
        {
            pChildThread->Abort();
            CombatBehaviorController_pCurrentThread->uiFlags |= 1;
        }
        UpdateTimer.Start(UpdateTimer.fDuration);
    }
}
}   // namespace ns_CombatBehaviorDynamicConditionalNode_Update

// @f4 0x1410c4c10  game/ai/combat/CombatBehaviorFlowControl.cpp:649
namespace ns_CombatBehaviorDynamicConditionalNode_Abort {
// src: reasoned (stand-in layouts)
class CombatBehaviorTreeNode;
class CombatBehaviorThread {
public:
    char pad[0x138];
    CombatBehaviorTreeNode* pChild;
    char pad2[0x150 - 0x140];
    uint32_t uiFlags;
    void Ascend();
    void Abort();
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorDynamicConditionalNode {
public:
    CombatBehaviorThread* pChildThread;
    void Abort();
};

// src: PC_PDB_2019 0x1410c4c10
void CombatBehaviorDynamicConditionalNode::Abort() {
    if (!pChildThread->pChild) {
        CombatBehaviorController_pCurrentThread->Ascend();
    } else {
        pChildThread->Abort();
        CombatBehaviorController_pCurrentThread->uiFlags |= 1;
    }
}
}   // namespace ns_CombatBehaviorDynamicConditionalNode_Abort

// @f4 0x1410c4c80  game/ai/combat/CombatBehaviorFlowControl.cpp:672
extern "C" {
    void AITimer_SaveGame(void* param);
    void CombatBehaviorThread_Save(void* param1, void* param2);
}

void CombatBehaviorDynamicConditionalNode_SaveGame(void* self, void* apSaveGameBuffer) {
    void* param_rbx = self;
    void* param_rdi = apSaveGameBuffer;

    AITimer_SaveGame((uint8_t*)self + 0x8);

    void* arg_rdx = *(void**)(param_rbx);
    CombatBehaviorThread_Save(param_rdi, arg_rdx);
}

// @f4 0x1410c4cc0  game/ai/combat/CombatBehaviorFlowControl.cpp:683
namespace ns_CombatBehaviorDynamicConditionalNode_LoadGame {
struct CombatBehaviorDynamicConditionalNode;
struct Type;

struct CombatBehaviorDynamicConditionalNode
{
	unsigned __int64 pChildThread;
	Member8_Object k8;
    void LoadGame(unsigned __int64 auiArg1);
};

struct Type
{
	char pad00[0x138];
	unsigned __int64 u138;
	char pad140[0x18];
	unsigned __int64 u158;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) Type* CombatBehaviorController_pCurrentThread;
extern MemoryManager MemoryManager_Instance_cbuffer;
void AITimer_LoadGame(void*);
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 CombatBehaviorThread_ctor(unsigned __int64, unsigned __int64, Type*);
void CombatBehaviorThread_Descend_CombatBehaviorTreeNode(unsigned __int64, unsigned __int64);
void CombatBehaviorThread_Load(unsigned __int64, unsigned __int64);

void CombatBehaviorDynamicConditionalNode::LoadGame(unsigned __int64 apLoadGameBuffer)
{
	AITimer_LoadGame(&k8);
	Type* v0 = CombatBehaviorController_pCurrentThread;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r2 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x198, 0, false);
	unsigned __int64 v1;
	v1 = r2;
	if (r2)
	{
	unsigned __int64 r3 = CombatBehaviorThread_ctor(r2, v0->u158, v0);
	v1 = r3;
	}
	pChildThread = v1;
	CombatBehaviorThread_Descend_CombatBehaviorTreeNode(v1, v0->u138);
	CombatBehaviorThread_Load(apLoadGameBuffer, pChildThread);
}
}   // namespace ns_CombatBehaviorDynamicConditionalNode_LoadGame

// @f4 0x1410c4d80  game/ai/combat/CombatBehaviorFlowControl.cpp:698
namespace ns_CombatBehaviorDynamicConditionalNode_Validate {
struct CombatBehaviorTreeNode {
    virtual void v0(); virtual void GetName(); virtual void Enter(); virtual void Exit();
    virtual void Update(); virtual void Abort(); virtual void SaveGame(); virtual void LoadGame();
    virtual void Validate();
    virtual void** GetType();
};

extern bool CombatBehaviorBranch_Validate(CombatBehaviorTreeNode* self);
extern void** CombatBehaviorTreeValueNode_unsigned_int_GetClassType();

bool check_v48(CombatBehaviorTreeNode* apNode) {
    bool ok = CombatBehaviorBranch_Validate(apNode);
    if (ok) {
        void** p = CombatBehaviorTreeValueNode_unsigned_int_GetClassType();
        if (*apNode->GetType() != *p) {
            ok = false;
        }
    }
    return ok;
}
}   // namespace ns_CombatBehaviorDynamicConditionalNode_Validate

// @f4 0x1410c4f10  game/ai/combat/CombatBehaviorFlowControl.cpp:745
struct SaveBuffer
{
    void* unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t position;

    void BGSSaveGameBuffer_ExpandBuffer(uint32_t required);

    template <class T>
    void WriteValue(T value)
    {
        uint32_t end = position + sizeof(T);
        if (end > capacity)
            BGSSaveGameBuffer_ExpandBuffer(end);
        *reinterpret_cast<T*>(data + position) = value;
        position = end;
    }
};

struct SavedState
{
    void AITimer_SaveGame(SaveBuffer* buffer);
};

struct SavedBase
{
    uint32_t unk00;

    void CombatFlagsT_int_SaveGame(SaveBuffer* buffer);
};

struct SavedValue : SavedBase
{
    float unk04;
    SavedState unk08;

    void CombatBehaviorRepeat_SaveGame(SaveBuffer* buffer);
};

void SavedValue::CombatBehaviorRepeat_SaveGame(SaveBuffer* buffer)
{
    CombatFlagsT_int_SaveGame(buffer);
    buffer->WriteValue(unk04);
    unk08.AITimer_SaveGame(buffer);
}

// @f4 0x1410c4f80  game/ai/combat/CombatBehaviorFlowControl.cpp:756
namespace ns_CombatBehaviorRepeat_LoadGame {
struct Stream;

void CombatFlagsT_int_LoadGame(void* self, Stream* stream);
void BGSLoadGameBuffer_LoadDataEndian(Stream* stream, void* data, uint32_t size, uint32_t count);
void AITimer_LoadGame(void* self, Stream* stream);

struct CombatBehaviorRepeat
{
    uint32_t Flags;
    uint32_t fRepeatTime;             // 0x04
    char sub[8];                // 0x08

    void CombatBehaviorRepeat_LoadGame(Stream* stream);
};

void CombatBehaviorRepeat::CombatBehaviorRepeat_LoadGame(Stream* apLoadGameBuffer)
{
    CombatFlagsT_int_LoadGame(this, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &fRepeatTime, 4, 4);
    AITimer_LoadGame(sub, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorRepeat_LoadGame

// @f4 0x1410c4fd0  game/ai/combat/CombatBehaviorFlowControl.cpp:777
namespace ns_CombatBehaviorWaitForCondition_Update {
// The thread-local holder slot at .tls offset 0x8f0.  src: data in the executable
extern "C" { extern __declspec(thread) uint8_t CombatBehaviorController_pCurrentThread[]; }

// The queue advance.  src: traced callee
extern "C" void CombatBehaviorThread_Ascend(void* p);

// The sub-object's virtual table; slot 10 is the predicate.  src: reasoned name
struct SubVTable {
    void* m_pad000[10];
    int (*m_pMethod10)(void* self);   // +0x50
};

// The sub-object.  src: reasoned name
struct SubObject {
    SubVTable* m_pVTable;   // +0x00
};

// The holder.  src: reasoned name
struct Holder {
    uint8_t m_pad000[0x138];
    SubObject* m_pSub;   // +0x138
};

// Advances the holder's queue when its sub-object predicate passes.  src: reasoned name
void CombatBehaviorWaitForCondition_Update()
{
    Holder* h = *(Holder**)CombatBehaviorController_pCurrentThread;

    if (h->m_pSub->m_pVTable->m_pMethod10(h->m_pSub))
        CombatBehaviorThread_Ascend(*(Holder**)CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorWaitForCondition_Update

// @f4 0x1410c5020  game/ai/combat/CombatBehaviorFlowControl.cpp:787
namespace ns_CombatBehaviorWaitForCondition_Validate {
extern "C" void* CombatBehaviorTreeValueNode_unsigned_int_GetClassType(void* self);

struct CombatBehaviorTreeNode
{
    virtual void V0();
    virtual void GetName();
    virtual void Enter();
    virtual void Exit();
    virtual void Update();
    virtual void Abort();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Validate();
    virtual void* GetType();
};

bool CombatBehaviorWaitForCondition_Validate(CombatBehaviorTreeNode* apNode)
{
    void** p = (void**)CombatBehaviorTreeValueNode_unsigned_int_GetClassType(apNode);
    void** r = (void**)apNode->GetType();
    return *r == *p;
}
}   // namespace ns_CombatBehaviorWaitForCondition_Validate

// @f4 0x1410c5060  game/ai/combat/CombatBehaviorFlowControl.cpp:795
namespace ns_CombatBehaviorIdle_ctor {
extern float AITimer_fTimer;

struct Range
{
    float minimum;
    float maximum;

    Range() : minimum(-FLT_MAX), maximum(-FLT_MAX)
    {
    }

    Range* CombatBehaviorIdle_ctor(float maximumValue);
};

Range* Range::CombatBehaviorIdle_ctor(float afTime)
{
    this->Range::Range();
    const float minimumValue = AITimer_fTimer;
    maximum = afTime;
    minimum = minimumValue;
    return this;
}
}   // namespace ns_CombatBehaviorIdle_ctor

// @f4 0x1410c5090  game/ai/combat/CombatBehaviorFlowControl.cpp:801
namespace ns_CombatBehaviorIdle_Update {
struct CombatBehaviorThread;

extern float AITimer_fTimer;
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

struct CombatBehaviorIdle
{
    float Timer_fStartTime;
    float Timer_fTargetTime;
    void Update();
};

void CombatBehaviorIdle::Update()
{
    float remaining = AITimer_fTimer - Timer_fStartTime;
    if (remaining >= Timer_fTargetTime)
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorIdle_Update

// @f4 0x1410c50d0  game/ai/combat/CombatBehaviorFlowControl.cpp:809
namespace ns_CombatBehaviorIdle_SaveGame {
void AITimer_SaveGame();

void CombatBehaviorIdle_SaveGame(void)
{
    AITimer_SaveGame();
    return;
}
}   // namespace ns_CombatBehaviorIdle_SaveGame

// @f4 0x1410c50e0  game/ai/combat/CombatBehaviorFlowControl.cpp:818
namespace ns_CombatBehaviorIdle_LoadGame {
void AITimer_LoadGame();

void CombatBehaviorIdle_LoadGame(void)
{
    AITimer_LoadGame();
    return;
}
}   // namespace ns_CombatBehaviorIdle_LoadGame

// @f4 0x1410c50f0  game/ai/combat/CombatBehaviorFlowControl.cpp:837
namespace ns_CombatBehaviorPause_Enter {
extern __declspec(thread) int64_t CombatBehaviorController_pCurrentThread;

void CombatBehaviorPause_Enter(void)

{
  uint32_t *destination1;
  destination1 = (uint32_t *)(CombatBehaviorController_pCurrentThread
                   + 0x150);
  *destination1 = *destination1 | 1;
  return;
}
}   // namespace ns_CombatBehaviorPause_Enter

// @f4 0x1410c5120  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* CombatBehaviorFlowControl_lambda_dc8d0307_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1410c5130  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatBehaviorFlowControl_lambda_dc8d0307_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorFlowControl_lambda_dc8d0307_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorFlowControl_lambda_dc8d0307_operator_call

// @f4 0x1410c51b0  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorFlowControl_lambda_a9202580_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x1410c5240  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorFlowControl_lambda_1833a05d_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatBehaviorFlowControl_lambda_1833a05d_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorFlowControl_lambda_1833a05d_operator_call

// @f4 0x1410c5260  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorFlowControl_lambda_1833a05d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatBehaviorFlowControl_lambda_1833a05d_helper_func_cdecl(void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatBehaviorFlowControl_lambda_1833a05d_helper_func_cdecl

// @f4 0x1410c52b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorFlowControl_lambda_502f50f1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorFlowControl_lambda_502f50f1_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorFlowControl_lambda_502f50f1_operator_call

// @f4 0x1410c5300  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatBehaviorFlowControl_lambda_502f50f1_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorFlowControl_lambda_502f50f1_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_CombatBehaviorFlowControl_lambda_502f50f1_helper_func_cdecl

// @f4 0x1410c5360  bscore/BSTArray.inl:641
struct Object;
struct Elem1_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Elem1_8
{
	unsigned int u0;
	float f4;
};

unsigned int BSTArray_Add_BSTTuple_uint_float(Object* apThis, unsigned int auiArg1, float afArg2)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm28(&apThis->k0);
	unsigned int r0 = apThis->k18.AddUninitialized(kLocalm28, capacity2, 8);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_8* v1 = (Elem1_8*)&((Elem1_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->f4 = afArg2;
	v1->u0 = (unsigned int)auiArg1;
	}
	}
	return r0;
}

// @f4 0x1410c5400  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSTTuple_unsigned_int_float_ctor_CombatBehaviorFlowControl {
// A scratch-memory allocator: a block pointer, a second pointer and a capacity.
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t itemSize);

// Constructs an empty scratch array and reserves room for the requested number of eight byte items.
ScrapArray* BSScrapArray_BSTTuple_unsigned_int_float_ctor_CombatBehaviorFlowControl(ScrapArray* array, uint32_t auiReserveSize)
{
    array->allocator.pScrapHeap = 0;
    array->allocator.pBuffer = 0;
    array->allocator.uiAllocSize = 0;
    BSTArrayBase_ctor(&array->base);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    BSTArrayBase_InitialReserve(&array->base, functor, auiReserveSize, 8);
    return array;
}
}   // namespace ns_BSScrapArray_BSTTuple_unsigned_int_float_ctor_CombatBehaviorFlowControl

// @f4 0x1410c5470  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator_ctor_CombatBehaviorFlowControl {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSTTuple<uint,float>, BSScrapArrayAllocator>
class BSTTupleUintFloatScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSTTupleUintFloatScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSTTupleUintFloatScrapBSTArray* BSTTupleUintFloatScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, 8  /* sizeof(BSTTuple<uint,float>) */);
    return this;
}
}   // namespace ns_BSTArray_BSTTuple_unsigned_int_float_BSScrapArrayAllocator_ctor_CombatBehaviorFlowControl

// @f4 0x1410c5590  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_CombatBehaviorFlowControl {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_CombatBehaviorFlowControl(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_InitialReserve_CombatBehaviorFlowControl(uint32_t aiReserveSize)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, aiReserveSize, sizeof(void*));
}
}   // namespace ns_BSTArray_InitialReserve_CombatBehaviorFlowControl

// @f4 0x1410c5600  bscore/BSTArray.inl:1076
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_CombatBehaviorThread_BSTArrayHeapAllocator_RemoveAt(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}

// @f4 0x142abbb50  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlowControl {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlowControl();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlowControl() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlowControl);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlowControl

// @f4 0x142abbb80  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorFlowControl()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142abbb90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFlowControl {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFlowControl();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFlowControl()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFlowControl);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFlowControl

// @f4 0x142abbba0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorFlowControl();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorFlowControl()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorFlowControl);
}

// @f4 0x142abbbb0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFlowControl {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFlowControl();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFlowControl()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFlowControl);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFlowControl

// @f4 0x142abbbc0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatBehaviorFlowControl {
extern float DEG_1_CombatBehaviorFlowControl;
extern float DEG_15_CombatBehaviorFlowControl;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorFlowControl()
{
    DEG_15_CombatBehaviorFlowControl = DEG_1_CombatBehaviorFlowControl * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorFlowControl

// @f4 0x142abbbe0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatBehaviorFlowControl {
extern float DEG_TO_RAD_CombatBehaviorFlowControl;
extern float DEG_1_CombatBehaviorFlowControl;

void init_DEG_1_CombatBehaviorFlowControl()
{
    DEG_1_CombatBehaviorFlowControl = DEG_TO_RAD_CombatBehaviorFlowControl;
}
}   // namespace ns_init_DEG_1_CombatBehaviorFlowControl

// @f4 0x142abbc00  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatBehaviorFlowControl[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorFlowControl()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorFlowControl, 0);
}

// @f4 0x142abbc10  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorFlowControl {
extern float fHk2BSScaleSC_CombatBehaviorFlowControl;
extern float fBS2HkScaleSC_CombatBehaviorFlowControl;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorFlowControl()
{
    fBS2HkScaleSC_CombatBehaviorFlowControl = 1.0f / fHk2BSScaleSC_CombatBehaviorFlowControl;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorFlowControl

// @f4 0x142abbc30  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorFlowControl {
extern float DEG_15_CombatBehaviorFlowControl;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorFlowControl;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorFlowControl()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorFlowControl = DEG_15_CombatBehaviorFlowControl;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorFlowControl

// @f4 0x142abbc50  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorFlowControl {
extern float DEG_1_CombatBehaviorFlowControl;
extern float fSmallAngleS_CombatBehaviorFlowControl;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorFlowControl()
{
    fSmallAngleS_CombatBehaviorFlowControl = DEG_1_CombatBehaviorFlowControl;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorFlowControl

// @f4 0x142abbc70  bspathfinding/MovementDefines.h:208
extern float DEG_1_CombatBehaviorFlowControl;
extern float fSmallAngleSpeedS_CombatBehaviorFlowControl;

// Copies one float setting into its dependent global
// src: reasoned name (static initializer)
void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorFlowControl()
{
    fSmallAngleSpeedS_CombatBehaviorFlowControl = DEG_1_CombatBehaviorFlowControl;
}

// @f4 0x142abbc90  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorFlowControl {
extern float fBS2HkScaleSC_CombatBehaviorFlowControl;
extern float vBS2HkScaleSC_CombatBehaviorFlowControl;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorFlowControl;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorFlowControl;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorFlowControl()
{
	vBS2HkScaleSC_CombatBehaviorFlowControl = fBS2HkScaleSC_CombatBehaviorFlowControl;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorFlowControl = fBS2HkScaleSC_CombatBehaviorFlowControl;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorFlowControl = fBS2HkScaleSC_CombatBehaviorFlowControl;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorFlowControl

// @f4 0x142abbcc0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorFlowControl {
extern float fHk2BSScaleSC_CombatBehaviorFlowControl;
extern float vHk2BSScaleSC_CombatBehaviorFlowControl;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorFlowControl;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorFlowControl;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorFlowControl()
{
	vHk2BSScaleSC_CombatBehaviorFlowControl = fHk2BSScaleSC_CombatBehaviorFlowControl;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorFlowControl = fHk2BSScaleSC_CombatBehaviorFlowControl;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorFlowControl = fHk2BSScaleSC_CombatBehaviorFlowControl;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorFlowControl

// @f4 0x142beb3d0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlowControl {
// dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'  // src: PDB 1.10.155

// One past the end of the 2^21-entry handle table cleared here.  // src: PDB 1.10.155
extern unsigned char BSTSingletonSDMBase_pinstanceS_Pathing[];

// Handle table object with the reference count and the release slot.  // src: PDB 1.10.155
struct BSHandleRefObject  // src: PDB 1.10.155
{
    virtual void slot0();
    virtual void DeleteThis();  // src: F4SE
    volatile long m_uiRefCount;  // src: PDB 1.10.155
};

struct HandleEntry  // src: PDB 1.10.155
{
    BSHandleRefObject* pObject;  // src: PDB 1.10.155
    unsigned __int64 uiUnused;
};

// Drops the table's reference to every live handle, newest entry first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlowControl()
{
    int index = 0x1FFFFF;
    HandleEntry* pEntry = reinterpret_cast<HandleEntry*>(BSTSingletonSDMBase_pinstanceS_Pathing);
    do
    {
        --pEntry;
        BSHandleRefObject* pObject = pEntry->pObject;
        if (pObject != nullptr && (_InterlockedDecrement(&pObject->m_uiRefCount) & 0x3FF) == 0)
            pObject->DeleteThis();
    } while (--index >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorFlowControl

// @f4 0x142beb430
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFlowControl {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFlowControl()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorFlowControl

// @f4 0x142beb440
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorFlowControl {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorFlowControl()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorFlowControl

// @f4 0x142beb450
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFlowControl {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFlowControl()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorFlowControl
