// Functions of game/ai/combat/CombatBehaviorChargingMovement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "BSPathingLocation.h"
#include "AITimer.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint2.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <float.h>
#include <new>
#include <type_traits>
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include <cstdint>
#include <string.h>
#include "BSFixedString.h"
#include <stdlib.h>
#include <cstring>
#include "shared/BGSSaveGameBuffer.h"
#include "shared/BSPathingSearchParameters.h"
#include "shared/CombatBehaviorStack.h"
#include "shared/CombatPathingSearchPolicy.h"
#include "shared/DeletableObject.h"
#include "shared/FactoryMapEntry.h"
#include "shared/FixedString.h"
#include "shared/IBSTCreator.h"
#include "shared/Member18_Object.h"
#include "shared/ObjectPtr.h"
#include "shared/ScatterEntry.h"
#include "Actor.h"
#include "shared/CombatState.h"
#include "shared/CombatInventory.h"
#include "shared/CombatPathDestinationActor.h"
#include "shared/BehaviorFrame.h"
#include "shared/BehaviorFrames.h"
#include "NiPointer.h"
#include "shared/CombatTargetLocationSearch.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "shared/CombatPathingGoalPolicy.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/BSPathingLockData.h"
#include "shared/BSPathingActorAttributes.h"
#include "shared/CombatObjectBase.h"
#include "fields/CombatBehaviorThread.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatBehaviorContextGrenade.h"
#include "types/CombatBehaviorThread.h"
#include "types/ConditionalChildSelector.h"
#include "types/CombatController.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSPathingCell.h"
#include "shared/TableEntry.h"
#include "types/CombatDelegateBase.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/CombatBehaviorContextChargingMovement.h"
#include "types/CombatBehaviorContextCloseMovement.h"
#include "types/BSFastNavmeshTriLocation.h"
#include "types/CombatNavmeshSearchNode.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/CombatPathingRequest.h"
#include "types/BSNavmesh.h"
#include "types/CombatPathingGoalPolicyLocation.h"
#include "types/CombatPathingGoalPolicyStandard.h"
#include "types/CombatPathingGoalPolicyFindTargetLocation.h"
#include "types/CombatPathingSearchPolicyCharge.h"
#include "types/IMovementParameters.h"
#include "types/BSPathingStart.h"
#include "types/BSPathingGoal.h"
#include "types/BSPathingSearchAreaRestrictions.h"
#include "types/BSPathingRestrictions.h"
#include "types/MeanderSettingsData.h"
#include "types/BSPathingSolution.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "BSTSingletonImplicit.h"
#include "shared/CombatBehaviorNode.h"
#include "types/CombatBehaviorController.h"
#include "types/CombatBehaviorAccessors.h"
#include "shared/CombatPathingGoalPolicyWithdraw.h"
#include "enums/BSCRC32.h"

// @f4 0x14086ead0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_CombatPathingRequestGeneric_CombatPathingGoalPolicyCharge {
// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy_CombatPathingRequestGeneric_CombatPathingGoalPolicyCharge(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy_CombatPathingRequestGeneric_CombatPathingGoalPolicyCharge(DeletableObject* apCreatedObject) const
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathingRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14086eaf0  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_Destroy_CombatPathingRequestGeneric_CombatPathingGoalPolicyWithdraw {
// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy_CombatPathingRequestGeneric_CombatPathingGoalPolicyWithdraw(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy_CombatPathingRequestGeneric_CombatPathingGoalPolicyWithdraw(DeletableObject* apCreatedObject) const
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatPathingRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14086eb10  bssystem/bstcreatefactory.h:111
namespace ns_BSTDerivedCreator_CombatChargingSearchData_CombatObjectBase_Destroy {
// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_CombatChargingSearchData_CombatObjectBase_Destroy(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_CombatChargingSearchData_CombatObjectBase_Destroy(DeletableObject* apCreatedObject) const
{
    delete apCreatedObject;
}
}   // namespace ns_BSTDerivedCreator_CombatChargingSearchData_CombatObjectBase_Destroy

// @f4 0x14086eb30  bscore/BSTScatterTable.h:211
void BSTScatterTableKernel_DestructEntry_BSTSmallArray(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}

// @f4 0x14086eb40  bscore/BSTScatterTable.h:211
void BSTScatterTableKernel_DestructEntry_CombatObjectBase(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}

// @f4 0x14086eb50  bscore/BSTScatterTable.h:211
void BSTScatterTableKernel_DestructEntry_uchar(void *object) {
  char *bytes = static_cast<char *>(object);
  *reinterpret_cast<uint64_t *>(bytes + 8) = 0;
}

// @f4 0x14086eb60  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_AStarNode()
{
}

// @f4 0x14086eb70  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_CombatBehaviorTreeNode_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x14086eb80  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_CombatStaticBlackboardMemberBase()
{
}

// @f4 0x14086eb90  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_float_bool()
{
}

// @f4 0x14086eba0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle()
{
}

// @f4 0x14086ebb0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_DestructItems()
{
}

// @f4 0x14086ebc0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_DestructItems()
{
}

// @f4 0x14086ebd0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_CombatProblematicTargets()
{
}

// @f4 0x14086ebe0  bscore/BSTScatterTable.h:1340
// src: modding community (BSTScatterTable entry, 0x10 bytes).
struct ScatterEntry10 {
    char bytes[0x10];
};

// src: reasoned name. A BSTScatterTable iterator: the current entry and the end of the entries.
struct ScatterIterator10 {
    ScatterIterator10(ScatterEntry10* entry, ScatterEntry10* end) : entry(entry), end(end) {}

    ScatterEntry10* entry;  // 00
    ScatterEntry10* end;    // 08
};

// src: modding community (BSTScatterTable with 0x10-byte entries).
struct ScatterTable10 {
    uint32_t unk00;            // 00
    uint32_t capacity;         // 04
    char unk08[0x18];          // 08
    ScatterEntry10* entries;   // 20
};

class ScatterTable10Ends : public ScatterTable10 {
public:
    ScatterIterator10 BSTScatterTableBase_EndImpl_uchar();
};

// src: reasoned name (BSTScatterTable::end, one instance of the template; the class exists only to make it a
// member). The past-the-end iterator, or a null one when no entries are allocated.
ScatterIterator10 ScatterTable10Ends::BSTScatterTableBase_EndImpl_uchar()
{
    if (entries) {
        ScatterEntry10* end = entries + capacity;
        return ScatterIterator10(end, end);
    }
    return ScatterIterator10(0, 0);
}

// @f4 0x14086ec10  game/ai/combat/CombatBehaviorFlowControl.inl:29
namespace ns_CombatBehaviorChildSelector_RandomChanceChildSelector_Enter {
// src: PC_PDB_2019 0x14086ec10 (declaration types; members are read and written at byte offsets)

extern __declspec(thread) uint8_t CombatBehaviorController_pCurrentThread[];
uint32_t RandomChanceChildSelector_SelectChild(uint8_t*, uint8_t*, uint32_t);
void CombatBehaviorThread_Ascend(uint8_t*);
void CombatBehaviorThread_Descend_uint(uint8_t*, uint32_t);
void CombatBehaviorThread_SetFailed(uint8_t*, bool);

void CombatBehaviorChildSelector_RandomChanceChildSelector_Enter(uint8_t* self)
{
    uint64_t t0;
    uint64_t t1;
    uint32_t selectChild;
    uint64_t t3;
    t0 = *(uint64_t*)(CombatBehaviorController_pCurrentThread);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x138);
    selectChild = RandomChanceChildSelector_SelectChild((self + 0x4), (uint8_t*)t1, 0xffffffffu);
    t3 = *(uint64_t*)(CombatBehaviorController_pCurrentThread);
    if ((selectChild != 0xffffffffu)) {
        CombatBehaviorThread_Descend_uint((uint8_t*)t3, selectChild);
        return;
    } else {
        CombatBehaviorThread_SetFailed((uint8_t*)t3, true);
        CombatBehaviorThread_Ascend((uint8_t*)*(uint64_t*)(CombatBehaviorController_pCurrentThread));
        return;
    }
}
}   // namespace ns_CombatBehaviorChildSelector_RandomChanceChildSelector_Enter

// @f4 0x14086ec80  game/ai/combat/CombatBehaviorFlowControl.inl:205
namespace ns_CombatBehaviorDynamicSelector_ConditionalChildSelector_Enter {

class CombatBehaviorThread
{
public:
    void Ascend();
    void SetFailed(bool abFailed);

    CombatBehaviorTreeNode* GetNode() const { return pNode; }
    char pad00[0x138];
    CombatBehaviorTreeNode* pNode;      // 0x138
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehavior
{
protected:
    CombatBehaviorThread* CreateChildThread(unsigned int auiChild, bool abFlag) const;
};

class CombatBehaviorNode : public CombatBehavior
{
public:
    char node;
};

class ConditionalChildSelector
{
public:
    unsigned int SelectChild(const CombatBehaviorTreeNode* apNode, unsigned int auiPrev) const;
    char sel;
};

template <class Selector>
class CombatBehaviorDynamicSelector : public CombatBehaviorNode, public Selector
{
public:
    void Enter();

    CombatBehaviorThread* pChildThread;     // 0x08
    unsigned int uiCurrentChild;            // 0x10
};

// src: PC_PDB_2019 0x14086ec80
template <>
void CombatBehaviorDynamicSelector<ConditionalChildSelector>::Enter()
{
    uiCurrentChild = SelectChild(CombatBehaviorController_pCurrentThread->GetNode(), 0xffffffff);
    if (uiCurrentChild != 0xffffffff)
    {
        pChildThread = CreateChildThread(uiCurrentChild, true);
    }
    else
    {
        CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
        thread->SetFailed(true);
        thread->Ascend();
    }
}
}   // namespace ns_CombatBehaviorDynamicSelector_ConditionalChildSelector_Enter

// @f4 0x14086ed10  game/ai/combat/CombatBehaviorFlowControl.inl:79
namespace ns_CombatBehaviorFallbackSelector_NextChildSelector_Enter {
// src: PC_PDB_2019 0x14086ed10 (declaration types; members are read and written at byte offsets)

extern __declspec(thread) uint8_t CombatBehaviorController_pCurrentThread[];
uint32_t NextChildSelector_SelectChild(uint8_t*, uint8_t*, uint32_t);
void CombatBehaviorThread_Ascend(uint8_t*);
void CombatBehaviorThread_Descend_uint(uint8_t*, uint32_t);
void CombatBehaviorThread_SetFailed(uint8_t*, bool);

void CombatBehaviorFallbackSelector_NextChildSelector_Enter(uint8_t* self)
{
    uint32_t t0;
    uint64_t t1;
    uint64_t t2;
    uint32_t selectChild;
    uint64_t t4;
    t0 = *(uint32_t*)(self + 0x4);
    t1 = *(uint64_t*)(CombatBehaviorController_pCurrentThread);
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x138);
    selectChild = NextChildSelector_SelectChild((self + 0x1), (uint8_t*)t2, t0);
    *(uint32_t*)(self + 0x4) = selectChild;
    t4 = *(uint64_t*)(CombatBehaviorController_pCurrentThread);
    if ((selectChild != 0xffffffffu)) {
        CombatBehaviorThread_Descend_uint((uint8_t*)t4, selectChild);
        return;
    } else {
        CombatBehaviorThread_SetFailed((uint8_t*)t4, true);
        CombatBehaviorThread_Ascend((uint8_t*)*(uint64_t*)(CombatBehaviorController_pCurrentThread));
        return;
    }
}
}   // namespace ns_CombatBehaviorFallbackSelector_NextChildSelector_Enter

// @f4 0x14086ed90  game/ai/combat/CombatBehaviorTreeNode.inl:214
namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorFunc {
typedef uint64_t (*Callback0R)(void);
typedef void (*Callback0V)(void);
extern void CombatBehaviorThread_Ascend(uint64_t);
extern void CombatBehaviorThread_Descend_uint(uint64_t, uint64_t);

void CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorFunc(int64_t self,int64_t apThread)
{
  char value1;

  ((Callback0V)(*(uint64_t *)(self + 0x30)))();
  value1 = (char)(((Callback0R)(*(uint64_t *)(self + 0x28)))());
  if (value1 != '\0') {
    CombatBehaviorThread_Descend_uint((uint64_t)(apThread), (uint64_t)(0));
    return;
  }
  if (*(char *)(self + 0x38) != '\0') {
    *(uint32_t *)&((fields::CombatBehaviorThread *)apThread)->eStatus = 1;
  }
  CombatBehaviorThread_Ascend((uint64_t)(apThread));
  return;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorFunc

// @f4 0x14086ede0  game/ai/combat/CombatBehaviorTreeNode.inl:214
namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1 {
struct Object;

struct Member28_Object
{
	char data[0x20];
};

struct Object
{
	char pad00[0x28];
	Member28_Object k28;
	unsigned char u48;
};


unsigned char CombatBehaviorFunc1_operator_cast_bool_bool_CombatBehaviorMemberFunc1(void*);
void CombatBehaviorThread_Descend_uint(CombatBehaviorThread*, unsigned int);
void CombatBehaviorThread_Ascend(CombatBehaviorThread*);

void CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1(Object* apThis, CombatBehaviorThread* apThread)
{
	unsigned char k282 = CombatBehaviorFunc1_operator_cast_bool_bool_CombatBehaviorMemberFunc1(&apThis->k28);
	if ((unsigned char)k282)
	{
	CombatBehaviorThread_Descend_uint(apThread, 0);
	return;
	}
	if (apThis->u48)
	{
	apThread->eStatus = CombatBehaviorThread::FAILED;
	}
	CombatBehaviorThread_Ascend(apThread);
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1

// @f4 0x14086ee40  game/ai/combat/CombatBehaviorTreeNode.inl:214
namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement {
// addr: 0x14088c6a0
// src: reasoned from PC_PDB_2019 0x14088c6a0 (CombatBehaviorTreeConditionalNode grenade expression Enter)

struct ValueEntry
{
    void* unk00;
    uint32_t offset;
    uint32_t unk0C;
};

struct ValueArray
{
    uint64_t base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    union
    {
        ValueEntry* heapEntries;
        ValueEntry localEntries[1];
    };

    ValueEntry* GetEntries() // inlined accessor
    {
        return (flags & 0x80000000) ? localEntries : heapEntries;
    }
};

struct ObjectPtr
{
    ValueArray* values;
    uint32_t index;
};

struct CombatBehaviorThread
{
    char pad000[0x128];
    ObjectPtr ContextPtr;
    char pad138[0x148 - 0x138];
    int eStatus;
};

// CombatBehaviorThread::Ascend
void CombatBehaviorThread_Ascend(CombatBehaviorThread* apThread);
// CombatBehaviorThread::Descend
void CombatBehaviorThread_Descend_uint(CombatBehaviorThread* apThread, unsigned int aChild);

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

inline void* GetValuePointer(ValueArray* const& values, const uint32_t& index) // inlined accessor
{
    return (void*)(values->GetEntries()[index].offset + values->base);
}

struct ContextBaseA
{
    uint64_t unk00;
};

struct ContextBaseB
{
    uint64_t unk00;
};


typedef float (CombatBehaviorContextGrenade::*MemberFunc)() const;

struct Expression
{
    bool (*func)(float);
    MemberFunc member;

    operator bool() const // inlined accessor
    {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        ObjectPtr handle = pThread->ContextPtr;
        return func((((CombatBehaviorContextGrenade*)GetValuePointer(handle.values, handle.index))->*member)());
    }
};

struct ConditionalNode
{
    char pad00[0x28];
    Expression expression;
    bool bFailState;
};

void CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement(const ConditionalNode* node, CombatBehaviorThread* apThread)
{
    if (node->expression)
    {
        CombatBehaviorThread_Descend_uint(apThread, 0);
        return;
    }
    if (node->bFailState)
        apThread->eStatus = ::CombatBehaviorThread::FAILED;
    CombatBehaviorThread_Ascend(apThread);
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement

// @f4 0x14086eee0  game/ai/combat/CombatBehaviorTreeNode.inl:214
namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement_2 {
// addr: 0x14088c6a0
// src: reasoned from PC_PDB_2019 0x14088c6a0 (CombatBehaviorTreeConditionalNode grenade expression Enter)

struct ValueEntry
{
    void* unk00;
    uint32_t offset;
    uint32_t unk0C;
};

struct ValueArray
{
    uint64_t base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    union
    {
        ValueEntry* heapEntries;
        ValueEntry localEntries[1];
    };

    ValueEntry* GetEntries() // inlined accessor
    {
        return (flags & 0x80000000) ? localEntries : heapEntries;
    }
};

struct ObjectPtr
{
    ValueArray* values;
    uint32_t index;
};

struct CombatBehaviorThread
{
    char pad000[0x128];
    ObjectPtr ContextPtr;
    char pad138[0x148 - 0x138];
    int eStatus;
};

// CombatBehaviorThread::Ascend
void CombatBehaviorThread_Ascend(CombatBehaviorThread* apThread);
// CombatBehaviorThread::Descend
void CombatBehaviorThread_Descend_uint(CombatBehaviorThread* apThread, unsigned int aChild);

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

inline void* GetValuePointer(ValueArray* const& values, const uint32_t& index) // inlined accessor
{
    return (void*)(values->GetEntries()[index].offset + values->base);
}

struct ContextBaseA
{
    uint64_t unk00;
};

struct ContextBaseB
{
    uint64_t unk00;
};


typedef float (CombatBehaviorContextGrenade::*MemberFunc)() const;

struct Expression
{
    bool (*func)(float);
    MemberFunc member;

    operator bool() const // inlined accessor
    {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        ObjectPtr handle = pThread->ContextPtr;
        return func((((CombatBehaviorContextGrenade*)GetValuePointer(handle.values, handle.index))->*member)());
    }
};

struct ConditionalNode
{
    char pad00[0x28];
    Expression expression;
    bool bFailState;
};

void CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement_2(const ConditionalNode* node, CombatBehaviorThread* apThread)
{
    if (node->expression)
    {
        CombatBehaviorThread_Descend_uint(apThread, 0);
        return;
    }
    if (node->bFailState)
        apThread->eStatus = ::CombatBehaviorThread::FAILED;
    CombatBehaviorThread_Ascend(apThread);
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement_2

// @f4 0x14086ef80  game/ai/combat/CombatBehaviorTreeNode.inl:260
namespace ns_CombatBehaviorTreeCreateContextNode_Enter_CombatBehaviorContextChargingMovement {
struct CombatBehaviorContextChargingMovement
{
    void CombatBehaviorContextChargingMovement_ctor();
};

struct CombatBehaviorStack;

struct CombatBehaviorStackObjectPtr
{
    CombatBehaviorStack* stack;
    uint32_t offset;
};

struct CombatBehaviorStack
{
    char* data;
    uint32_t capacity;
    uint32_t size;
    void CheckBuffer(uint32_t newSize);
    CombatBehaviorStackObjectPtr Push(uint32_t size);
};

struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;
    char pad10[278];
};

struct CombatStaticBlackboardMemberArrayCloseMovement
{
    char pad00[24];
    uint32_t count;
};

struct CombatBehaviorTreeCreateContextNodeBase;

struct CombatBehaviorTreeCreateContextNodeCombatBehaviorContextChargingMovement
{
    CombatBehaviorTreeCreateContextNodeBase* base;
    void CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextChargingMovement(CombatBehaviorThread* thread, CombatBehaviorStackObjectPtr contextPtr) const;
    void Enter(CombatBehaviorThread* apThread) const;
};

CombatStaticBlackboardMemberArrayCloseMovement* BSTSingletonImplicit_QInstance_CombatBehaviorContextCloseMovement();

CombatBehaviorStackObjectPtr CombatBehaviorStack::Push(uint32_t size)
{
    uint32_t newSize = size + this->size;
    CheckBuffer(newSize);
    CombatBehaviorStackObjectPtr result;
    result.stack = this;
    result.offset = this->size;
    this->size = newSize;
    if (this->data + result.offset)
        ((CombatBehaviorContextChargingMovement*)(this->data + result.offset))->CombatBehaviorContextChargingMovement_ctor();
    return result;
}

// src: PC_PDB_2019 0x14086ef80
void CombatBehaviorTreeCreateContextNodeCombatBehaviorContextChargingMovement::Enter(CombatBehaviorThread* apThread) const
{
    uint32_t contextSize = (BSTSingletonImplicit_QInstance_CombatBehaviorContextCloseMovement()->count + 3) & 0xfffffffc;
    CombatBehaviorStackObjectPtr pcontextPtr = apThread->Stack.Push((contextSize + 0x70) & 0xfffffffc);
    this->CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextChargingMovement(apThread, pcontextPtr);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Enter_CombatBehaviorContextChargingMovement

// @f4 0x14086f000  game/ai/combat/CombatBehaviorTreeNode.inl:107
namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorDynamicSelector {


// src: PDB 1.10.155 (CombatBehaviorDynamicSelector<Selector>: CombatBehaviorNode, Selector; both bases empty)
template <class Selector>
struct CombatBehaviorDynamicSelector
{
	unsigned __int8 gap0;
	CombatBehaviorThread* pChildThread;
	unsigned int uiCurrentChild;
	float fInterval;
	AITimer UpdateTimer;
};


// src: PDB 1.10.155 (CombatBehaviorTreeNodeObjectBase<NodeT> is an empty base between the two)
template <class NodeT, class DataT>
struct CombatBehaviorTreeNodeObject1 : CombatBehaviorTreeNode
{
	DataT Data1;
};

// AITimer::fTimer (src: PDB 1.10.155)
extern float AITimer_fTimer;

// CombatBehaviorStack::CheckBuffer (src: PDB 1.10.155)
void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* pStack, unsigned int uiSize);

// CombatBehaviorDynamicSelector<ConditionalChildSelector>::Enter (src: PDB 1.10.155)
void CombatBehaviorDynamicSelector_ConditionalChildSelector_Enter(CombatBehaviorDynamicSelector<ConditionalChildSelector>* pSelector);

// CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>::Enter
// (src: PDB 1.10.155; RTTI virtual slot 2 of the node object class)
void CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorDynamicSelector(
	CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>* pThis,
	CombatBehaviorThread* apThread)
{
	unsigned int uiNewSize =
		apThread->Stack.uiSize + sizeof(CombatBehaviorDynamicSelector<ConditionalChildSelector>);
	CombatBehaviorStack_CheckBuffer(&apThread->Stack, uiNewSize);

	unsigned int uiOldSize = apThread->Stack.uiSize;
	apThread->Stack.uiSize = uiNewSize;

	CombatBehaviorDynamicSelector<ConditionalChildSelector>* pSelector =
		(CombatBehaviorDynamicSelector<ConditionalChildSelector>*)(apThread->Stack.pBuffer + uiOldSize);
	if (pSelector != nullptr)
	{
		float fTimer;
		float Data1 = pThis->Data1;
		pSelector->pChildThread = nullptr;
		pSelector->uiCurrentChild = -1;
		pSelector->fInterval = Data1;
		AITimer* pUpdateTimer = &pSelector->UpdateTimer;
		pUpdateTimer->fStartTime = -FLT_MAX;
		pUpdateTimer->fTargetTime = -FLT_MAX;
		fTimer = AITimer_fTimer;
		pUpdateTimer->fTargetTime = Data1;
		pUpdateTimer->fStartTime = fTimer;
	}

	CombatBehaviorDynamicSelector_ConditionalChildSelector_Enter((CombatBehaviorDynamicSelector<ConditionalChildSelector>*)(
		apThread->Stack.pBuffer + apThread->uiStackPosition));
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorDynamicSelector

// @f4 0x14086f110  game/ai/combat/CombatBehaviorTreeNode.inl:107
namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float_Enter {
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatBehaviorIdle_ctor(uint64_t, float);

uint64_t CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float_Enter(uint64_t self, uint64_t apThread)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(apThread + 0xc);
    const uint64_t callResult1 = CombatBehaviorStack_CheckBuffer(apThread, (value1 + 8));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(apThread + 0xc);
    *reinterpret_cast<uint32_t*>(apThread + 0xc) = (value1 + 8);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(apThread);
    if ((static_cast<uint64_t>(value3) + value5) == 0) {
        return callResult1;
    }
    const float value6 = *reinterpret_cast<const float*>(self + 0x28);
    const uint64_t callResult2 = CombatBehaviorIdle_ctor((static_cast<uint64_t>(value3) + value5), value6);
    return callResult2;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float_Enter

// @f4 0x14086f160  game/ai/combat/CombatBehaviorTreeNode.inl:119
namespace ns_CombatBehaviorTreeNodeObject2_Enter_CombatBehaviorSetBlackboardFlag {
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatBehaviorSetBlackboardFlag_ctor(uint64_t, uint64_t, uint32_t);

uint64_t CombatBehaviorTreeNodeObject2_Enter_CombatBehaviorSetBlackboardFlag(uint64_t self, uint64_t apThread)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(apThread + 0xc);
    const uint64_t callResult1 = CombatBehaviorStack_CheckBuffer(apThread, (value1 + 4));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(apThread + 0xc);
    *reinterpret_cast<uint32_t*>(apThread + 0xc) = (value1 + 4);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(apThread);
    if ((static_cast<uint64_t>(value3) + value5) == 0) {
        return callResult1;
    }
    const uint8_t value6 = *reinterpret_cast<const uint8_t*>(self + 0x30);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(self + 0x28);
    const uint64_t callResult2 = CombatBehaviorSetBlackboardFlag_ctor((static_cast<uint64_t>(value3) + value5), value7, static_cast<uint32_t>(value6));
    return callResult2;
}
}   // namespace ns_CombatBehaviorTreeNodeObject2_Enter_CombatBehaviorSetBlackboardFlag

// @f4 0x14086f1b0  game/ai/combat/CombatBehaviorTreeNode.inl:119
namespace ns_CombatBehaviorTreeNodeObject2_Enter_CombatBehaviorWithdraw {
struct Source_14086f1b0 {
    uint8_t unk00[0x28];
    uint32_t firstValue;
    uint32_t secondValue;
};

struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;
    uint8_t unk08[4];
    uint32_t Stack_uiSize;
    uint8_t unk10[0x110];
    uint32_t uiStackPosition;
};

struct Record_14086f1b0 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02[2];
    uint32_t firstValue;
    uint32_t secondValue;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread* buffer, uint32_t size);
void CombatBehaviorEventSink_ctor_CombatBehaviorWithdraw(void* target);
void CombatBehaviorWithdraw_Enter(uint8_t* data);

void CombatBehaviorTreeNodeObject2_Enter_CombatBehaviorWithdraw(Source_14086f1b0* source, CombatBehaviorThread* apThread)
{
    uint32_t end = apThread->Stack_uiSize + 0x30;
    CombatBehaviorStack_CheckBuffer(apThread, end);
    uint32_t start = apThread->Stack_uiSize;
    apThread->Stack_uiSize = end;
    Record_14086f1b0* record = (Record_14086f1b0*)(apThread->Stack_pBuffer + start);

    if (record != 0)
    {
        uint32_t second = source->secondValue;
        uint32_t first = source->firstValue;
        CombatBehaviorEventSink_ctor_CombatBehaviorWithdraw(&record->unk01);
        record->firstValue = first;
        record->secondValue = second;
        (&record->unk10)[0] = 0;
        record->unk18 = 0;
        record->unk20 = 0;
        record->unk28 = 0;
    }

    CombatBehaviorWithdraw_Enter(apThread->Stack_pBuffer + apThread->uiStackPosition);
}
}   // namespace ns_CombatBehaviorTreeNodeObject2_Enter_CombatBehaviorWithdraw

// @f4 0x14086f240  game/ai/combat/CombatBehaviorTreeNode.inl:131
namespace ns_CombatBehaviorTreeNodeObject3_Enter_CombatBehaviorAnimate {
struct CombatBehaviorThread;
struct Object2;
struct Object3;

struct CombatBehaviorThread
{
    void* Stack_pBuffer;
    uint8_t pad8[0x4];
    int Stack_uiSize;
    int8_t pad10[0x110];
    int uiStackPosition;
};

struct Object2
{
    uint8_t pad0[0x28];
    int m28;
    volatile int m2c;
    void CombatBehaviorTreeNodeObject3_Enter_CombatBehaviorAnimate(CombatBehaviorThread* apArg2);
    uint8_t m30;

};

struct Object3
{
    void* __restrict m0;
    void* m8;
    uint32_t m10;
    unsigned int m14;
    uint32_t m18;
    int m1c;
    unsigned char m20;
};

void CombatBehaviorAnimate_Enter(void*);
void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread*, int) throw();
void Object2::CombatBehaviorTreeNodeObject3_Enter_CombatBehaviorAnimate(CombatBehaviorThread* apThread)
{
    auto t1 = apThread->Stack_uiSize;
    int value = t1 + 0x28;
    CombatBehaviorStack_CheckBuffer(apThread, value);
    int value2 = apThread->Stack_uiSize;
    apThread->Stack_uiSize = value;
    auto t3 = (uint8_t*)apThread->Stack_pBuffer;
    Object3* sub = (Object3*)(((unsigned __int64)(uint32_t)value2) + (t3));
    if (sub)
    {
        unsigned char value4 = this->m30;
        int value3 = this->m2c;
        int value5 = (&this->m28)[0];
        auto t4 = (uint64_t*)sub;
        sub->m10 = 0xff7fffff;
        (&sub->m14)[0] = 0xff7fffff;

        (t4)[0] = 0;
        ((uint64_t*)sub)[1] = 0;
        sub->m1c = value3;
        sub->m18 = value5;
        sub->m20 = value4;
    }
    auto t2 = (uint8_t*)apThread->Stack_pBuffer;
    auto t5 = apThread->uiStackPosition;
    CombatBehaviorAnimate_Enter(t2 + ((unsigned __int64)(unsigned int)(t5)));
}
}   // namespace ns_CombatBehaviorTreeNodeObject3_Enter_CombatBehaviorAnimate

// @f4 0x14086f350  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_Enter_CombatBehaviorChildSelector_RandomChanceChildSelector {
struct BehaviorChildArray;

struct CombatBehaviorThread {
    unsigned char* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
    unsigned char recordState[0x110];
    uint32_t uiStackPosition;
};

struct SelectorRecord {
    uint32_t kind;
    uint32_t triedChildren;

    SelectorRecord() : triedChildren(0) {}
};

struct BehaviorSaveRegistry {
    unsigned char registryState[0x138];
    BehaviorChildArray* children;
};

extern __declspec(thread) BehaviorSaveRegistry* CombatBehaviorController_pCurrentThread;
extern void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread*, uint32_t);
extern int RandomChanceChildSelector_SelectChild(uint32_t*, BehaviorChildArray*, int);
extern void CombatBehaviorThread_Descend_uint(BehaviorSaveRegistry*, int);
extern void CombatBehaviorThread_SetFailed(BehaviorSaveRegistry*, bool);
extern void CombatBehaviorThread_Ascend(BehaviorSaveRegistry*);

struct RandomChanceNode {
    void CombatBehaviorTreeNodeObject_Enter_CombatBehaviorChildSelector_RandomChanceChildSelector(CombatBehaviorThread& buffer);
};

void RandomChanceNode::CombatBehaviorTreeNodeObject_Enter_CombatBehaviorChildSelector_RandomChanceChildSelector(CombatBehaviorThread& apThread)
{
    const uint32_t nextSize = apThread.Stack_uiSize + sizeof(SelectorRecord);
    CombatBehaviorStack_CheckBuffer(&apThread, nextSize);
    const uint32_t offset = apThread.Stack_uiSize;
    apThread.Stack_uiSize = nextSize;
    new (apThread.Stack_pBuffer + offset) SelectorRecord;

    SelectorRecord* selector = reinterpret_cast<SelectorRecord*>(apThread.Stack_pBuffer + apThread.uiStackPosition);
    BehaviorSaveRegistry*& registry = CombatBehaviorController_pCurrentThread;
    BehaviorChildArray* children = CombatBehaviorController_pCurrentThread->children;
    const int index = RandomChanceChildSelector_SelectChild(&selector->triedChildren, children, -1);
    if (index != -1)
        return CombatBehaviorThread_Descend_uint(registry, index);
    CombatBehaviorThread_SetFailed(registry, true);
    return CombatBehaviorThread_Ascend(registry);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_Enter_CombatBehaviorChildSelector_RandomChanceChildSelector

// @f4 0x14086f3f0  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_Enter_CombatBehaviorFallbackSelector_NextChildSelector {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorFallbackSelector_NextChildSelector_Enter(void* pointer);

struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
};

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint8_t unknown008[4];
    uint32_t Stack_uiSize;
    uint8_t unknown010[0x110];
    uint32_t uiStackPosition;
};

void CombatBehaviorTreeNodeObject_Enter_CombatBehaviorFallbackSelector_NextChildSelector(void* context, CombatBehaviorThread* apThread)
{
    uint32_t nextOffset = apThread->Stack_uiSize + 8;
    CombatBehaviorStack_CheckBuffer(apThread, nextOffset);
    uint32_t currentOffset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = nextOffset;
    Element* element = (Element*)(apThread->Stack_pBuffer + currentOffset);
    if (element != nullptr)
    {
        element->unknown004 = 0xffffffff;
    }
    CombatBehaviorFallbackSelector_NextChildSelector_Enter(apThread->Stack_pBuffer + apThread->uiStackPosition);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_Enter_CombatBehaviorFallbackSelector_NextChildSelector

// @f4 0x14086f440  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAOEAttack_Enter {

// Per-node frame: two cleared handles and two scores starting at the lowest float.
struct AttackFrame
{
    uint64_t target;
    uint64_t timer;    // 0x08
    float bestScore;   // 0x10
    float lastScore;   // 0x14

    AttackFrame() : target(0), timer(0), bestScore(-FLT_MAX), lastScore(-FLT_MAX) {}
};

// Execution stack: a byte buffer, its used size, and the offset of the current frame.
struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;     // 0x08
    uint32_t Stack_uiSize;         // 0x0c
    uint8_t pad10[0x110];
    uint32_t uiStackPosition;  // 0x120
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread* stack, uint32_t size);
void CombatBehaviorAOEAttack_Enter(void* frame);

// Enter: pushes a fresh frame, then starts the current one.
void CombatBehaviorTreeNodeObject_CombatBehaviorAOEAttack_Enter(CombatBehaviorNode* node, CombatBehaviorThread* apThread)
{
    uint32_t newUsed = apThread->Stack_uiSize + sizeof(AttackFrame);
    CombatBehaviorStack_CheckBuffer(apThread, newUsed);
    uint32_t offset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = newUsed;
    void* memory = apThread->Stack_pBuffer + offset;
    if (memory)
        new (memory) AttackFrame;
    CombatBehaviorAOEAttack_Enter(apThread->Stack_pBuffer + apThread->uiStackPosition);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAOEAttack_Enter

// @f4 0x14086f4a0  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAdvance_Enter {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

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
class CombatBehaviorAdvance {
public:
    // The data it keeps on the behavior stack (32 bytes).  src: reasoned
    struct Context {
        // src: reasoned (the values the game stores, in its order)
        Context()
        {
            value00 = 0;
            value08 = 0;
            value10 = 0;
            value18 = 0;
        }

        uint64_t value00;
        uint64_t value08;
        uint64_t value10;
        uint64_t value18;
    };

    // CombatBehaviorAdvance::Enter  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorAdvance_Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorAdvance>::Enter(CombatBehaviorThread* apThread)
{
    apThread->stack.Allocate<CombatBehaviorAdvance::Context>();
    apThread->GetObject<CombatBehaviorAdvance>()->CombatBehaviorAdvance_Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAdvance_Enter

// @f4 0x14086f500  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBackoff_Enter {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorBackoff_Enter(void* pointer);

struct Element
{
    uint64_t unknown000;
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

void CombatBehaviorTreeNodeObject_CombatBehaviorBackoff_Enter(void* context, CombatBehaviorThread* apThread)
{
    uint32_t nextOffset = apThread->Stack_uiSize + 0x10;
    CombatBehaviorStack_CheckBuffer(apThread, nextOffset);
    uint32_t currentOffset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = nextOffset;
    Element* element = (Element*)(apThread->Stack_pBuffer + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0;
        element->unknown008 = 0xff7fffff;
        element->unknown00c = 0xff7fffff;
    }
    CombatBehaviorBackoff_Enter(apThread->Stack_pBuffer + apThread->uiStackPosition);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBackoff_Enter

// @f4 0x14086f5c0  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCircle_Enter {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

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
class CombatBehaviorCircle {
public:
    // The data it keeps on the behavior stack (16 bytes).  src: reasoned
    struct Context {
        // src: reasoned (the values the game stores, in its order)
        Context()
        {
            value00 = 0;
            value08 = -3.402823466e+38f;
            value0C = -3.402823466e+38f;
        }

        uint64_t value00;
        float value08;
        float value0C;
    };

    // CombatBehaviorCircle::Enter  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorCircle_Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorCircle>::Enter(CombatBehaviorThread* apThread)
{
    apThread->stack.Allocate<CombatBehaviorCircle::Context>();
    apThread->GetObject<CombatBehaviorCircle>()->CombatBehaviorCircle_Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCircle_Enter

// @f4 0x14086f620  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFallback_Enter {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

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
class CombatBehaviorFallback {
public:
    // The data it keeps on the behavior stack (24 bytes).  src: reasoned
    struct Context {
        // src: reasoned (the values the game stores, in its order)
        Context()
        {
            value08 = -3.402823466e+38f;
            value0C = -3.402823466e+38f;
            value00 = 0;
            value10 = -3.402823466e+38f;
            value14 = -3.402823466e+38f;
        }

        uint64_t value00;
        float value08;
        float value0C;
        float value10;
        float value14;
    };

    // CombatBehaviorFallback::Enter  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorFallback_Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorFallback>::Enter(CombatBehaviorThread* apThread)
{
    apThread->stack.Allocate<CombatBehaviorFallback::Context>();
    apThread->GetObject<CombatBehaviorFallback>()->CombatBehaviorFallback_Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFallback_Enter

// @f4 0x14086f700  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorForceFail_Enter {
struct Arg1;

struct Arg1
{
	char pad00[0xc];
	unsigned int uc;
};

extern __declspec(thread) unsigned __int64 CombatBehaviorController_pCurrentThread;
void CombatBehaviorStack_CheckBuffer(Arg1*, unsigned int);
void CombatBehaviorThread_SetFailed(unsigned __int64, unsigned char);
void CombatBehaviorThread_Ascend(unsigned __int64);

void CombatBehaviorTreeNodeObject_CombatBehaviorForceFail_Enter(void*, Arg1* apThread)
{
	unsigned int v0 = apThread->uc + 4;
	CombatBehaviorStack_CheckBuffer(apThread, v0);
	apThread->uc = v0;
	unsigned __int64 v1 = CombatBehaviorController_pCurrentThread;
	CombatBehaviorThread_SetFailed(v1, 1);
	CombatBehaviorThread_Ascend(v1);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorForceFail_Enter

// @f4 0x14086f760  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_Enter {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A behavior that repeats its child.  src: RTTI (name); layout src: reasoned
class CombatBehaviorRepeat {
public:
    CombatBehaviorRepeat() : count(3), delay(0.001f), startTime(-FLT_MAX), endTime(-FLT_MAX) {}

    // Starts the behavior.  src: reasoned
    void Enter()
    {
        CombatBehaviorController_pCurrentThread->CombatBehaviorThread_Descend_uint(0);
    }

    uint32_t count;
    float delay;
    float startTime;
    float endTime;
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorRepeat>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorRepeat))) CombatBehaviorRepeat;
    thread->GetObject<CombatBehaviorRepeat>()->Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_Enter

// @f4 0x14086f7e0  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorReposition_Enter {
// CombatBehaviorTreeNodeObject_CombatBehaviorReposition_Enter: appends a zeroed 32-byte record to a growable buffer, then hands the header to a callee.
struct Record_14086f7e0 {
    Record_14086f7e0() : a(0), b(0), c(0), d(0) {}
    void* a;
    void* b;
    void* c;
    void* d;
};

struct CombatBehaviorThread {
    char* Stack_pBuffer;             // 0x00
    char pad08[4];
    uint32_t Stack_uiSize;          // 0x0c
    char pad10[0x110];
    uint32_t uiStackPosition;  // 0x120
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread* buffer, uint32_t size);
void* CombatBehaviorReposition_Enter(void* header);

class Node_14086f7e0 {
public:
    void* CombatBehaviorTreeNodeObject_CombatBehaviorReposition_Enter(CombatBehaviorThread* buffer);
};

void* Node_14086f7e0::CombatBehaviorTreeNodeObject_CombatBehaviorReposition_Enter(CombatBehaviorThread* apThread)
{
    uint32_t newSize = apThread->Stack_uiSize + 0x20;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);
    uint32_t offset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = newSize;
    new (apThread->Stack_pBuffer + offset) Record_14086f7e0();
    return CombatBehaviorReposition_Enter(apThread->Stack_pBuffer + apThread->uiStackPosition);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorReposition_Enter

// @f4 0x14086f840  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSequence_Enter {
// src: reasoned name. A byte stack of entries: the block, the byte offset past the top entry, and the offset of a
// marked entry.
struct CombatBehaviorThread {
    char* Stack_pBuffer;           // 000
    uint32_t Stack_uiBufferSize;       // 008
    uint32_t Stack_uiSize;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t uiStackPosition;  // 120  byte offset of the marked entry
};

// src: reasoned name. The 0x4-byte entry pushed here; it starts zeroed.
struct PushedEntry4 {
    PushedEntry4() : value(0) {}

    uint32_t value;  // 00
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread* stack, uint32_t size);  // makes room for the given byte size
void CombatBehaviorSequence_Enter(void* entry);  // handles the marked entry

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Pushes a zeroed
// 0x4-byte entry, then hands the marked entry to 0x1410c3680.
void CombatBehaviorTreeNodeObject_CombatBehaviorSequence_Enter(void* owner, CombatBehaviorThread* apThread)
{
    uint32_t top = apThread->Stack_uiSize + 0x4;
    CombatBehaviorStack_CheckBuffer(apThread, top);
    uint32_t offset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = top;
    new (apThread->Stack_pBuffer + offset) PushedEntry4;
    CombatBehaviorSequence_Enter(apThread->Stack_pBuffer + apThread->uiStackPosition);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSequence_Enter

// @f4 0x14086f960  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSurround_Enter {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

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
class CombatBehaviorSurround {
public:
    // The data it keeps on the behavior stack (8 bytes).  src: reasoned
    struct Context {
        // src: reasoned (the values the game stores, in its order)
        Context()
        {
            value00 = 0;
        }

        uint64_t value00;
    };

    // CombatBehaviorSurround::Enter  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorSurround_Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorSurround>::Enter(CombatBehaviorThread* apThread)
{
    apThread->stack.Allocate<CombatBehaviorSurround::Context>();
    apThread->GetObject<CombatBehaviorSurround>()->CombatBehaviorSurround_Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSurround_Enter

// @f4 0x14086fa30  game/ai/combat/CombatBehaviorFlowControl.h:420
namespace ns_CombatBehaviorForceFail_Enter {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

void CombatBehaviorThread_SetFailed(ThreadState* state, bool flag);  // the first step
void CombatBehaviorThread_Ascend(ThreadState* state);  // the second step

// src: reasoned name (one instance of a template). Runs both steps on this thread's state object.
void CombatBehaviorForceFail_Enter()
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    CombatBehaviorThread_SetFailed(state, true);
    CombatBehaviorThread_Ascend(state);
}
}   // namespace ns_CombatBehaviorForceFail_Enter

// @f4 0x14086fab0  game/ai/combat/CombatBehaviorTreeNode.inl:332
namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextChargingMovement {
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

// src: RTTI (class key)


// One running behavior tree.  src: RTTI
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
    uint8_t pad14c[0xC];
    CombatBehaviorController* owner;  // src: reasoned (leads to the combat controller)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// The game time.  src: reasoned (a .data float read as "now" by several contexts)
extern float AITimer_fTimer;
// The values of two game settings (30 and 60).  src: reasoned (.data, a setting's value at +8)
extern float fCombatChargingFlipThrowRechargeMinTime_uValue_str;
extern float fCombatChargingFlipThrowRechargeMaxTime_uValue_str;

// src: modding community (Buffout 4 PDB)
namespace BSRandom {
// BSRandom::Float(float,float)  // src: modding community (Buffout 4 PDB)
float BSRandom_Float(float low, float high);
}

// The context CombatBehaviorContextChargingMovement behaviors run in.  src: RTTI
class CombatBehaviorContextChargingMovement {
public:
    // CombatBehaviorContextCloseMovement::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorContextCloseMovement_Enter();

    // Starts like close movement, then picks a random time to charge.  src: reasoned
    void Enter()
    {
        CombatBehaviorContextCloseMovement_Enter();
        float delay = BSRandom::BSRandom_Float(0.0f, BSRandom::BSRandom_Float(fCombatChargingFlipThrowRechargeMinTime_uValue_str, fCombatChargingFlipThrowRechargeMaxTime_uValue_str));
        chargeTime = AITimer_fTimer + delay;
    }

    // CombatBehaviorContextChargingMovement::Update(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorContextChargingMovement_Update();
    void Update() { CombatBehaviorContextChargingMovement_Update(); }

    uint8_t pad000[0x30];
    float chargeTime;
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
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextChargingMovement>::EnterContext(CombatBehaviorThread* apThread, CombatBehaviorStack::ObjectPtr apContextPtr)
{
    apThread->stack.Push(apThread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &apThread->stack, apThread->lastObjectOffset - 1 };
    apThread->context = newContext;
    void* node = apThread->activeNode;
    CombatBehaviorContextChargingMovement* context = apContextPtr.Get<CombatBehaviorContextChargingMovement>();
    context->Enter();
    if (node == apThread->activeNode) {
        context->Update();
        if (apThread->state != 1) {
            apThread->CombatBehaviorThread_Descend_uint(0);
        }
    }
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextChargingMovement

// @f4 0x14086fbb0  game/ai/combat/CombatBehaviorFlowControl.inl:329
namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorChargePast {
// src: reasoned name. A guard taken on the object's first word for the duration of a call (constructed by
// 0x1409b3c40, released by 0x1409b3c70).
struct ObjectCallGuard {
    void* unk00;
};

void AutoSetCurrentCombatBehaviorThread_ctor(ObjectCallGuard* guard, void* target);  // takes the guard
void AutoSetCurrentCombatBehaviorThread_dtor(ObjectCallGuard* guard);                // releases the guard
void* CombatPtr_GetObjectA(void* owner);                          // the object to call
void CombatBehaviorChargePast_ProcessEvent(void* object, void* argument);                // the call made under the guard

// src: reasoned name. An owner whose first word is guarded during the call.
struct CombatPtr {
    void* pPointer;  // 00
};

// src: reasoned name (one instance of a guarded-call template). Takes the guard on the owner's target, makes the
// call on the owner's object with the argument, then releases the guard.
void CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorChargePast(CombatPtr* owner, void* arEvent)
{
    ObjectCallGuard guard;
    AutoSetCurrentCombatBehaviorThread_ctor(&guard, owner->pPointer);
    CombatBehaviorChargePast_ProcessEvent(CombatPtr_GetObjectA(owner), arEvent);
    AutoSetCurrentCombatBehaviorThread_dtor(&guard);
}
}   // namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorChargePast

// @f4 0x14086fc00  game/ai/combat/CombatBehaviorFlowControl.inl:329
namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorContextChargingMovement {
// src: reasoned name. A guard taken on the object's first word for the duration of a call (constructed by
// 0x1409b3c40, released by 0x1409b3c70).
struct ObjectCallGuard {
    void* unk00;
};

void AutoSetCurrentCombatBehaviorThread_ctor(ObjectCallGuard* guard, void* target);  // takes the guard
void AutoSetCurrentCombatBehaviorThread_dtor(ObjectCallGuard* guard);                // releases the guard
void* CombatPtr_GetObjectA(void* owner);                          // the object to call
void CombatBehaviorContextChargingMovement_ProcessEvent_CombatActorHitEvent(void* object, void* argument);                // the call made under the guard

// src: reasoned name. An owner whose first word is guarded during the call.
struct CombatPtr {
    void* pPointer;  // 00
};

// src: reasoned name (one instance of a guarded-call template). Takes the guard on the owner's target, makes the
// call on the owner's object with the argument, then releases the guard.
void CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorContextChargingMovement(CombatPtr* owner, void* arEvent)
{
    ObjectCallGuard guard;
    AutoSetCurrentCombatBehaviorThread_ctor(&guard, owner->pPointer);
    CombatBehaviorContextChargingMovement_ProcessEvent_CombatActorHitEvent(CombatPtr_GetObjectA(owner), arEvent);
    AutoSetCurrentCombatBehaviorThread_dtor(&guard);
}
}   // namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorContextChargingMovement

// @f4 0x14086fc50  game/ai/combat/CombatBehaviorFlowControl.inl:329
namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatMeleeAttackEvent {
// src: reasoned name. A guard taken on the object's first word for the duration of a call (constructed by
// 0x1409b3c40, released by 0x1409b3c70).
struct ObjectCallGuard {
    void* unk00;
};

void AutoSetCurrentCombatBehaviorThread_ctor(ObjectCallGuard* guard, void* target);  // takes the guard
void AutoSetCurrentCombatBehaviorThread_dtor(ObjectCallGuard* guard);                // releases the guard
void* CombatPtr_GetObjectA(void* owner);                          // the object to call
void CombatBehaviorContextChargingMovement_ProcessEvent_CombatMeleeAttackEvent(void* object, void* argument);                // the call made under the guard

// src: reasoned name. An owner whose first word is guarded during the call.
struct CombatPtr {
    void* pPointer;  // 00
};

// src: reasoned name (one instance of a guarded-call template). Takes the guard on the owner's target, makes the
// call on the owner's object with the argument, then releases the guard.
void CombatBehaviorEventSink_EvalBehaviorFunction_CombatMeleeAttackEvent(CombatPtr* owner, void* arEvent)
{
    ObjectCallGuard guard;
    AutoSetCurrentCombatBehaviorThread_ctor(&guard, owner->pPointer);
    CombatBehaviorContextChargingMovement_ProcessEvent_CombatMeleeAttackEvent(CombatPtr_GetObjectA(owner), arEvent);
    AutoSetCurrentCombatBehaviorThread_dtor(&guard);
}
}   // namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatMeleeAttackEvent

// @f4 0x14086fca0  game/ai/combat/CombatBehaviorFlowControl.inl:329
namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorFlipDynamicObject {
// src: reasoned name. A guard taken on the object's first word for the duration of a call (constructed by
// 0x1409b3c40, released by 0x1409b3c70).
struct ObjectCallGuard {
    void* unk00;
};

void AutoSetCurrentCombatBehaviorThread_ctor(ObjectCallGuard* guard, void* target);  // takes the guard
void AutoSetCurrentCombatBehaviorThread_dtor(ObjectCallGuard* guard);                // releases the guard
void* CombatPtr_GetObjectA(void* owner);                          // the object to call
void CombatBehaviorFlipDynamicObject_ProcessEvent(void* object, void* argument);                // the call made under the guard

// src: reasoned name. An owner whose first word is guarded during the call.
struct CombatPtr {
    void* pPointer;  // 00
};

// src: reasoned name (one instance of a guarded-call template). Takes the guard on the owner's target, makes the
// call on the owner's object with the argument, then releases the guard.
void CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorFlipDynamicObject(CombatPtr* owner, void* arEvent)
{
    ObjectCallGuard guard;
    AutoSetCurrentCombatBehaviorThread_ctor(&guard, owner->pPointer);
    CombatBehaviorFlipDynamicObject_ProcessEvent(CombatPtr_GetObjectA(owner), arEvent);
    AutoSetCurrentCombatBehaviorThread_dtor(&guard);
}
}   // namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorFlipDynamicObject

// @f4 0x14086fcf0  game/ai/combat/CombatBehaviorFlowControl.inl:329
namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorSideswipe {
// src: reasoned name. A guard taken on the object's first word for the duration of a call (constructed by
// 0x1409b3c40, released by 0x1409b3c70).
struct ObjectCallGuard {
    void* unk00;
};

void AutoSetCurrentCombatBehaviorThread_ctor(ObjectCallGuard* guard, void* target);  // takes the guard
void AutoSetCurrentCombatBehaviorThread_dtor(ObjectCallGuard* guard);                // releases the guard
void* CombatPtr_GetObjectA(void* owner);                          // the object to call
void CombatBehaviorSideswipe_ProcessEvent(void* object, void* argument);                // the call made under the guard

// src: reasoned name. An owner whose first word is guarded during the call.
struct CombatPtr {
    void* pPointer;  // 00
};

// src: reasoned name (one instance of a guarded-call template). Takes the guard on the owner's target, makes the
// call on the owner's object with the argument, then releases the guard.
void CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorSideswipe(CombatPtr* owner, void* arEvent)
{
    ObjectCallGuard guard;
    AutoSetCurrentCombatBehaviorThread_ctor(&guard, owner->pPointer);
    CombatBehaviorSideswipe_ProcessEvent(CombatPtr_GetObjectA(owner), arEvent);
    AutoSetCurrentCombatBehaviorThread_dtor(&guard);
}
}   // namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorSideswipe

// @f4 0x14086fd40  game/ai/combat/CombatBehaviorFlowControl.inl:329
namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorSprintAway {
// src: reasoned name. A guard taken on the object's first word for the duration of a call (constructed by
// 0x1409b3c40, released by 0x1409b3c70).
struct ObjectCallGuard {
    void* unk00;
};

void AutoSetCurrentCombatBehaviorThread_ctor(ObjectCallGuard* guard, void* target);  // takes the guard
void AutoSetCurrentCombatBehaviorThread_dtor(ObjectCallGuard* guard);                // releases the guard
void* CombatPtr_GetObjectA(void* owner);                          // the object to call
void CombatBehaviorSprintAway_ProcessEvent(void* object, void* argument);                // the call made under the guard

// src: reasoned name. An owner whose first word is guarded during the call.
struct CombatPtr {
    void* pPointer;  // 00
};

// src: reasoned name (one instance of a guarded-call template). Takes the guard on the owner's target, makes the
// call on the owner's object with the argument, then releases the guard.
void CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorSprintAway(CombatPtr* owner, void* arEvent)
{
    ObjectCallGuard guard;
    AutoSetCurrentCombatBehaviorThread_ctor(&guard, owner->pPointer);
    CombatBehaviorSprintAway_ProcessEvent(CombatPtr_GetObjectA(owner), arEvent);
    AutoSetCurrentCombatBehaviorThread_dtor(&guard);
}
}   // namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorSprintAway

// @f4 0x14086fd90  game/ai/combat/CombatBehaviorFlowControl.inl:329
namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorWithdraw {
// Stand-in (Q5 flagged until include/ has the class).
class CombatPtr {
public:
    void* pPointer;        // +0x00

    void CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorWithdraw(void* a2);
};

extern void AutoSetCurrentCombatBehaviorThread_ctor(void**, void*);
extern void* CombatPtr_GetObjectA(CombatPtr*);
extern void CombatBehaviorWithdraw_ProcessEvent(void*, void*);
extern void AutoSetCurrentCombatBehaviorThread_dtor(void**);

void CombatPtr::CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorWithdraw(void* arEvent)
{
    void* guard;
    AutoSetCurrentCombatBehaviorThread_ctor(&guard, pPointer);
    CombatBehaviorWithdraw_ProcessEvent(CombatPtr_GetObjectA(this), arEvent);
    AutoSetCurrentCombatBehaviorThread_dtor(&guard);
}
}   // namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorWithdraw

// @f4 0x14086fdf0  game/ai/combat/CombatBehaviorTreeNode.inl:297
namespace ns_CombatBehaviorTreeCreateContextNode_Exit_CombatBehaviorContextChargingMovement {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// src: PC_PDB_2019 0x1410f63c0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::Exit(CombatBehaviorThread* apThread)

extern "C" void* BSTSingletonImplicit_QInstance_CombatBehaviorContextCloseMovement();
extern "C" void CombatBehaviorContextChargingMovement_dtor(void* apObject);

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

// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextChargingMovement>::Exit in the 2019 PC symbols; placeholder name kept (template: CombatBehaviorTreeCreateContextNode<CombatBehaviorContextChargingMovement>::Exit)
void CombatBehaviorTreeCreateContextNode_Exit_CombatBehaviorContextChargingMovement(void* /*aThis*/, CombatBehaviorThreadLayout* apThread)
{
    CombatBehaviorStackLayout* stack = &apThread->Stack;

    uint32_t uiPos = stack->uiPos;
    uint32_t uiNewPos = uiPos - 0x10u;
    char* pEntry = stack->pBase + (uiPos - 0x10u);
    void* pFirst = *reinterpret_cast<void**>(pEntry);
    void* pSecond = *reinterpret_cast<void**>(pEntry + 8);
    stack->uiPos = uiNewPos;

    void* pMembers = BSTSingletonImplicit_QInstance_CombatBehaviorContextCloseMovement();
    uint32_t uiCount = *reinterpret_cast<uint32_t*>(static_cast<char*>(pMembers) + 0x18);
    uint32_t uiObjectSize = ((uiCount + 3u) & ~3u) + 0x70u;

    uint32_t uiTargetPos = stack->uiPos - uiObjectSize;
    void* pObject = stack->pBase + uiTargetPos;
    CombatBehaviorContextChargingMovement_dtor(pObject);

    uint32_t uiAlign = (uiObjectSize + 3u) & ~3u;
    stack->uiPos -= uiAlign;

    ObjectPtr ctx;
    ctx.p0 = pFirst;
    ctx.p1 = pSecond;
    apThread->ContextPtr = ctx;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Exit_CombatBehaviorContextChargingMovement

// @f4 0x14086fe70  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorChildSelector_RandomChanceChildSelector {
// Virtual function slot 3 of ?$CombatBehaviorTreeNodeObjectBase@V?$CombatBehaviorChildSelector@VRandomChanceChildSelector@@
// (RTTI). Shrinks a signed counter at +0x0C of the given node by 8.
// src: RTTI

class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void ShrinkChildCount(void* node);
};

void CombatBehaviorTreeNodeObjectBase::ShrinkChildCount(void* apThread)
{
    int* counter = static_cast<int*>(apThread);
    counter[3] += -8;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorChildSelector_RandomChanceChildSelector

// @f4 0x14086fe80  game/ai/combat/CombatBehaviorTreeNode.inl:25
extern void CombatBehaviorStack_Deallocate_CombatBehaviorDynamicSelector(void* value);

void CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorDynamicSelector(void*, void* value)
{
    CombatBehaviorStack_Deallocate_CombatBehaviorDynamicSelector(value);
}

// @f4 0x14086fe90  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorFallbackSelector_NextChildSelector {
// stand-in for the per-thread data stack the combat behaviour nodes push their state on; only the size is known
struct CombatBehaviorDataStack {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t size;
};

class NextChildSelector;

template <class Selector>
class CombatBehaviorFallbackSelector;

// src: RTTI (CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<NextChildSelector> >, vtable slot 3)
template <class Node>
class CombatBehaviorTreeNodeObjectBase {
public:
    // pops this node's 8 bytes of state off the thread's data stack
    virtual void CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorFallbackSelector_NextChildSelector(CombatBehaviorDataStack* apThread)
    {
        apThread->size -= 8;
    }
};

template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<NextChildSelector> >::CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorFallbackSelector_NextChildSelector(CombatBehaviorDataStack* stack);
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorFallbackSelector_NextChildSelector

// @f4 0x14086ff00  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_Exit {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct CombatBehaviorThread {
    char* Stack_pBuffer;           // 000
    uint32_t Stack_uiBufferSize;       // 008
    uint32_t Stack_uiSize;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t uiStackPosition;  // 120  byte offset of the marked entry
};

void CombatBehaviorAdvance_Exit(void* entry);  // called on the marked entry
void CombatBehaviorAdvance_dtor(void* entry);  // destroys one 0x20-byte entry

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Handles the marked
// entry, then destroys the top 0x20-byte entry and pops it.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_Exit(void* owner, CombatBehaviorThread* apThread)
{
    CombatBehaviorAdvance_Exit(apThread->Stack_pBuffer + apThread->uiStackPosition);
    CombatBehaviorAdvance_dtor(apThread->Stack_pBuffer + (apThread->Stack_uiSize - 0x20));
    apThread->Stack_uiSize -= 0x20;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_Exit

// @f4 0x14086ff30  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_Exit {
struct CombatBehaviorThread;
struct Object2;
struct NiRefObject;
struct Object4;

struct CombatBehaviorThread
{
    void* Stack_pBuffer; // +0x0
    uint8_t pad8[0x4];
    int Stack_uiSize; // +0xc
};

struct Object2
{
    Object4* m0; // +0x0
    NiRefObject* m8; // +0x8
};

struct NiRefObject
{
    virtual void vf0();
    virtual void vf1(CombatBehaviorThread*);
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_Exit(void* apArg1, CombatBehaviorThread* apArg2)
{
    Object2* sub = (Object2*)((uint8_t*)apArg2->Stack_pBuffer + ((unsigned __int64)(unsigned int)(apArg2->Stack_uiSize - 0x28)));
    if (sub->m8 != 0)
    {
        NiRefObject* value2 = sub->m8;
        long count0 = _InterlockedDecrement((long*)&sub->m8->m8);
        if (count0 == 0)
        {
            value2->vf1(apArg2);
        }
    }
    if (sub->m0 != 0)
    {
        Object4* value3 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value3->vf1();
        }
    }
    apArg2->Stack_uiSize += -0x28;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_Exit

// @f4 0x14086ff90  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_Exit {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;  // 08
};

// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct CombatBehaviorThread {
    char* Stack_pBuffer;      // 00
    uint32_t Stack_uiBufferSize;  // 08
    uint32_t Stack_uiSize;    // 0C  byte offset past the top entry
};

// src: reasoned name. A stack entry whose first field holds a reference to an object; destroying it releases that
// reference.
struct ObjectStackEntry {
    ~ObjectStackEntry()
    {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->m_uiRefCount) == 0) {
            held->DeleteThis();
        }
    }

    NiRefObject* object;  // 00
};

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Destroys the top
// 0x10-byte entry, which releases the object it holds, then pops it.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_Exit(void* owner, CombatBehaviorThread* apThread)
{
    reinterpret_cast<ObjectStackEntry*>(apThread->Stack_pBuffer + (apThread->Stack_uiSize - 0x10))->~ObjectStackEntry();
    apThread->Stack_uiSize -= 0x10;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_Exit

// @f4 0x14086ffd0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_Exit {
// src: reasoned name. A 0x40-byte element of a byte stack; 0x1408634b0 destroys one.
struct StackElement_1408634b0 {
    char bytes[0x40];

    void CombatBehaviorChargePast_dtor();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct CombatBehaviorThread {
    char* Stack_pBuffer;     // 00
    uint32_t Stack_uiBufferSize;  // 08
    uint32_t Stack_uiSize;   // 0c
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x40-byte element and pops it; the
// first argument is unused.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_Exit(void* unused, CombatBehaviorThread* apThread)
{
    reinterpret_cast<StackElement_1408634b0*>(apThread->Stack_pBuffer + (apThread->Stack_uiSize - 0x40))->CombatBehaviorChargePast_dtor();
    apThread->Stack_uiSize -= 0x40;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_Exit

// @f4 0x140870000  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_Exit {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;  // 08
};

// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct CombatBehaviorThread {
    char* Stack_pBuffer;      // 00
    uint32_t Stack_uiBufferSize;  // 08
    uint32_t Stack_uiSize;    // 0C  byte offset past the top entry
};

// src: reasoned name. A stack entry whose first field holds a reference to an object; destroying it releases that
// reference.
struct ObjectStackEntry {
    ~ObjectStackEntry()
    {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->m_uiRefCount) == 0) {
            held->DeleteThis();
        }
    }

    NiRefObject* object;  // 00
};

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Destroys the top
// 0x10-byte entry, which releases the object it holds, then pops it.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_Exit(void* owner, CombatBehaviorThread* apThread)
{
    reinterpret_cast<ObjectStackEntry*>(apThread->Stack_pBuffer + (apThread->Stack_uiSize - 0x10))->~ObjectStackEntry();
    apThread->Stack_uiSize -= 0x10;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_Exit

// @f4 0x140870040  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_Exit {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;  // 08
};

// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct CombatBehaviorThread {
    char* Stack_pBuffer;      // 00
    uint32_t Stack_uiBufferSize;  // 08
    uint32_t Stack_uiSize;    // 0C  byte offset past the top entry
};

// src: reasoned name. A stack entry whose first field holds a reference to an object; destroying it releases that
// reference.
struct ObjectStackEntry {
    ~ObjectStackEntry()
    {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->m_uiRefCount) == 0) {
            held->DeleteThis();
        }
    }

    NiRefObject* object;  // 00
};

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Destroys the top
// 0x18-byte entry, which releases the object it holds, then pops it.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_Exit(void* owner, CombatBehaviorThread* apThread)
{
    reinterpret_cast<ObjectStackEntry*>(apThread->Stack_pBuffer + (apThread->Stack_uiSize - 0x18))->~ObjectStackEntry();
    apThread->Stack_uiSize -= 0x18;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_Exit

// @f4 0x140870080  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlipDynamicObject_Exit {
// src: reasoned name. A 0x40-byte element of a byte stack; 0x140863590 destroys one.
struct StackElement {
    char bytes[0x40];

    void CombatBehaviorFlipDynamicObject_dtor();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct CombatBehaviorThread {
    char* Stack_pBuffer;     // 00
    uint32_t Stack_uiBufferSize;  // 08
    uint32_t Stack_uiSize;   // 0c
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x40-byte element and pops it; the
// first argument is unused.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlipDynamicObject_Exit(void* unused, CombatBehaviorThread* apThread)
{
    reinterpret_cast<StackElement*>(apThread->Stack_pBuffer + (apThread->Stack_uiSize - 0x40))->CombatBehaviorFlipDynamicObject_dtor();
    apThread->Stack_uiSize -= 0x40;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlipDynamicObject_Exit

// @f4 0x1408700b0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_Exit {
// src: RTTI — vtable of CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceFail>, virtual function slot 3.

struct CombatBehaviorThread
{
    // src: reasoned — a block of node objects the pool hands out
    void* Stack_pBuffer;
    int Stack_uiBufferSize;
    int Stack_uiSize; // next free offset within the block
};

class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void Exit(CombatBehaviorThread* pool);
};

// Returns a four-byte slot from the pool.
void CombatBehaviorTreeNodeObjectBase::Exit(CombatBehaviorThread* apThread)
{
    apThread->Stack_uiSize -= 4;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_Exit

// @f4 0x1408700c0  game/ai/combat/CombatBehaviorTreeNode.inl:25
// Virtual slot 3 of the combat idle behavior node
// (?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorIdle, from the game's own type information).
// Lowers the 32-bit state word at offset 0xC of the node's state by 8.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_Exit(void* a, int* b)
{
    b[3] -= 8;
}

// @f4 0x1408700d0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_Exit {
// src: RTTI ?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorRepeat
class CombatBehaviorRepeat;

// Execution state handed to the node; the dword at 0x0C tracks allocated bytes.
struct CombatBehaviorNodeState
{
    void* unk00;
    int   unk08;
    int   unk0C;
};
static_assert(offsetof(CombatBehaviorNodeState, unk0C) == 0x0C, "");

template <typename T>
class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void Exit(CombatBehaviorNodeState* state);
};

template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorRepeat>::Exit(CombatBehaviorNodeState* apThread)
{
    apThread->unk0C += -16;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_Exit

// @f4 0x1408700e0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_Exit {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct CombatBehaviorThread {
    char* Stack_pBuffer;           // 000
    uint32_t Stack_uiBufferSize;       // 008
    uint32_t Stack_uiSize;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t uiStackPosition;  // 120  byte offset of the marked entry
};

void CombatBehaviorAdvance_Exit(void* entry);  // called on the marked entry
void CombatBehaviorAdvance_dtor(void* entry);  // destroys one 0x20-byte entry

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Handles the marked
// entry, then destroys the top 0x20-byte entry and pops it.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_Exit(void* owner, CombatBehaviorThread* apThread)
{
    CombatBehaviorAdvance_Exit(apThread->Stack_pBuffer + apThread->uiStackPosition);
    CombatBehaviorAdvance_dtor(apThread->Stack_pBuffer + (apThread->Stack_uiSize - 0x20));
    apThread->Stack_uiSize -= 0x20;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_Exit

// @f4 0x140870110  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_Exit {
// Memory block the combat behavior tree nodes allocate from.
struct CombatBehaviorTreeMemory
{
    void* base;   // 0x00
    int unk08;    // 0x08
    int offset;   // 0x0C
};

class CombatBehaviorSequence;

// src: RTTI ?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorSequence
template <class T>
class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void Exit(CombatBehaviorTreeMemory* memory);
};

// Rewinds the block's offset by four bytes.
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSequence>::Exit(CombatBehaviorTreeMemory* apThread)
{
    apThread->offset -= 4;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_Exit

// @f4 0x140870120  game/ai/combat/CombatBehaviorTreeNode.inl:25
// src: RTTI — virtual function slot 3 of the class
// CombatBehaviorTreeNodeObjectBase<VCombatBehaviorSetBlackboardFlag>.
// Removes a 4-byte payload node from the node chain by moving the chain's
// offset past it; the first parameter is the node set, the second the node.
struct BehaviorTreeNode
{
    void* unk00;
    int   unk08;
    int   unk0c;
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardFlag_Exit(void* self, BehaviorTreeNode* apThread)
{
    apThread->unk0c -= 4;
}

// @f4 0x140870130  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_Exit {
// src: reasoned name. A 0x38-byte element of a byte stack; 0x140863640 destroys one.
struct StackElement {
    char bytes[0x38];

    void CombatBehaviorSideswipe_dtor();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct CombatBehaviorThread {
    char* Stack_pBuffer;     // 00
    uint32_t Stack_uiBufferSize;  // 08
    uint32_t Stack_uiSize;   // 0c
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x38-byte element and pops it; the
// first argument is unused.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_Exit(void* unused, CombatBehaviorThread* apThread)
{
    reinterpret_cast<StackElement*>(apThread->Stack_pBuffer + (apThread->Stack_uiSize - 0x38))->CombatBehaviorSideswipe_dtor();
    apThread->Stack_uiSize -= 0x38;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_Exit

// @f4 0x140870160  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_Exit {
// src: reasoned name. A 0x18-byte element of a byte stack; 0x140863720 destroys one.
struct StackElement {
    char bytes[0x18];

    void CombatBehaviorSprintAway_dtor();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct CombatBehaviorThread {
    char* Stack_pBuffer;     // 00
    uint32_t Stack_uiBufferSize;  // 08
    uint32_t Stack_uiSize;   // 0c
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x18-byte element and pops it; the
// first argument is unused.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_Exit(void* unused, CombatBehaviorThread* apThread)
{
    reinterpret_cast<StackElement*>(apThread->Stack_pBuffer + (apThread->Stack_uiSize - 0x18))->CombatBehaviorSprintAway_dtor();
    apThread->Stack_uiSize -= 0x18;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_Exit

// @f4 0x140870190  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_Exit {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;  // 08
};

// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct CombatBehaviorThread {
    char* Stack_pBuffer;      // 00
    uint32_t Stack_uiBufferSize;  // 08
    uint32_t Stack_uiSize;    // 0C  byte offset past the top entry
};

// src: reasoned name. A stack entry whose first field holds a reference to an object; destroying it releases that
// reference.
struct ObjectStackEntry {
    ~ObjectStackEntry()
    {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->m_uiRefCount) == 0) {
            held->DeleteThis();
        }
    }

    NiRefObject* object;  // 00
};

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Destroys the top
// 0x8-byte entry, which releases the object it holds, then pops it.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_Exit(void* owner, CombatBehaviorThread* apThread)
{
    reinterpret_cast<ObjectStackEntry*>(apThread->Stack_pBuffer + (apThread->Stack_uiSize - 0x8))->~ObjectStackEntry();
    apThread->Stack_uiSize -= 0x8;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_Exit

// @f4 0x1408701d0  game/ai/combat/CombatBehaviorTreeNode.inl:25
// src: reasoned name. A 0x30-byte element of the stack; 0x140863820 destroys one.
struct StackElement30 {
    char bytes[0x30];

    void CombatBehaviorWithdraw_dtor();
};

// src: reasoned name. A byte stack: the block at +0 and the used size at +0xc.
struct ByteStack30 {
    char* block;     // 00
    uint32_t unk08;  // 08
    uint32_t used;   // 0c
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x30-byte element and pops it.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_Exit(void* unused, ByteStack30* stack)
{
    reinterpret_cast<StackElement30*>(stack->block + (stack->used - 0x30))->CombatBehaviorWithdraw_dtor();
    stack->used -= 0x30;
}

// @f4 0x140870210  game/ai/combat/CombatBehaviorContext.inl:35
namespace ns_CombatBehaviorContext_CombatBehaviorContextCloseMovement_Fail {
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

void CombatBehaviorContext_CombatBehaviorContextCloseMovement_Fail(void* address)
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
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextCloseMovement_Fail

// @f4 0x140870280  game/ai/combat/CombatBehavior.h:62

// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

void CombatBehaviorThread_SetFailed(ThreadState* state, bool flag);  // the first step
void CombatBehaviorThread_Ascend(ThreadState* state);  // the second step

// src: reasoned name (one instance of a template). Runs both steps on this thread's state object.
void CombatBehaviorAccessors::Fail()
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    CombatBehaviorThread_SetFailed(state, true);
    CombatBehaviorThread_Ascend(state);
}


// @f4 0x140870310  game/ai/combat/CombatPathBuilder.inl:378
struct Handler
{
    virtual bool unk00();
    virtual bool unk08();
    virtual bool unk10();
    virtual bool unk18();
    virtual bool unk20();
    virtual bool unk28();
    virtual bool unk30();
    virtual bool unk38();
    virtual bool unk40();
    virtual bool unk48();
    virtual bool Check(void* owner);
};

struct State
{
    char unk00[0x170];
    Handler* handler;
    char unk178[0x50];
    int status;
};

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel(State* self)
{
    if (!self->handler->Check(self))
        self->status = 2;
}

// @f4 0x140870340  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge {
class StateCheckOwner;

// src: reasoned name. The checker asked about the owner (virtual slot 10).
class CombatPathingRequest {
public:
    virtual void Unk00();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual void SetupSearch();
    virtual void StartSearch();
    virtual bool Check(StateCheckOwner* owner);  // 0A (reasoned name)
};

// src: reasoned name. An owner with a checker at +0x170 and a state word at +0x1c8.
class StateCheckOwner {
public:
    char unk000[0x170];
    CombatPathingRequest* checker;  // 170
    char unk178[0x50];
    uint32_t state;              // 1C8
};

// src: reasoned name (one instance of a template). Sets the owner's state to 2 unless its checker accepts it.
void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge(StateCheckOwner* owner)
{
    if (!owner->checker->Check(owner)) {
        owner->state = 2;
    }
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge

// @f4 0x140870370  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel {
class StateCheckOwner;

// src: reasoned name. The checker asked about the owner (virtual slot 10).
class CombatPathingRequest {
public:
    virtual void Unk00();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual void SetupSearch();
    virtual void StartSearch();
    virtual bool Check(StateCheckOwner* owner);  // 0A (reasoned name)
};

// src: reasoned name. An owner with a checker at +0x170 and a state word at +0x1c8.
class StateCheckOwner {
public:
    char unk000[0x170];
    CombatPathingRequest* checker;  // 170
    char unk178[0x50];
    uint32_t state;              // 1C8
};

// src: reasoned name (one instance of a template). Sets the owner's state to 2 unless its checker accepts it.
void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel(StateCheckOwner* owner)
{
    if (!owner->checker->Check(owner)) {
        owner->state = 2;
    }
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel

// @f4 0x1408703a0  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw {
class StateCheckOwner;

// src: reasoned name. The checker asked about the owner (virtual slot 10).
class CombatPathingRequest {
public:
    virtual void Unk00();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual void SetupSearch();
    virtual void StartSearch();
    virtual bool Check(StateCheckOwner* owner);  // 0A (reasoned name)
};

// src: reasoned name. An owner with a checker at +0x170 and a state word at +0x1c8.
class StateCheckOwner {
public:
    char unk000[0x170];
    CombatPathingRequest* checker;  // 170
    char unk178[0x50];
    uint32_t state;              // 1C8
};

// src: reasoned name (one instance of a template). Sets the owner's state to 2 unless its checker accepts it.
void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw(StateCheckOwner* owner)
{
    if (!owner->checker->Check(owner)) {
        owner->state = 2;
    }
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw

// @f4 0x1408703f0  game/ai/combat/combatpathingrequestgeneric.inl:50
namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatPathingGoalPolicyCharge {
void CombatPathingRequest_FinishedBuilding();

void CombatPathingRequestGeneric_FinishedBuilding_CombatPathingGoalPolicyCharge(void)
{
    CombatPathingRequest_FinishedBuilding();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatPathingGoalPolicyCharge

// @f4 0x140870400  game/ai/combat/combatpathingrequestgeneric.inl:50
namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatPathingGoalPolicyWithdraw {
void CombatPathingRequest_FinishedBuilding();

void CombatPathingRequestGeneric_FinishedBuilding_CombatPathingGoalPolicyWithdraw(void)
{
    CombatPathingRequest_FinishedBuilding();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatPathingGoalPolicyWithdraw

// @f4 0x140870410  game/ai/combat/CombatPathingPolicy.h:55

uint32_t* BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

// src: reasoned name (one instance of a lookup template). Looks the name up and returns the id it gives (0 when
// there is none).
uint32_t CombatPathingGoalPolicy::GenerateClassType(const char* name)
{
    uint32_t id = 0;
    BSCRC32_GenerateCRC_char_ForceCaseMode(&id, name, 0, 0);
    return id;
}


// @f4 0x140870440  game/ai/combat/CombatPathingRequest.h:129

uint32_t* BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

// src: reasoned name (one instance of a lookup template). Looks the name up and returns the id it gives (0 when
// there is none).
uint32_t CombatPathingRequest::GenerateClassType(const char* name)
{
    uint32_t id = 0;
    BSCRC32_GenerateCRC_char_ForceCaseMode(&id, name, 0, 0);
    return id;
}


// @f4 0x140870470  game/ai/combat/CombatPathingPolicy.h:107

uint32_t* BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

// src: reasoned name (one instance of a lookup template). Looks the name up and returns the id it gives (0 when
// there is none).
uint32_t CombatPathingSearchPolicy::GenerateClassType(const char* name)
{
    uint32_t id = 0;
    BSCRC32_GenerateCRC_char_ForceCaseMode(&id, name, 0, 0);
    return id;
}


// @f4 0x1408704f0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_CombatBehaviorChargingMovement_2 {
// One entry of the hash map: key, value, chain link.
struct Entry {
    uint32_t key;            // 00
    void* value;             // 08
    Entry* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry* sentinel;   // 10 (end of chain)

    Entry* BSTScatterTableKernel_GetAt_CombatBehaviorChargingMovement_2(Entry* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry* ScatterTable::BSTScatterTableKernel_GetAt_CombatBehaviorChargingMovement_2(Entry* apTable, uint32_t aHashValue, const uint32_t& aKey)
{
    Entry* result = NULL;
    if (apTable != NULL)
    {
        Entry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == aKey)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_CombatBehaviorChargingMovement_2

// @f4 0x1408705a0  bscore/bstbtree.h:338
struct BTreeEntry
{
    uint64_t key;    // 00
    uint64_t value;  // 08
};

struct BTreeNode
{
    BTreeEntry entries[84];   // 000
    BTreeNode* children[85];  // 540
    uint32_t count;           // 7E8
};

struct BTreeMap
{
    uint64_t unk00;   // 00
    BTreeNode* root;  // 08
};

// Looks up key in a B-tree map (84 sorted entries and 85 children per node).
// On a hit, stores the entry's value and returns true.
bool BSTBTreePolicy_GetAtImpl_CombatNavmeshSearchNode(const BTreeMap* map, const uint64_t& key, uint64_t& value)
{
    if (map->root)
    {
        BTreeNode* node = map->root;
        bool found = false;
        do
        {
            uint32_t count = node->count;
            uint32_t lo = 0;
            uint32_t hi = count;
            while (lo < hi)
            {
                uint32_t mid = (lo + hi) >> 1;
                if (key <= node->entries[mid].key)
                    hi = mid;
                else
                    lo = mid + 1;
            }
            if (hi < count && node->entries[hi].key == key)
            {
                value = node->entries[hi].value;
                found = true;
                break;
            }
            node = node->children[hi];
        } while (node);
        return found;
    }
    return false;
}

// @f4 0x140870670  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_CombatDelegateBase {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl_CombatDelegateBase(HashTable* table, const uint32_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *aKey)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *aValue = found->value;
    return any;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_CombatDelegateBase

// @f4 0x140870700  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSTTuple_uchar {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct SmallHashEntry {
    uint32_t key;
    uint8_t flagA;
    uint8_t flagB;
    uint8_t pad06[2];
    uint64_t unk08;
};

struct SmallHashTable {
    uint32_t unk00;
    uint32_t mask;
    uint64_t unk08;
    SmallHashEntry* end;
    uint64_t unk18;
    SmallHashEntry* buckets;
};

bool BSTScatterTableBase_GetAtImpl_BSTTuple_uchar(SmallHashTable* table, const uint32_t* aKey, uint8_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    SmallHashEntry* found = 0;
    SmallHashEntry* buckets = table->buckets;
    if (buckets) {
        uint64_t index = (uint64_t)(table->mask - 1) & (uint64_t)hash;
        SmallHashEntry* entry = &buckets[index];
        if (entry && entry->unk08) {
            do {
                if (entry->key == *aKey) {
                    found = entry;
                    break;
                }
                entry = (SmallHashEntry*)entry->unk08;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        uint8_t* src = (uint8_t*)found + 4;
        if (src != aValue) {
            aValue[0] = src[0];
            aValue[1] = src[1];
        }
    }

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSTTuple_uchar

// @f4 0x140870860  game/ai/combat/combatpathingrequestgeneric.h:62
namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyCharge {
// CombatPathingRequestStandard::GetBuilderType - class type of the path builder
// this request builds.
// src: PC_PDB_2019 0x140870860

// BSCRC32::GenerateCRC - CRC of a class name, written through the result pointer.
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* result, const char* name, int caseMode, int startValue);

extern const char str_CombatPathBuilderStandard[];  // "CombatPathBuilderStandard"
extern unsigned int CombatPathBuilderStandard_GetClassType_uiclassType;  // CombatPathBuilderStandard::GetClassType's class type
extern unsigned int CombatPathBuilderStandard_GetClassType_local_static_guard;  // and the guard of its one-time initialisation

template <class T>
struct CombatFlagsT  // src: PDB 1.10.155
{
    T Flags;
};

struct CombatPathingRequestStandard  // src: PDB 1.10.155
{
    virtual unsigned int GetBuilderType() const;

    char pad008[0x13c];
    CombatFlagsT<int> Flags;
};

// Every builder variant of the standard request is a CombatPathBuilderStandard,
// so each arm hands back its class type, initialised on first use.
unsigned int CombatPathingRequestStandard::GetBuilderType() const
{
    unsigned int uiNoneClassType;
    unsigned int uiLastClassType;
    unsigned int uiFirstClassType;

    if (((unsigned char)((unsigned int)Flags.Flags >> 1) & 1) != 0 && ((unsigned char)Flags.Flags & 1) != 0)
    {
        if ((CombatPathBuilderStandard_GetClassType_local_static_guard & 1) == 0)
        {
            CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&uiFirstClassType, str_CombatPathBuilderStandard, BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathBuilderStandard_GetClassType_uiclassType = uiFirstClassType;
            return uiFirstClassType;
        }
    }
    else if (((unsigned char)((unsigned int)Flags.Flags >> 1) & 1) != 0 && ((unsigned char)Flags.Flags & 1) == 0)
    {
        if ((CombatPathBuilderStandard_GetClassType_local_static_guard & 1) == 0)
        {
            CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&uiLastClassType, str_CombatPathBuilderStandard, BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathBuilderStandard_GetClassType_uiclassType = uiLastClassType;
            return uiLastClassType;
        }
    }
    else
    {
        if ((CombatPathBuilderStandard_GetClassType_local_static_guard & 1) == 0)
        {
            CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&uiNoneClassType, str_CombatPathBuilderStandard, BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathBuilderStandard_GetClassType_uiclassType = uiNoneClassType;
            return uiNoneClassType;
        }
    }
    return CombatPathBuilderStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyCharge

// @f4 0x140870940  game/ai/combat/combatpathingrequestgeneric.h:62
namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyWithdraw {
namespace BSCRC32 {
enum ForceCaseMode {};
}
namespace BSCRC32 { unsigned int GenerateCRC(unsigned int &, char const *__restrict, BSCRC32::ForceCaseMode, unsigned int); }
uint32_t CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyWithdraw(uint8_t *self);

extern uint32_t CombatPathBuilderOpen_GetClassType_uiclassType;
extern uint32_t CombatPathBuilderOpen_GetClassType_local_static_guard;

inline bool bit_1(uint32_t f) { return (f >> 1) & 1; }

uint32_t CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyWithdraw(uint8_t *self)
{
    uint32_t home_8;
    uint32_t home_10;
    uint32_t home_18;

    if ((!bit_1(*(uint32_t *)(self + 0x144))) || (((uint8_t)self[0x144] & 1) == 0)) {
        if ((!bit_1(*(uint32_t *)(self + 0x144))) || (((uint8_t)self[0x144] & 1) != 0)) {
            if ((CombatPathBuilderOpen_GetClassType_local_static_guard & 1) == 0) {
                CombatPathBuilderOpen_GetClassType_local_static_guard = CombatPathBuilderOpen_GetClassType_local_static_guard | 1;
                BSCRC32::GenerateCRC(*(unsigned int *)(&home_18), (char const *__restrict)("CombatPathBuilderOpen"), (BSCRC32::ForceCaseMode)(0), 0);
                CombatPathBuilderOpen_GetClassType_uiclassType = home_18;
                return home_18;
            }
        }
        else if ((CombatPathBuilderOpen_GetClassType_local_static_guard & 1) == 0) {
            CombatPathBuilderOpen_GetClassType_local_static_guard = CombatPathBuilderOpen_GetClassType_local_static_guard | 1;
            BSCRC32::GenerateCRC(*(unsigned int *)(&home_10), (char const *__restrict)("CombatPathBuilderOpen"), (BSCRC32::ForceCaseMode)(0), 0);
            CombatPathBuilderOpen_GetClassType_uiclassType = home_10;
            return home_10;
        }
    }
    else if ((CombatPathBuilderOpen_GetClassType_local_static_guard & 1) == 0) {
        CombatPathBuilderOpen_GetClassType_local_static_guard = CombatPathBuilderOpen_GetClassType_local_static_guard | 1;
        BSCRC32::GenerateCRC(*(unsigned int *)(&home_8), (char const *__restrict)("CombatPathBuilderOpen"), (BSCRC32::ForceCaseMode)(0), 0);
        CombatPathBuilderOpen_GetClassType_uiclassType = home_8;
        return home_8;
    }
    return CombatPathBuilderOpen_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyWithdraw

// @f4 0x140870a20  bspathfinding/BSNavmesh.inl:200
struct Vec3
{
    float x, y, z;
    Vec3() {}
    Vec3(float x, float y, float z) : x(x), y(y), z(z) {}
};

struct Triangle
{
    uint16_t v0, v1, v2;        // 0x00
    char pad06[0x18 - 0x6];
};

struct Mesh
{
    char pad00[0x10];
    Vec3* vertices;   // 0x10
    char pad18[0x28 - 0x18];
    Triangle* triangles;  // 0x28
};

struct TriangleRef
{
    Mesh* mesh;       // 0x00
    uint16_t index;             // 0x08
};

extern float real_3eaaaa9f;

Vec3 BSNavmesh_GetCenter(TriangleRef* ref)
{
    Mesh* mesh = ref->mesh;
    Vec3* verts = mesh->vertices;
    const Triangle& t = mesh->triangles[ref->index];
    const Vec3& a = verts[t.v0];
    const Vec3& b = verts[t.v1];
    const Vec3& c = verts[t.v2];
    return Vec3((b.x + a.x + c.x) * real_3eaaaa9f, (b.y + a.y + c.y) * real_3eaaaa9f, (b.z + a.z + c.z) * real_3eaaaa9f);
}

// @f4 0x140870b20  game/ai/combat/CombatBehaviorTreeNode.h:231
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorFunc {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorFunc()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorFunc

// @f4 0x140870b80  game/ai/combat/CombatBehaviorTreeNode.h:231
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1 {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1 & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1 = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1

// @f4 0x140870be0  game/ai/combat/CombatBehaviorTreeNode.h:231
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_float_2;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_2[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_float_2 & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_float_2 = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_float_2 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_2, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_2;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement

// @f4 0x140870c40  game/ai/combat/CombatBehaviorTreeNode.h:231
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement_2 {
extern uint32_t CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_float;
extern FixedString CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float;

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*function)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement_2();

// The node type name, built on first use and released at exit.
const FixedString* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement_2()
{
    if (!(CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_float & 1))
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_float |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement_2);
    }
    return &CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement_2

// @f4 0x140870ca0  game/ai/combat/CombatBehaviorTreeNode.h:214
namespace ns_CombatBehaviorTreeNodeExecuteFunction_GetClassType_float {
extern int CombatBehaviorTreeNodeExecuteFunction_local_static_guard_float;
extern unsigned char CombatBehaviorTreeNodeExecuteFunction_type_float[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeExecuteFunction_type_float();

void* CombatBehaviorTreeNodeExecuteFunction_GetClassType_float()
{
    if ((CombatBehaviorTreeNodeExecuteFunction_local_static_guard_float & 1) == 0)
    {
        CombatBehaviorTreeNodeExecuteFunction_local_static_guard_float = CombatBehaviorTreeNodeExecuteFunction_local_static_guard_float | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeExecuteFunction_type_float, "CombatBehaviorTreeNodeExecuteFunction");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeExecuteFunction_type_float);
    }
    return CombatBehaviorTreeNodeExecuteFunction_type_float;
}
}   // namespace ns_CombatBehaviorTreeNodeExecuteFunction_GetClassType_float

// @f4 0x140870d00  game/ai/combat/CombatBehaviorTreeNode.h:214
namespace ns_CombatBehaviorTreeNodeExecuteFunction_GetClassType_CombatBehaviorMemberFunc {
extern int CombatBehaviorTreeNodeExecuteFunction_local_static_guard_CombatBehaviorMemberFunc;
extern unsigned char CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorMemberFunc[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorMemberFunc();

void* CombatBehaviorTreeNodeExecuteFunction_GetClassType_CombatBehaviorMemberFunc()
{
    if ((CombatBehaviorTreeNodeExecuteFunction_local_static_guard_CombatBehaviorMemberFunc & 1) == 0)
    {
        CombatBehaviorTreeNodeExecuteFunction_local_static_guard_CombatBehaviorMemberFunc = CombatBehaviorTreeNodeExecuteFunction_local_static_guard_CombatBehaviorMemberFunc | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorMemberFunc, "CombatBehaviorTreeNodeExecuteFunction");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorMemberFunc);
    }
    return CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorMemberFunc;
}
}   // namespace ns_CombatBehaviorTreeNodeExecuteFunction_GetClassType_CombatBehaviorMemberFunc

// @f4 0x140870d60  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorChildSelector_RandomChanceChildSelector {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChildSelector_RandomChanceChildSelector;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChildSelector_RandomChanceChildSelector[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChildSelector_RandomChanceChildSelector();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorChildSelector_RandomChanceChildSelector()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChildSelector_RandomChanceChildSelector & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChildSelector_RandomChanceChildSelector = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChildSelector_RandomChanceChildSelector | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChildSelector_RandomChanceChildSelector, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChildSelector_RandomChanceChildSelector);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChildSelector_RandomChanceChildSelector;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorChildSelector_RandomChanceChildSelector

// @f4 0x140870dc0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorDynamicSelector {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDynamicSelector;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDynamicSelector[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDynamicSelector();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorDynamicSelector()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDynamicSelector & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDynamicSelector = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDynamicSelector | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDynamicSelector, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDynamicSelector);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDynamicSelector;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorDynamicSelector

// @f4 0x140870e20  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFallbackSelector_NextChildSelector {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFallbackSelector_NextChildSelector;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallbackSelector_NextChildSelector[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallbackSelector_NextChildSelector();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFallbackSelector_NextChildSelector()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFallbackSelector_NextChildSelector & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFallbackSelector_NextChildSelector = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFallbackSelector_NextChildSelector | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallbackSelector_NextChildSelector, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallbackSelector_NextChildSelector);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallbackSelector_NextChildSelector;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFallbackSelector_NextChildSelector

// @f4 0x140870e80  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAOEAttack;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAOEAttack[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAOEAttack();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAOEAttack & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAOEAttack = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAOEAttack | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAOEAttack, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAOEAttack);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAOEAttack;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_GetClassType

// @f4 0x140870ee0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAdvance;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAdvance();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAdvance & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAdvance = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAdvance | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAdvance);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_GetClassType

// @f4 0x140870f40  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAnimate;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAnimate();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAnimate & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAnimate = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAnimate | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAnimate);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_GetClassType

// @f4 0x140870fa0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBackoff;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBackoff();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBackoff & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBackoff = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBackoff | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBackoff);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_GetClassType

// @f4 0x140871000  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChargePast;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargePast[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargePast();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChargePast & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChargePast = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChargePast | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargePast, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargePast);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargePast;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_GetClassType

// @f4 0x140871060  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCircle;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCircle();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCircle & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCircle = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCircle | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCircle);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_GetClassType

// @f4 0x1408710c0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFallback;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallback[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallback();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFallback & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFallback = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFallback | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallback, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallback);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallback;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_GetClassType

// @f4 0x140871120  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFlipDynamicObject {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlipDynamicObject;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlipDynamicObject[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlipDynamicObject();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFlipDynamicObject()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlipDynamicObject & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlipDynamicObject = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlipDynamicObject | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlipDynamicObject, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlipDynamicObject);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlipDynamicObject;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFlipDynamicObject

// @f4 0x140871180  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorForceFail;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorForceFail[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorForceFail();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorForceFail & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorForceFail = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorForceFail | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorForceFail, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorForceFail);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorForceFail;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_GetClassType

// @f4 0x1408711e0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_GetClassType {
struct StringEntry;

extern FixedString CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_GetClassType_type;
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorIdle;

void BSFixedString_ctor_char(FixedString* name, const char* text);
int atexit_atonexit(void (*cleanup)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorIdle();

FixedString* CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_GetClassType()
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorIdle & 1))
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorIdle |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorIdle);
    }
    return &CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_GetClassType

// @f4 0x140871240  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorRepeat;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRepeat();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorRepeat & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorRepeat = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorRepeat | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRepeat);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_GetClassType

// @f4 0x1408712a0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorReposition;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReposition[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReposition();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorReposition & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorReposition = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorReposition | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReposition, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReposition);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReposition;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_GetClassType

// @f4 0x140871300  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSequence;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSequence[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSequence();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSequence & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSequence = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSequence | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSequence, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSequence);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSequence;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_GetClassType

// @f4 0x140871360  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorSetBlackboardFlag {
struct StringEntry;

extern FixedString CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSetBlackboardFlag;
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSetBlackboardFlag;

void BSFixedString_ctor_char(FixedString* name, const char* text);
int atexit_atonexit(void (*cleanup)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSetBlackboardFlag();

FixedString* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorSetBlackboardFlag()
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSetBlackboardFlag & 1))
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSetBlackboardFlag |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSetBlackboardFlag, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSetBlackboardFlag);
    }
    return &CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSetBlackboardFlag;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorSetBlackboardFlag

// @f4 0x1408713c0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSideswipe;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSideswipe[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSideswipe();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSideswipe & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSideswipe = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSideswipe | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSideswipe, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSideswipe);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSideswipe;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_GetClassType

// @f4 0x140871420  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSprintAway;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSprintAway[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSprintAway();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSprintAway & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSprintAway = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSprintAway | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSprintAway, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSprintAway);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSprintAway;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_GetClassType

// @f4 0x140871480  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSurround;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSurround[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSurround();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSurround & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSurround = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSurround | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSurround, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSurround);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSurround;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_GetClassType

// @f4 0x1408714e0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_GetClassType {
extern const char str_CombatBehaviorTreeNodeObject[];  // "CombatBehaviorTreeNodeObject"
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWithdraw[];
extern unsigned CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWithdraw;

extern void BSFixedString_ctor_char(void* aString, const void* aSource);
extern void atexit_atonexit(void (*aFunc)());
extern void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWithdraw();  // dynamic atexit destructor for type  // src: PDB 1.10.155

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorWithdraw>::GetClassType  // src: PDB 1.10.155
void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_GetClassType()
{
    unsigned guard = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWithdraw;
    if ((guard & 1) == 0) {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWithdraw = guard | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWithdraw, str_CombatBehaviorTreeNodeObject);
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWithdraw);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWithdraw;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_GetClassType

// @f4 0x140871740  game/ai/combat/CombatPath.h:488
namespace ns_CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge: an id that combines the hashes of two pathing policy names with the request id; each is computed once.

uint32_t CombatObjectBase_GenerateClassType(const char* name);
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* text, int unknown1, int unknown2);

static inline uint32_t HashName(const char* name)
{
    uint32_t hash = 0;
    BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, name, BSCRC32::FORCE_CASE_NONE, 0);
    return hash;
}
extern uint32_t CombatPathRequestGeneric_local_static_guard_CombatPathingGoalPolicyCharge;   // guard bit of the combined id
extern uint32_t CombatPathRequestGeneric_uiclassType_CombatPathingGoalPolicyCharge;   // the combined id
extern uint32_t CombatPathingGoalPolicyCharge_GetClassType_local_static_guard;   // guard bit of the goal policy hash
extern uint32_t CombatPathingGoalPolicyCharge_GetClassType_uiclassType;   // the goal policy hash
extern uint32_t CombatPathingSearchPolicyCharge_GetClassType_local_static_guard;   // guard bit of the search policy hash
extern uint32_t CombatPathingSearchPolicyCharge_GetClassType_uiclassType;   // the search policy hash

static inline uint32_t GoalPolicyId()
{
    if ((CombatPathingGoalPolicyCharge_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingGoalPolicyCharge_GetClassType_local_static_guard |= 1;
        CombatPathingGoalPolicyCharge_GetClassType_uiclassType = HashName("CombatPathingGoalPolicyCharge");
    }
    return CombatPathingGoalPolicyCharge_GetClassType_uiclassType;
}

static inline uint32_t SearchPolicyId()
{
    if ((CombatPathingSearchPolicyCharge_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingSearchPolicyCharge_GetClassType_local_static_guard |= 1;
        CombatPathingSearchPolicyCharge_GetClassType_uiclassType = HashName("CombatPathingSearchPolicyCharge");
    }
    return CombatPathingSearchPolicyCharge_GetClassType_uiclassType;
}

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge()
{
    if ((CombatPathRequestGeneric_local_static_guard_CombatPathingGoalPolicyCharge & 1) == 0)
    {
        CombatPathRequestGeneric_local_static_guard_CombatPathingGoalPolicyCharge |= 1;
        CombatPathRequestGeneric_uiclassType_CombatPathingGoalPolicyCharge = GoalPolicyId() ^ SearchPolicyId() ^ CombatObjectBase_GenerateClassType("CombatPathRequestGeneric");
    }
    return CombatPathRequestGeneric_uiclassType_CombatPathingGoalPolicyCharge;
}
}   // namespace ns_CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge

// @f4 0x140871820  game/ai/combat/CombatPath.h:488
namespace ns_CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw {
extern void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatObjectBase_GenerateClassType(const char* name);
extern uint32_t CombatPathRequestGeneric_local_static_guard_CombatPathingGoalPolicyWithdraw;
extern uint32_t CombatPathRequestGeneric_uiclassType_CombatPathingGoalPolicyWithdraw;
extern uint32_t CombatPathingGoalPolicyWithdraw_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyWithdraw_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyWithdraw_GetClassType_uiclassType;

// src: reasoned name (type id of CombatPathRequestGeneric combined with its goal and search policy name hashes)
uint32_t GetCombatPathRequestTypeId()
{
    if (!(CombatPathRequestGeneric_local_static_guard_CombatPathingGoalPolicyWithdraw & 1)) {
        CombatPathRequestGeneric_local_static_guard_CombatPathingGoalPolicyWithdraw |= 1;
        uint32_t goalHash;
        uint32_t searchHash;
        if (!(CombatPathingGoalPolicyWithdraw_GetClassType_local_static_guard & 1)) {
            CombatPathingGoalPolicyWithdraw_GetClassType_local_static_guard |= 1;
            goalHash = 0;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&goalHash, "CombatPathingGoalPolicyWithdraw", BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathingGoalPolicyWithdraw_GetClassType_uiclassType = goalHash;
        }
        uint32_t goalPolicy = CombatPathingGoalPolicyWithdraw_GetClassType_uiclassType;
        if (!(CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard & 1)) {
            CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard |= 1;
            searchHash = 0;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&searchHash, "CombatPathingSearchPolicyWithdraw", BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathingSearchPolicyWithdraw_GetClassType_uiclassType = searchHash;
        }
        uint32_t searchPolicy = CombatPathingSearchPolicyWithdraw_GetClassType_uiclassType;
        CombatPathRequestGeneric_uiclassType_CombatPathingGoalPolicyWithdraw = CombatObjectBase_GenerateClassType("CombatPathRequestGeneric") ^ searchPolicy ^ goalPolicy;
    }
    return CombatPathRequestGeneric_uiclassType_CombatPathingGoalPolicyWithdraw;
}
}   // namespace ns_CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw

// @f4 0x140871900  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge: an id that combines the destination-actor id with the ids of CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge and CombatSharedPathT_CombatCoveredPath_GetClassType;
// each is computed once.

extern uint32_t CombatPathT_local_static_guard;   // guard bit of the combined id
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge;   // the combined id
extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;   // guard bit of the destination-actor id
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;   // the destination-actor id

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge();
uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();

static inline uint32_t DestinationActorId()
{
    if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
        CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
    }
    return CombatPathDestinationActor_GetClassType_uiclassType;
}

uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge()
{
    if ((CombatPathT_local_static_guard & 1) == 0)
    {
        CombatPathT_local_static_guard |= 1;
        CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge = DestinationActorId() ^ CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge() ^ CombatSharedPathT_CombatCoveredPath_GetClassType();
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140871990  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
extern uint32_t CombatPathT_local_static_guard_2;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw();
uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw()
{
    if ((CombatPathT_local_static_guard_2 & 1) == 0) {
        CombatPathT_local_static_guard_2 |= 1;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t base = CombatPathDestinationLocation_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw() ^ CombatSharedPathT_CombatCoveredPath_GetClassType() ^ base;
        CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw = id;
        return id;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140871a20  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge;
extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge();
uint32_t CombatSharedPathT_CombatPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge |= 1;
        if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
            CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        }
        uint32_t base = CombatPathDestinationActor_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge() ^ CombatSharedPathT_CombatPath_GetClassType() ^ base;
        CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge = id;
        return id;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140871ab0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
extern uint32_t CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw();
uint32_t CombatSharedPathT_CombatPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw()
{
    if ((CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw & 1) == 0) {
        CombatPathT_local_static_guard_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw |= 1;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t base = CombatPathDestinationLocation_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw() ^ CombatSharedPathT_CombatPath_GetClassType() ^ base;
        CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw = id;
        return id;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140871b40  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;
extern uint32_t CombatCoveredPath_GetClassType_uiclassType;
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge;
extern uint32_t CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge;

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge()
{
    if ((CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge & 1) == 0) {
        CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge |= 1;
        if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
            CombatCoveredPath_GetClassType_local_static_guard |= 1;
            CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
        }
        uint32_t value = CombatCoveredPath_GetClassType_uiclassType;
        if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
            CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        }
        uint32_t value2 = CombatPathDestinationActor_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge;
}
}   // namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140871bf0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatCoveredPath_GetClassType_uiclassType;
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw;
extern uint32_t CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw;

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw()
{
    if ((CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw & 1) == 0) {
        CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw |= 1;
        if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
            CombatCoveredPath_GetClassType_local_static_guard |= 1;
            CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
        }
        uint32_t value = CombatCoveredPath_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw;
}
}   // namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140871ca0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;
extern uint32_t CombatPath_GetClassType_uiclassType;
extern uint32_t CombatPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge;
extern uint32_t CombatPathT_local_static_guard_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge;

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge()
{
    if ((CombatPathT_local_static_guard_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge & 1) == 0) {
        CombatPathT_local_static_guard_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge |= 1;
        if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
            CombatPath_GetClassType_local_static_guard |= 1;
            CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
        }
        uint32_t value = CombatPath_GetClassType_uiclassType;
        if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
            CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        }
        uint32_t value2 = CombatPathDestinationActor_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140871d50  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPath_GetClassType_uiclassType;
extern uint32_t CombatPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw;
extern uint32_t CombatPathT_local_static_guard_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw;

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw()
{
    if ((CombatPathT_local_static_guard_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw & 1) == 0) {
        CombatPathT_local_static_guard_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw |= 1;
        if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
            CombatPath_GetClassType_local_static_guard |= 1;
            CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
        }
        uint32_t value = CombatPath_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140871e00  game/ai/combat/combatpathingrequestgeneric.h:72
namespace ns_CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* src, uint32_t mode, uint32_t seed);
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);

extern uint32_t CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyCharge;
extern uint32_t CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyCharge;
extern uint32_t CombatPathingGoalPolicyCharge_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyCharge_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyCharge_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyCharge_GetClassType_uiclassType;
extern "C" const char str_CombatPathingGoalPolicyCharge[];
extern "C" const char str_CombatPathingSearchPolicyCharge[];
extern "C" const char str_CombatPathingRequestGeneric[];

inline uint32_t StringHash(const char* text)
{
    uint32_t hash = 0;
    BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, text, BSCRC32::FORCE_CASE_NONE, 0);
    return hash;
}

inline uint32_t KeyHash(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

inline uint32_t GoalPolicy()
{
    if (!(CombatPathingGoalPolicyCharge_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyCharge_GetClassType_local_static_guard |= 1;
        CombatPathingGoalPolicyCharge_GetClassType_uiclassType = StringHash(str_CombatPathingGoalPolicyCharge);
    }
    return CombatPathingGoalPolicyCharge_GetClassType_uiclassType;
}

inline uint32_t SearchPolicy()
{
    if (!(CombatPathingSearchPolicyCharge_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyCharge_GetClassType_local_static_guard |= 1;
        CombatPathingSearchPolicyCharge_GetClassType_uiclassType = StringHash(str_CombatPathingSearchPolicyCharge);
    }
    return CombatPathingSearchPolicyCharge_GetClassType_uiclassType;
}

uint32_t CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge()
{
    if (!(CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyCharge & 1)) {
        CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyCharge |= 1;
        uint64_t key = ((uint64_t)GoalPolicy() << 32) | SearchPolicy();
        CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyCharge = StringHash(str_CombatPathingRequestGeneric) ^ KeyHash(key);
    }
    return CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyCharge;
}
}   // namespace ns_CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge

// @f4 0x140871f10  game/ai/combat/combatpathingrequestgeneric.h:72
namespace ns_CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw: an id made from the hashes of two pathing policy names (one 64-bit key, hashed again) and the hash of
// the request name; each value is computed once.

void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* text, int unknown1, int unknown2);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, int unknown);

static inline uint32_t HashName(const char* name)
{
    uint32_t hash = 0;
    BSCRC32_GenerateCRC_char_ForceCaseMode(&hash, name, BSCRC32::FORCE_CASE_NONE, 0);
    return hash;
}

static inline uint32_t HashKey(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

extern uint32_t CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyWithdraw;   // guard bit of the combined id
extern uint32_t CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyWithdraw;   // the combined id
extern uint32_t CombatPathingGoalPolicyWithdraw_GetClassType_local_static_guard;   // guard bit of the goal policy hash
extern uint32_t CombatPathingGoalPolicyWithdraw_GetClassType_uiclassType;   // the goal policy hash
extern uint32_t CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard;   // guard bit of the search policy hash
extern uint32_t CombatPathingSearchPolicyWithdraw_GetClassType_uiclassType;   // the search policy hash

static inline uint32_t GoalPolicyId()
{
    if ((CombatPathingGoalPolicyWithdraw_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingGoalPolicyWithdraw_GetClassType_local_static_guard |= 1;
        CombatPathingGoalPolicyWithdraw_GetClassType_uiclassType = HashName("CombatPathingGoalPolicyWithdraw");
    }
    return CombatPathingGoalPolicyWithdraw_GetClassType_uiclassType;
}

static inline uint32_t SearchPolicyId()
{
    if ((CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard |= 1;
        CombatPathingSearchPolicyWithdraw_GetClassType_uiclassType = HashName("CombatPathingSearchPolicyWithdraw");
    }
    return CombatPathingSearchPolicyWithdraw_GetClassType_uiclassType;
}

uint32_t CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw()
{
    if ((CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyWithdraw & 1) == 0)
    {
        CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyWithdraw |= 1;
        uint64_t key = (static_cast<uint64_t>(GoalPolicyId()) << 32) | SearchPolicyId();
        CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyWithdraw = HashName("CombatPathingRequestGeneric") ^ HashKey(key);
    }
    return CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyWithdraw;
}
}   // namespace ns_CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw

// @f4 0x140872020  game/ai/combat/CombatSharedPath.h:63
namespace ns_CombatSharedPathT_CombatCoveredPath_GetClassType {
extern uint32_t CombatCoveredPath_GetClassType_uiclassType;
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard;
extern uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType_uiclassType;
extern uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType_local_static_guard;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType()
{
    if ((CombatSharedPathT_CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
        CombatSharedPathT_CombatCoveredPath_GetClassType_local_static_guard |= 1;
        if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
            CombatCoveredPath_GetClassType_local_static_guard |= 1;
            CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
        }
        uint32_t value = CombatCoveredPath_GetClassType_uiclassType;
        CombatSharedPathT_CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatSharedPath") ^ value;
    }
    return CombatSharedPathT_CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatSharedPathT_CombatCoveredPath_GetClassType

// @f4 0x1408720a0  game/ai/combat/CombatSharedPath.h:63
namespace ns_CombatSharedPathT_CombatPath_GetClassType {
extern uint32_t CombatPath_GetClassType_uiclassType;
extern uint32_t CombatPath_GetClassType_local_static_guard;
extern uint32_t CombatSharedPathT_CombatPath_GetClassType_uiclassType;
extern uint32_t CombatSharedPathT_CombatPath_GetClassType_local_static_guard;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatSharedPathT_CombatPath_GetClassType()
{
    if ((CombatSharedPathT_CombatPath_GetClassType_local_static_guard & 1) == 0) {
        CombatSharedPathT_CombatPath_GetClassType_local_static_guard |= 1;
        if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
            CombatPath_GetClassType_local_static_guard |= 1;
            CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
        }
        uint32_t value = CombatPath_GetClassType_uiclassType;
        CombatSharedPathT_CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatSharedPath") ^ value;
    }
    return CombatSharedPathT_CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatSharedPathT_CombatPath_GetClassType

// @f4 0x140872120  game/ai/combat/CombatBehaviorTreeNode.h:326
namespace ns_CombatBehaviorTreeCreateContextNodeBase_GetClassType {

extern FixedString CombatBehaviorTreeCreateContextNodeBase_GetClassType_type;
extern uint32_t CombatBehaviorTreeCreateContextNodeBase_GetClassType_local_static_guard;

void BSFixedString_ctor_char(FixedString* destination, const char* text);
int atexit_atonexit(void (*cleanup)());
void atexit_CombatBehaviorTreeCreateContextNodeBase_GetClassType_type();

const FixedString* CombatBehaviorTreeCreateContextNodeBase_GetClassType()
{
    if (!(CombatBehaviorTreeCreateContextNodeBase_GetClassType_local_static_guard & 1))
    {
        CombatBehaviorTreeCreateContextNodeBase_GetClassType_local_static_guard |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeCreateContextNodeBase_GetClassType_type, "CombatBehaviorTreeCreateContextNode");
        atexit_atonexit(atexit_CombatBehaviorTreeCreateContextNodeBase_GetClassType_type);
    }
    return &CombatBehaviorTreeCreateContextNodeBase_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNodeBase_GetClassType

// @f4 0x140872180  game/ai/combat/CombatBehaviorChargingMovement.cpp:1027
namespace ns_CombatChargingSearchData_GetClassType {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t CombatChargingSearchData_GetClassType_uiclassType;
extern uint32_t CombatChargingSearchData_GetClassType_local_static_guard;

uint32_t CombatObjectBase_GenerateClassType(const char* name);

uint32_t CombatChargingSearchData_GetClassType()
{
    if ((CombatChargingSearchData_GetClassType_local_static_guard & 1) == 0)
    {
        CombatChargingSearchData_GetClassType_local_static_guard |= 1;
        CombatChargingSearchData_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatChargingSearch");
    }
    return CombatChargingSearchData_GetClassType_uiclassType;
}
}   // namespace ns_CombatChargingSearchData_GetClassType

// @f4 0x1408721c0  game/ai/combat/CombatCoveredPath.h:75
extern int32_t CombatCoveredPath_GetClassType_local_static_guard;
extern int32_t CombatCoveredPath_GetClassType_uiclassType;

int32_t CombatObjectBase_GenerateClassType(const char* name);

int32_t CombatCoveredPath_GetClassType()
{
    int32_t flag = CombatCoveredPath_GetClassType_local_static_guard;
    if ((flag & 1) == 0) {
        flag |= 1;
        const char* name = "CombatCoveredPath";
        CombatCoveredPath_GetClassType_local_static_guard = flag;
        int32_t result = CombatObjectBase_GenerateClassType(name);
        CombatCoveredPath_GetClassType_uiclassType = result;
        return result;
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}

// @f4 0x140872200  game/ai/combat/CombatPathUtilities.h:181
namespace ns_CombatFollowTargetPathController_GetClassType {
extern int32_t CombatFollowTargetPathController_GetClassType_local_static_guard;
extern int32_t CombatFollowTargetPathController_GetClassType_uiclassType;

int32_t CombatObjectBase_GenerateClassType(const char* name);

int32_t CombatFollowTargetPathController_GetClassType()
{
    int32_t flag = CombatFollowTargetPathController_GetClassType_local_static_guard;
    if ((flag & 1) == 0) {
        flag |= 1;
        const char* name = "CombatFollowTargetPathController";
        CombatFollowTargetPathController_GetClassType_local_static_guard = flag;
        int32_t result = CombatObjectBase_GenerateClassType(name);
        CombatFollowTargetPathController_GetClassType_uiclassType = result;
        return result;
    }
    return CombatFollowTargetPathController_GetClassType_uiclassType;
}
}   // namespace ns_CombatFollowTargetPathController_GetClassType

// @f4 0x140872240  game/ai/combat/CombatPath.h:188
namespace ns_CombatPath_GetClassType {
// Hash a type name into a type id.
uint32_t CombatObjectBase_GenerateClassType(const char* name);
// The function-local static type id and its guard bits.
extern uint32_t CombatPath_GetClassType_uiclassType;
extern uint32_t CombatPath_GetClassType_local_static_guard;

// src: string "CombatPath" - the type id of CombatPath, computed once.
uint32_t CombatPath_GetClassType()
{
    if ((CombatPath_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPath_GetClassType

// @f4 0x140872280  game/ai/combat/CombatPathBuilder.h:241
namespace ns_CombatPathBuilderOpen_GetClassType {
uint32_t* BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t CombatPathBuilderOpen_GetClassType_local_static_guard;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t CombatPathBuilderOpen_GetClassType_uiclassType;  // the cached type id

// src: STRING "CombatPathBuilderOpen" (the type name looked up once and cached); reasoned name for the rest. Returns the id of the
// type, computing it the first time.
uint32_t CombatPathBuilderOpen_GetClassType()
{
    uint32_t id;
    if (!(CombatPathBuilderOpen_GetClassType_local_static_guard & 1)) {
        CombatPathBuilderOpen_GetClassType_local_static_guard |= 1;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&id, "CombatPathBuilderOpen", 0, 0);
        CombatPathBuilderOpen_GetClassType_uiclassType = id;
    }
    return CombatPathBuilderOpen_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathBuilderOpen_GetClassType

// @f4 0x1408722d0  game/ai/combat/CombatPathBuilder.h:203
namespace ns_CombatPathBuilderStandard_GetClassType {
extern int CombatPathBuilderStandard_GetClassType_local_static_guard;
extern int CombatPathBuilderStandard_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int CombatPathBuilderStandard_GetClassType()
{
    if ((CombatPathBuilderStandard_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathBuilderStandard_GetClassType_local_static_guard = CombatPathBuilderStandard_GetClassType_local_static_guard | 1;
        int result;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&result, "CombatPathBuilderStandard", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathBuilderStandard_GetClassType_uiclassType = result;
    }
    return CombatPathBuilderStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathBuilderStandard_GetClassType

// @f4 0x140872320  game/ai/combat/CombatPath.h:619
namespace ns_CombatPathDestinationActor_GetClassType {
extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard, CombatPathDestinationActor_GetClassType_uiclassType;
extern const char str_CombatPathDestinationActor[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathDestinationActor; caches the registered type ID.
uint32_t CombatPathDestinationActor_GetClassType() {
    if (!(CombatPathDestinationActor_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
        return CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathDestinationActor);
    }
    return CombatPathDestinationActor_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathDestinationActor_GetClassType

// @f4 0x140872360  game/ai/combat/CombatPath.h:537
namespace ns_CombatPathDestinationLocation_GetClassType {
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard, CombatPathDestinationLocation_GetClassType_uiclassType;
extern const char str_CombatPathDestinationLocation[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathDestinationLocation; caches the registered type ID.
uint32_t CombatPathDestinationLocation_GetClassType() {
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        return CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPathDestinationLocation);
    }
    return CombatPathDestinationLocation_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathDestinationLocation_GetClassType

// @f4 0x1408723a0  game/ai/combat/CombatBehaviorChargingMovement.cpp:1145
namespace ns_CombatPathingGoalPolicyCharge_GetClassType {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t CombatPathingGoalPolicyCharge_GetClassType_uiclassType;
extern uint32_t CombatPathingGoalPolicyCharge_GetClassType_local_static_guard;

uint32_t BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* value, const char* name, uint32_t flags, uint32_t reserved);

uint32_t CombatPathingGoalPolicyCharge_GetClassType()
{
    if ((CombatPathingGoalPolicyCharge_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingGoalPolicyCharge_GetClassType_local_static_guard |= 1;
        uint32_t value = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&value, "CombatPathingGoalPolicyCharge", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyCharge_GetClassType_uiclassType = value;
    }
    return CombatPathingGoalPolicyCharge_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingGoalPolicyCharge_GetClassType

// @f4 0x1408723f0  game/ai/combat/CombatBehaviorChargingMovement.cpp:1922

extern const char str_CombatPathingGoalPolicyWithdraw[];  // "CombatPathingGoalPolicyWithdraw"
extern unsigned CombatPathingGoalPolicyWithdraw_GetClassType_uiclassType;
extern unsigned CombatPathingGoalPolicyWithdraw_GetClassType_local_static_guard;

extern void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* aiCRC, const char* className, int forceCase, int a4);

// CombatPathingGoalPolicyWithdraw::GetClassType
// src: PDB 1.10.155
unsigned int CombatPathingGoalPolicyWithdraw::GetClassType()
{
    if ((CombatPathingGoalPolicyWithdraw_GetClassType_local_static_guard & 1u) == 0)
    {
        unsigned int aiCRC = 0;
        CombatPathingGoalPolicyWithdraw_GetClassType_local_static_guard |= 1u;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&aiCRC, str_CombatPathingGoalPolicyWithdraw, BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyWithdraw_GetClassType_uiclassType = aiCRC;
        return aiCRC;
    }
    return CombatPathingGoalPolicyWithdraw_GetClassType_uiclassType;
}


// @f4 0x140872440  game/ai/combat/CombatBehaviorChargingMovement.cpp:1239
namespace ns_CombatPathingSearchPolicyCharge_GetClassType {
extern int CombatPathingSearchPolicyCharge_GetClassType_local_static_guard;
extern int CombatPathingSearchPolicyCharge_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int CombatPathingSearchPolicyCharge_GetClassType()
{
    if ((CombatPathingSearchPolicyCharge_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingSearchPolicyCharge_GetClassType_local_static_guard = CombatPathingSearchPolicyCharge_GetClassType_local_static_guard | 1;
        int local = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&local, "CombatPathingSearchPolicyCharge", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingSearchPolicyCharge_GetClassType_uiclassType = local;
    }
    return CombatPathingSearchPolicyCharge_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingSearchPolicyCharge_GetClassType

// @f4 0x140872490  game/ai/combat/CombatBehaviorChargingMovement.cpp:1846
namespace ns_CombatPathingSearchPolicyWithdraw_GetClassType {
extern int CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard;
extern int CombatPathingSearchPolicyWithdraw_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int CombatPathingSearchPolicyWithdraw_GetClassType()
{
    if ((CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard = CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard | 1;
        int result = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&result, "CombatPathingSearchPolicyWithdraw", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingSearchPolicyWithdraw_GetClassType_uiclassType = result;
    }
    return CombatPathingSearchPolicyWithdraw_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingSearchPolicyWithdraw_GetClassType

// @f4 0x140872590  game/ai/combat/CombatBehaviorContext.inl:16
namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorContextChargingMovement {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. One entry of a script frame: the data offset at +8.
struct ScriptFrameEntry {
    uint32_t unk00;   // 00
    uint32_t unk04;   // 04
    uint32_t offset;  // 08
    uint32_t unk0C;   // 0C
};

// src: reasoned name. A script frame: its data block, then a small array of entries (inline when the top bit of
// the capacity word is set).
struct ScriptFrame {
    char* data;                  // 00
    char unk08[8];               // 08
    uint32_t capacityAndFlag;    // 10
    uint32_t pad14;              // 14
    union {
        ScriptFrameEntry* heapEntries;    // 18
        ScriptFrameEntry inlineEntries[1];  // 18
    };
};

// src: reasoned name. The part of the state object that tracks the current frame and entry.
struct ThreadStateFrame {
    char unk000[0x128];
    ScriptFrame* frame;   // 128
    uint64_t index;       // 130
};

// src: reasoned name (one instance of a template). The address of the current entry's data in the current frame.
char* CombatBehaviorContextChild_GetContext_CombatBehaviorContextChargingMovement()
{
    ThreadStateFrame* state = reinterpret_cast<ThreadStateFrame*>(CombatBehaviorController_pCurrentThread);
    ScriptFrame* frame = state->frame;
    uint64_t index = state->index;
    ScriptFrameEntry* entries = (frame->capacityAndFlag & 0x80000000) ? frame->inlineEntries : frame->heapEntries;
    return frame->data + entries[static_cast<uint32_t>(index)].offset;
}
}   // namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorContextChargingMovement

// @f4 0x1408725e0  game/ai/combat/CombatBehavior.h:59

// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. The part of the state object this test reads (+0x148).
struct ThreadStateMode {
    char unk000[0x148];
    uint32_t mode;  // 148
};

// src: reasoned name. Whether this thread's state object is in mode 1.
bool CombatBehaviorAccessors::GetFailed()
{
    return reinterpret_cast<ThreadStateMode*>(CombatBehaviorController_pCurrentThread)->mode == 1;
}


// @f4 0x140872610  bscore/BSTArray.inl:510
namespace ns_BSTArray_GetFirst_BSPointerHandle {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* BSTArray_GetFirst_BSPointerHandle(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace ns_BSTArray_GetFirst_BSPointerHandle

// @f4 0x140872620  bscore/BSTArray.inl:519
namespace ns_BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_GetFirst {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_GetFirst(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace ns_BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_GetFirst

// @f4 0x140872630  game/ai/combat/CombatPathingPolicy.h:38
extern float real_7f7fffff;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float CombatPathingGoalPolicy_GetGoalHeuristic()
{
    return real_7f7fffff;
}

// @f4 0x140872640  game/ai/combat/CombatBehaviorChargingMovement.cpp:1916
// Always false (a trivial override).
bool CombatPathingGoalPolicyWithdraw_GetGoalLocation()
{
    return false;
}

// @f4 0x140872650  game/ai/combat/CombatPathBuilder.inl:554
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern int CombatPathingGoalPolicyCharge_GetClassType_local_static_guard;
extern int CombatPathingGoalPolicyCharge_GetClassType_uiclassType;


struct GoalContainer
{
    uint8_t unknown000[0x1d0];
    CombatPathingGoalPolicy chargeGoal;
};

void BSCRC32_GenerateCRC_char_ForceCaseMode(int* policyIndex, const char* policyName, int defaultIndex, int searchFlags);

CombatPathingGoalPolicy* CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel(GoalContainer* object, int goalPolicy)
{
    int flags = CombatPathingGoalPolicyCharge_GetClassType_local_static_guard;
    int policy;
    if ((flags & 1) == 0)
    {
        int policyIndex = 0;
        CombatPathingGoalPolicyCharge_GetClassType_local_static_guard |= 1;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&policyIndex, "CombatPathingGoalPolicyCharge", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyCharge_GetClassType_uiclassType = policyIndex;
        policy = policyIndex;
    }
    else
    {
        policy = CombatPathingGoalPolicyCharge_GetClassType_uiclassType;
    }
    if (policy == goalPolicy && object != NULL)
        return &object->chargeGoal;
    return NULL;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel

// @f4 0x1408726d0  game/ai/combat/CombatPathBuilder.inl:554
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge {
extern int CombatPathingGoalPolicyCharge_GetClassType_uiclassType;
extern int CombatPathingGoalPolicyCharge_GetClassType_local_static_guard;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

void* CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge(void* apArg1, int apArg2)
{
    if ((CombatPathingGoalPolicyCharge_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingGoalPolicyCharge_GetClassType_local_static_guard = CombatPathingGoalPolicyCharge_GetClassType_local_static_guard | 1;
        int result = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&result, "CombatPathingGoalPolicyCharge", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyCharge_GetClassType_uiclassType = result;
    }
    if (CombatPathingGoalPolicyCharge_GetClassType_uiclassType == apArg2 && apArg1 != nullptr)
    {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x1d0);
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge

// @f4 0x140872750  game/ai/combat/CombatPathBuilder.inl:554
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel {
uint32_t* BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t CombatPathingGoalPolicyWithdraw_GetClassType_local_static_guard;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t CombatPathingGoalPolicyWithdraw_GetClassType_uiclassType;  // the cached type id

// src: reasoned name. An object with the part for this type at +0x1d0.
struct TypedPartOwner1d0 {
    char unk000[0x1d0];
    char part[1];  // 1d0
};

// src: STRING "CombatPathingGoalPolicyWithdraw" (the type name looked up once and cached); reasoned name for the rest. Returns the
// object's part for this type when the id asked for is this type's id, else null.
void* CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel(TypedPartOwner1d0* object, uint32_t id)
{
    uint32_t typeId;
    if (!(CombatPathingGoalPolicyWithdraw_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyWithdraw_GetClassType_local_static_guard |= 1;
        typeId = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&typeId, "CombatPathingGoalPolicyWithdraw", 0, 0);
        CombatPathingGoalPolicyWithdraw_GetClassType_uiclassType = typeId;
    }
    if (CombatPathingGoalPolicyWithdraw_GetClassType_uiclassType == id && object) {
        return object->part;
    }
    return 0;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel

// @f4 0x1408727d0  game/ai/combat/CombatPathBuilder.inl:554
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw {
uint32_t* BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t CombatPathingGoalPolicyWithdraw_GetClassType_local_static_guard;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t CombatPathingGoalPolicyWithdraw_GetClassType_uiclassType;  // the cached type id

// src: reasoned name. An object with the part for this type at +0x1d0.
struct TypedPartOwner1d0 {
    char unk000[0x1d0];
    char part[1];  // 1d0
};

// src: STRING "CombatPathingGoalPolicyWithdraw" (the type name looked up once and cached); reasoned name for the rest. Returns the
// object's part for this type when the id asked for is this type's id, else null.
void* CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw(TypedPartOwner1d0* object, uint32_t id)
{
    uint32_t typeId;
    if (!(CombatPathingGoalPolicyWithdraw_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyWithdraw_GetClassType_local_static_guard |= 1;
        typeId = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&typeId, "CombatPathingGoalPolicyWithdraw", 0, 0);
        CombatPathingGoalPolicyWithdraw_GetClassType_uiclassType = typeId;
    }
    if (CombatPathingGoalPolicyWithdraw_GetClassType_uiclassType == id && object) {
        return object->part;
    }
    return 0;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw

// @f4 0x140872850  game/ai/combat/CombatPathBuilder.h:123
void CombatPathBuilder_GetTargetRadius();

void CombatPathBuilder_GetGoalRadius(void)
{
    CombatPathBuilder_GetTargetRadius();
    return;
}

// @f4 0x140872860  game/ai/combat/CombatPathingPolicy.h:39
// Zero value for callers that query this entry.
float CombatPathingGoalPolicy_GetHeuristic()
{
    return 0.0f;
}

// @f4 0x1408728b0  bscore/BSTArray.inl:865
struct BSSmallString {
    unsigned int flags;
    unsigned int unk04;
    union {
        const char* heapData;
        char inlineData[0x30];
    };
    unsigned int length;
};

int64_t BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_GetIndex(BSSmallString* self, const char** ptr)
{
    const char* data;
    if ((self->flags & 0x80000000u) != 0)
        data = self->inlineData;
    else
        data = self->heapData;

    return (*ptr - data) / 24;
}

// @f4 0x1408728f0  bscore/BSTArray.inl:865
int64_t BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_GetIndex(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}

// @f4 0x140872900  bscore/BSTArray.inl:546
// src: reasoned name. A 0x28-byte item.
struct Item28 {
    char bytes[0x28];
};

// src: reasoned name. An array of 0x28-byte items (block at +0, count at +0x10).
struct Item28Array {
    Item28* data;       // 00
    uint32_t capacity;  // 08
    uint32_t pad0C;     // 0C
    uint32_t size;      // 10
};

// src: reasoned name (BSTArray<T>::back, one instance of the template). Returns the last item.
Item28* BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_GetLast(Item28Array* array)
{
    return &array->data[array->size - 1];
}

// @f4 0x140872920  game/ai/combat/CombatDefs.h:41
// Returns the bits of *value that are also set in mask.
unsigned int CombatFlagsT_int_GetMasked(const unsigned int* value, unsigned int mask)
{
    return *value & mask;
}

// @f4 0x140872930  game/ai/ActorState.h:56
namespace ns_ActorState_GetMeleeAttackState {
// src: reasoned name. The fields this function touches.
struct ActorState {
    char unk0[0x8];
    uint32_t bits;  // 8
    uint32_t GetMeleeAttackState() const;
};

// src: reasoned name. Returns the 3-bit field at bits 25-27.
uint32_t ActorState::GetMeleeAttackState() const
{
    return (bits >> 25) & 7;
}
}   // namespace ns_ActorState_GetMeleeAttackState

// @f4 0x140872940  game/ai/combat/CombatBlackboard.inl:733
namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextCloseMovement {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* BSTSingletonImplicit_QInstance_CombatBehaviorContextCloseMovement();

int CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextCloseMovement()
{
    Object* obj = BSTSingletonImplicit_QInstance_CombatBehaviorContextCloseMovement();
    return obj->field;
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextCloseMovement

// @f4 0x140872970  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<uint, BSTSmallArray<CombatDelegateBase,2>*>: one slot of the hash table.
struct UintBSTSmallArrayCombatDelegateBase2Entry {
    uint32_t key;
    void* value;
    UintBSTSmallArrayCombatDelegateBase2Entry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmallArray<CombatDelegateBase,2>*: the counts of a hash table.
struct UintBSTSmallArrayCombatDelegateBase2EntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmallArrayCombatDelegateBase2Entry* GetNewEntry(UintBSTSmallArrayCombatDelegateBase2Entry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmallArrayCombatDelegateBase2Entry* UintBSTSmallArrayCombatDelegateBase2EntryKernel::GetNewEntry(UintBSTSmallArrayCombatDelegateBase2Entry* entries)
{
    UintBSTSmallArrayCombatDelegateBase2Entry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}

// @f4 0x1408729d0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_CombatObjectBase_512 {
struct ScatterTable
{
    uint32_t entryCount;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;

    ScatterEntry* BSTScatterTableKernel_GetNewEntry_CombatObjectBase_512(ScatterEntry* entries);
};

ScatterEntry* ScatterTable::BSTScatterTableKernel_GetNewEntry_CombatObjectBase_512(ScatterEntry* apTable)
{
    ScatterEntry* entry = 0;
    if (freeCount)
    {
        const uint32_t mask = capacity - 1;
        do
        {
            freeHint = (freeHint - 1) & mask;
            ScatterEntry* candidate = &apTable[freeHint];
            if (candidate->next == 0)
                entry = candidate;
        }
        while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_CombatObjectBase_512

// @f4 0x140872a30  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSTTuple_uchar {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_BSTTuple_uchar(HashTable* table, HashEntry* apTable)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &apTable[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSTTuple_uchar

// @f4 0x140872a80  game/ai/combat/CombatBehavior.h:41
namespace ns_CombatBehaviorAccessors_GetNode {
class CombatBehaviorTreeNode;
struct ThreadState {
    char pad000[0x138];
    void* current;  // 138
};

// The current thread's state object (thread-local).
extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;

// The current thread's object at +0x138 of its state.
void* CombatBehaviorAccessors_GetNode()
{
    return CombatBehaviorController_pCurrentThread->current;
}
}   // namespace ns_CombatBehaviorAccessors_GetNode

// @f4 0x140874c30  game/ai/combat/CombatPathingPolicy.h:93
// src: reasoned name. Gives a 16-bit high part (virtual slot 1).
class HighPartSource {
public:
    virtual void Unk00();
    virtual uint32_t High();  // 01 (reasoned name)
};

// src: reasoned name. A packed id: the source of the high part and the low 16 bits.
struct PackedIdParts {
    HighPartSource* source;  // 00
    uint16_t low;            // 08
};

// src: reasoned name (the first parameter is the unused owner). Packs the high part and the low 16 bits.
uint32_t CombatPathingSearchPolicy_GetNodeKey(void* owner, const PackedIdParts* parts)
{
    return (parts->source->High() << 16) | parts->low;
}

// @f4 0x140874c60  game/ai/combat/CombatBehaviorContext.inl:67
namespace ns_CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorContextCloseMovement {
class SizedSource;

// src: reasoned name. A description whose 32-bit size is at +0x18.
struct SizedInfo {
    char unk00[0x18];
    uint32_t size;  // 18
};

SizedInfo* BSTSingletonImplicit_QInstance_CombatBehaviorContextCloseMovement(SizedSource* source);  // the description of the source

// src: reasoned name (one instance of a size getter template). Returns the source's size rounded up to a multiple
// of 4.
uint32_t CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorContextCloseMovement(SizedSource* source)
{
    return (BSTSingletonImplicit_QInstance_CombatBehaviorContextCloseMovement(source)->size + 3) & ~3u;
}
}   // namespace ns_CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorContextCloseMovement

// @f4 0x140874c80  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
void CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140874c90  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
void CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140874ca0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
void CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140874cb0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
void CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140874cc0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
void CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge();

void CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(void)
{
    CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140874cd0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
void CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw();

void CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(void)
{
    CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140874ce0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
void CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge();

void CombatPathT_GetObjectType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(void)
{
    CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140874cf0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
void CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw();

void CombatPathT_GetObjectType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(void)
{
    CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140874d00  game/ai/combat/CombatBehaviorChargingMovement.cpp:1026
namespace ns_CombatChargingSearchData_GetObjectType {
extern int32_t CombatChargingSearchData_GetClassType_local_static_guard;
extern int32_t CombatChargingSearchData_GetClassType_uiclassType;

int32_t CombatObjectBase_GenerateClassType(const char* name);

int32_t CombatChargingSearchData_GetObjectType()
{
    int32_t flag = CombatChargingSearchData_GetClassType_local_static_guard;
    if ((flag & 1) == 0) {
        flag |= 1;
        const char* name = "CombatChargingSearch";
        CombatChargingSearchData_GetClassType_local_static_guard = flag;
        int32_t result = CombatObjectBase_GenerateClassType(name);
        CombatChargingSearchData_GetClassType_uiclassType = result;
        return result;
    }
    return CombatChargingSearchData_GetClassType_uiclassType;
}
}   // namespace ns_CombatChargingSearchData_GetObjectType

// @f4 0x140874d60  bspathfinding/astarsearch.h:719
void AStarSearch_GetOrCreateAStarNode_CombatNavmeshSearchNode_DefaultConstructNodeHelper(void* object, void* first, void* second, void** member, void* third);

// Calls AStarSearch_GetOrCreateAStarNode_CombatNavmeshSearchNode_DefaultConstructNodeHelper with the address of a local holding the object's member at +0x10.
void AStarSearch_GetOrCreateAStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_CombatBehaviorChargingMovem(char* object, void* first, void* second, void* third)
{
    void* member = object + 0x10;
    AStarSearch_GetOrCreateAStarNode_CombatNavmeshSearchNode_DefaultConstructNodeHelper(object, first, second, &member, third);
}

// @f4 0x140874d90  bspathfinding/astarsearch.h:733
namespace ns_AStarSearch_GetOrCreateAStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_CombatBehaviorChargingMovem_2 {
struct Pair {
    void* member;
    void* extra;
};

void AStarSearch_GetOrCreateAStarNode_CombatNavmeshSearchNode_CopyConstructNodeHelper(void* object, void* first, void* second, Pair* pair, void* fourth);

// Calls AStarSearch_GetOrCreateAStarNode_CombatNavmeshSearchNode_CopyConstructNodeHelper with a local pair of the object's member at +0x10 and the third argument.
void AStarSearch_GetOrCreateAStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_CombatBehaviorChargingMovem_2(char* object, void* aiKey, void* afCost, void* arNodeData, void* arpRetNode)
{
    Pair constructNodeHelper;
    constructNodeHelper.member = object + 0x10;
    constructNodeHelper.extra = arNodeData;
    AStarSearch_GetOrCreateAStarNode_CombatNavmeshSearchNode_CopyConstructNodeHelper(object, aiKey, afCost, &constructNodeHelper, arpRetNode);
}
}   // namespace ns_AStarSearch_GetOrCreateAStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_CombatBehaviorChargingMovem_2

// @f4 0x140874de0  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorChargingMovement {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

struct Actor
{
    uint8_t unknown000[0xd0];
    uint8_t unknown0d0;
};

extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;

uint32_t CombatObjectBase_GenerateClassType(const char* className);

uint8_t* CombatPathT_GetPathDestination_CombatBehaviorChargingMovement(Actor* object, uint32_t auiType)
{
    uint32_t cachedTypeID;
    if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
        cachedTypeID = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = cachedTypeID;
    }
    else
    {
        cachedTypeID = CombatPathDestinationActor_GetClassType_uiclassType;
    }
    if (cachedTypeID == auiType && object != NULL)
        return &object->unknown0d0;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorChargingMovement

// @f4 0x140874e50  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorChargingMovement_2 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;

struct Location
{
    uint8_t unknown000[0x120];
    uint8_t unknown120;
};

uint32_t CombatObjectBase_GenerateClassType(const char* className);

uint8_t* CombatPathT_GetPathDestination_CombatBehaviorChargingMovement_2(Location* object, uint32_t auiType)
{
    uint32_t cachedTypeID;
    if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        cachedTypeID = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        CombatPathDestinationLocation_GetClassType_uiclassType = cachedTypeID;
    }
    else
    {
        cachedTypeID = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (cachedTypeID == auiType && object != NULL)
        return &object->unknown120;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorChargingMovement_2

// @f4 0x140874ec0  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {

struct CombatPath
{
    std::aligned_storage<0x98, 8>::type pathState;
    CombatPathDestinationActor destination;
};

extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

CombatPathDestinationActor* CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(CombatPath* path, uint32_t auiType)
{
    if (!(CombatPathDestinationActor_GetClassType_local_static_guard & 1))
    {
        CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
        CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
    }
    if (CombatPathDestinationActor_GetClassType_uiclassType == auiType && path)
    {
        return &path->destination;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140874f30  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

struct Location
{
    uint8_t unknown000[0xe8];
    uint8_t unknown0e8;
};

extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* className);

uint8_t* CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(Location* object, uint32_t auiType)
{
    uint32_t flags = CombatPathDestinationLocation_GetClassType_local_static_guard;
    uint32_t cachedTypeId;
    if ((flags & 1) == 0)
    {
        CombatPathDestinationLocation_GetClassType_local_static_guard = flags | 1;
        cachedTypeId = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        CombatPathDestinationLocation_GetClassType_uiclassType = cachedTypeId;
    }
    else
    {
        cachedTypeId = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (cachedTypeId == auiType && object != NULL)
        return &object->unknown0e8;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140874fa0  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;

struct Actor
{
    uint8_t unknown000[0x78];
    uint8_t unknown078;
};

uint32_t CombatObjectBase_GenerateClassType(const char* name);

uint8_t* CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(Actor* actor, uint32_t auiType)
{
    uint32_t flags = CombatPathDestinationActor_GetClassType_local_static_guard;
    uint32_t cachedTypeId;
    if ((flags & 1) == 0)
    {
        CombatPathDestinationActor_GetClassType_local_static_guard = flags | 1;
        cachedTypeId = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = cachedTypeId;
    }
    else
    {
        cachedTypeId = CombatPathDestinationActor_GetClassType_uiclassType;
    }
    if (cachedTypeId == auiType && actor != NULL)
        return &actor->unknown078;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140875010  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;

struct Location
{
    uint8_t unknown000[0xc8];
    uint8_t unknown0c8;
};

uint32_t CombatObjectBase_GenerateClassType(const char* className);

uint8_t* CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(Location* object, uint32_t auiType)
{
    uint32_t flags = CombatPathDestinationLocation_GetClassType_local_static_guard;
    uint32_t cachedTypeId;
    if ((flags & 1) == 0)
    {
        CombatPathDestinationLocation_GetClassType_local_static_guard = flags | 1;
        cachedTypeId = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        CombatPathDestinationLocation_GetClassType_uiclassType = cachedTypeId;
    }
    else
    {
        cachedTypeId = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (cachedTypeId == auiType && object != NULL)
        return &object->unknown0c8;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140875080  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;

struct Actor
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

uint32_t CombatObjectBase_GenerateClassType(const char* name);

uint8_t* CombatPathT_GetPathDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(Actor* actor, uint32_t auiType)
{
    uint32_t flags = CombatPathDestinationActor_GetClassType_local_static_guard;
    uint32_t cachedTypeId;
    if ((flags & 1) == 0)
    {
        CombatPathDestinationActor_GetClassType_local_static_guard = flags | 1;
        cachedTypeId = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = cachedTypeId;
    }
    else
    {
        cachedTypeId = CombatPathDestinationActor_GetClassType_uiclassType;
    }
    if (cachedTypeId == auiType && actor != NULL)
        return &actor->unknown040;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x1408750f0  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
struct CombatPathDestinationLocation;

struct CombatPath
{
    std::aligned_storage<0x90, 8>::type pathState;
    unsigned char destinationStorage[1];
};

extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

CombatPathDestinationLocation* CombatPathT_GetPathDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(CombatPath* path, uint32_t auiType)
{
    uint32_t destinationType;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1))
    {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        destinationType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        CombatPathDestinationLocation_GetClassType_uiclassType = destinationType;
    }
    else
    {
        destinationType = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (destinationType == auiType && path)
    {
        return reinterpret_cast<CombatPathDestinationLocation*>(path->destinationStorage);
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140875160  game/ai/combat/CombatSharedPath.inl:538
namespace ns_CombatSharedPathT_CombatCoveredPath_GetPathDestination {
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return pObject; }
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return BSTArrayBase::size; }
    bool empty() const { return BSTArrayBase::size == 0; }
    T& operator[](uint32_t index) { return static_cast<T*>(Allocator::data)[index]; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(Allocator::data)[index]; }
};

class BSPathingLocation {
public:
    BSPathingLocation& operator=(const BSPathingLocation& arOther);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class BSPathingNode : public BSPathingLocation {
public:
    char pad30[0x18];
};

class BSPathingSolution {
public:
    uint32_t GetNodeCount() const { return Nodes.GetSize(); }
    BSPathingNode* GetLastNode() {
        if (Nodes.GetSize() == 0) {
            return 0;
        }
        return &Nodes[Nodes.GetSize() - 1];
    }

    char pad00[0x90];
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> Nodes;
};

class CombatCoveredPath {
public:
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;

    char pad08[0x70];
};

template <class Base>
class CombatSharedPathT : public Base {
public:
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;

    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
};

// src: PC_PDB_2019 0x140875160
template <>
bool CombatSharedPathT<CombatCoveredPath>::GetPathDestination(BSPathingLocation& arDestination) const {
    bool bResult = true;
    if (spPath && spPath->GetNodeCount() != 0) {
        arDestination = *spPath->GetLastNode();
    } else {
        bResult = CombatCoveredPath::GetPathDestination(arDestination);
    }
    return bResult;
}
}   // namespace ns_CombatSharedPathT_CombatCoveredPath_GetPathDestination

// @f4 0x1408751c0  game/ai/combat/CombatSharedPath.inl:538
namespace ns_CombatSharedPathT_CombatPath_GetPathDestination {
// src: PC_PDB_2019 0x1408751c0

class BSPathingLocation {
public:
    BSPathingLocation& operator=(const BSPathingLocation& other);
    unsigned char reserved[48];
};

struct PathNode {
    BSPathingLocation location;
    unsigned char reserved[24];
};

class BSPathingSolution {
public:
    unsigned char reserved[0x90];
    PathNode* pBuffer;
    unsigned int reserved2[2];
    union {
        unsigned int iSize;
        volatile unsigned int viSize;
    };
};

class CombatPath {
public:
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;
    unsigned char reserved[0x38];
};

// A smart path handle: the pointer is the first member and converts to bool.
struct SolutionHandle {
    BSPathingSolution* pPtr;
    operator bool() const { return pPtr != nullptr; }
    BSPathingSolution* operator->() const { return pPtr; }
};

template <class T> class CombatSharedPathT;

template <> class CombatSharedPathT<CombatPath> : public CombatPath {
public:
    SolutionHandle spPath;  // +0x40
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;
};

bool CombatSharedPathT<CombatPath>::GetPathDestination(BSPathingLocation& arDestination) const
{
    SolutionHandle path = spPath;
    if (!path || path->iSize == 0)
        return this->CombatPath::GetPathDestination(arDestination);

    unsigned int count = path->viSize;
    if (count == 0)
        arDestination = *(BSPathingLocation*)nullptr;
    else
        arDestination = path->pBuffer[count - 1].location;
    return true;
}
}   // namespace ns_CombatSharedPathT_CombatPath_GetPathDestination

// @f4 0x140875220  game/ai/combat/CombatSharedPath.inl:552
namespace ns_CombatSharedPathT_CombatCoveredPath_GetPathDistance {
struct Object;
struct BSPathingSolution;
struct Object3;

struct Object
{
    uint8_t pad0[0x78];
    BSPathingSolution* m78; // +0x78
    uint8_t pad80[0x48];
    int mc8; // +0xc8
};

struct BSPathingSolution
{
    uint8_t pad0[0xa0];
    int CurrentPathingNodes_iSize; // +0xa0
};

struct Object3
{
    int m0; // +0x0
};

bool CombatCoveredPath_GetPathDistance(Object*, Object3*, void*);

bool CombatSharedPathT_CombatCoveredPath_GetPathDistance(Object* arfPathDistance, Object3* apArg1)
{
    bool ret_p2;
    if (arfPathDistance->m78 != 0 && arfPathDistance->m78->CurrentPathingNodes_iSize != 0)
    {
        ret_p2 = true;
        apArg1->m0 = arfPathDistance->mc8; goto exit_p2;
    }
    auto t1 = arfPathDistance->m78;
    ret_p2 = CombatCoveredPath_GetPathDistance(arfPathDistance, apArg1, t1);
    exit_p2:
    return ret_p2;
}
}   // namespace ns_CombatSharedPathT_CombatCoveredPath_GetPathDistance

// @f4 0x140875250  game/ai/combat/CombatSharedPath.inl:552
struct PathData {
    uint32_t GetCount() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0xa0); }
};

struct CombatSharedPath {
    PathData* GetShared() const { return *reinterpret_cast<PathData* const*>(reinterpret_cast<const uint8_t*>(this) + 0x40); }
    uint32_t GetCachedValue() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x90); }

    bool CombatPath_GetPathDistance_float(uint32_t& value);
    bool CombatSharedPathT_CombatPath_GetPathDistance(uint32_t& value);
};

// Returns the cached value while the shared path has entries, otherwise asks the base path.
bool CombatSharedPath::CombatSharedPathT_CombatPath_GetPathDistance(uint32_t& value)
{
    bool result = true;
    PathData* shared = GetShared();
    if (shared && shared->GetCount() != 0) {
        value = GetCachedValue();
    } else {
        result = CombatPath_GetPathDistance_float(value);
    }
    return result;
}

// @f4 0x140875280  game/ai/combat/CombatPath.h:140
// src: reasoned name. An object that may give a float (vtable slot 10).
class FloatGiver {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual bool GetValue(float* value);  // 50
};

// src: reasoned name. The object's value, or -1 when it gives none.
float CombatPath_GetPathDistance_CombatBehaviorChargingMovement(FloatGiver* giver)
{
    float value = 0.0f;
    if (giver->GetValue(&value)) {
        return value;
    }
    return -1.0f;
}

// @f4 0x1408752c0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
// src: reasoned name. An object that may be of a given type; its type part starts at +0x110.
struct TypedObject110 {
    char unk00[0x110];
    char typedPart[1];  // 110
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge(TypedObject110* object);  // the object's type id

// src: reasoned name (one instance of a typed-cast template). Returns the object's typed part when its type id
// is the one asked for, else null.
void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(TypedObject110* object, uint32_t auiType)
{
    if (CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge(object) == auiType && object) {
        return object->typedPart;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140875300  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
// The sub-object handed out at 0xD0.
struct SubObject
{
    int unk00;
};

// The object being queried.
struct SomeObject
{
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    SubObject target;  // D0
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw(SomeObject* object);

// Hands out the sub-object when the object reports the wanted kind.
SubObject* CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(SomeObject* object, uint32_t auiType)
{
    if (CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw(object) == auiType && object != 0)
        return &object->target;
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140875340  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
// src: reasoned name. An object that may be of a given type; its type part starts at +0xd8.
struct TypedObjectd8 {
    char unk00[0xd8];
    char typedPart[1];  // d8
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge(TypedObjectd8* object);  // the object's type id

// src: reasoned name (one instance of a typed-cast template). Returns the object's typed part when its type id
// is the one asked for, else null.
void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(TypedObjectd8* object, uint32_t auiType)
{
    if (CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge(object) == auiType && object) {
        return object->typedPart;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140875380  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
struct Actor
{
    uint8_t unknown000[0x98];
    uint8_t unknown098;
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw(Actor* object, uint32_t typeId);

uint8_t* CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(Actor* object, uint32_t auiType)
{
    if (CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw(object, auiType) == auiType && object != NULL)
        return &object->unknown098;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x1408753c0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
// src: reasoned name. An object that may be of a given type; its type part starts at +0xb8.
struct TypedObjectb8 {
    char unk00[0xb8];
    char typedPart[1];  // b8
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge(TypedObjectb8* object);  // the object's type id

// src: reasoned name (one instance of a typed-cast template). Returns the object's typed part when its type id
// is the one asked for, else null.
void* CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(TypedObjectb8* object, uint32_t auiType)
{
    if (CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge(object) == auiType && object) {
        return object->typedPart;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140875400  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
struct Actor
{
    uint8_t unknown000[0x78];
    uint8_t unknown078;
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw(Actor* object);

uint8_t* CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(Actor* object, uint32_t auiType)
{
    if (CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw(object) == auiType && object != NULL)
        return &object->unknown078;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140875440  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
// src: reasoned name. An object that may be of a given type; its type part starts at +0x80.
struct TypedObject80 {
    char unk00[0x80];
    char typedPart[1];  // 80
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge(TypedObject80* object);  // the object's type id

// src: reasoned name (one instance of a typed-cast template). Returns the object's typed part when its type id
// is the one asked for, else null.
void* CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(TypedObject80* object, uint32_t auiType)
{
    if (CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge(object) == auiType && object) {
        return object->typedPart;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140875480  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
struct Actor
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw(Actor* object, uint32_t typeId);

uint8_t* CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(Actor* object, uint32_t auiType)
{
    if (CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw(object, auiType) == auiType && object != NULL)
        return &object->unknown040;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x1408754c0  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x1408754d0  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x1408754e0  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x1408754f0  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140875500  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char str_CombatCoveredPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoveredPath);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140875540  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char str_CombatCoveredPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoveredPath);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140875580  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char str_CombatPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPath);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x1408755c0  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char str_CombatPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPath);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140875620  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
// src: reasoned name. An object with a void* field at +0x110.
struct FieldHolder_ptr_110 {
    char unk00[0x110];
    void* field;  // 110
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(const FieldHolder_ptr_110* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140875630  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorChargingMovement {
// src: reasoned name. An object with a void* field at +0xd0.
struct FieldHolder_ptr_d0 {
    char unk00[0xd0];
    void* field;  // d0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetPathingRequest_CombatBehaviorChargingMovement(const FieldHolder_ptr_d0* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorChargingMovement

// @f4 0x140875640  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
// src: reasoned name. An object with a void* field at +0xd8.
struct FieldHolder_ptr_d8 {
    char unk00[0xd8];
    void* field;  // d8
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(const FieldHolder_ptr_d8* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140875650  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
// src: reasoned name. An object with a void* field at +0x98.
struct FieldHolder_ptr_98 {
    char unk00[0x98];
    void* field;  // 98
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(const FieldHolder_ptr_98* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140875660  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
// src: reasoned name. An object with a void* field at +0xb8.
struct FieldHolder_ptr_b8 {
    char unk00[0xb8];
    void* field;  // b8
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(const FieldHolder_ptr_b8* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140875670  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
// src: reasoned name. An object with a void* field at +0x78.
struct FieldHolder_ptr_78 {
    char unk00[0x78];
    void* field;  // 78
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(const FieldHolder_ptr_78* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140875680  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
// src: reasoned name. An object with a void* field at +0x80.
struct FieldHolder_ptr_80 {
    char unk00[0x80];
    void* field;  // 80
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(const FieldHolder_ptr_80* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140875690  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
// src: reasoned name. An object with a void* field at +0x40.
struct FieldHolder_ptr_40 {
    char unk00[0x40];
    void* field;  // 40
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(const FieldHolder_ptr_40* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x1408756a0  bssystem/BSTSmartPointer.h:74
namespace ns_GetPtr_CombatPathingRequest {
class CombatPathingRequest;
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* GetPtr_CombatPathingRequest(const FieldHolder_ptr_0* aPtr)
{
    return aPtr->field;
}
}   // namespace ns_GetPtr_CombatPathingRequest

// @f4 0x1408756b0  game/ai/combat/CombatPath.h:293
namespace ns_CombatPathRequest_GetRequest_CombatPathingGoalPolicyCharge {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathRequest_GetRequest_CombatPathingGoalPolicyCharge(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathRequest_GetRequest_CombatPathingGoalPolicyCharge

// @f4 0x1408756c0  game/ai/combat/CombatPath.h:293
namespace ns_CombatPathRequest_GetRequest_CombatPathingGoalPolicyWithdraw {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathRequest_GetRequest_CombatPathingGoalPolicyWithdraw(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathRequest_GetRequest_CombatPathingGoalPolicyWithdraw

// @f4 0x1408756d0  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
// src: reasoned name. An object with a void* field at +0x110.
struct FieldHolder_ptr_110 {
    char unk00[0x110];
    void* field;  // 110
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(const FieldHolder_ptr_110* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x1408756e0  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
// src: reasoned name. An object with a void* field at +0xd0.
struct FieldHolder_ptr_d0 {
    char unk00[0xd0];
    void* field;  // d0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(const FieldHolder_ptr_d0* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x1408756f0  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
// src: reasoned name. An object with a void* field at +0xd8.
struct FieldHolder_ptr_d8 {
    char unk00[0xd8];
    void* field;  // d8
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(const FieldHolder_ptr_d8* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140875700  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
// src: reasoned name. An object with a void* field at +0x98.
struct FieldHolder_ptr_98 {
    char unk00[0x98];
    void* field;  // 98
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(const FieldHolder_ptr_98* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140875710  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
// src: reasoned name. An object with a void* field at +0xb8.
struct FieldHolder_ptr_b8 {
    char unk00[0xb8];
    void* field;  // b8
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(const FieldHolder_ptr_b8* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140875720  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
// src: reasoned name. An object with a void* field at +0x78.
struct FieldHolder_ptr_78 {
    char unk00[0x78];
    void* field;  // 78
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(const FieldHolder_ptr_78* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140875730  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
// src: reasoned name. An object with a void* field at +0x80.
struct FieldHolder_ptr_80 {
    char unk00[0x80];
    void* field;  // 80
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(const FieldHolder_ptr_80* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140875740  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
// src: reasoned name. An object with a void* field at +0x40.
struct FieldHolder_ptr_40 {
    char unk00[0x40];
    void* field;  // 40
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(const FieldHolder_ptr_40* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140875750  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge();

void CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140875760  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw();

void CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140875770  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge();

void CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140875780  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw();

void CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140875790  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge();

void CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x1408757a0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw();

void CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x1408757b0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge();

void CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x1408757c0  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw();

void CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x1408757d0  game/ai/combat/CombatPathBuilder.inl:563
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel {
uint32_t* BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t CombatPathingSearchPolicyCharge_GetClassType_local_static_guard;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t CombatPathingSearchPolicyCharge_GetClassType_uiclassType;  // the cached type id

// src: reasoned name. An object with the part for this type at +0x208.
struct TypedPartOwner208 {
    char unk000[0x208];
    char part[1];  // 208
};

// src: STRING "CombatPathingSearchPolicyCharge" (the type name looked up once and cached); reasoned name for the rest. Returns the
// object's part for this type when the id asked for is this type's id, else null.
void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel(TypedPartOwner208* object, uint32_t id)
{
    uint32_t typeId;
    if (!(CombatPathingSearchPolicyCharge_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyCharge_GetClassType_local_static_guard |= 1;
        typeId = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&typeId, "CombatPathingSearchPolicyCharge", 0, 0);
        CombatPathingSearchPolicyCharge_GetClassType_uiclassType = typeId;
    }
    if (CombatPathingSearchPolicyCharge_GetClassType_uiclassType == id && object) {
        return object->part;
    }
    return 0;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel

// @f4 0x140875850  game/ai/combat/CombatPathBuilder.inl:563
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge {
uint32_t* BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t CombatPathingSearchPolicyCharge_GetClassType_local_static_guard;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t CombatPathingSearchPolicyCharge_GetClassType_uiclassType;  // the cached type id

// src: reasoned name. An object with the part for this type at +0x208.
struct TypedPartOwner208 {
    char unk000[0x208];
    char part[1];  // 208
};

// src: STRING "CombatPathingSearchPolicyCharge" (the type name looked up once and cached); reasoned name for the rest. Returns the
// object's part for this type when the id asked for is this type's id, else null.
void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge(TypedPartOwner208* object, uint32_t id)
{
    uint32_t typeId;
    if (!(CombatPathingSearchPolicyCharge_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyCharge_GetClassType_local_static_guard |= 1;
        typeId = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&typeId, "CombatPathingSearchPolicyCharge", 0, 0);
        CombatPathingSearchPolicyCharge_GetClassType_uiclassType = typeId;
    }
    if (CombatPathingSearchPolicyCharge_GetClassType_uiclassType == id && object) {
        return object->part;
    }
    return 0;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge

// @f4 0x1408758d0  game/ai/combat/CombatPathBuilder.inl:563
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

struct SearchPolicyObject
{
    uint8_t unknown000[0x1f8];
    uint8_t unknown1f8;
};

extern int CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard;
extern int CombatPathingSearchPolicyWithdraw_GetClassType_uiclassType;

void BSCRC32_GenerateCRC_char_ForceCaseMode(int* policyIndex, const char* policyName, int defaultIndex, int searchFlags);

uint8_t* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel(SearchPolicyObject* object, int searchPolicy)
{
    int flags = CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard;
    int policy;
    if ((flags & 1) == 0)
    {
        int policyIndex = 0;
        CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard |= 1;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&policyIndex, "CombatPathingSearchPolicyWithdraw", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingSearchPolicyWithdraw_GetClassType_uiclassType = policyIndex;
        policy = policyIndex;
    }
    else
    {
        policy = CombatPathingSearchPolicyWithdraw_GetClassType_uiclassType;
    }
    if (policy == searchPolicy && object != NULL)
        return &object->unknown1f8;
    return NULL;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel

// @f4 0x140875950  game/ai/combat/CombatPathBuilder.inl:563
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw {
extern int CombatPathingSearchPolicyWithdraw_GetClassType_uiclassType;
extern int CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw(void* apArg1, int apArg2)
{
    if ((CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard = CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard | 1;
        int result = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&result, "CombatPathingSearchPolicyWithdraw", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingSearchPolicyWithdraw_GetClassType_uiclassType = result;
    }
    if (CombatPathingSearchPolicyWithdraw_GetClassType_uiclassType == apArg2 && apArg1 != nullptr)
    {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x1f8);
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw

// @f4 0x140875a80  game/ai/combat/CombatBehaviorTreeNode.h:230
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorFunc {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorFunc()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorFunc

// @f4 0x140875ae0  game/ai/combat/CombatBehaviorTreeNode.h:230
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1 {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1 & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1 = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorFunc1_bool_float_CombatBehaviorMemberFunc1

// @f4 0x140875b40  game/ai/combat/CombatBehaviorTreeNode.h:230
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_float_2;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_2[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_float_2 & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_float_2 = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_float_2 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_2, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_2;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement

// @f4 0x140875ba0  game/ai/combat/CombatBehaviorTreeNode.h:230
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement_2 {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_float;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement_2();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement_2()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_float & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_float = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_float | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement_2);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorFunc1_bool_float_CombatBehaviorChargingMovement_2

// @f4 0x140875c00  game/ai/combat/CombatBehaviorTreeNode.h:213
namespace ns_CombatBehaviorTreeNodeExecuteFunction_GetType_float {
extern int CombatBehaviorTreeNodeExecuteFunction_local_static_guard_float;
extern unsigned char CombatBehaviorTreeNodeExecuteFunction_type_float[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeExecuteFunction_type_float();

void* CombatBehaviorTreeNodeExecuteFunction_GetType_float()
{
    if ((CombatBehaviorTreeNodeExecuteFunction_local_static_guard_float & 1) == 0)
    {
        CombatBehaviorTreeNodeExecuteFunction_local_static_guard_float = CombatBehaviorTreeNodeExecuteFunction_local_static_guard_float | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeExecuteFunction_type_float, "CombatBehaviorTreeNodeExecuteFunction");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeExecuteFunction_type_float);
    }
    return CombatBehaviorTreeNodeExecuteFunction_type_float;
}
}   // namespace ns_CombatBehaviorTreeNodeExecuteFunction_GetType_float

// @f4 0x140875c60  game/ai/combat/CombatBehaviorTreeNode.h:213
namespace ns_CombatBehaviorTreeNodeExecuteFunction_GetType_CombatBehaviorMemberFunc {

extern FixedString CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorMemberFunc;
extern uint32_t CombatBehaviorTreeNodeExecuteFunction_local_static_guard_CombatBehaviorMemberFunc;
void BSFixedString_ctor_char(FixedString* destination, const char* text);
int atexit_atonexit(void (*cleanup)());
void atexit_CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorMemberFunc();

FixedString* CombatBehaviorTreeNodeExecuteFunction_GetType_CombatBehaviorMemberFunc()
{
    if (!(CombatBehaviorTreeNodeExecuteFunction_local_static_guard_CombatBehaviorMemberFunc & 1))
    {
        CombatBehaviorTreeNodeExecuteFunction_local_static_guard_CombatBehaviorMemberFunc |= 1;
        FixedString* name = &CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorMemberFunc;
        BSFixedString_ctor_char(name, "CombatBehaviorTreeNodeExecuteFunction");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorMemberFunc);
    }
    return &CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorMemberFunc;
}
}   // namespace ns_CombatBehaviorTreeNodeExecuteFunction_GetType_CombatBehaviorMemberFunc

// @f4 0x140875cc0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorChildSelector_RandomChanceChildSelector {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChildSelector_RandomChanceChildSelector;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChildSelector_RandomChanceChildSelector[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChildSelector_RandomChanceChildSelector();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorChildSelector_RandomChanceChildSelector()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChildSelector_RandomChanceChildSelector & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChildSelector_RandomChanceChildSelector = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChildSelector_RandomChanceChildSelector | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChildSelector_RandomChanceChildSelector, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChildSelector_RandomChanceChildSelector);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChildSelector_RandomChanceChildSelector;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorChildSelector_RandomChanceChildSelector

// @f4 0x140875d20  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorDynamicSelector {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDynamicSelector;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDynamicSelector[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDynamicSelector();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorDynamicSelector()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDynamicSelector & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDynamicSelector = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorDynamicSelector | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDynamicSelector, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDynamicSelector);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDynamicSelector;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorDynamicSelector

// @f4 0x140875d80  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorFallbackSelector_NextChildSelector {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFallbackSelector_NextChildSelector;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallbackSelector_NextChildSelector[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallbackSelector_NextChildSelector();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorFallbackSelector_NextChildSelector()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFallbackSelector_NextChildSelector & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFallbackSelector_NextChildSelector = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFallbackSelector_NextChildSelector | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallbackSelector_NextChildSelector, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallbackSelector_NextChildSelector);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallbackSelector_NextChildSelector;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorFallbackSelector_NextChildSelector

// @f4 0x140875de0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_GetType {

extern BSFixedString CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAOEAttack;
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAOEAttack;

void BSFixedString_ctor_char(BSFixedString* name, const char* text);
int atexit_atonexit(void (*cleanup)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAOEAttack();

BSFixedString* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_GetType()
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAOEAttack & 1))
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAOEAttack |= 1;
        BSFixedString* name = &CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAOEAttack;
        BSFixedString_ctor_char(name, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAOEAttack);
    }
    return &CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAOEAttack;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_GetType

// @f4 0x140875e40  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAdvance;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAdvance();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAdvance & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAdvance = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAdvance | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAdvance);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_GetType

// @f4 0x140875ea0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAnimate;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAnimate();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAnimate & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAnimate = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAnimate | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAnimate);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_GetType

// @f4 0x140875f00  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBackoff;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBackoff();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBackoff & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBackoff = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBackoff | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBackoff);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_GetType

// @f4 0x140875f60  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_GetType {
class BSFixedString {
public:
    BSFixedString(const char* string) throw();

    const char* data;
};

int atexit_atonexit(void (*handler)()) throw();
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargePast();

extern BSFixedString CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargePast;
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChargePast;

// Returns the shared "CombatBehaviorTreeNodeObject" fixed string, creating it and registering its exit-time destructor on first use.
BSFixedString* CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_GetType()
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChargePast & 1)) {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChargePast |= 1;
        new (&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargePast) BSFixedString("CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargePast);
    }
    return &CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargePast;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_GetType

// @f4 0x140875fc0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCircle;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCircle();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCircle & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCircle = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCircle | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCircle);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_GetType

// @f4 0x140876020  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFallback;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallback[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallback();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFallback & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFallback = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFallback | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallback, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallback);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallback;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_GetType

// @f4 0x140876080  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlipDynamicObject_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlipDynamicObject;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlipDynamicObject[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlipDynamicObject();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlipDynamicObject_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlipDynamicObject & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlipDynamicObject = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFlipDynamicObject | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlipDynamicObject, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlipDynamicObject);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFlipDynamicObject;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlipDynamicObject_GetType

// @f4 0x1408760e0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_GetType {

extern FixedString CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorForceFail;
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorForceFail;
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorForceFail();

void BSFixedString_ctor_char(FixedString* name, const char* text);
int atexit_atonexit(void (*cleanup)());

FixedString* CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_GetType()
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorForceFail & 1))
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorForceFail |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorForceFail, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorForceFail);
    }
    return &CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorForceFail;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_GetType

// @f4 0x140876140  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorIdle;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorIdle();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorIdle & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorIdle = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorIdle | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorIdle);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_GetType

// @f4 0x1408761a0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorRepeat;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRepeat();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorRepeat & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorRepeat = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorRepeat | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRepeat);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_GetType

// @f4 0x140876200  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorReposition;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReposition[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReposition();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorReposition & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorReposition = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorReposition | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReposition, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReposition);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorReposition;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_GetType

// @f4 0x140876260  game/ai/combat/CombatBehaviorTreeNode.h:91
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSequence;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSequence[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSequence();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSequence & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSequence = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSequence | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSequence, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSequence);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSequence;
}

// @f4 0x1408762c0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardFlag_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSetBlackboardFlag;
extern BSFixedString CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSetBlackboardFlag;
extern void* atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSetBlackboardFlag;
void BSFixedString_ctor_char(BSFixedString* obj, const char* name);
void atexit_atonexit(void* reg);
// Returns the singleton, constructing it on first use.
BSFixedString* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardFlag_GetType()
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSetBlackboardFlag & 1)) {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSetBlackboardFlag |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSetBlackboardFlag, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(&atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSetBlackboardFlag);
    }
    return &CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSetBlackboardFlag;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardFlag_GetType

// @f4 0x140876320  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSideswipe;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSideswipe[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSideswipe();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSideswipe & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSideswipe = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSideswipe | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSideswipe, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSideswipe);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSideswipe;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_GetType

// @f4 0x140876380  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSprintAway;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSprintAway[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSprintAway();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSprintAway & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSprintAway = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSprintAway | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSprintAway, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSprintAway);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSprintAway;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_GetType

// @f4 0x1408763e0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSurround;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSurround[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSurround();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSurround & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSurround = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorSurround | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSurround, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSurround);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorSurround;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_GetType

// @f4 0x140876440  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWithdraw;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWithdraw[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWithdraw();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWithdraw & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWithdraw = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWithdraw | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWithdraw, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWithdraw);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWithdraw;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_GetType

// @f4 0x1408764a0  game/ai/combat/CombatBehaviorTreeNode.h:272
void CombatBehaviorTreeValueNode_unsigned_int_GetClassType();

void CombatBehaviorTreeValueNode_unsigned_int_GetType(void)
{
    CombatBehaviorTreeValueNode_unsigned_int_GetClassType();
    return;
}

// @f4 0x1408764b0  game/ai/combat/CombatBehaviorTreeNode.h:272
void CombatBehaviorTreeValueNode_float_GetClassType();

void CombatBehaviorTreeValueNode_float_GetType(void)
{
    CombatBehaviorTreeValueNode_float_GetClassType();
    return;
}

// @f4 0x1408764c0  game/ai/combat/combatpathingrequestgeneric.h:71
namespace ns_CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyCharge {
void CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge();

void CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyCharge(void)
{
    CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyCharge();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyCharge

// @f4 0x1408764d0  game/ai/combat/combatpathingrequestgeneric.h:71
namespace ns_CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyWithdraw {
void CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw();

void CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyWithdraw(void)
{
    CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyWithdraw();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyWithdraw

// @f4 0x1408764e0  game/ai/combat/CombatBehaviorTreeNode.h:325
namespace ns_CombatBehaviorTreeCreateContextNodeBase_GetType {
extern int CombatBehaviorTreeCreateContextNodeBase_GetClassType_local_static_guard;
extern unsigned char CombatBehaviorTreeCreateContextNodeBase_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeCreateContextNodeBase_GetClassType_type();

void* CombatBehaviorTreeCreateContextNodeBase_GetType()
{
    if ((CombatBehaviorTreeCreateContextNodeBase_GetClassType_local_static_guard & 1) == 0)
    {
        CombatBehaviorTreeCreateContextNodeBase_GetClassType_local_static_guard = CombatBehaviorTreeCreateContextNodeBase_GetClassType_local_static_guard | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeCreateContextNodeBase_GetClassType_type, "CombatBehaviorTreeCreateContextNode");
        atexit_atonexit(atexit_CombatBehaviorTreeCreateContextNodeBase_GetClassType_type);
    }
    return CombatBehaviorTreeCreateContextNodeBase_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNodeBase_GetType

// @f4 0x140876540  game/ai/combat/CombatBehaviorTreeNode.h:283
// src: reasoned name. An object with a uint32_t field at +0x30.
struct FieldHolder_u32_30 {
    char unk00[0x30];
    uint32_t field;  // 30
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint32_t CombatBehaviorTreeValueNodeT_unsigned_int_int_GetValue(const FieldHolder_u32_30* holder)
{
    return holder->field;
}

// @f4 0x140876550  game/ai/combat/CombatBehaviorTreeNode.h:283
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_uint_CombatBehaviorExpression_CombatBehaviorMemberFunc1 {
// addr: 0x140876550
// src: reasoned name

struct ValueEntry
{
    void* unk00;
    uint32_t offset;
    uint32_t unk0C;
};

struct ValueArray
{
    uint64_t base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    union
    {
        ValueEntry* heapEntries;
        ValueEntry localEntries[1];
    };

    ValueEntry* GetEntries() // inlined accessor
    {
        return (flags & 0x80000000) ? localEntries : heapEntries;
    }
};

struct ValueHandle
{
    ValueArray* values;
    uint32_t index;
};

struct ThreadContext
{
    char pad000[0x128];
    ValueHandle handle;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

inline void* GetValuePointer(ValueArray* const& values, const uint32_t& index) // inlined accessor
{
    return (void*)(values->GetEntries()[index].offset + values->base);
}

struct TargetBaseA
{
    uint64_t unk00;
};

struct TargetBaseB
{
    uint64_t unk00;
};

struct CombatBehaviorContextChargingMovement : TargetBaseA, TargetBaseB
{
    bool Evaluate(bool flag);
};

typedef bool (CombatBehaviorContextChargingMovement::*Evaluator)(bool flag);

struct ValueNode
{
    char pad00[0x30];
    Evaluator evaluator;
    bool flag;
};

uint32_t CombatBehaviorTreeValueNodeT_GetValue_uint(const ValueNode* node)
{
    return (((CombatBehaviorContextChargingMovement*)GetValuePointer(CombatBehaviorController_pCurrentThread->handle.values, CombatBehaviorController_pCurrentThread->handle.index))->*node->evaluator)(node->flag);
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_uint_CombatBehaviorExpression_CombatBehaviorMemberFunc1

// @f4 0x1408765c0  game/ai/combat/CombatBehaviorTreeNode.h:283
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorContextChargingMovement_bool {
// addr: 0x1408765c0
// src: reasoned; PC_PDB_2019 0x1408765c0 (CombatBehaviorTreeValueNodeT::GetValue)

struct ValueEntry
{
    void* unk00;
    uint32_t offset;
    uint32_t unk0C;
};

struct ValueArray
{
    uint64_t base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    union
    {
        ValueEntry* heapEntries;
        ValueEntry localEntries[1];
    };

    ValueEntry* GetEntries() // inlined accessor
    {
        return (flags & 0x80000000) ? localEntries : heapEntries;
    }
};

struct ValueHandle
{
    ValueArray* values;
    uint32_t index;
};

struct ThreadContext
{
    char pad000[0x128];
    ValueHandle handle;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

inline void* GetValuePointer(ValueArray* const& values, const uint32_t& index) // inlined accessor
{
    return (void*)(values->GetEntries()[index].offset + values->base);
}

struct ContextBaseA
{
    uint64_t unk00;
};

struct ContextBaseB
{
    uint64_t unk00;
};


typedef bool (CombatBehaviorContextChargingMovement::*MemberFunc)() const;

struct ValueNode
{
    char pad00[0x30];
    MemberFunc func;
};

uint32_t CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorMemberFunc_CombatBehaviorContextChargingMovement(const ValueNode* node)
{
    return (((CombatBehaviorContextChargingMovement*)GetValuePointer(CombatBehaviorController_pCurrentThread->handle.values, CombatBehaviorController_pCurrentThread->handle.index))->*node->func)();
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorContextChargingMovement_bool

// @f4 0x140876620  game/ai/combat/CombatBehaviorTreeNode.h:283
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_uint_CombatBehaviorExpression_CombatBehaviorMemberFunc {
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
// src: PC_PDB_2019 0x140876620
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextChargingMovement, bool (CombatBehaviorContextCloseMovement::*)() const> > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorContextChargingMovement>()->*Value.Expression.Function)();
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_uint_CombatBehaviorExpression_CombatBehaviorMemberFunc

// @f4 0x140876680  game/ai/combat/CombatBehaviorTreeNode.h:283
class StepTarget;

// src: reasoned name. A step: what it is run on at +0x30 (a function) and the source of its argument at +0x38.
struct DeferredCall {
    char unk00[0x30];
    void (*run)(StepTarget* target);  // 30
    char source[8];                   // 38
};

StepTarget* CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(void* source);  // resolves the argument

// src: reasoned name (one instance of a template). Resolves the argument and runs the call on it.
void CombatBehaviorTreeValueNodeT_GetValue_float_CombatBehaviorFunc1(DeferredCall* call)
{
    call->run(CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(call->source));
}

// @f4 0x1408767a0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_bool {
// A BSTArray on a scrap heap, seen as its allocator and base parts.
struct ScrapArrayParts {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::reserve, one instance of the template). Makes room for count items of
// 0xc bytes through a temporary scrap-allocator functor.
void BSTArray_InitialReserve_bool(ScrapArrayParts* array, uint32_t aiReserveSize)
{
    BSTArrayBase_InitialReserve(&array->base, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&array->allocator), aiReserveSize, 0xc);
}
}   // namespace ns_BSTArray_InitialReserve_bool

// @f4 0x1408767e0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_InitialReserve_CombatNavmeshSearchNode {
// A BSTArray on a scrap heap, seen as its allocator and base parts.
struct ScrapArrayParts {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::reserve, one instance of the template). Makes room for count items of
// 0x40 bytes through a temporary scrap-allocator functor.
void BSTArray_InitialReserve_CombatNavmeshSearchNode(ScrapArrayParts* array, uint32_t aiReserveSize)
{
    BSTArrayBase_InitialReserve(&array->base, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&array->allocator), aiReserveSize, 0x40);
}
}   // namespace ns_BSTArray_InitialReserve_CombatNavmeshSearchNode

// @f4 0x140876880  bscore/BSTArray.inl:745
namespace ns_BSTArray_Insert_bool {
// addr: 0x140876880
// src: PC_PDB_2019 0x140876880
// src: reasoned layouts from the disassembly
// BSTArray<BSTTuple<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator>::Insert

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

struct AllocatorFunctor {
    void* vtbl;
    void* allocator;
};

bool BSTArrayBase_InsertUninitialized(void* base, AllocatorFunctor& allocator, void* items,
                   uint32_t capacity, uint32_t position, uint32_t itemSize);

struct InnerTuple {
    InnerTuple(const InnerTuple& rhs) : first(rhs.first), second(rhs.second)  // memberwise
    {
    }
    uint32_t first;
    bool second;
};

struct OuterTuple {
    OuterTuple(const OuterTuple& rhs) : first(rhs.first), second(rhs.second)  // memberwise
    {
    }
    float first;
    InnerTuple second;
};

struct ScrapTupleArray {
    void* heap;
    OuterTuple* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

bool BSTArray_Insert_bool(ScrapTupleArray* self, uint32_t aiIndex, const OuterTuple& aValue) {
    AllocatorFunctor functor;
    functor.vtbl = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = self;
    OuterTuple* p = self->data;
    bool result = BSTArrayBase_InsertUninitialized(&self->size, functor, p, self->capacity, aiIndex, sizeof(OuterTuple));
    if (result) {
        p = &self->data[aiIndex];
        new (p) OuterTuple(aValue);
    }
    return result;
}
}   // namespace ns_BSTArray_Insert_bool

// @f4 0x140876910  bscore/BSTArray.inl:763
namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Insert {
struct BSFastNavmeshEdgeHandle {
    uint64_t pNavMesh;
    uint16_t usTriangle;
    uint8_t unk0a;
    uint8_t unk0b;
    uint32_t unk0c;
    uint32_t iEdgeIndex;
    uint32_t unk14;
};

struct ScrapEntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ScrapEntryAllocatorFunctor;

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* items,
                   uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Insert(ScrapEntryArray* array, uint32_t aiIndex, const BSFastNavmeshEdgeHandle* amValue)
{
    ScrapEntryAllocatorFunctor allocator(&array->allocator);
    bool added = BSTArrayBase_InsertUninitialized(&array->base, allocator, array->allocator.data, array->allocator.capacity, aiIndex, sizeof(BSFastNavmeshEdgeHandle));
    if (added)
    {
        BSFastNavmeshEdgeHandle* slot = (BSFastNavmeshEdgeHandle*)array->allocator.data + aiIndex;
        if (slot)
        {
            slot->pNavMesh = amValue->pNavMesh;
            slot->usTriangle = amValue->usTriangle;
            slot->iEdgeIndex = amValue->iEdgeIndex;
        }
    }
    return added;
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Insert

// @f4 0x1408769a0  bscore/BSTArray.inl:763
namespace ns_BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Insert {
struct Object;
struct CombatNavmeshSearchNode;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct CombatNavmeshSearchNode
{
    BSNavmesh* pNavMesh; // +0x0
    unsigned short usTriangle; // +0x8
    uint8_t pada[0x6];
    int Location_x; // +0x10
    int Location_y; // +0x14
    int Location_z; // +0x18
    uint8_t pad1c[0x4];
    int fDistance; // +0x20
    unsigned short usUserData; // +0x24
    unsigned char ucGoalIndex; // +0x26
    unsigned char Flags_Flags; // +0x27
};

struct Object3
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
    uint8_t pada[0x6];
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    uint8_t pad1c[0x4];
    int m20; // +0x20
    unsigned short m24; // +0x24
    unsigned char m26; // +0x26
    unsigned char m27; // +0x27
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
unsigned char BSTArrayBase_InsertUninitialized(void*, void*, void*, int, int, int);

int BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Insert(Object* apArg1, int aiIndex, CombatNavmeshSearchNode* amValue)
{
    StackObj30 tmp;
    int value = apArg1->m8;
    void* value2 = apArg1->m0;
    tmp.m8 = apArg1;
    tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    unsigned char result = BSTArrayBase_InsertUninitialized(&apArg1->m10, &tmp, value2, value, aiIndex, 0x28);
    if (result != 0 && ((uint8_t*)apArg1->m0 + (((unsigned __int64)(unsigned int)aiIndex) * 5) * 8) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (((unsigned __int64)(unsigned int)aiIndex) * 5) * 8);
        sub->m0 = amValue->pNavMesh;
        sub->m8 = amValue->usTriangle;
        sub->m10 = amValue->Location_x;
        sub->m14 = amValue->Location_y;
        sub->m18 = amValue->Location_z;
        sub->m20 = amValue->fDistance;
        sub->m24 = amValue->usUserData;
        sub->m26 = amValue->ucGoalIndex;
        sub->m27 = amValue->Flags_Flags;
    }
    return result;
}
}   // namespace ns_BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Insert

// @f4 0x140876a60  bscore/BSTArray.inl:1024
namespace ns_BSTArray_InsertUninitialized_float_bool {
// A BSTArray on the scrap heap (allocator first, then the count).
struct ScrapArrayForResize : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);  // sets the item count, growing the block

// src: reasoned name (BSScrapArray<T>::resize, one instance of the template). Sets the count to the given number of
// 0xc-byte items, passing the current block and capacity with a scrap-allocator functor.
void BSTArray_InsertUninitialized_float_bool(ScrapArrayForResize* array, uint32_t aiIndex)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InsertUninitialized(&(*array), allocator, data, capacity, aiIndex, 0xc);
}
}   // namespace ns_BSTArray_InsertUninitialized_float_bool

// @f4 0x140876aa0  bscore/BSTArray.inl:1024
namespace ns_BSTArray_InsertUninitialized_BSFastNavmeshEdgeHandle {
// A BSTArray on the engine heap (allocator first, then the count).
struct HeapArrayForResize : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);  // sets the item count, growing the block

// src: reasoned name (BSTArray<T>::resize, one instance of the template). Sets the count to the given number of
// 0x18-byte items, passing the current block and capacity with a heap-allocator functor.
void BSTArray_InsertUninitialized_BSFastNavmeshEdgeHandle(HeapArrayForResize* array, uint32_t aiIndex)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    BSTArrayBase_InsertUninitialized(&(*array), allocator, data, capacity, aiIndex, 0x18);
}
}   // namespace ns_BSTArray_InsertUninitialized_BSFastNavmeshEdgeHandle

// @f4 0x140876ae0  bscore/BSTArray.inl:1024
namespace ns_BSTArray_InsertUninitialized_CombatNavmeshSearchNode {
// A BSTArray on the engine heap (allocator first, then the count).
struct HeapArrayForResize : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);  // sets the item count, growing the block

// src: reasoned name (BSTArray<T>::resize, one instance of the template). Sets the count to the given number of
// 0x28-byte items, passing the current block and capacity with a heap-allocator functor.
void BSTArray_InsertUninitialized_CombatNavmeshSearchNode(HeapArrayForResize* array, uint32_t aiIndex)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    BSTArrayBase_InsertUninitialized(&(*array), allocator, data, capacity, aiIndex, 0x28);
}
}   // namespace ns_BSTArray_InsertUninitialized_CombatNavmeshSearchNode

// @f4 0x140876b20  game/ai/combat/CombatBehaviorChargingMovement.cpp:1154
namespace ns_CombatPathingGoalPolicyCharge_IsGoal {
// src: PC_PDB_2019 0x140876b20
// Game/AI/Combat/CombatBehaviorChargingMovement.cpp
// Charge policy goal test: ask the LOS map, or the base policy, whether the
// search node is the goal, then record the goal's charge state.

class CombatPathingGoalPolicy
{
public:
    enum RESULT
    {
        RESULT_NONE = 0,
        RESULT_DONE = 1
    };
};


// Object reached through the policy's first pointer member.
class CombatPathingGoal
{
public:
    unsigned long long unk00;    // +0x00
    unsigned long long unk08;    // +0x08
    unsigned long long unk10;    // +0x10
    unsigned long long unk18;    // +0x18
    unsigned long long unk20;    // +0x20
    unsigned long long unk28;    // +0x28
    unsigned long long unk30;    // +0x30
    unsigned long long unk38;    // +0x38
    unsigned long long unk40;    // +0x40
    unsigned int uiFlags;        // +0x48
};

class CombatNavmeshSearch
{
public:
    unsigned long long unk00;    // +0x00
    unsigned long long unk08;    // +0x08
    unsigned long long unk10;    // +0x10
    unsigned long long unk18;    // +0x18
    unsigned long long unk20;    // +0x20
    unsigned long long unk28;    // +0x28
    unsigned long long unk30;    // +0x30
    unsigned long long unk38;    // +0x38
    unsigned long long unk40;    // +0x40
    unsigned long long unk48;    // +0x48
    unsigned long long unk50;    // +0x50
    unsigned long long unk58;    // +0x58
    unsigned long long unk60;    // +0x60
    unsigned long long unk68;    // +0x68
    unsigned long long unk70;    // +0x70
    unsigned long long unk78;    // +0x78
    unsigned long long unk80;    // +0x80
    unsigned long long unk88;    // +0x88
    unsigned long long unk90;    // +0x90
    unsigned long long unk98;    // +0x98
    unsigned long long unkA0;    // +0xA0
    unsigned long long unkA8;    // +0xA8
    unsigned long long unkB0;    // +0xB0
    unsigned long long unkB8;    // +0xB8
    unsigned long long unkC0;    // +0xC0
    unsigned long long unkC8;    // +0xC8
    unsigned long long unkD0;    // +0xD0
    unsigned long long unkD8;    // +0xD8
    unsigned long long unkE0;    // +0xE0
    unsigned long long unkE8;    // +0xE8
    unsigned long long unkF0;    // +0xF0
    unsigned long long unkF8;    // +0xF8
    unsigned long long unk100;   // +0x100
    unsigned long long unk108;   // +0x108
    unsigned long long unk110;   // +0x110
    CombatPathingGoal* pLastSearchedNode;   // +0x118
};


class CombatChargingSearchData
{
public:
    unsigned long long unk00;    // +0x00
    unsigned long long unk08;    // +0x08
    unsigned long long unk10;    // +0x10
    unsigned long long unk18;    // +0x18
    unsigned long long unk20;    // +0x20
    unsigned long long unk28;    // +0x28
    unsigned long long unk30;    // +0x30
    unsigned long long unk38;    // +0x38
    unsigned long long unk40;    // +0x40
    unsigned long long unk48;    // +0x48
    unsigned long long unk50;    // +0x50
    unsigned int uiChargeState;  // +0x58
};

class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicy
{
public:
    bool IsGoal(CombatNavmeshSearchNode const& arNode);

    CombatNavmeshSearch* spSearch;        // +0x00
    unsigned long long unk08;             // +0x08
    unsigned long long unk10;             // +0x10
    unsigned long long unk18;             // +0x18
    unsigned long long unk20;             // +0x20
    CombatTargetLocationSearch* spLOSMap;        // +0x28
};

class CombatPathingGoalPolicyCharge : public CombatPathingGoalPolicyFindTargetLocation
{
public:
    RESULT IsGoal(CombatNavmeshSearchNode const& arNode);

    CombatChargingSearchData* spSearchData;  // +0x30
};

CombatPathingGoalPolicy::RESULT CombatPathingGoalPolicyCharge::IsGoal(
    CombatNavmeshSearchNode const& arNode)
{
    RESULT eResult = RESULT_NONE;
    if (spLOSMap)
    {
        if (spLOSMap->eState == 3)
        {
            eResult = RESULT_DONE;
        }
    }
    else
    {
        eResult = CombatPathingGoalPolicyFindTargetLocation::IsGoal(arNode)
                      ? RESULT_DONE
                      : RESULT_NONE;
    }

    if (eResult == RESULT_DONE)
    {
        spSearchData->uiChargeState = spSearch->pLastSearchedNode->uiFlags & 0xF;
    }
    return eResult;
}
}   // namespace ns_CombatPathingGoalPolicyCharge_IsGoal

// @f4 0x140876c10  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// Stand-in types: only the members this function touches.
struct BSFastNavmeshEdgeHandle;

class CombatNavmeshSearchNode
{
public:
    char pad0[0x40];
    unsigned int uiFlags;   // 40
};

template <class NODE, class EDGE>
class AStarNode
{
public:
    float fCost;
    float fHeuristic;
    NODE NodeData;
};

template <class NODE, class EDGE>
class AStarQueue
{
public:
    void AddNode(AStarNode<NODE, EDGE>* apNode);
};

template <class NODE, class EDGE, int N>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    void BuildPathStart();

    char pad8[0x60];
    AStarQueue<NODE, EDGE> OpenQueue;            // 68
    char pad69[0xaf];
    AStarNode<NODE, EDGE>* pCurrentNode;         // 118
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
protected:
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddWaypoint(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);

public:
    char pad120[0xa0];
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pGoalNode;   // 1C0
    char pad1c8[0x8];
};

class CombatPathingGoalPolicy
{
public:
    enum RESULT
    {
        RESULT_NONE,
        RESULT_GOAL,
        RESULT_PARTIAL_GOAL,
        RESULT_UPDATE_HEURISTIC,
        RESULT_CONTINUE,
        RESULT_WAYPOINT
    };
};

class CombatPathingGoalPolicyFindTargetLocation
{
public:
    bool IsGoal(const CombatNavmeshSearchNode& arNode);

    CombatNavmeshSearch* pSearch;   // 00
    char pad8[0x20];
};

class CombatTargetLocationSearch
{
public:
    char pad0[0x68];
    int eState;   // 68
};

class CombatFlankingSearchData
{
public:
    char pad0[0x58];
    unsigned int uiDirection;   // 58
};

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation
{
public:
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode& arNode)
    {
        CombatPathingGoalPolicy::RESULT eResult = CombatPathingGoalPolicy::RESULT_NONE;
        if (pFlankTarget)
        {
            if (pFlankTarget->eState == 3)
                eResult = CombatPathingGoalPolicy::RESULT_GOAL;
        }
        else
        {
            eResult = CombatPathingGoalPolicyFindTargetLocation::IsGoal(arNode) ? CombatPathingGoalPolicy::RESULT_GOAL : CombatPathingGoalPolicy::RESULT_NONE;
        }
        if (eResult == CombatPathingGoalPolicy::RESULT_GOAL)
            pFlankData->uiDirection = pSearch->pCurrentNode->NodeData.uiFlags & 0xf;
        return eResult;
    }

    CombatTargetLocationSearch* pFlankTarget;   // 28
    CombatFlankingSearchData* pFlankData;       // 30
};

class CombatPathingSearchPolicyFlank
{
};

template <class GOAL, class SEARCH>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL, public SEARCH
{
protected:
    virtual bool IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);
};

// src: PC_PDB_2019 (CombatNavmeshSearchT<GOAL,SEARCH>::IsGoalNode, virtual slot 2; twin of 0x1411b3ee0)
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode)
{
    CombatPathingGoalPolicy::RESULT eResult = IsGoal(apNode->NodeData);
    if (eResult == CombatPathingGoalPolicy::RESULT_WAYPOINT)
    {
        AddWaypoint(apNode);
        BuildPathStart();
    }
    else if (eResult == CombatPathingGoalPolicy::RESULT_PARTIAL_GOAL)
    {
        pGoalNode = apNode;
    }
    return eResult == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyTunnel

// @f4 0x140876cd0  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// Stand-in types: only the members this function touches.
struct BSFastNavmeshEdgeHandle;

class CombatNavmeshSearchNode
{
public:
    char pad0[0x40];
    unsigned int uiFlags;   // 40
};

template <class NODE, class EDGE>
class AStarNode
{
public:
    float fCost;
    float fHeuristic;
    NODE NodeData;
};

template <class NODE, class EDGE>
class AStarQueue
{
public:
    void AddNode(AStarNode<NODE, EDGE>* apNode);
};

template <class NODE, class EDGE, int N>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    void BuildPathStart();

    char pad8[0x60];
    AStarQueue<NODE, EDGE> OpenQueue;            // 68
    char pad69[0xaf];
    AStarNode<NODE, EDGE>* pCurrentNode;         // 118
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
protected:
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddWaypoint(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);

public:
    char pad120[0xa0];
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pGoalNode;   // 1C0
    char pad1c8[0x8];
};

class CombatPathingGoalPolicy
{
public:
    enum RESULT
    {
        RESULT_NONE,
        RESULT_GOAL,
        RESULT_PARTIAL_GOAL,
        RESULT_UPDATE_HEURISTIC,
        RESULT_CONTINUE,
        RESULT_WAYPOINT
    };
};

class CombatPathingGoalPolicyFindTargetLocation
{
public:
    bool IsGoal(const CombatNavmeshSearchNode& arNode);

    CombatNavmeshSearch* pSearch;   // 00
    char pad8[0x20];
};

class CombatTargetLocationSearch
{
public:
    char pad0[0x68];
    int eState;   // 68
};

class CombatFlankingSearchData
{
public:
    char pad0[0x58];
    unsigned int uiDirection;   // 58
};

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation
{
public:
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode& arNode)
    {
        CombatPathingGoalPolicy::RESULT eResult = CombatPathingGoalPolicy::RESULT_NONE;
        if (pFlankTarget)
        {
            if (pFlankTarget->eState == 3)
                eResult = CombatPathingGoalPolicy::RESULT_GOAL;
        }
        else
        {
            eResult = CombatPathingGoalPolicyFindTargetLocation::IsGoal(arNode) ? CombatPathingGoalPolicy::RESULT_GOAL : CombatPathingGoalPolicy::RESULT_NONE;
        }
        if (eResult == CombatPathingGoalPolicy::RESULT_GOAL)
            pFlankData->uiDirection = pSearch->pCurrentNode->NodeData.uiFlags & 0xf;
        return eResult;
    }

    CombatTargetLocationSearch* pFlankTarget;   // 28
    CombatFlankingSearchData* pFlankData;       // 30
};

class CombatPathingSearchPolicyFlank
{
};

template <class GOAL, class SEARCH>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL, public SEARCH
{
protected:
    virtual bool IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);
};

// src: PC_PDB_2019 (CombatNavmeshSearchT<GOAL,SEARCH>::IsGoalNode, virtual slot 2; twin of 0x1411b3ee0)
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode)
{
    CombatPathingGoalPolicy::RESULT eResult = IsGoal(apNode->NodeData);
    if (eResult == CombatPathingGoalPolicy::RESULT_WAYPOINT)
    {
        AddWaypoint(apNode);
        BuildPathStart();
    }
    else if (eResult == CombatPathingGoalPolicy::RESULT_PARTIAL_GOAL)
    {
        pGoalNode = apNode;
    }
    return eResult == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyCharge_CombatPathingSearchPolicyCharge

// @f4 0x140876d90  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel {

struct SearchNode
{
    uint64_t unk00;
    CombatNavmeshSearchNode unk08;
};

struct SearchState
{
    uint8_t unk00[8];
};

struct NavSearch
{
    uint8_t pad[0x1c0];
    SearchNode* unk1C0;
    uint8_t pad2[8];
    SearchState unk1D0;
};

uint8_t CombatPathingGoalPolicyWithdraw_IsGoal(SearchState* state, CombatNavmeshSearchNode* payload);
void CombatNavmeshSearch_AddWaypoint(NavSearch* self, SearchNode* node);
void AStarSearch_BuildPathStart_CombatNavmeshSearchNode(NavSearch* self);

bool CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel(NavSearch* self, SearchNode* apNode)
{
    uint32_t result = CombatPathingGoalPolicyWithdraw_IsGoal(&self->unk1D0, &apNode->unk08);
    if (result == 5) {
        CombatNavmeshSearch_AddWaypoint(self, apNode);
        AStarSearch_BuildPathStart_CombatNavmeshSearchNode(self);
    } else if (result == 2) {
        self->unk1C0 = apNode;
    }
    return result == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyTunnel

// @f4 0x140876e00  game/ai/combat/CombatPathBuilder.inl:465
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw {
// src: RTTI
struct CombatNavmeshSearchT {
    char pad[0x1c0];
    void* field_1c0;
    char pad3[8];
    char field_1d0;
};

// src: reasoned from owner class and call site
struct PathRequest {
    char pad[8];
    char field_8;
};

unsigned char CombatPathingGoalPolicyWithdraw_IsGoal(void* a, void* b);
void CombatNavmeshSearch_AddWaypoint(void* a, void* b);
void AStarSearch_BuildPathStart_CombatNavmeshSearchNode(void* a);

bool CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw(CombatNavmeshSearchT* self, PathRequest* apNode)
{
    int status = CombatPathingGoalPolicyWithdraw_IsGoal(&self->field_1d0, &apNode->field_8);
    if (status == 5) {
        CombatNavmeshSearch_AddWaypoint(self, apNode);
        AStarSearch_BuildPathStart_CombatNavmeshSearchNode(self);
    } else if (status == 2) {
        self->field_1c0 = apNode;
    }
    return status == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatPathingGoalPolicyWithdraw_CombatPathingSearchPolicyWithdraw

// @f4 0x140876e70  bscore/BSSpinLock.h:156
namespace ns_BSSpinLock_IsLockedByUs {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// src: reasoned name. Whether the recorded thread id is the calling thread's.
bool BSSpinLock_IsLockedByUs(const uint32_t* threadId)
{
    return *threadId == GetCurrentThreadId();
}
}   // namespace ns_BSSpinLock_IsLockedByUs

// @f4 0x140876ea0  game/ai/combat/CombatState.h:164
float CombatState_GetUnreachableTargetDistance(void* object);  // a measure of the object

// src: reasoned name (one instance of a test template). Whether the measure is above zero.
bool CombatState_IsTargetUnreachable(void* object)
{
    return CombatState_GetUnreachableTargetDistance(object) > 0.0f;
}

// @f4 0x140876ed0  game/ai/combat/CombatBehaviorFlowControl.inl:314
namespace ns_CombatBehaviorDynamicSelector_ConditionalChildSelector_LoadGame {
struct Object;
struct Type;

struct Member10_Object
{
	char data[0x4];
};

struct Member14_Object
{
	char data[0x4];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	Member10_Object k10;
	Member14_Object k14;
	Member18_Object k18;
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
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void AITimer_LoadGame(void*, unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 CombatBehaviorThread_ctor(unsigned __int64, unsigned __int64, Type*);
void CombatBehaviorThread_Descend_CombatBehaviorTreeNode(unsigned __int64, unsigned __int64);
void CombatBehaviorThread_Load(unsigned __int64, unsigned __int64);

void CombatBehaviorDynamicSelector_ConditionalChildSelector_LoadGame(Object* apThis, unsigned __int64 apLoadGameBuffer)
{
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->k10, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &apThis->k14, 4, 4);
	AITimer_LoadGame(&apThis->k18, apLoadGameBuffer);
	Type* v0 = CombatBehaviorController_pCurrentThread;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r4 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x198, 0, false);
	unsigned __int64 v1;
	v1 = r4;
	if (r4)
	{
	unsigned __int64 r5 = CombatBehaviorThread_ctor(r4, v0->u158, v0);
	v1 = r5;
	}
	apThis->u8 = v1;
	CombatBehaviorThread_Descend_CombatBehaviorTreeNode(v1, v0->u138);
	CombatBehaviorThread_Load(apLoadGameBuffer, apThis->u8);
}
}   // namespace ns_CombatBehaviorDynamicSelector_ConditionalChildSelector_LoadGame

// @f4 0x140877090  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorChildSelector_RandomChanceChildSelector {
extern "C" void CombatBehaviorStack_CheckBuffer(void* buffer, uint32_t capacity);
extern "C" void RandomChanceChildSelector_LoadGame(void* source, void* out);

// A block buffer with a bump allocator and a block-relative pointer.  src: reasoned name
struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;        // 0x000
    uint32_t Stack_uiBufferSize;    // 0x008
    uint32_t Stack_uiSize;      // 0x00c
    uint8_t m_auGap10[0x110];
    uint32_t uiStackPosition;    // 0x120
};

// src: reasoned name — reserves the block header and copies the relative record.
void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorChildSelector_RandomChanceChildSelector(void* unused, CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    uint32_t offset = apThread->Stack_uiSize + 8;
    CombatBehaviorStack_CheckBuffer(apThread, offset);

    uint32_t previous = apThread->Stack_uiSize;
    apThread->Stack_uiSize = offset;

    uint8_t* record = apThread->Stack_pBuffer + previous;
    if (record)
        *(uint32_t*)(record + 4) = 0;

    RandomChanceChildSelector_LoadGame(apThread->Stack_pBuffer + apThread->uiStackPosition + 4, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorChildSelector_RandomChanceChildSelector

// @f4 0x140877180  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFallbackSelector_NextChildSelector {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void BGSLoadGameBuffer_LoadDataEndian(void* object, void* pointer, uint32_t count, uint32_t size);

struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
};

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint8_t unknown008[4];
    uint32_t Stack_uiSize;
    uint8_t unknown010[0x110];
    uint32_t uiStackPosition;
};

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFallbackSelector_NextChildSelector(void* context, CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    uint32_t nextOffset = apThread->Stack_uiSize + 8;
    CombatBehaviorStack_CheckBuffer(apThread, nextOffset);
    uint32_t currentOffset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = nextOffset;
    Element* element = (Element*)(apThread->Stack_pBuffer + currentOffset);
    if (element != nullptr)
    {
        element->unknown004 = 0xffffffff;
    }
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, apThread->Stack_pBuffer + apThread->uiStackPosition + 4, 4, 4);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFallbackSelector_NextChildSelector

// @f4 0x1408771f0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_LoadGame {
// Scratch record appended into the behavior-tree arena; 0x18 bytes per node.
struct AoeNodeState {
    uint64_t unk00;
    uint64_t unk08;
    float unk10;
    float unk14;
};

// Arena owner: byte arena at +0x00, write cursor at +0x0c, tail offset at +0x120.
struct CombatBehaviorThread {
    char* Stack_pBuffer;   // 0x00
    int Stack_uiBufferSize;     // 0x08
    uint32_t Stack_uiSize;    // 0x0c
    int unk010;    // 0x010
    int unk014;    // 0x014
    int unk018;    // 0x018
    int unk01c;    // 0x01c
    int unk020;    // 0x020
    int unk024;    // 0x024
    int unk028;    // 0x028
    int unk02c;    // 0x02c
    int unk030;    // 0x030
    int unk034;    // 0x034
    int unk038;    // 0x038
    int unk03c;    // 0x03c
    int unk040;    // 0x040
    int unk044;    // 0x044
    int unk048;    // 0x048
    int unk04c;    // 0x04c
    int unk050;    // 0x050
    int unk054;    // 0x054
    int unk058;    // 0x058
    int unk05c;    // 0x05c
    int unk060;    // 0x060
    int unk064;    // 0x064
    int unk068;    // 0x068
    int unk06c;    // 0x06c
    int unk070;    // 0x070
    int unk074;    // 0x074
    int unk078;    // 0x078
    int unk07c;    // 0x07c
    int unk080;    // 0x080
    int unk084;    // 0x084
    int unk088;    // 0x088
    int unk08c;    // 0x08c
    int unk090;    // 0x090
    int unk094;    // 0x094
    int unk098;    // 0x098
    int unk09c;    // 0x09c
    int unk0a0;    // 0x0a0
    int unk0a4;    // 0x0a4
    int unk0a8;    // 0x0a8
    int unk0ac;    // 0x0ac
    int unk0b0;    // 0x0b0
    int unk0b4;    // 0x0b4
    int unk0b8;    // 0x0b8
    int unk0bc;    // 0x0bc
    int unk0c0;    // 0x0c0
    int unk0c4;    // 0x0c4
    int unk0c8;    // 0x0c8
    int unk0cc;    // 0x0cc
    int unk0d0;    // 0x0d0
    int unk0d4;    // 0x0d4
    int unk0d8;    // 0x0d8
    int unk0dc;    // 0x0dc
    int unk0e0;    // 0x0e0
    int unk0e4;    // 0x0e4
    int unk0e8;    // 0x0e8
    int unk0ec;    // 0x0ec
    int unk0f0;    // 0x0f0
    int unk0f4;    // 0x0f4
    int unk0f8;    // 0x0f8
    int unk0fc;    // 0x0fc
    int unk100;    // 0x100
    int unk104;    // 0x104
    int unk108;    // 0x108
    int unk10c;    // 0x10c
    int unk110;    // 0x110
    int unk114;    // 0x114
    int StackFrameArray_iSize;    // 0x118
    int unk11c;    // 0x11c
    uint32_t uiStackPosition;    // 0x120
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread* arena, uint32_t count);
void CombatBehaviorAOEAttack_LoadGame(char* node, void* context);

// CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_LoadGame: virtual slot 7, node base of CombatBehaviorAOEAttack.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_LoadGame(void* self, CombatBehaviorThread* apThread, void* apLoadGameBuffer) {
    uint32_t index = apThread->Stack_uiSize;
    uint32_t next = index + 0x18;
    CombatBehaviorStack_CheckBuffer(apThread, next);
    uint32_t old = apThread->Stack_uiSize;
    apThread->Stack_uiSize = next;
    AoeNodeState* state = (AoeNodeState*)(apThread->Stack_pBuffer + old);
    if (state) {
        state->unk00 = 0;
        state->unk08 = 0;
        state->unk10 = -3.402823466e38f;
        state->unk14 = -3.402823466e38f;
    }
    CombatBehaviorAOEAttack_LoadGame(apThread->Stack_pBuffer + apThread->uiStackPosition, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_LoadGame

// @f4 0x140877260  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_LoadGame {
struct CombatBehaviorThread {
    unsigned char* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
    unsigned char behaviorOffsets[0x110];
    uint32_t uiStackPosition;
};

struct AdvanceState {
    uint64_t target;
    uint64_t path;
    uint64_t startTime;
    uint64_t flags;

    AdvanceState() : target(0), path(0), startTime(0), flags(0) {}
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread*, uint32_t);
void CombatBehaviorAdvance_LoadGame(unsigned char*, void*);

struct CombatBehaviorAdvanceNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_LoadGame(CombatBehaviorThread* buffer, void* context);
};

void CombatBehaviorAdvanceNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_LoadGame(CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    const uint32_t newSize = apThread->Stack_uiSize + sizeof(AdvanceState);
    CombatBehaviorStack_CheckBuffer(apThread, newSize);
    const uint32_t offset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = newSize;
    new (apThread->Stack_pBuffer + offset) AdvanceState();
    CombatBehaviorAdvance_LoadGame(apThread->Stack_pBuffer + apThread->uiStackPosition, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_LoadGame

// @f4 0x1408772d0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_LoadGame {
extern void CombatBehaviorAnimate_LoadGame(uint64_t, uint64_t);
extern void CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_LoadGame(uint64_t self,int64_t *apThread,uint64_t apLoadGameBuffer)
{
  uint32_t stack_uiSize;
  uint64_t *value2;
  int value3;

  value3 = *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize + 0x28;
  CombatBehaviorStack_CheckBuffer((uint64_t)(apThread), (uint32_t)(value3));
  stack_uiSize = ((fields::CombatBehaviorThread *)apThread)->Stack_uiSize;
  *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize = value3;
  value2 = (uint64_t *)((uint64_t)stack_uiSize + *apThread);
  if (value2 != (uint64_t *)0x0) {
    *(uint32_t *)(value2 + 2) = 0xff7fffff;
    *(uint32_t *)((int64_t)value2 + 0x14) = 0xff7fffff;
    *value2 = 0;
    value2[1] = 0;
    value2[3] = 0x19;
    *(uint8_t *)(value2 + 4) = 1;
  }
  CombatBehaviorAnimate_LoadGame((uint64_t)((uint64_t)*(uint32_t *)(apThread + 0x24) + *apThread), (uint64_t)(apLoadGameBuffer));
  return;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_LoadGame

// @f4 0x140877350  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_LoadGame {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorBackoff_LoadGame(void* pointer, void* context);

struct Element
{
    uint64_t unknown000;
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

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_LoadGame(void* context, CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    uint32_t nextOffset = apThread->Stack_uiSize + 0x10;
    CombatBehaviorStack_CheckBuffer(apThread, nextOffset);
    uint32_t currentOffset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = nextOffset;
    Element* element = (Element*)(apThread->Stack_pBuffer + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0;
        element->unknown008 = 0xff7fffff;
        element->unknown00c = 0xff7fffff;
    }
    CombatBehaviorBackoff_LoadGame(apThread->Stack_pBuffer + apThread->uiStackPosition, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_LoadGame

// @f4 0x140877430  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_LoadGame {
struct ReferenceObject;
struct SourceController;

struct CombatBehaviorCircle
{
    ReferenceObject* object;
    float minimum;
    float maximum;

    CombatBehaviorCircle() : object(0), minimum(-FLT_MAX), maximum(-FLT_MAX) {}
};

struct CombatBehaviorThread
{
    static const size_t ControllerOffsetField = 0x120;

    char* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;

    CombatBehaviorCircle* GetControllerState()
    {
        const char* storage = reinterpret_cast<const char*>(this);
        const uint32_t offset = *reinterpret_cast<const uint32_t*>(storage + ControllerOffsetField);
        return reinterpret_cast<CombatBehaviorCircle*>(Stack_pBuffer + offset);
    }
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread* buffer, uint32_t requiredCapacity);
void CombatBehaviorCircle_LoadGame(CombatBehaviorCircle* state, const SourceController* source);

struct ControllerFactory
{
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_LoadGame(CombatBehaviorThread* buffer, const SourceController* source);
};

void ControllerFactory::CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_LoadGame(CombatBehaviorThread* apThread, const SourceController* apLoadGameBuffer)
{
    const uint32_t newSize = apThread->Stack_uiSize + sizeof(CombatBehaviorCircle);
    CombatBehaviorStack_CheckBuffer(apThread, newSize);
    const uint32_t offset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = newSize;
    new (apThread->Stack_pBuffer + offset) CombatBehaviorCircle;
    return CombatBehaviorCircle_LoadGame(apThread->GetControllerState(), apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_LoadGame

// @f4 0x1408774a0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_LoadGame {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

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

// src: RTTI (class key)

// class key unknown (no RTTI)
class CombatBehaviorFallback {
public:
    // src: reasoned (the values the game stores, in its order)
    CombatBehaviorFallback()
    {
        value08 = -3.402823466e+38f;
        value0C = -3.402823466e+38f;
        value00 = 0;
        value10 = -3.402823466e+38f;
        value14 = -3.402823466e+38f;
    }

    uint64_t value00;
    float value08;
    float value0C;
    float value10;
    float value14;

    // CombatBehaviorFallback::LoadGame  // src: modding community (Buffout 4 PDB)
    void LoadGame(BGSLoadFormBuffer* buffer);
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer);
};

// Pushes a new CombatBehaviorFallback and loads its state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallback>::LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer)
{
    apThread->stack.Allocate<CombatBehaviorFallback>();
    apThread->GetObject<CombatBehaviorFallback>()->LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_LoadGame

// @f4 0x1408775a0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_LoadGame {
struct CombatAction;

struct ActionBuffer
{
    char* data;
    uint32_t capacity;
    uint32_t usedSize;
};

void CombatBehaviorStack_CheckBuffer(ActionBuffer* buffer, uint32_t size);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_LoadGame(CombatAction*, ActionBuffer* apThread)
{
    const uint32_t newSize = apThread->usedSize + sizeof(uint32_t);
    CombatBehaviorStack_CheckBuffer(apThread, newSize);
    apThread->usedSize = newSize;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_LoadGame

// @f4 0x1408775d0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_LoadGame {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorIdle_ctor(void* element, float value);
void CombatBehaviorIdle_LoadGame(void* pointer, void* source);

extern float real_3e800000;

struct Element
{
    float unknown000;
};

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint8_t unknown008[4];
    uint32_t Stack_uiSize;
    uint8_t unknown010[0x110];
    uint32_t uiStackPosition;
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_LoadGame(void* context, CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    uint32_t nextOffset = apThread->Stack_uiSize + 8;
    CombatBehaviorStack_CheckBuffer(apThread, nextOffset);
    uint32_t currentOffset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = nextOffset;
    Element* element = (Element*)(apThread->Stack_pBuffer + currentOffset);
    if (element != nullptr)
    {
        CombatBehaviorIdle_ctor(element, real_3e800000);
    }
    CombatBehaviorIdle_LoadGame(apThread->Stack_pBuffer + apThread->uiStackPosition, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_LoadGame

// @f4 0x140877630  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_LoadGame {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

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

// src: RTTI (class key)

// class key unknown (no RTTI)
class CombatBehaviorRepeat {
public:
    // src: reasoned (the values the game stores, in its order)
    CombatBehaviorRepeat()
    {
        value00 = 3;
        value04 = 0x3A83126F;
        value08 = -3.402823466e+38f;
        value0C = -3.402823466e+38f;
    }

    uint32_t value00;
    uint32_t value04;
    float value08;
    float value0C;

    // CombatBehaviorRepeat::LoadGame  // src: modding community (Buffout 4 PDB)
    void LoadGame(BGSLoadFormBuffer* buffer);
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer);
};

// Pushes a new CombatBehaviorRepeat and loads its state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorRepeat>::LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer)
{
    apThread->stack.Allocate<CombatBehaviorRepeat>();
    apThread->GetObject<CombatBehaviorRepeat>()->LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_LoadGame

// @f4 0x1408776a0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_LoadGame {


struct CombatBehaviorAdvance;

// src: PDB 1.10.155 - CombatBehaviorStack::CheckBuffer
void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* apStack, unsigned int auiSize);
// src: PDB 1.10.155 - CombatBehaviorAdvance::LoadGame
void CombatBehaviorAdvance_LoadGame(CombatBehaviorAdvance* apAdvance, BGSLoadFormBuffer* apBuffer);

// LoadGame, CombatBehaviorTreeNodeObjectBase<CombatBehaviorReposition>  // src: PDB 1.10.155
struct CombatBehaviorTreeNodeObjectBase
{
    void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer);
};

void CombatBehaviorTreeNodeObjectBase::LoadGame(
    CombatBehaviorThread* apThread,
    BGSLoadFormBuffer* apLoadGameBuffer)
{
    unsigned int newSize = apThread->Stack.uiSize + 32;
    CombatBehaviorStack_CheckBuffer(&apThread->Stack, newSize);

    unsigned int oldSize = apThread->Stack.uiSize;
    apThread->Stack.uiSize = newSize;

    unsigned char* slot = &apThread->Stack.pBuffer[oldSize];
    if (slot != nullptr)
    {
        memset(slot, 0, 32);
    }

    CombatBehaviorAdvance_LoadGame(
        (CombatBehaviorAdvance*)&apThread->Stack.pBuffer[apThread->uiStackPosition],
        apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_LoadGame

// @f4 0x140877710  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_LoadGame {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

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

// src: RTTI (class key)

// class key unknown (no RTTI)
class CombatBehaviorSequence {
public:
    // src: reasoned (the values the game stores, in its order)
    CombatBehaviorSequence()
    {
        value00 = 0;
    }

    uint32_t value00;

    // CombatBehaviorSequence::LoadGame  // src: modding community (Buffout 4 PDB)
    void LoadGame(BGSLoadFormBuffer* buffer);
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer);
};

// Pushes a new CombatBehaviorSequence and loads its state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSequence>::LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer)
{
    apThread->stack.Allocate<CombatBehaviorSequence>();
    apThread->GetObject<CombatBehaviorSequence>()->LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_LoadGame

// @f4 0x140877770  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorSetBlackboardFlag {
void CombatBehaviorStack_CheckBuffer(void* object, int value);

struct CombatBehaviorThread
{
    uint8_t unknown000[0xc];
    int Stack_uiSize;
};

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorSetBlackboardFlag(void* context, CombatBehaviorThread* apThread)
{
    int nextValue = apThread->Stack_uiSize + 4;
    CombatBehaviorStack_CheckBuffer(apThread, nextValue);
    apThread->Stack_uiSize = nextValue;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorSetBlackboardFlag

// @f4 0x140877820  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_LoadGame {
// Stand-in for the sink member; its constructor is CombatBehaviorEventSink_ctor_CombatBehaviorSprintAway.
class Sink_CombatBehaviorEventSink_ctor_CombatBehaviorSprintAway
{
public:
    Sink_CombatBehaviorEventSink_ctor_CombatBehaviorSprintAway() throw();
};

// src: RTTI (CombatBehaviorTreeNodeObjectBase<CombatBehaviorSprintAway>, virtual slot 7)
struct LocalCombatBehaviorSprintAway
{
    LocalCombatBehaviorSprintAway() throw() : first(0), second(0) {}

    char tag;                       // 0x00
    Sink_CombatBehaviorEventSink_ctor_CombatBehaviorSprintAway sink;        // 0x01
    void* first;                    // 0x08
    void* second;                   // 0x10
};

struct CombatBehaviorThread
{
    char* Stack_pBuffer;                     // 0x000
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;                   // 0x00C
    char pad010[0x120 - 0x10];
    uint32_t uiStackPosition;                 // 0x120
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread* stack, uint32_t size);
void CombatBehaviorSprintAway_LoadGame(void* frame, void* argument);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_LoadGame(void* node, CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    uint32_t top = apThread->Stack_uiSize + sizeof(LocalCombatBehaviorSprintAway);
    CombatBehaviorStack_CheckBuffer(apThread, top);
    uint32_t offset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = top;
    new (apThread->Stack_pBuffer + offset) LocalCombatBehaviorSprintAway;
    CombatBehaviorSprintAway_LoadGame(apThread->Stack_pBuffer + apThread->uiStackPosition, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_LoadGame

// @f4 0x140877890  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_LoadGame {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorSurround_LoadGame(void* pointer, void* source);

struct Element
{
    uint64_t unknown000;
};

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint8_t unknown008[4];
    uint32_t Stack_uiSize;
    uint8_t unknown010[0x110];
    uint32_t uiStackPosition;
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_LoadGame(void* context, CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    uint32_t nextOffset = apThread->Stack_uiSize + 8;
    CombatBehaviorStack_CheckBuffer(apThread, nextOffset);
    uint32_t currentOffset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = nextOffset;
    Element* element = (Element*)(apThread->Stack_pBuffer + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0;
    }
    CombatBehaviorSurround_LoadGame(apThread->Stack_pBuffer + apThread->uiStackPosition, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_LoadGame

// @f4 0x140877ab0  game/ai/combat/CombatPath.inl:207
namespace ns_CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyCharge {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer


// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatChargingSearchData)
class CombatChargingSearchData : public CombatObject {
};


// src: PC_PDB_2019 CombatPathingGoalPolicyCharge
class CombatPathingGoalPolicyCharge : public CombatPathingGoalPolicyFindTargetLocation {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathingGoalPolicyFindTargetLocation::LoadGame(apLoadGameBuffer);
        spSearchData = static_cast<CombatChargingSearchData*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    }

    NiPointer<CombatChargingSearchData> spSearchData;
};


template <class Goal, class Search>
class CombatPathingRequestGeneric;

// A smart pointer to an intrusively counted object.  src: PC_PDB_2019 BSTSmartPointer
template <class T>
class Unknown_SmartPointer {
public:
    T* pObject;
};

// The path request wrapper of a pathing request type.  src: PC_PDB_2019 CombatPathRequest
template <class Request>
class CombatPathRequest {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Unknown_SmartPointer<CombatPathingRequest> spRequest;
};

// A path request with a goal policy and a search policy.  src: PC_PDB_2019 CombatPathRequestGeneric
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> > {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Goal GoalData;
    Search SearchData;
};

// Reads the request, its goal and its search state from a save game.  src: PC_PDB_2019 0x140877ab0
template <>
void CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> >::LoadGame(apLoadGameBuffer);
    GoalData.LoadGame(apLoadGameBuffer);
    SearchData.LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyCharge

// @f4 0x140877b20  game/ai/combat/CombatPath.inl:207
namespace ns_CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyWithdraw {
uint64_t CombatPathRequest_LoadGame_CombatPathingGoalPolicyWithdraw();
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t CombatPathingSearchPolicyStandard_LoadGame(uint64_t, uint64_t);

uint64_t CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyWithdraw(uint64_t self, uint64_t apLoadGameBuffer)
{
    CombatPathRequest_LoadGame_CombatPathingGoalPolicyWithdraw();
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x10, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x1c, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x28, 4, 4);
    CombatPathingSearchPolicyStandard_LoadGame(self + 0x30, apLoadGameBuffer);
    return BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x48, 4, 4);
}
}   // namespace ns_CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyWithdraw

// @f4 0x140877bb0  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct PathingStreamLoadGame {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(PathingStreamLoadGame*, long**);
    };
    Vtbl* vtbl;
    uint64_t apLoadGameBuffer;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual BSPathingRequest* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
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
    int mode;
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub2;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyCharge(void* sub, void* arg);
void CombatPathDestinationActor_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(PathingStreamLoadGame* obj, void* arg);
void PathingStreamLoadGame_dtor(PathingStreamLoadGame* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* apLoadGameBuffer) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyCharge(&sub1, apLoadGameBuffer);
    CombatPathDestinationActor_LoadGame(&sub2, apLoadGameBuffer);
    if (mode == 8) {
        PathingStreamLoadGame stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140877d20  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct PathingStreamLoadGame {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(PathingStreamLoadGame*, long**);
    };
    Vtbl* vtbl;
    uint64_t apLoadGameBuffer;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual BSPathingRequest* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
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
    int mode;
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub1;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyWithdraw(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(PathingStreamLoadGame* obj, void* arg);
void PathingStreamLoadGame_dtor(PathingStreamLoadGame* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* apLoadGameBuffer) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyWithdraw(&sub1, apLoadGameBuffer);
    CombatPathDestinationLocation_LoadGame(&sub2, apLoadGameBuffer);
    if (mode == 8) {
        PathingStreamLoadGame stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140877e90  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct PathingStreamLoadGame {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(PathingStreamLoadGame*, long**);
    };
    Vtbl* vtbl;
    uint64_t apLoadGameBuffer;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual BSPathingRequest* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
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
    int mode;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub2;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyCharge(void* sub, void* arg);
void CombatPathDestinationActor_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(PathingStreamLoadGame* obj, void* arg);
void PathingStreamLoadGame_dtor(PathingStreamLoadGame* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* apLoadGameBuffer) {
    CombatSharedPathT_CombatPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyCharge(&sub1, apLoadGameBuffer);
    CombatPathDestinationActor_LoadGame(&sub2, apLoadGameBuffer);
    if (mode == 8) {
        PathingStreamLoadGame stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x140878000  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct PathingStreamLoadGame {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(PathingStreamLoadGame*, long**);
    };
    Vtbl* vtbl;
    uint64_t apLoadGameBuffer;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual BSPathingRequest* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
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
    int mode;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub1;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyWithdraw(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(PathingStreamLoadGame* obj, void* arg);
void PathingStreamLoadGame_dtor(PathingStreamLoadGame* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* apLoadGameBuffer) {
    CombatSharedPathT_CombatPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyWithdraw(&sub1, apLoadGameBuffer);
    CombatPathDestinationLocation_LoadGame(&sub2, apLoadGameBuffer);
    if (mode == 8) {
        PathingStreamLoadGame stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140878170  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct PathingStreamLoadGame {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(PathingStreamLoadGame*, long**);
    };
    Vtbl* vtbl;
    uint64_t apLoadGameBuffer;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual BSPathingRequest* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    int mode;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t sub2;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t sub1;
};

extern "C" {
void CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyCharge(void* sub, void* arg);
void CombatPathDestinationActor_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(PathingStreamLoadGame* obj, void* arg);
void PathingStreamLoadGame_dtor(PathingStreamLoadGame* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* apLoadGameBuffer) {
    CombatCoveredPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyCharge(&sub1, apLoadGameBuffer);
    CombatPathDestinationActor_LoadGame(&sub2, apLoadGameBuffer);
    if (mode == 8) {
        PathingStreamLoadGame stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x1408782e0  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct PathingStreamLoadGame {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(PathingStreamLoadGame*, long**);
    };
    Vtbl* vtbl;
    uint64_t apLoadGameBuffer;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual BSPathingRequest* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    int mode;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t sub1;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t sub2;
};

extern "C" {
void CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyWithdraw(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(PathingStreamLoadGame* obj, void* arg);
void PathingStreamLoadGame_dtor(PathingStreamLoadGame* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* apLoadGameBuffer) {
    CombatCoveredPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyWithdraw(&sub1, apLoadGameBuffer);
    CombatPathDestinationLocation_LoadGame(&sub2, apLoadGameBuffer);
    if (mode == 8) {
        PathingStreamLoadGame stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140878450  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct PathingStreamLoadGame {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(PathingStreamLoadGame*, long**);
    };
    Vtbl* vtbl;
    uint64_t apLoadGameBuffer;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual BSPathingRequest* fn90();

    uint64_t unk08;
    uint32_t unk10;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t sub2;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t sub1;
};

extern "C" {
void CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyCharge(void* sub, void* arg);
void CombatPathDestinationActor_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(PathingStreamLoadGame* obj, void* arg);
void PathingStreamLoadGame_dtor(PathingStreamLoadGame* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* apLoadGameBuffer) {
    CombatPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyCharge(&sub1, apLoadGameBuffer);
    CombatPathDestinationActor_LoadGame(&sub2, apLoadGameBuffer);
    if (mode == 8) {
        PathingStreamLoadGame stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x1408785c0  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
struct BSPathingRequest {
    virtual void Delete(int flags);
    long uiRefCount;
};

struct PathingStreamLoadGame {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(PathingStreamLoadGame*, long**);
    };
    Vtbl* vtbl;
    uint64_t apLoadGameBuffer;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual BSPathingRequest* fn90();

    uint64_t unk08;
    uint32_t unk10;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t sub1;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t sub2;
};

extern "C" {
void CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyWithdraw(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(PathingStreamLoadGame* obj, void* arg);
void PathingStreamLoadGame_dtor(PathingStreamLoadGame* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, BSPathingRequest** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, BSPathingRequest** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* apLoadGameBuffer) {
    CombatPath_LoadGame(this, apLoadGameBuffer);
    CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyWithdraw(&sub1, apLoadGameBuffer);
    CombatPathDestinationLocation_LoadGame(&sub2, apLoadGameBuffer);
    if (mode == 8) {
        PathingStreamLoadGame stream;
        PathingStreamLoadGame_ctor(&stream, apLoadGameBuffer);
        long* sppath = 0;
        stream.vtbl->fn70(&stream, &sppath);
        BSPathingRequest* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp, &sppath);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
        long* p = sppath;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&stream);
    } else if (mode == 7) {
        BSPathingRequest* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->uiRefCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sp);
        BSPathingRequest* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->uiRefCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x140878730  game/ai/combat/combatpathingrequestgeneric.inl:73
namespace ns_CombatPathingRequestGeneric_LoadGame_CombatPathingGoalPolicyCharge {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer


// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatChargingSearchData)
class CombatChargingSearchData : public CombatObject {
};


// The reference manager of an intrusively counted smart pointer.  src: PC_PDB_2019 (BSTSmartPointer argument)
struct BSTSmartPointerIntrusiveRefCount {
};

// A smart pointer.  src: PC_PDB_2019 BSTSmartPointer
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    T* get() const { return pObject; }

    T* pObject;
};


class BSPathingAvoidNodeArray;

// A BSTArray on the heap allocator.  src: PC_PDB_2019 BSTArray layout
template <class T>
class Unknown_HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// A place on the navmesh.  src: PC_PDB_2019 BSPathingLocation


// A BSTSmallArray<unsigned int, 1>.  src: PC_PDB_2019 BSTSmallArray layout
struct Unknown_SmallArray {
    uint32_t capacityAndFlag;
    union {
        void* heap;
        uint32_t local;
    };
    BSTArrayBase base;
};

// The actors a path avoids.  src: PC_PDB_2019 MovementActorAvoidanceParameters
struct MovementActorAvoidanceParameters {
    Unknown_SmallArray Actors;
    uint32_t uiFlags;
};


// A request for a path.  src: PC_PDB_2019 BSPathingRequest, f4decomp_symbols.json (CopyTo)
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    virtual void CopyTo(BSPathingRequest* apOther) const;

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    BSTSmartPointer<IMovementParameters> spDefaultParameters;
    MeanderSettingsData MeanderSettings;
    Unknown_HeapArray<BSPathingStart> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};

class CombatPathingSearchArea;

// A handle to an actor.  src: PC_PDB_2019 BSPointerHandle
template <class T>
class BSPointerHandle {
public:
    uint32_t uiHandle;
};

// A set of combat flags.  src: PC_PDB_2019 CombatFlagsT
template <class T>
class CombatFlagsT {
public:
    T Flags;
};

// A combat request for a path.  src: PC_PDB_2019 CombatPathingRequest
class CombatPathingRequest : public BSPathingRequest {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    BSPointerHandle<Actor> hActor;
    CombatFlagsT<int> Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    BSTSmartPointer<BSPathingSolution> spUpdatingPath;
};


// src: PC_PDB_2019 CombatPathingGoalPolicyCharge
class CombatPathingGoalPolicyCharge : public CombatPathingGoalPolicyFindTargetLocation {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathingGoalPolicyFindTargetLocation::LoadGame(apLoadGameBuffer);
        spSearchData = static_cast<CombatChargingSearchData*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    }

    NiPointer<CombatChargingSearchData> spSearchData;
};

// Search policy: the standard search.  src: PC_PDB_2019 CombatPathingSearchPolicyStandard
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    CombatPathingRequest* pRequest;
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};


// A combat pathing request with a goal policy and a search policy.  src: PC_PDB_2019 CombatPathingRequestGeneric
template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric : public CombatPathingRequest {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    GoalPolicy GoalData;
    SearchPolicy SearchData;
};

// Reads the request, its goal and its search state from a save game.  src: PC_PDB_2019 0x140878730
template <>
void CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathingRequest::LoadGame(apLoadGameBuffer);
    GoalData.LoadGame(apLoadGameBuffer);
    SearchData.LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatPathingRequestGeneric_LoadGame_CombatPathingGoalPolicyCharge

// @f4 0x1408787b0  game/ai/combat/combatpathingrequestgeneric.inl:73
namespace ns_CombatPathingRequestGeneric_LoadGame_CombatPathingGoalPolicyWithdraw {
uint64_t CombatPathingRequest_LoadGame();
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t CombatPathingSearchPolicyStandard_LoadGame(uint64_t, uint64_t);

uint64_t CombatPathingRequestGeneric_LoadGame_CombatPathingGoalPolicyWithdraw(uint64_t self, uint64_t apLoadGameBuffer)
{
    CombatPathingRequest_LoadGame();
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x170, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x17c, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x188, 4, 4);
    CombatPathingSearchPolicyStandard_LoadGame(self + 0x190, apLoadGameBuffer);
    return BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, self + 0x1a8, 4, 4);
}
}   // namespace ns_CombatPathingRequestGeneric_LoadGame_CombatPathingGoalPolicyWithdraw

// @f4 0x140878bf0  game/ai/combat/CombatSharedPath.inl:39
namespace ns_AcquirePartnerLock_Lock {
// src: PC_PDB_2019 0x140878bf0

extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

namespace {
struct ActorInner {
    uint8_t u0[0x30];
    BSSpinLock lock;
};

struct ActorStub {
    uint8_t u0[0x328];
    ActorInner* inner;
};

struct CombatHandleActor {
    uint64_t u0;
    ActorStub* actor;
};
}  // namespace

class AcquirePartnerLock {
public:
    BSSpinLock* pActorLock;
    BSSpinLock* pPartnerLock;
    CombatHandleActor spActor;
    CombatHandleActor spPartner;

    bool Lock();
};

bool AcquirePartnerLock::Lock() {
    ActorInner* partnerInner = spPartner.actor->inner;
    BSSpinLock* actorLock = &spActor.actor->inner->lock;
    if (actorLock->owningThread == GetCurrentThreadId()) {
        BSSpinLock* partnerLock = &partnerInner->lock;
        pActorLock = actorLock;
        pPartnerLock = partnerLock;
        actorLock->Unlock();
        pPartnerLock->Lock();
    }
    return true;
}
}   // namespace ns_AcquirePartnerLock_Lock

// @f4 0x140878c70  game/ai/combat/CombatEvent.h:117
namespace ns_CombatAutoSwapSpinlocks_Lock {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

void BSSpinLock_Lock(void* obj, int flag);

struct CombatAutoSwapSpinlocks {
    BSSpinLock* pSpinLock1;
    void* pSpinLock2;

    void CombatAutoSwapSpinlocks_Lock(BSSpinLock* a_lock, void* a_obj);
};

// Records the lock and object, releases one level of the lock held by the current thread, then hands the object on.
// src: reasoned name unknown; kept as the placeholder.
void CombatAutoSwapSpinlocks::CombatAutoSwapSpinlocks_Lock(BSSpinLock* arSpinLock1, void* arSpinLock2)
{
    if (arSpinLock1->owningThread == GetCurrentThreadId()) {
        pSpinLock1 = arSpinLock1;
        pSpinLock2 = arSpinLock2;
        uint32_t count = arSpinLock1->lockCount;
        uint32_t newCount = count - 1;
        if (newCount == 0) {
            arSpinLock1->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&arSpinLock1->lockCount, newCount, count);
        } else {
            _InterlockedDecrement((long*)&arSpinLock1->lockCount);
        }
        BSSpinLock_Lock(pSpinLock2, 0);
    }
}
}   // namespace ns_CombatAutoSwapSpinlocks_Lock

// @f4 0x140878ce0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_MoveItems {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x30 bytes inline (count after the inline space).
struct SmallArray30 : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::MoveItems, one instance of the template). Moves count 0x18-byte items
// from srcIndex to destIndex within the array's storage (inline or heap).
void BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_MoveItems(SmallArray30* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    array->MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 0x18);
}
}   // namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_MoveItems

// @f4 0x140878d20  bscore/BSTArray.inl:1478
namespace ns_BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_MoveItems {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_MoveItems(PointerArray* array, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(void*));
}
}   // namespace ns_BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_MoveItems

// @f4 0x140878d50  bscore/bstbtree.h:952
// BSTBTreePolicy_MoveToNode_CombatNavmeshSearchNode: copies a run of slots from one store to another: count entries of the first array (16 bytes each)
// and the matching count of entries of the second array (8 bytes each), from the source index to the destination
// index. The store and its entries are private stand-ins in own words (fields by offset).

struct Slot
{
    uint8_t unknown000[0x10];
};

struct Store
{
    Slot slots[84];
    uint8_t unknown540[0x8];
    uint64_t values[84];
};

void BSTBTreePolicy_MoveToNode_CombatNavmeshSearchNode(Store* destination, uint32_t destinationIndex, const Store* source, uint32_t sourceIndex,
                   uint32_t count)
{
    if (count)
    {
        memcpy_s(&destination->slots[destinationIndex], count * sizeof(Slot), &source->slots[sourceIndex],
                 count * sizeof(Slot));
        memcpy_s(&destination->values[destinationIndex], count * sizeof(uint64_t), &source->values[sourceIndex],
                 count * sizeof(uint64_t));
    }
}

// @f4 0x140878df0  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_CombatNavmeshSearchNode {
struct Object
{
    uint8_t unknown000[0x540];
    Object* unknown540;
    uint8_t unknown548[0x2a0];
    uint32_t unknown7e8;
};

struct Container
{
    uint8_t unknown000[4];
    uint32_t unknown004;
    uint8_t unknown008[8];
    Object* unknown010;
};

extern Object* BSTObjectArenaHeapAlloc_Allocate(Container* container, uint32_t size);

Object* BSTBTreePolicy_NewNode_CombatNavmeshSearchNode(Container* container)
{
    Object* object = container->unknown010;
    if (object != NULL)
    {
        container->unknown010 = object->unknown540;
    }
    else
    {
        Object* allocated = BSTObjectArenaHeapAlloc_Allocate(container, 0x800);
        container->unknown004 += 0x54;
        object = allocated;
    }
    object->unknown540 = NULL;
    object->unknown7e8 = 0;
    return object;
}
}   // namespace ns_BSTBTreePolicy_NewNode_CombatNavmeshSearchNode

// @f4 0x140878e40  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_CombatObjectBase_512()
{
}

// @f4 0x140878e50  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSTTuple_uchar()
{
}

// @f4 0x140878e60  bscore/BSTObjectArena.h:66
// src: reasoned name. An owner with an embedded member at +0xd000.
struct MemberOwnerd000 {
    char unk00[0xd000];
    char member[1];  // d000
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEnd_AStarNode(MemberOwnerd000* owner)
{
    return owner->member;
}

// @f4 0x140878e70  game/ai/combat/CombatBehaviorThread.h:91
// Sets bit 0 of the flags word at +0x150.
void CombatBehaviorThread_Pause(void* obj)
{
    *(uint32_t *)&((fields::CombatBehaviorThread *)obj)->Flags_Flags |= 1u;
}

// @f4 0x140878e80  bspathfinding/astarqueue.h:131
namespace ns_AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_PopFront {


template <class Node, class Edge> class AStarNode {
public:
    float cost;
    float heuristic;
    Node data;
    Edge parentLink;
    uint64_t key;
    AStarNode* parent;
    AStarNode** previousLink;
    AStarNode* next;
};

template <class Node, class Edge> class AStarQueue {
    typedef AStarNode<Node, Edge> Entry;
    float costScale;
    Entry* buckets[20];

public:
    Entry* PopFront();
};

// src: PC_PDB_2019 0x140878e80
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
AStarQueue<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>::PopFront() {
    Entry* front = nullptr;
    Entry** head = buckets;
    for (unsigned int bucket = 0; bucket < 20; ++bucket, ++head) {
        if (*head) {
            front = *head;
            if (front->next) {
                front->next->previousLink = head;
                *head = (*head)->next;
            } else {
                *head = nullptr;
            }
            front->previousLink = nullptr;
            front->next = nullptr;
            break;
        }
    }
    return front;
}
}   // namespace ns_AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_PopFront

// @f4 0x140878ee0  game/ai/combat/CombatBehaviorThread.h:81
namespace ns_CombatBehaviorThread_QAborted {
// src: reasoned name. The fields this function touches.
struct CombatBehaviorThread {
    char unk0[0x148];
    uint32_t eStatus;  // 148
    bool QAborted() const;
};

// src: reasoned name. Whether the state is 2.
bool CombatBehaviorThread::QAborted() const
{
    return eStatus == 2;
}
}   // namespace ns_CombatBehaviorThread_QAborted

// @f4 0x140878ef0  game/ai/combat/CombatBehaviorMovementRequest.h:86
namespace ns_CombatMovementRequest_QActive {
struct Record
{
    unsigned __int64 field00, field08;
    int flags;
};

// src: reasoned - checks whether the upper three-bit field equals one.
bool IsUpperFlagFieldOne(const Record* record)
{
    unsigned char field = static_cast<unsigned char>(record->flags >> 29);
    field &= 7;
    return field == 1;
}
}   // namespace ns_CombatMovementRequest_QActive

// @f4 0x140878f00  game/ai/combat/CombatPath.h:110
// Stand-in layout for the object whose state accessor this is.
struct StateHolder {
    void* vtable;           // +0x00
    int field08;            // +0x08
    int field0C;            // +0x0C
    unsigned int field10;   // +0x10
    unsigned int state14;   // +0x14
    void* field18;          // +0x18
};

// Reports whether the state field holds one of the four codes above zero.
bool CombatPath_QActive(StateHolder* self) {
    unsigned int state = self->state14;
    --state;
    return state <= 3;
}

// @f4 0x140878f10  game/ai/combat/CombatSharedPath.inl:43
// src: reasoned name. An object with a void* field at +0x18.
struct FieldHolder_ptr_18 {
    char unk00[0x18];
    void* field;  // 18
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* AcquirePartnerLock_QActor(const FieldHolder_ptr_18* holder)
{
    return holder->field;
}

// @f4 0x140878f20  game/ai/combat/CombatPath.h:91
namespace ns_CombatPath_QActor {
// CombatPath_QActor: returns the 32-bit handle at +0x10 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct CombatPath {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint32_t hActor;  // 10

    Handle CombatPath_QActor();
};

Handle CombatPath::CombatPath_QActor()
{
    return Handle(hActor);
}
}   // namespace ns_CombatPath_QActor

// @f4 0x140878f30  bscore/BSTArray.inl:367
// src: reasoned name. An object with a uint32_t field at +0x8.
struct FieldHolder_u32_8 {
    char unk00[0x8];
    uint32_t field;  // 8
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint32_t BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_QAllocSize(const FieldHolder_u32_8* holder)
{
    return holder->field;
}

// @f4 0x140878f40  shared/misc/GlobalFunc.h:688
namespace ns_FixedStrings_QAttackStopEvent {
struct StaticObject;

extern StaticObject FixedStrings_strAttackStopEvent;  // a static object

// src: reasoned name (one instance of a singleton getter). Returns the static object.
StaticObject* FixedStrings_QAttackStopEvent()
{
    return &FixedStrings_strAttackStopEvent;
}
}   // namespace ns_FixedStrings_QAttackStopEvent

// @f4 0x140878f50  game/ai/combat/CombatEvents.h:37
namespace ns_CombatActorHitEvent_QAttacker {
// src: reasoned name. An object with a void* field at +0x0.
struct CombatActorHitEvent {
    Actor* pAttacker;  // 0
    void* QAttacker() const;
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatActorHitEvent::QAttacker() const
{
    return pAttacker;
}
}   // namespace ns_CombatActorHitEvent_QAttacker

// @f4 0x140878f60  game/ai/combat/CombatEvents.h:61
namespace ns_CombatMeleeAttackEvent_QAttacker {
// src: reasoned name. An object with a void* field at +0x0.
struct CombatMeleeAttackEvent {
    Actor* pAttacker;  // 0
    void* QAttacker() const;
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatMeleeAttackEvent::QAttacker() const
{
    return pAttacker;
}
}   // namespace ns_CombatMeleeAttackEvent_QAttacker

// @f4 0x140878f70  game/ai/combat/CombatPathBuilder.h:118
// src: reasoned name. An owner with an embedded member at +0x60.
struct MemberOwner60 {
    char unk00[0x60];
    char member[1];  // 60
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* CombatPathBuilder_QBadLinkArray(MemberOwner60* owner)
{
    return owner->member;
}

// @f4 0x140878f80  bscore/BSTSmallArray.inl:77
namespace ns_BSTSmallArrayHeapAllocator_256_QBuffer {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* BSTSmallArrayHeapAllocator_256_QBuffer();
};

void* Cls::BSTSmallArrayHeapAllocator_256_QBuffer()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_256_QBuffer

// @f4 0x140878fa0  bscore/BSTSmallArray.inl:77
namespace ns_BSTSmallArrayHeapAllocator_320_QBuffer {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* BSTSmallArrayHeapAllocator_320_QBuffer();
};

void* Cls::BSTSmallArrayHeapAllocator_320_QBuffer()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_320_QBuffer

// @f4 0x140878fc0  game/ai/combat/CombatPathBuilder.h:317
// src: reasoned name. An object with a void* field at +0x168.
struct FieldHolder_ptr_168 {
    char unk00[0x168];
    void* field;  // 168
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatNavmeshSearch_QBuilder(const FieldHolder_ptr_168* holder)
{
    return holder->field;
}

// @f4 0x140878fd0  game/ai/combat/CombatPathingPolicy.h:49
void* CombatPathingGoalPolicy_QBuilder(char** apThis)
{
	return *reinterpret_cast<void**>(*apThis + 0x168);
}

// @f4 0x140878fe0  game/ai/combat/CombatPathingPolicy.h:98
void* CombatPathingSearchPolicy_QBuilder(char** apThis)
{
	return *reinterpret_cast<void**>(*apThis + 0x168);
}

// @f4 0x140878ff0  game/ai/combat/CombatPath.h:97
namespace ns_CombatPath_QBuilding {
// src: unknown; tests whether the kind value at +0x14 equals 1.
struct CombatPath
{
    uint8_t header[0x14];
    int32_t eState;       // +0x14
    bool QBuilding() const;
};

bool CombatPath::QBuilding() const
{
    return eState == 1;
}
}   // namespace ns_CombatPath_QBuilding

// @f4 0x140879000  game/ai/combat/CombatPath.h:102
namespace ns_CombatPath_QBuilt {
// src: unknown; tests whether the kind value at +0x14 equals 8.
struct CombatPath
{
    uint8_t header[0x14];
    int32_t eState;       // +0x14
    bool QBuilt() const;
};

bool CombatPath::QBuilt() const
{
    return eState == 8;
}
}   // namespace ns_CombatPath_QBuilt

// @f4 0x140879010  game/ai/combat/CombatBehaviorChargingMovement.cpp:1005
// src: reasoned name. An object with a float field at +0x50.
struct FieldHolder_f32_50 {
    char unk00[0x50];
    float field;  // 50
};

// src: reasoned name (one instance of a field getter). Returns the field.
float CombatChargingSearchData_QChargeDistance(const FieldHolder_f32_50* holder)
{
    return holder->field;
}

// @f4 0x140879020  game/ai/combat/CombatBehaviorTreeNode.h:41
// src: reasoned name. An object with a uint32_t field at +0x20.
struct FieldHolder_u32_20 {
    char unk00[0x20];
    uint32_t field;  // 20
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint32_t CombatBehaviorTreeNode_QChildCount(const FieldHolder_u32_20* holder)
{
    return holder->field;
}

// @f4 0x140879030  game/ai/combat/CombatBehaviorChargingMovement.cpp:1016
// src: reasoned name. An owner with an embedded member at +0x34.
struct MemberOwner34 {
    char unk00[0x34];
    char member[1];  // 34
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* CombatChargingSearchData_QChosenLocation(MemberOwner34* owner)
{
    return owner->member;
}

// @f4 0x140879040  bspathfinding/imovementstaticavoider.h:74
namespace ns_IMovementQueryStaticAvoider_QClassType {
struct StaticObject;

extern StaticObject IMovementQueryStaticAvoider_TypeString;  // a static object

// src: reasoned name (one instance of a singleton getter). Returns the static object.
StaticObject* IMovementQueryStaticAvoider_QClassType()
{
    return &IMovementQueryStaticAvoider_TypeString;
}
}   // namespace ns_IMovementQueryStaticAvoider_QClassType

// @f4 0x140879050  game/ai/combat/CombatController.h:121
// src: reasoned name. An object with a void* field at +0x58.
struct FieldHolder_ptr_58 {
    char unk00[0x58];
    void* field;  // 58
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatController_QCombatBlackboard(const FieldHolder_ptr_58* holder)
{
    return holder->field;
}

// @f4 0x140879060  game/ai/combat/CombatBehaviorController.h:42
// src: reasoned name. An object with a void* field at +0x68.
struct FieldHolder_ptr_68 {
    char unk00[0x68];
    void* field;  // 68
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatBehaviorController_QCombatController(const FieldHolder_ptr_68* holder)
{
    return holder->field;
}

// @f4 0x140879070  game/ai/combat/CombatController.h:120
// src: reasoned name. An object with a void* field at +0x50.
struct FieldHolder_ptr_50 {
    char unk00[0x50];
    void* field;  // 50
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatController_QCombatInventory(const FieldHolder_ptr_50* holder)
{
    return holder->field;
}

// @f4 0x140879080  game/ai/combat/CombatBehaviorThread.h:75
namespace ns_CombatBehaviorThread_QCompleted {
// src: reasoned name. The fields this function touches.
struct CombatBehaviorThread {
    char unk0[0x138];
    CombatBehaviorTreeNode* pCurrentNode;  // 138
    bool QCompleted() const;
};

// src: reasoned name. Whether the pointer at +0x138 is null.
bool CombatBehaviorThread::QCompleted() const
{
    return pCurrentNode == 0;
}
}   // namespace ns_CombatBehaviorThread_QCompleted

// @f4 0x140879090  game/ai/combat/CombatBehaviorMovementRequest.h:88
bool CombatMovementRequest_QCompleted(uint64_t self)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0x10);
    return (static_cast<uint8_t>((static_cast<int32_t>(value1) >> 0x1d)) & 7) == 2;
}

// @f4 0x1408790a0  game/ai/combat/CombatBehaviorChargingMovement.cpp:1014
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint32_t unk58;
    uint8_t unk5C;
};

unsigned int CombatChargingSearchData_QConsiderDirectPath(UnkObject* self) {
    return self->unk5C;
}

// @f4 0x1408790b0  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_uchar {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_uchar(void*);

void BSTHashMapBase_QContainsKey_uchar(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_uchar(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_uchar

// @f4 0x1408790c0  bscore/BSTScatterTable.h:360
struct BSTTuple8790c0 {
    uint8_t first;
    bool second;
};

struct BSTScatterTableEntry8790c0 {
    uint32_t key;
    BSTTuple8790c0 value;
    BSTScatterTableEntry8790c0* next;
};

struct BSTScatterTableKernel8790c0 {
    int32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry8790c0* pTerminator;

    bool QContainsKey(BSTScatterTableEntry8790c0 const* apTable, unsigned int auiHashValue, unsigned int const& aKey) const;
};

// src: PC_PDB_2019 0x1408790c0
bool BSTScatterTableKernel8790c0::QContainsKey(BSTScatterTableEntry8790c0 const* apTable, unsigned int auiHashValue, unsigned int const& aKey) const
{
    BSTScatterTableEntry8790c0 const* result = 0;
    if (apTable) {
        BSTScatterTableEntry8790c0 const* entry = &apTable[(uiSize - 1) & auiHashValue];
        if (entry && entry->next) {
            unsigned int wanted;
            wanted = aKey;
            do {
                if (entry->key == wanted) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != pTerminator);
        }
    }
    return result ? true : false;
}

// @f4 0x140879110  bscore/BSTScatterTable.h:1138
namespace ns_BSTScatterTableBase_QContainsKeyImpl_uchar {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry { uint32_t key; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x8];
    Entry* entries;

    __forceinline Entry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains(Table* table, const uint32_t& aKey)
{
    return table->find(aKey) ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_uchar

// @f4 0x140879650  bscore/bstsingleton.h:412
// src: PC_PDB_2019 0x140879650
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<CombatObjectBase>,64,BSTSingletonImplicit> >::QInstance

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);


// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char BSTScatterTableKernel_deadbeef_CombatObjectBase_512;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&BSTScatterTableKernel_deadbeef_CombatObjectBase_512), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};


typedef BSTFactoryManager<unsigned int, IBSTCreator<CombatObjectBase>, 512, BSTSingletonImplicit> FactoryInstance;

extern unsigned int BSTSingletonImplicit_initBarrier_CombatObjectBase;
extern uint32_t BSTSingletonImplicit_local_static_guard_CombatObjectBase;
extern FactoryInstance BSTSingletonImplicit_instance_CombatObjectBase;
void atexit_BSTSingletonImplicit_instance_CombatObjectBase();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = BSTSingletonImplicit_initBarrier_CombatObjectBase;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_CombatObjectBase, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = BSTSingletonImplicit_initBarrier_CombatObjectBase;
            } while (uiBarrier == 1);
        }
    }

    if (!(BSTSingletonImplicit_local_static_guard_CombatObjectBase & 1))
    {
        BSTSingletonImplicit_local_static_guard_CombatObjectBase |= 1;
        new (&BSTSingletonImplicit_instance_CombatObjectBase) FactoryInstance;
        atexit(atexit_BSTSingletonImplicit_instance_CombatObjectBase);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_CombatObjectBase = 2;
    }
    return BSTSingletonImplicit_instance_CombatObjectBase;
}

// @f4 0x140879730  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextCloseMovement {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSTSingletonImplicit_QInstance_CombatBehaviorContextCloseMovement: returns a static array that is built on first use; a state word makes the first use thread-safe
// (0 not started, 1 being built, 2 done): the first caller marks it busy, the others wait until it is done.

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);   // the allocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* base);                 // the array base's constructor

extern uint32_t BSTSingletonImplicit_initBarrier_CombatBehaviorContextCloseMovement;                  // the state of the first use
extern uint32_t BSTSingletonImplicit_local_static_guard_CombatBehaviorContextCloseMovement;                  // guard bit of the array
extern BSTArrayHeapAllocator BSTSingletonImplicit_instance_CombatBehaviorContextCloseMovement;     // the array: its allocator
extern BSTArrayBase instance_MemberArray_iSize;              // the array: its element count
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextCloseMovement();                           // the array's destructor, run at exit
int atexit_atonexit(void (*function)());          // atexit

BSTArrayHeapAllocator* BSTSingletonImplicit_QInstance_CombatBehaviorContextCloseMovement()
{
    uint32_t state = BSTSingletonImplicit_initBarrier_CombatBehaviorContextCloseMovement;
    if (state != 2)
    {
        state = _InterlockedCompareExchange(reinterpret_cast<long*>(&BSTSingletonImplicit_initBarrier_CombatBehaviorContextCloseMovement), 1, 0);
        if (state == 1)
        {
            uint32_t spinCount = 0;
            do
            {
                uint32_t milliseconds;
                if (spinCount < 10000)
                {
                    ++spinCount;
                    milliseconds = 0;
                }
                else
                {
                    milliseconds = 1;
                }
                Sleep(milliseconds);
                state = BSTSingletonImplicit_initBarrier_CombatBehaviorContextCloseMovement;
            } while (state == 1);
        }
    }
    if ((BSTSingletonImplicit_local_static_guard_CombatBehaviorContextCloseMovement & 1) == 0)
    {
        BSTSingletonImplicit_local_static_guard_CombatBehaviorContextCloseMovement |= 1;
        BSTArrayHeapAllocator_ctor(&BSTSingletonImplicit_instance_CombatBehaviorContextCloseMovement);
        BSTArrayBase_ctor(&instance_MemberArray_iSize);
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorContextCloseMovement);
    }
    if (state == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_CombatBehaviorContextCloseMovement = 2;
    }
    return &BSTSingletonImplicit_instance_CombatBehaviorContextCloseMovement;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextCloseMovement

// @f4 0x140879ee0  game/ai/combat/CombatPath.inl:112
namespace ns_CombatPathRequest_Queue_CombatPathingGoalPolicyCharge {
// Passes a_arg and a counted copy of this holder's object to the manager at BSTSingletonSDMBase_pinstanceS_CombatPathManager; returns its result.

class CombatPathingRequest
{
public:
	virtual void DeleteThis(uint32_t a_flags);

	long uiRefCount;  // 08
};

struct RefPtr
{
	RefPtr(CombatPathingRequest* a_object) : ptr(a_object)
	{
		if (ptr)
			_InterlockedIncrement(&ptr->uiRefCount);
	}

	~RefPtr()
	{
		CombatPathingRequest* object = ptr;
		if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
			object->DeleteThis(1);
	}

	CombatPathingRequest* ptr;  // 00
};

struct Manager
{
	bool CombatPathManager_QueuePath(void* a_arg, const RefPtr& a_object) throw();
};

extern Manager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;

struct RefHolder
{
	bool CombatPathRequest_Queue_CombatPathingGoalPolicyCharge(void* a_arg);

	CombatPathingRequest* object;  // 00
};

bool RefHolder::CombatPathRequest_Queue_CombatPathingGoalPolicyCharge(void* apPath)
{
	RefPtr copy(object);
	return BSTSingletonSDMBase_pinstanceS_CombatPathManager->CombatPathManager_QueuePath(apPath, copy);
}
}   // namespace ns_CombatPathRequest_Queue_CombatPathingGoalPolicyCharge

// @f4 0x140879f30  game/ai/combat/CombatPath.inl:112
namespace ns_CombatPathRequest_Queue_CombatPathingGoalPolicyWithdraw {
class NiRefObject
{
public: // members
    virtual void DeleteThis(uint32_t flags); // the scalar deleting destructor

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }

    volatile long refCount;
};

template <class T>
class NiPointer
{
public: // members
    NiPointer(const NiPointer& other) : object(other.object)
    {
        if (object)
            object->IncRefCount();
    }

    T* object;
};

struct QueuedObjectManager;

extern QueuedObjectManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
bool CombatPathManager_QueuePath(QueuedObjectManager* manager, void* key, NiPointer<NiRefObject>& object);

// src: reasoned name (hands a reference-counted copy of the object to the global manager)
bool CombatPathRequest_Queue_CombatPathingGoalPolicyWithdraw(const NiPointer<NiRefObject>& object, void* apPath)
{
    NiPointer<NiRefObject> copy(object);
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, apPath, copy);
    if (copy.object)
        copy.object->DecRefCount();
    return result;
}
}   // namespace ns_CombatPathRequest_Queue_CombatPathingGoalPolicyWithdraw

// @f4 0x140879f80  game/ai/combat/CombatSharedPath.inl:139
namespace ns_CombatSharedPathT_CombatCoveredPath_Queue {
// src: reasoned name. A request with a state at +0x14 and a second state word at +0xb8; virtual slot 26 cancels it.
class StatedRequest_b8 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Cancel();  // 1A (reasoned name)

    char unk08[0xc];        // 08
    uint32_t state;         // 14
    char unk18[0xa0];
    uint32_t outerState;    // B8
};

void CombatPath_SetState(StatedRequest_b8* request, uint32_t state);  // moves the request to the state

// src: reasoned name (one instance of a template). Cancels the request unless it is in state 5 or 6, then moves it
// and the outer state to 7.
void CombatSharedPathT_CombatCoveredPath_Queue(StatedRequest_b8* request)
{
    if (request->state - 5 > 1) {
        request->Cancel();
    }
    CombatPath_SetState(request, 7);
    request->outerState = 7;
}
}   // namespace ns_CombatSharedPathT_CombatCoveredPath_Queue

// @f4 0x140879fc0  game/ai/combat/CombatSharedPath.inl:139
namespace ns_CombatSharedPathT_CombatPath_Queue {
// src: reasoned name. A request with a state at +0x14 and a second state word at +0x80; virtual slot 26 cancels it.
class StatedRequest_80 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Cancel();  // 1A (reasoned name)

    char unk08[0xc];        // 08
    uint32_t state;         // 14
    char unk18[0x68];
    uint32_t outerState;    // 80
};

void CombatPath_SetState(StatedRequest_80* request, uint32_t state);  // moves the request to the state

// src: reasoned name (one instance of a template). Cancels the request unless it is in state 5 or 6, then moves it
// and the outer state to 7.
void CombatSharedPathT_CombatPath_Queue(StatedRequest_80* request)
{
    if (request->state - 5 > 1) {
        request->Cancel();
    }
    CombatPath_SetState(request, 7);
    request->outerState = 7;
}
}   // namespace ns_CombatSharedPathT_CombatPath_Queue

// @f4 0x14087a000  game/ai/combat/CombatPath.h:272
namespace ns_CombatPathT_QueueRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
struct CombatPathingRequest;
struct CombatPathingManager;
typedef void (*DestroyPathRequest)(CombatPathingRequest* request, uint32_t flags);

struct CombatPathingRequest
{
    const DestroyPathRequest* vtable;
    long uiRefCount;
};

struct CombatPathingContext
{
    uint8_t combatState[0x110];
    CombatPathingRequest* request;
};

struct PathRequestReference
{
    CombatPathingRequest* request;

    void Release()
    {
        CombatPathingRequest* current = request;
        if (current && _InterlockedDecrement(&current->uiRefCount) == 0)
        {
            current->vtable[0](current, 1);
        }
    }
};

extern CombatPathingManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
bool CombatPathManager_QueuePath(CombatPathingManager* manager, CombatPathingContext* context,
                   PathRequestReference* request);

bool CombatPathT_QueueRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(CombatPathingContext* context)
{
    PathRequestReference reference = {context->request};
    if (reference.request)
    {
        _InterlockedIncrement(&reference.request->uiRefCount);
    }

    const bool success = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, context, &reference);
    reference.Release();
    return success;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14087a060  game/ai/combat/CombatPath.h:272
namespace ns_CombatPathT_QueueRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
class RefCallManager;

// src: reasoned name. A counted object (BSIntrusiveRefCounted-style count at +8, deleted through its virtual
// destructor at zero).
class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();

    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0) {
            delete this;
        }
    }

    long uiRefCount;  // 08
};

// src: reasoned name. An owner holding a counted reference at +0xd0.
struct CountedArgumentOwnerd0 {
    char unk00[0xd0];                // 00
    CombatPathingRequest* argument;  // d0
};

extern RefCallManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;  // the manager the call goes to

bool CombatPathManager_QueuePath(RefCallManager* manager, void* owner, CombatPathingRequest** argument);  // the call

// src: reasoned name (one instance of a template). Passes the owner and a counted copy of its reference at
// +0xd0 to 0x1411de900 on the manager, then drops the copy; returns the call's answer.
bool CombatPathT_QueueRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(CountedArgumentOwnerd0* owner)
{
    CombatPathingRequest* argument = owner->argument;
    if (argument) {
        _InterlockedIncrement(&argument->uiRefCount);
    }
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, owner, &argument);
    CombatPathingRequest* held = argument;
    if (held) {
        held->DecRef();
    }
    return result;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14087a0c0  game/ai/combat/CombatPath.h:272
namespace ns_CombatPathT_QueueRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
class RefCallManager;

// src: reasoned name. A counted object (BSIntrusiveRefCounted-style count at +8, deleted through its virtual
// destructor at zero).
class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();

    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0) {
            delete this;
        }
    }

    long uiRefCount;  // 08
};

// src: reasoned name. An owner holding a counted reference at +0xd8.
struct CountedArgumentOwnerd8 {
    char unk00[0xd8];                // 00
    CombatPathingRequest* argument;  // d8
};

extern RefCallManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;  // the manager the call goes to

bool CombatPathManager_QueuePath(RefCallManager* manager, void* owner, CombatPathingRequest** argument);  // the call

// src: reasoned name (one instance of a template). Passes the owner and a counted copy of its reference at
// +0xd8 to 0x1411de900 on the manager, then drops the copy; returns the call's answer.
bool CombatPathT_QueueRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(CountedArgumentOwnerd8* owner)
{
    CombatPathingRequest* argument = owner->argument;
    if (argument) {
        _InterlockedIncrement(&argument->uiRefCount);
    }
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, owner, &argument);
    CombatPathingRequest* held = argument;
    if (held) {
        held->DecRef();
    }
    return result;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14087a120  game/ai/combat/CombatPath.h:272
namespace ns_CombatPathT_QueueRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
class RefCallManager;

// src: reasoned name. A counted object (BSIntrusiveRefCounted-style count at +8, deleted through its virtual
// destructor at zero).
class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();

    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0) {
            delete this;
        }
    }

    long uiRefCount;  // 08
};

// src: reasoned name. An owner holding a counted reference at +0x98.
struct CountedArgumentOwner98 {
    char unk00[0x98];                // 00
    CombatPathingRequest* argument;  // 98
};

extern RefCallManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;  // the manager the call goes to

bool CombatPathManager_QueuePath(RefCallManager* manager, void* owner, CombatPathingRequest** argument);  // the call

// src: reasoned name (one instance of a template). Passes the owner and a counted copy of its reference at
// +0x98 to 0x1411de900 on the manager, then drops the copy; returns the call's answer.
bool CombatPathT_QueueRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(CountedArgumentOwner98* owner)
{
    CombatPathingRequest* argument = owner->argument;
    if (argument) {
        _InterlockedIncrement(&argument->uiRefCount);
    }
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, owner, &argument);
    CombatPathingRequest* held = argument;
    if (held) {
        held->DecRef();
    }
    return result;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14087a180  game/ai/combat/CombatPath.h:272
namespace ns_CombatPathT_QueueRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
class RefCallManager;

// src: reasoned name. A counted object (BSIntrusiveRefCounted-style count at +8, deleted through its virtual
// destructor at zero).
class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();

    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0) {
            delete this;
        }
    }

    long uiRefCount;  // 08
};

// src: reasoned name. An owner holding a counted reference at +0xb8.
struct CountedArgumentOwnerb8 {
    char unk00[0xb8];                // 00
    CombatPathingRequest* argument;  // b8
};

extern RefCallManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;  // the manager the call goes to

bool CombatPathManager_QueuePath(RefCallManager* manager, void* owner, CombatPathingRequest** argument);  // the call

// src: reasoned name (one instance of a template). Passes the owner and a counted copy of its reference at
// +0xb8 to 0x1411de900 on the manager, then drops the copy; returns the call's answer.
bool CombatPathT_QueueRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(CountedArgumentOwnerb8* owner)
{
    CombatPathingRequest* argument = owner->argument;
    if (argument) {
        _InterlockedIncrement(&argument->uiRefCount);
    }
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, owner, &argument);
    CombatPathingRequest* held = argument;
    if (held) {
        held->DecRef();
    }
    return result;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14087a1e0  game/ai/combat/CombatPath.h:272
namespace ns_CombatPathT_QueueRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
class RefCallManager;

// src: reasoned name. A counted object (BSIntrusiveRefCounted-style count at +8, deleted through its virtual
// destructor at zero).
class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();

    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0) {
            delete this;
        }
    }

    long uiRefCount;  // 08
};

// src: reasoned name. An owner holding a counted reference at +0x78.
struct CountedArgumentOwner78 {
    char unk00[0x78];                // 00
    CombatPathingRequest* argument;  // 78
};

extern RefCallManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;  // the manager the call goes to

bool CombatPathManager_QueuePath(RefCallManager* manager, void* owner, CombatPathingRequest** argument);  // the call

// src: reasoned name (one instance of a template). Passes the owner and a counted copy of its reference at
// +0x78 to 0x1411de900 on the manager, then drops the copy; returns the call's answer.
bool CombatPathT_QueueRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(CountedArgumentOwner78* owner)
{
    CombatPathingRequest* argument = owner->argument;
    if (argument) {
        _InterlockedIncrement(&argument->uiRefCount);
    }
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, owner, &argument);
    CombatPathingRequest* held = argument;
    if (held) {
        held->DecRef();
    }
    return result;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14087a240  game/ai/combat/CombatPath.h:272
namespace ns_CombatPathT_QueueRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge {
class RefCallManager;

// src: reasoned name. A counted object (BSIntrusiveRefCounted-style count at +8, deleted through its virtual
// destructor at zero).
class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();

    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0) {
            delete this;
        }
    }

    long uiRefCount;  // 08
};

// src: reasoned name. An owner holding a counted reference at +0x80.
struct CountedArgumentOwner80 {
    char unk00[0x80];                // 00
    CombatPathingRequest* argument;  // 80
};

extern RefCallManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;  // the manager the call goes to

bool CombatPathManager_QueuePath(RefCallManager* manager, void* owner, CombatPathingRequest** argument);  // the call

// src: reasoned name (one instance of a template). Passes the owner and a counted copy of its reference at
// +0x80 to 0x1411de900 on the manager, then drops the copy; returns the call's answer.
bool CombatPathT_QueueRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge(CountedArgumentOwner80* owner)
{
    CombatPathingRequest* argument = owner->argument;
    if (argument) {
        _InterlockedIncrement(&argument->uiRefCount);
    }
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, owner, &argument);
    CombatPathingRequest* held = argument;
    if (held) {
        held->DecRef();
    }
    return result;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyCharge

// @f4 0x14087a2a0  game/ai/combat/CombatPath.h:272
namespace ns_CombatPathT_QueueRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw {
class RefCallManager;

// src: reasoned name. A counted object (BSIntrusiveRefCounted-style count at +8, deleted through its virtual
// destructor at zero).
class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();

    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0) {
            delete this;
        }
    }

    long uiRefCount;  // 08
};

// src: reasoned name. An owner holding a counted reference at +0x40.
struct CountedArgumentOwner40 {
    char unk00[0x40];                // 00
    CombatPathingRequest* argument;  // 40
};

extern RefCallManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;  // the manager the call goes to

bool CombatPathManager_QueuePath(RefCallManager* manager, void* owner, CombatPathingRequest** argument);  // the call

// src: reasoned name (one instance of a template). Passes the owner and a counted copy of its reference at
// +0x40 to 0x1411de900 on the manager, then drops the copy; returns the call's answer.
bool CombatPathT_QueueRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw(CountedArgumentOwner40* owner)
{
    CombatPathingRequest* argument = owner->argument;
    if (argument) {
        _InterlockedIncrement(&argument->uiRefCount);
    }
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, owner, &argument);
    CombatPathingRequest* held = argument;
    if (held) {
        held->DecRef();
    }
    return result;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyWithdraw

// @f4 0x14087a300  bscore/BSRandom.h:111
// src: reasoned name. An object whose 32-bit position is valid below 0x7fffffff.
class PositionedValue {
public:
    uint32_t BSRandom_UnsignedInt();  // the position
    bool RandomBool_CombatBehaviorChargingMovement();
};

// Whether the position is valid.
bool PositionedValue::RandomBool_CombatBehaviorChargingMovement()
{
    return BSRandom_UnsignedInt() < 0x7fffffff;
}

// @f4 0x14087a320  bscore/BSRandom.h:121
float BSRandom_Float0To1();

// Whether the given value is at least the number the call returns.
bool RandomBoolChance(float value)
{
    return value >= BSRandom_Float0To1();
}

// @f4 0x14087a550  bssystem/bstfactory.h:100
void BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(uint64_t* next, uint64_t value, uint64_t* count);

bool BSTFactoryManager_RegisterFactory_CombatObjectBase(uint64_t* object, uint64_t source, uint64_t count)
{
    BSTScatterTableBase_SetAtImpl_CombatObjectBase_512(object + 1, source, &count);
    return true;
}

// @f4 0x14087a570  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_CombatDelegateBase {
// Resizes a scatter table and re-inserts the occupied entries of the old table.
// src: PDB 1.10.155 (BSTScatterTableBase<...>::Rehash)

extern unsigned char MemoryManager_Instance_cbuffer[];  // memory manager buffer
extern unsigned MemoryManager_Instance_uiinitFence;         // memory manager init fence

void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);                         // MemoryManager::UpdateInitState
void* MemoryManager_Allocate(void* buffer, size_t bytes, unsigned align, bool aligned); // MemoryManager::Allocate
void MemoryManager_Deallocate(void* buffer, const void* memory, bool aligned);        // MemoryManager::Deallocate
void BSCRC32_GenerateCRC_2(unsigned* crc, unsigned key, unsigned seed);            // BSCRC32::GenerateCRC
void BSTScatterTableKernel_SetAt_BSTSmallArray_CombatDelegateBase_2_BSTScatterTableHeapAllocator(void* table, void* entries, unsigned crc, void* entry); // SetAt

// BSTScatterTableEntry<unsigned, BSTSmallArray<CombatDelegateBase, 2> *, ...>  src: PDB 1.10.155
struct RehashEntry
{
    unsigned Key;
    void* Value;
    RehashEntry* pNext;
};

// BSTScatterTableBase<...>  src: PDB 1.10.155
struct RehashTable
{
    unsigned char gap0;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    unsigned char gap10[0x10];
    RehashEntry* pTable;
};

void BSTScatterTableBase_Rehash_CombatDelegateBase(RehashTable* table)
{
    unsigned uiSize = table->uiSize;
    RehashEntry* pTable = table->pTable;
    unsigned newSize = uiSize ? 2 * uiSize : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    RehashEntry* newTable = (RehashEntry*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, (size_t)newSize * 24, 0, false);
    table->uiSize = newSize;
    table->uiFree = newSize;
    table->pTable = newTable;
    table->uiLastFree = newSize;

    if (newTable != nullptr && newSize != 0)
    {
        RehashEntry** pNext = &newTable->pNext;
        do
        {
            *pNext = nullptr;
            pNext += 3;
            --newSize;
        } while (newSize != 0);
    }

    if (pTable != nullptr)
    {
        for (RehashEntry* entry = pTable; uiSize != 0; ++entry)
        {
            --uiSize;
            if (entry->pNext != nullptr)
            {
                unsigned crc;
                BSCRC32_GenerateCRC_2(&crc, entry->Key, 0);
                BSTScatterTableKernel_SetAt_BSTSmallArray_CombatDelegateBase_2_BSTScatterTableHeapAllocator(table, table->pTable, crc, entry);
            }
        }

        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_CombatDelegateBase

// @f4 0x14087a680  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_CombatObjectBase_512 {

struct InlineTable
{
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    TableEntry* sentinel;
    TableEntry inlineEntries[512];
    TableEntry* entries;

    void BSTScatterTableBase_Rehash_CombatObjectBase_512();
};

uint32_t* BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
void BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(InlineTable* table, TableEntry* entries, uint32_t hash, const TableEntry* source);

void InlineTable::BSTScatterTableBase_Rehash_CombatObjectBase_512()
{
    uint32_t oldCount = capacity;
    TableEntry* oldEntry = entries;
    uint32_t newCapacity = oldCount ? oldCount * 2 : 512;
    TableEntry* newEntries = reinterpret_cast<TableEntry*>(reinterpret_cast<uintptr_t>(this) + offsetof(InlineTable, inlineEntries));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeIndex = newCapacity;
    if (newEntries)
    {
        for (uint32_t remaining = newCapacity; remaining; --remaining, ++newEntries)
            newEntries->next = 0;
    }

    if (oldEntry && oldCount)
    {
        do
        {
            --oldCount;
            if (oldEntry->next)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, oldEntry->key, 0);
                BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_2(this, entries, hash, oldEntry);
            }
            ++oldEntry;
        } while (oldCount);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_CombatObjectBase_512

// @f4 0x14087a730  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSTTuple_uchar {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_BSTTuple_uchar
{
    unsigned int key;
    unsigned int pad04;
    Entry_BSTScatterTableBase_Rehash_BSTTuple_uchar* next;
};

struct Table_BSTScatterTableBase_Rehash_BSTTuple_uchar
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BSTTuple_uchar* entries;
};

void BSTScatterTableKernel_SetAt_BSTTuple_uchar_bool_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_BSTTuple_uchar* table, Entry_BSTScatterTableBase_Rehash_BSTTuple_uchar* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BSTTuple_uchar* source);

void BSTScatterTableBase_Rehash_BSTTuple_uchar(Table_BSTScatterTableBase_Rehash_BSTTuple_uchar* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BSTTuple_uchar* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BSTTuple_uchar* entries = (Entry_BSTScatterTableBase_Rehash_BSTTuple_uchar*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BSTTuple_uchar), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_BSTTuple_uchar* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BSTTuple_uchar_bool_BSTScatterTableHeapAllocator(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSTTuple_uchar

// @f4 0x14087aa20  bscore/BSTArray.inl:1040
// 0x18-byte array element.
struct Item
{
    uint8_t bytes[0x18];
};

// Small-buffer allocator: two items inline, heap block once grown (top bit of the capacity word marks inline).
struct SmallArrayAllocator
{
    uint32_t capacity;
    uint32_t pad04;
    union
    {
        void* heap;
        uint8_t local[2 * sizeof(Item)];
    };  // 0x08

    void* GetData() { return (capacity & 0x80000000) ? local : heap; }
};

// BSTSmallArray of 0x18-byte items.
struct SmallItemArray : SmallArrayAllocator
{
    BSTArrayBase base;  // 0x38

    void BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_Remove(uint32_t index, uint32_t count);
};

// Removes count items starting at index, shifting the rest down.
void SmallItemArray::BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_Remove(uint32_t index, uint32_t count)
{
    if (count == base.size)
    {
        if (GetData())
            base.size = 0;
    }
    else
    {
        uint32_t tailCount = base.size - index - count;
        base.MoveItems(GetData(), index, index + count, tailCount, sizeof(Item));
        base.size -= count;
    }
}

// @f4 0x14087aaa0  bscore/BSTArray.inl:1040
void BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}

// @f4 0x14087ab00  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BSTSmallArray {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSTSmallArray(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_BSTSmallArray(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BSTSmallArray(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BSTSmallArray

// @f4 0x14087ab50  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BSTSmallArray {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool BSTScatterTableKernel_ConditionalRemoveAt_BSTSmallArray(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool BSTScatterTableKernel_Remove_BSTSmallArray(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::BSTScatterTableKernel_Remove_BSTSmallArray(Entry* apTable, uint32_t auiHashValue, const uint32_t& aKey)
{
    Pair functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSTSmallArray(apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BSTSmallArray

// @f4 0x14087ab70  bscore/BSTArray.inl:1076
namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_RemoveAt {

// The block of a BSTArray that keeps up to N bytes of elements inside the object.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return local ? static_cast<void*>(localData) : heapData; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heapData;
        char localData[N];
    };
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->GetData())); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x14087ab70
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->GetData()) + index);
}

template BSTArrayIterator<CombatDelegateBase> BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48 > >::RemoveAt(BSTArrayIterator<CombatDelegateBase>);
}   // namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_RemoveAt

// @f4 0x14087ac10  bscore/BSTArray.inl:1076
namespace ns_BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_RemoveAt {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_RemoveAt(Iterator pos);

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

Iterator PointerArray::BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_RemoveAt(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_RemoveAt

// @f4 0x14087acb0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_RemoveFast_CombatProblematicTargets_Target_BSTArrayIterator {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveFast_CombatProblematicTargets_Target_BSTArrayIterator(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveFast_CombatProblematicTargets_Target_BSTArrayIterator(Iterator aWhere)
{
    uint32_t index = IndexOf(aWhere);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_RemoveFast_CombatProblematicTargets_Target_BSTArrayIterator

// @f4 0x14087ad40  bscore/BSTArray.inl:1146
void BSTArray_RemoveFast_CombatProblematicTargets_Target_uint(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}

// @f4 0x14087ada0  bscore/BSTArray.h:588
// Removes the first element of an array of 32-bit values (clearing it when that was the only one).

struct UInt32Array
{
	void BSTArray_RemoveFirst_BSPointerHandle();

	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10
};

void UInt32Array::BSTArray_RemoveFirst_BSPointerHandle()
{
	if (base.size == 1) {
		if (allocator.data)
			base.size = 0;
	} else {
		base.MoveItems(allocator.data, 0, 1, base.size - 1, sizeof(uint32_t));
		--base.size;
	}
}

// @f4 0x14087adf0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_CombatNavmeshSearchNode {

// A stand-in for AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle> (104 bytes, read from the page size).  src: reasoned
struct AStarNodeCombatNavmeshSearchNodeBSFastNavmeshEdgeHandleItem {
    uint8_t bytes[0x68];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<AStarNodeCombatNavmeshSearchNodeBSFastNavmeshEdgeHandleItem, BSTObjectArenaHeapAlloc, 512>::RemoveHeadPage(bool abFreeMemory)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (abFreeMemory) {
        Deallocate(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_CombatNavmeshSearchNode

// @f4 0x14087ae70  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BSTSmallArray {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_BSTSmallArray(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_BSTSmallArray(UnkMap* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSTSmallArray(map, map->entries, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BSTSmallArray

// @f4 0x14087aef0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_CombatNavmeshSearchNode {
// One 0x68-byte pooled item.
struct PoolItem
{
    uint8_t data[0x68];
};

// A block of 512 items followed by the link to the next block.
struct PoolBlock
{
    PoolItem items[512];
    PoolBlock* next;  // 0xd000
};

// Pool that hands out items from chained blocks, reusing freed blocks first.
struct ItemPool
{
    void* owner;              // 0x00
    PoolBlock** tailLink;     // 0x08
    PoolBlock* currentBlock;  // 0x10
    PoolBlock* freeBlocks;    // 0x18
    PoolItem* cursor;         // 0x20
    PoolBlock* firstBlock;    // 0x28
    uint32_t count;           // 0x30

    PoolItem* BSTObjectArena_Reserve_CombatNavmeshSearchNode();
};

PoolBlock* BSTObjectArenaHeapAlloc_Allocate(ItemPool* pool, uint32_t size);

// Returns the next free item, starting a new block when the current one is full.
PoolItem* ItemPool::BSTObjectArena_Reserve_CombatNavmeshSearchNode()
{
    if (!currentBlock || cursor == currentBlock->items + 512)
    {
        PoolBlock* block = freeBlocks;
        if (block)
            freeBlocks = block->next;
        else
            block = BSTObjectArenaHeapAlloc_Allocate(this, sizeof(PoolBlock));
        if (block)
        {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }
        currentBlock = block;
        cursor = block->items;
        if (!firstBlock)
            firstBlock = block;
    }
    PoolItem* item = cursor;
    ++count;
    cursor = item + 1;
    return item;
}
}   // namespace ns_BSTObjectArena_Reserve_CombatNavmeshSearchNode

// @f4 0x14087afd0  game/ai/combat/CombatSharedPath.inl:198
namespace ns_CombatSharedPathT_CombatCoveredPath_RetryPath {
extern float AITimer_fTimer;

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    char pad1[0x14];        // Q4 debt (0x00-0x13)
    int f14;                // +0x14
    char pad2[0x10];        // Q4 debt (0x18-0x27)
    float f28;              // +0x28
    float f2c;              // +0x2c
    char pad3[0x88];        // Q4 debt (0x30-0xb7)
    int fB8;                // +0xb8 state

    void CombatSharedPathT_CombatCoveredPath_RetryPath();
};

extern bool CombatPath_CanRetryPath(Cls*);
extern bool CombatPath_StartRetryWaitTimer(Cls*);
extern void CombatPath_SetState(Cls*, int);
extern void CombatCoveredPath_Repath(Cls*);

void Cls::CombatSharedPathT_CombatCoveredPath_RetryPath()
{
    if (fB8 == 9 || CombatPath_CanRetryPath(this)) {
        if (fB8 == 7) {
            int six = 6;
            bool b = CombatPath_StartRetryWaitTimer(this);
            int s = b ? 9 : six;
            int arg = six;
            if (s != six) {
                arg = f14;
            }
            CombatPath_SetState(this, arg);
            fB8 = s;
        } else {
            float d = AITimer_fTimer - f28;
            if (d >= f2c) {
                CombatCoveredPath_Repath(this);
            }
        }
    } else {
        int six = 6;
        CombatPath_SetState(this, six);
        fB8 = six;
    }
}
}   // namespace ns_CombatSharedPathT_CombatCoveredPath_RetryPath

// @f4 0x14087b090  game/ai/combat/CombatSharedPath.inl:198
namespace ns_CombatSharedPathT_CombatPath_RetryPath {
struct Object;

struct Object
{
	char pad00[0x14];
	unsigned int u14;
	char pad18[0x10];
	float f28;
	float f2c;
	char pad30[0x50];
	unsigned int u80;
};

extern float AITimer_fTimer;
unsigned char CombatPath_CanRetryPath();
void CombatPath_SetState(Object*, unsigned int);
unsigned char CombatPath_StartRetryWaitTimer(Object*);
void CombatPath_Repath(Object*);

void CombatSharedPathT_CombatPath_RetryPath(Object* apThis)
{
	if (apThis->u80 != 9)
	{
	unsigned char canRetryPath = CombatPath_CanRetryPath();
	if (!(unsigned char)canRetryPath)
	{
	CombatPath_SetState(apThis, 6);
	apThis->u80 = 6;
	return;
	}
	}
	if (apThis->u80 == 7)
	{
	unsigned char startRetryWaitTimer = CombatPath_StartRetryWaitTimer(apThis);
	unsigned int v0 = (unsigned char)startRetryWaitTimer ? 9 : 6;
	unsigned int u142;
	u142 = 6;
	if ((v0) != 6)
	{
	u142 = apThis->u14;
	}
	CombatPath_SetState(apThis, u142);
	apThis->u80 = v0;
	return;
	}
	float f282 = AITimer_fTimer - apThis->f28;
	if ((f282) >= apThis->f2c)
	{
	CombatPath_Repath(apThis);
	}
}
}   // namespace ns_CombatSharedPathT_CombatPath_RetryPath

// @f4 0x14087b190  game/ai/combat/CombatBehaviorFlowControl.inl:299
namespace ns_CombatBehaviorDynamicSelector_ConditionalChildSelector_SaveGame {
struct BGSSaveFormBuffer {
    uint64_t unk00;
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};


struct Record {
    uint64_t unk00;
    void* link;
    uint32_t id;
    float value;
    AITimer sub;

    void CombatBehaviorDynamicSelector_ConditionalChildSelector_SaveGame(BGSSaveFormBuffer* buffer);
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* buffer, uint32_t size);
void AITimer_SaveGame(AITimer* sub, BGSSaveFormBuffer* buffer);
void CombatBehaviorThread_Save(BGSSaveFormBuffer* buffer, void* link);

static inline void WriteDword(BGSSaveFormBuffer* b, uint32_t v)
{
    uint32_t end = b->iBufferPosition + 4;
    if (end > b->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(b, end);
    *(uint32_t*)(b->Buffer + b->iBufferPosition) = v;
    b->iBufferPosition = end;
}

static inline void WriteFloat(BGSSaveFormBuffer* b, float v)
{
    uint32_t end = b->iBufferPosition + 4;
    if (end > b->iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(b, end);
    *(float*)(b->Buffer + b->iBufferPosition) = v;
    b->iBufferPosition = end;
}

void Record::CombatBehaviorDynamicSelector_ConditionalChildSelector_SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    WriteDword(apSaveGameBuffer, id);
    WriteFloat(apSaveGameBuffer, value);
    AITimer_SaveGame(&sub, apSaveGameBuffer);
    CombatBehaviorThread_Save(apSaveGameBuffer, link);
}
}   // namespace ns_CombatBehaviorDynamicSelector_ConditionalChildSelector_SaveGame

// @f4 0x14087b230  game/ai/combat/CombatBehaviorFlowControl.inl:113
namespace ns_CombatBehaviorFallbackSelector_NextChildSelector_SaveGame {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t newCapacity);

// A growable byte buffer: element size four, capacity and length both in bytes.
// src: reasoned name
struct GrowBuffer {
    void* unknown0;     // +0x00
    uint8_t* data;      // +0x08
    uint32_t capacity;  // +0x10
    uint32_t length;    // +0x14
};

// Appends the four-byte value stored after the source's first field.
// src: reasoned name
void AppendValue(uint32_t* source, GrowBuffer* apSaveGameBuffer)
{
    uint32_t value = source[1];
    uint32_t newLength = apSaveGameBuffer->length + 4;
    if (newLength > apSaveGameBuffer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newLength);
    *reinterpret_cast<uint32_t*>(apSaveGameBuffer->data + apSaveGameBuffer->length) = value;
    apSaveGameBuffer->length = newLength;
}
}   // namespace ns_CombatBehaviorFallbackSelector_NextChildSelector_SaveGame

// @f4 0x14087b280  game/ai/combat/CombatBehaviorTreeNode.inl:357
namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorContextChargingMovement {
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextChargingMovement>::SaveGame  // src: PDB 1.10.155
// Saves the active movement context on top of the behavior thread's stack.

extern "C" void CombatBehaviorContextChargingMovement_SaveGame(unsigned char* apContext, void* apSaveGameBuffer); // src: PDB 1.10.155 : CombatBehaviorContextChargingMovement::SaveGame

struct CombatBehaviorThread // src: PDB 1.10.155 (private: not in shared headers)
{
    unsigned char* pBuffer;          // +0x000
    unsigned char pad08[0x118];      // +0x008
    unsigned int   uiStackPosition;  // +0x120
};

void CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorContextChargingMovement(void* apThis, CombatBehaviorThread* apThread, void* apSaveGameBuffer)
{
    (void)apThis;
    CombatBehaviorContextChargingMovement_SaveGame(&apThread->pBuffer[apThread->uiStackPosition], apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorContextChargingMovement

// @f4 0x14087b2a0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorChildSelector_RandomChanceChildSelector {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct CombatBehaviorThread {
    char* Stack_pBuffer;           // 000
    uint32_t Stack_uiBufferSize;       // 008
    uint32_t Stack_uiSize;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t uiStackPosition;  // 120  byte offset of the marked entry
};

void RandomChanceChildSelector_SaveGame(void* entry, void* argument);  // works on the entry with the argument

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Passes the 4 bytes
// after the marked entry's start and the argument to 0x1410c3af0.
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorChildSelector_RandomChanceChildSelector(void* owner, CombatBehaviorThread* apThread, void* apSaveGameBuffer)
{
    RandomChanceChildSelector_SaveGame(apThread->Stack_pBuffer + (static_cast<uint64_t>(apThread->uiStackPosition) + 4), apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorChildSelector_RandomChanceChildSelector

// @f4 0x14087b2c0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorDynamicSelector {
void CombatBehaviorDynamicSelector_ConditionalChildSelector_SaveGame(uint64_t address, void* context);

struct CombatBehaviorThread
{
    uint64_t Stack_pBuffer;
    uint8_t unknown008[0x118];
    uint32_t uiStackPosition;
};

void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorDynamicSelector(void* object, CombatBehaviorThread* apThread, void* apSaveGameBuffer)
{
    CombatBehaviorDynamicSelector_ConditionalChildSelector_SaveGame(apThread->uiStackPosition + apThread->Stack_pBuffer, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorDynamicSelector

// @f4 0x14087b2e0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFallbackSelector_NextChildSelector {
struct CombatBehaviorThread
{
    const uint8_t* Stack_pBuffer;
    uint8_t readerState[0x118];
    uint32_t uiStackPosition;
};

struct BGSSaveFormBuffer
{
    void* allocator;
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer* output, uint32_t capacity);

struct RecordCopier
{
    void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFallbackSelector_NextChildSelector(const CombatBehaviorThread& input, BGSSaveFormBuffer& output);
};

void RecordCopier::CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFallbackSelector_NextChildSelector(const CombatBehaviorThread& apThread, BGSSaveFormBuffer& apSaveGameBuffer)
{
    const uint32_t newSize = apSaveGameBuffer.iBufferPosition + sizeof(uint32_t);
    uint32_t value;
    memcpy(&value, apThread.Stack_pBuffer + apThread.uiStackPosition + 4, sizeof(value));
    if (newSize > apSaveGameBuffer.iBufferSize)
    {
        BGSSaveGameBuffer_ExpandBuffer(&apSaveGameBuffer, newSize);
    }
    memcpy(apSaveGameBuffer.Buffer + apSaveGameBuffer.iBufferPosition, &value, sizeof(value));
    apSaveGameBuffer.iBufferPosition = newSize;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFallbackSelector_NextChildSelector

// @f4 0x14087b340  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_SaveGame {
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

// src: RTTI (class key)
class CombatObject;
// class key unknown (no RTTI)

// Saves and loads combat objects by id.  src: modding community (Buffout 4 PDB)
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    // CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save  // src: modding community (Buffout 4 PDB)
    static void CombatObjectT_Save_CombatObject(BGSSaveGameBuffer* buffer, CombatObject* object);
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
class CombatBehaviorAOEAttack {
public:
    CombatObject* combatObject00;
    CombatObject* combatObject08;
    AITimer aiTimer10;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorAOEAttack's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorAOEAttack>::SaveGame(CombatBehaviorThread* apThread, BGSSaveFormBuffer* apSaveGameBuffer)
{
    CombatBehaviorAOEAttack* object = apThread->GetObject<CombatBehaviorAOEAttack>();
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save_CombatObject(apSaveGameBuffer, object->combatObject00);
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save_CombatObject(apSaveGameBuffer, object->combatObject08);
    object->aiTimer10.AITimer_SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_SaveGame
