// Functions of game/ai/combat/CombatBehaviorUseCover in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint2.h"
#include <intrin.h>
#include <new>
#include <float.h>
#include <string.h>
#include "BSTArray.h"
#include <cstdint>
#include "BSFixedString.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <windows.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "shared/AStarNode.h"
#include "shared/BGSSaveGameBuffer.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "shared/BSPathingRequest.h"
#include "shared/BSPathingSearchParameters.h"
#include "shared/BehaviorThread.h"
#include "shared/Blob.h"
#include "shared/CombatBehaviorStack.h"
#include "shared/CombatObjectBase.h"
#include "shared/CombatPathBuilder.h"
#include "shared/CombatPathingGoalPolicy.h"
#include "shared/CombatPathingSearchPolicy.h"
#include "shared/CombatPathingSearchPolicyCharge.h"
#include "shared/CombatPathingSearchPolicyCovered.h"
#include "shared/CombatPathingSearchPolicyDistract.h"
#include "shared/CombatPathingSearchPolicyFlank.h"
#include "shared/CombatPathingSearchPolicyTunnel.h"
#include "shared/CombatPathingSearchPolicyWithdraw.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/KeyObject.h"
#include "shared/PopStackObject.h"
#include "shared/FixedString.h"
#include "shared/CombatPathDestinationNone.h"
#include "shared/BehaviorFrame.h"
#include "shared/BehaviorFrames.h"
#include "NiPointer.h"
#include "BSPointerHandle.h"
#include "Actor.h"
#include "shared/BSPathingLockData.h"
#include "shared/BSPathingActorAttributes.h"
#include "shared/BSPathingSolution.h"
#include "shared/CombatPathDestination.h"
#include "fields/CombatBehaviorThread.h"
#include "types/BSNavmesh.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatBehaviorContextFlee.h"
#include "types/CombatBehaviorContextCover.h"
#include "types/BGSLoadGameBuffer.h"
#include "shared/CombatPathingGoalPolicyFindCover.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "types/CombatObjectSaveLoadManager.h"
#include "types/BSPathingStreamWrite.h"
#include "types/CombatConnectedCoverLocation.h"
#include "AITimer.h"
#include "types/IMovementParameters.h"
#include "types/BSPathingStart.h"
#include "types/BSPathingGoal.h"
#include "types/BSPathingSearchAreaRestrictions.h"
#include "types/BSPathingRestrictions.h"
#include "types/MeanderSettingsData.h"
#include "types/CombatObjectSharedSaveLoadManager.h"
#include "enums/BSCRC32.h"

// @f4 0x1411d00a0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatBehaviorUseCover {
struct Object;

struct Object
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindFlankCover(void*);

void CombatPathT_CreateRequest_CombatBehaviorUseCover(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindFlankCover(&apArg1->md0);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatBehaviorUseCover

// @f4 0x1411d00b0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
struct Object;

struct Object
{
    uint8_t pad0[0x98];
    unsigned char m98; // +0x98
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindFlankCover(void*);

void CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindFlankCover(&apArg1->m98);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d00c0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
struct Object;

struct Object
{
    uint8_t pad0[0x78];
    unsigned char m78; // +0x78
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindFlankCover(void*);

void CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindFlankCover(&apArg1->m78);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d00d0  game/ai/combat/CombatPath.h:276
namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
struct Object;

struct Object
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
};

void CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindFlankCover(void*);

void CombatPathT_CreateRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(Object* apArg1)
{
    CombatPathRequestGeneric_CreateRequest_CombatPathingGoalPolicyFindFlankCover(&apArg1->m40);
}
}   // namespace ns_CombatPathT_CreateRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d00e0  game/ai/combat/CombatBlackboard.inl:706
// Does nothing (an empty override or callback).
void CombatBehaviorStaticBlackboardBase_DeallocateBuffer_CombatBehaviorContextCover()
{
}

// @f4 0x1411d00f0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatCoveredPath_CombatBehaviorUseCover(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411d0110  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatSharedPathT_CombatPath_CombatBehaviorUseCover(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411d0130  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411d0150  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatPath_CombatPathingGoalPolicyFindFlankCover_CombatPathDestinationNone(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411d0170  bssystem/bstcreatefactory.h:111
// An object owned through a pointer and destroyed through its virtual destructor.
class OwnedObject
{
public:
    virtual ~OwnedObject();
};

// src: reasoned name (deletes the object it is given through its virtual destructor)
void DeleteOwnedObject(void* owner, OwnedObject* object)
{
    delete object;
}

// @f4 0x1411d0190  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatChangePositionPathController(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411d01b0  bssystem/bstcreatefactory.h:111
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_Destroy_CombatFindCoverPathSpeedController(void*, CombatObjectBase* product)
{
    delete product;
}
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x1411d01d0  bscore/BSTArray.inl:1452
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_CombatConnectedCoverLocation()
{
}

// @f4 0x1411d01e0  game/ai/AITimer.h:36
namespace ns_AITimer_ElapsedTimePercent {
extern "C" float real_ff7fffff;
extern "C" float AITimer_fTimer;


extern "C" float AITimer_ElapsedTimePercent(const AITimer* self)
{
    float threshold = real_ff7fffff;
    float val42 = self->fTargetTime;

    if (val42 > threshold)
    {
        float val02 = self->fStartTime;
        float v_const = AITimer_fTimer;
        return (v_const - val02) / val42;
    }

    return 0.0f;
}
}   // namespace ns_AITimer_ElapsedTimePercent

// @f4 0x1411d0210  game/ai/combat/CombatBehaviorFlowControl.inl:29
namespace ns_CombatBehaviorChildSelector_RandomChoiceChildSelector_Enter {
// Per-thread context whose name table lives at +0x138.
struct ThreadContext1411d0210 {
    uint8_t unknown000[0x138];
    void* nameTable;
};

extern __declspec(thread) ThreadContext1411d0210* CombatBehaviorController_pCurrentThread; // current thread's context

int RandomChoiceChildSelector_SelectChild(const char* name, void* table, int length);
void CombatBehaviorThread_Descend_uint(ThreadContext1411d0210* context, int index);
void CombatBehaviorThread_SetFailed(ThreadContext1411d0210* context, bool flag);
void CombatBehaviorThread_Ascend(ThreadContext1411d0210* context);

// Looks up the name (skipping its one-character prefix) in the current context's table and selects it; an unknown
// name falls back to the default entry.
void CombatBehaviorChildSelector_RandomChoiceChildSelector_Enter(const char* prefixedName)
{
    void* table = CombatBehaviorController_pCurrentThread->nameTable;
    int index = RandomChoiceChildSelector_SelectChild(prefixedName + 1, table, -1);
    if (index != -1) {
        CombatBehaviorThread_Descend_uint(CombatBehaviorController_pCurrentThread, index);
        return;
    }
    CombatBehaviorThread_SetFailed(CombatBehaviorController_pCurrentThread, true);
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorChildSelector_RandomChoiceChildSelector_Enter

// @f4 0x1411d0270  game/ai/combat/CombatBehaviorFlowControl.inl:79
namespace ns_CombatBehaviorFallbackSelector_RandomChanceChildSelector_Enter {
struct BehaviorThreadContext_1411d0270 {
    char pad000[0x138];
    void* data;                 // 0x138
};

struct Node_1411d0270 {
    uint32_t pad00;
    uint32_t key[1];            // 0x04
    uint32_t index;             // 0x08

    void CombatBehaviorFallbackSelector_RandomChanceChildSelector_Enter();
};

extern __declspec(thread) BehaviorThreadContext_1411d0270* CombatBehaviorController_pCurrentThread;

uint32_t RandomChanceChildSelector_SelectChild(void* key, void* data, uint32_t index);
void CombatBehaviorThread_Descend_uint(void* context, uint32_t index);
void CombatBehaviorThread_SetFailed(void* context, bool failed);
void CombatBehaviorThread_Ascend(void* context);

void Node_1411d0270::CombatBehaviorFallbackSelector_RandomChanceChildSelector_Enter()
{
    uint32_t i = index;
    void* data = CombatBehaviorController_pCurrentThread->data;
    index = RandomChanceChildSelector_SelectChild(key, data, i);
    if (index != 0xffffffff) {
        CombatBehaviorThread_Descend_uint(CombatBehaviorController_pCurrentThread, index);
        return;
    }
    CombatBehaviorThread_SetFailed(CombatBehaviorController_pCurrentThread, true);
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorFallbackSelector_RandomChanceChildSelector_Enter

// @f4 0x1411d0390  game/ai/combat/CombatBehaviorTreeNode.inl:214
namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorMemberFunc_CombatBehaviorContextCover {
typedef uint64_t code_t(...);


extern __declspec(thread) uint8_t CombatBehaviorController_pCurrentThread;
void CombatBehaviorThread_Ascend(int64_t a1);
void CombatBehaviorThread_Descend_uint(int64_t a1,uint32_t a2);

void CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorMemberFunc_CombatBehaviorContextCover(int64_t self,int64_t apThread)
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
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorMemberFunc_CombatBehaviorContextCover

// @f4 0x1411d0430  game/ai/combat/CombatBehaviorTreeNode.inl:214
namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorUnaryExpression_CombatBehaviorContextCover {
typedef uint64_t code_t(...);


extern __declspec(thread) uint8_t CombatBehaviorController_pCurrentThread;
void CombatBehaviorThread_Ascend(int64_t a1);
void CombatBehaviorThread_Descend_uint(int64_t a1,uint32_t a2);

void CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorUnaryExpression_CombatBehaviorContextCover(int64_t self,int64_t apThread)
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
  if (c3 == '\0') {
    CombatBehaviorThread_Descend_uint(apThread,0);
    return;
  }
  if (*(char *)(self + 0x30) != '\0') {
    *(uint32_t *)&((fields::CombatBehaviorThread *)apThread)->eStatus = 1;
  }
  CombatBehaviorThread_Ascend(apThread);
  return;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorUnaryExpression_CombatBehaviorContextCover

// @f4 0x1411d04d0  game/ai/combat/CombatBehaviorTreeNode.inl:260
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextCover_Enter {
struct Info_1411d04d0 {
    uint8_t unk00[0x18];
    uint32_t size;
};

struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;
    uint8_t unk08[4];
    uint32_t Stack_uiSize;
};

struct Element_1411d04d0 {
    float unk00;
    float unk04;
    float unk08;
    float unk0c;
    float unk10;
    float unk14;
    float unk18;
    float unk1c;
    uint16_t unk20;
    uint8_t unk22;
};

struct ObjectPtr {
    CombatBehaviorThread* buffer;
    uint32_t offset;
};

Info_1411d04d0* BSTSingletonImplicit_QInstance_CombatBehaviorContextCover(void* context, CombatBehaviorThread* buffer);
void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread* buffer, uint32_t size);
void CombatStaticBlackboard_ctor_CombatBehaviorContextCover(Element_1411d04d0* element);
void CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextCover(void* context, CombatBehaviorThread* buffer, ObjectPtr location);

void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextCover_Enter(void* context, CombatBehaviorThread* apThread)
{
    Info_1411d04d0* info = BSTSingletonImplicit_QInstance_CombatBehaviorContextCover(context, apThread);
    uint32_t alignedSize = (info->size + 3) & ~3u;
    uint32_t increment = (alignedSize + 0x28) & ~3u;
    uint32_t newSize = apThread->Stack_uiSize + increment;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);

    uint32_t oldSize = apThread->Stack_uiSize;
    apThread->Stack_uiSize = newSize;

    ObjectPtr pcontextPtr;
    pcontextPtr.buffer = apThread;
    pcontextPtr.offset = oldSize;

    Element_1411d04d0* element = reinterpret_cast<Element_1411d04d0*>(apThread->Stack_pBuffer + oldSize);
    if (element != 0)
    {
        CombatStaticBlackboard_ctor_CombatBehaviorContextCover(element);
        element->unk10 = -3.4028234663852886e+38f;
        element->unk14 = -3.4028234663852886e+38f;
        (&element->unk00)[0] = 0.0f;
        element->unk04 = 0.0f;
        element->unk18 = -3.4028234663852886e+38f;
        element->unk08 = 0.0f;
        element->unk0c = 0.0f;
        element->unk1c = -3.4028234663852886e+38f;
        element->unk20 = 0;
        element->unk22 = 0;
    }

    CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextCover(context, apThread, pcontextPtr);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextCover_Enter

// @f4 0x1411d0600  game/ai/combat/CombatBehaviorTreeNode.inl:107
namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorWaitBehindCover {
// CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorWaitBehindCover -- CombatBehaviorTreeNodeObject1<CombatBehaviorWaitBehindCover,
// CombatBehaviorExpression<CombatBehaviorFunc1<float(SettingT<GameSettingCollection>*)>>>,
// virtual function slot 2.  src: RTTI (owner in the symbol registry).
//
// Grows a per-frame node buffer by one 0x20-byte entry and fills the new entry:
// the wait time comes from the node's behaviour callback, the remaining fields
// are zeroed or defaulted.  The final call consumes the completed buffer.

extern "C" {
    void CombatBehaviorStack_CheckBuffer(void* buffer, uint32_t required);
    void CombatBehaviorEventSink_ctor_CombatBehaviorWaitBehindCover(void* item);
    void CombatBehaviorWaitBehindCover_Enter(void* item);
    extern float AITimer_fTimer;
}

// The 0x20-byte record appended to the buffer.
struct WaitBehindCoverNode {
    char       reserved[8];   // +0x00
    uint64_t   endTime;       // +0x08
    uint64_t   startTime;     // +0x10
    float      waitTime;      // +0x18
    float      speed;         // +0x1c
};

// The growable node buffer passed in as the second argument.
struct CombatBehaviorThread {
    char*      Stack_pBuffer;          // +0x00
    char       reserved8[4];  // +0x08 (capacity, managed by the grow helper)
    uint32_t   Stack_uiSize;          // +0x0c  byte offset of the next free slot
    char       reserved10[0x110];
    uint32_t   uiStackPosition;    // +0x120
};

// The behaviour node.  At +0x28 it holds the evaluation callback and at +0x30
// the setting object that is passed to it.
struct BehaviorNode {
    char       reserved[0x28];
    float      (*evaluate)(void* setting);  // +0x28
    void*      setting;                     // +0x30
};

void CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorWaitBehindCover(BehaviorNode* self, CombatBehaviorThread* apThread)
{
    const uint32_t newUsed = apThread->Stack_uiSize + 0x20;
    CombatBehaviorStack_CheckBuffer(apThread, newUsed);

    const uint32_t oldUsed = apThread->Stack_uiSize;
    apThread->Stack_uiSize = newUsed;

    char* const slot = apThread->Stack_pBuffer + oldUsed;
    if (slot != 0) {
        const float value = self->evaluate(self->setting);

        CombatBehaviorEventSink_ctor_CombatBehaviorWaitBehindCover(slot + 1);

        WaitBehindCoverNode* node = reinterpret_cast<WaitBehindCoverNode*>(slot);
        node->endTime = 0;
        node->startTime = 0;
        const float defaultWait = AITimer_fTimer;
        node->speed = value;
        node->waitTime = defaultWait;
    }

    CombatBehaviorWaitBehindCover_Enter(apThread->Stack_pBuffer + apThread->uiStackPosition);
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorWaitBehindCover

// @f4 0x1411d0690  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_Enter_RandomChoiceChildSelector {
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

// src: RTTI (class key)
class CombatBehaviorTreeNode;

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
    uint8_t pad124[0x14];
    CombatBehaviorTreeNode* activeNode;  // src: reasoned (the node that is running)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// The empty first base of a behavior (the selector sits at offset 1).  src: reasoned
class CombatBehaviorBase {
};

// Picks which child of a node runs next.  src: modding community (Buffout 4 PDB)
class RandomChoiceChildSelector {
public:
    // RandomChoiceChildSelector::SelectChild(CombatBehaviorTreeNode*,uint)  // src: modding community (Buffout 4 PDB)
    uint32_t RandomChoiceChildSelector_SelectChild(CombatBehaviorTreeNode* node, uint32_t previous);
    uint32_t SelectChild(CombatBehaviorTreeNode* node, uint32_t previous) { return RandomChoiceChildSelector_SelectChild(node, previous); }
};

// A behavior that runs the child its selector picks; it fails when there is none.  src: RTTI
template <class Selector>
class CombatBehaviorChildSelector : public CombatBehaviorBase, public Selector {
public:
    // Picks a child and enters it, or fails.  src: reasoned
    void Enter()
    {
        uint32_t child = SelectChild(CombatBehaviorController_pCurrentThread->activeNode, 0xFFFFFFFF);
        if (child != 0xFFFFFFFF) {
            CombatBehaviorController_pCurrentThread->CombatBehaviorThread_Descend_uint(child);
        } else {
            CombatBehaviorController_pCurrentThread->CombatBehaviorThread_SetFailed(true);
            CombatBehaviorController_pCurrentThread->CombatBehaviorThread_Ascend();
        }
    }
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
void CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<RandomChoiceChildSelector>>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorChildSelector<RandomChoiceChildSelector>))) CombatBehaviorChildSelector<RandomChoiceChildSelector>;
    thread->GetObject<CombatBehaviorChildSelector<RandomChoiceChildSelector>>()->Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_Enter_RandomChoiceChildSelector

// @f4 0x1411d0720  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_Enter_CombatBehaviorFallbackSelector_RandomChanceChildSelector {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorFallbackSelector_RandomChanceChildSelector_Enter(void* self);

struct Cls_1411d0720 {
    uint8_t* data;
    uint8_t unk08[0x4];
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter_CombatBehaviorFallbackSelector_RandomChanceChildSelector(Cls_1411d0720* self, Cls_1411d0720* apThread)
{
    uint32_t newSize = apThread->size + 0xC;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);
    uint32_t oldSize = apThread->size;
    apThread->size = newSize;
    uint8_t* p = apThread->data + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p + 4) = 0;
        *reinterpret_cast<uint32_t*>(p + 8) = 0xFFFFFFFF;
    }
    CombatBehaviorFallbackSelector_RandomChanceChildSelector_Enter(apThread->data + apThread->unk120);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_Enter_CombatBehaviorFallbackSelector_RandomChanceChildSelector

// @f4 0x1411d0770  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAttackFromCover_Enter {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorEventSink_ctor_CombatBehaviorAttackFromCover_CombatSuppressiveFireRequest(void* self);
extern "C" void CombatBehaviorEventSink_ctor_CombatActorHitEvent(void* self);
extern "C" void CombatBehaviorAttackFromCover_Enter(void* self);

struct Container_1411d0770 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_CombatBehaviorAttackFromCover_Enter(Container_1411d0770* self, Container_1411d0770* apThread)
{
    uint32_t newSize = apThread->size + 0x20;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);
    uint32_t oldSize = apThread->size;
    apThread->size = newSize;
    uint8_t* p = apThread->data + oldSize;
    if (p != nullptr) {
        CombatBehaviorEventSink_ctor_CombatBehaviorAttackFromCover_CombatSuppressiveFireRequest(p + 1);
        CombatBehaviorEventSink_ctor_CombatActorHitEvent(p + 2);
        *reinterpret_cast<uint32_t*>(p + 4) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 8) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0xc) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x10) = 0xff7fffff;
        *reinterpret_cast<uint64_t*>(p + 0x18) = 0;
    }
    CombatBehaviorAttackFromCover_Enter(apThread->data + apThread->unk120);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAttackFromCover_Enter

// @f4 0x1411d07f0  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBlindFireFromCover_Enter {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorEventSink_ctor_CombatBehaviorAttackFromCover_CombatSuppressiveFireRequest(void* self);
extern "C" void CombatBehaviorEventSink_ctor_CombatActorHitEvent(void* self);
extern "C" void CombatBehaviorBlindFireFromCover_Enter(void* self);

struct Container_1411d0770 {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_CombatBehaviorBlindFireFromCover_Enter(Container_1411d0770* self, Container_1411d0770* apThread)
{
    uint32_t newSize = apThread->size + 0x20;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);
    uint32_t oldSize = apThread->size;
    apThread->size = newSize;
    uint8_t* p = apThread->data + oldSize;
    if (p != nullptr) {
        CombatBehaviorEventSink_ctor_CombatBehaviorAttackFromCover_CombatSuppressiveFireRequest(p + 1);
        CombatBehaviorEventSink_ctor_CombatActorHitEvent(p + 2);
        *reinterpret_cast<uint32_t*>(p + 4) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 8) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0xc) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x10) = 0xff7fffff;
        *reinterpret_cast<uint64_t*>(p + 0x18) = 0;
    }
    CombatBehaviorBlindFireFromCover_Enter(apThread->data + apThread->unk120);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBlindFireFromCover_Enter

// @f4 0x1411d0870  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorChangeCoverDirection_Enter {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorChangeCoverDirection_Enter(void* pointer);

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

void CombatBehaviorTreeNodeObject_CombatBehaviorChangeCoverDirection_Enter(void* context, CombatBehaviorThread* apThread)
{
    uint32_t nextOffset = apThread->Stack_uiSize + 8;
    CombatBehaviorStack_CheckBuffer(apThread, nextOffset);
    uint32_t currentOffset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = nextOffset;
    Element* element = (Element*)(apThread->Stack_pBuffer + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0xff7fffff;
        element->unknown004 = 0xff7fffff;
    }
    CombatBehaviorChangeCoverDirection_Enter(apThread->Stack_pBuffer + apThread->uiStackPosition);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorChangeCoverDirection_Enter

// @f4 0x1411d08c0  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorChangeCoverPosition_Enter {
// The node keeps a byte buffer, a byte count and an index of its active element.
struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;
    uint8_t pad08[4];
    uint32_t Stack_uiSize;
    uint8_t pad10[0x110];
    uint32_t uiStackPosition;
};

// One record in the node's buffer.
struct BehaviorRecord {
    uint64_t first;
    uint64_t second;
    uint32_t reserved;
    uint32_t minRadius;
    uint32_t maxRadius;
};

extern "C" void CombatBehaviorStack_CheckBuffer(void* node, uint32_t count);
extern "C" void CombatBehaviorChangeCoverPosition_Enter(void* record);

void CombatBehaviorTreeNodeObject_CombatBehaviorChangeCoverPosition_Enter(void* context, CombatBehaviorThread* apThread) {
    uint32_t newCount = apThread->Stack_uiSize + 0x20;
    CombatBehaviorStack_CheckBuffer(apThread, newCount);
    uint32_t oldCount = apThread->Stack_uiSize;
    apThread->Stack_uiSize = newCount;
    uint8_t* fresh = apThread->Stack_pBuffer + oldCount;
    if (fresh) {
        BehaviorRecord* record = (BehaviorRecord*)fresh;
        record->minRadius = 0xff7fffff;
        record->maxRadius = 0xff7fffff;
        record->first = 0;
        record->second = 0;
    }
    CombatBehaviorChangeCoverPosition_Enter((void*)(apThread->Stack_pBuffer + apThread->uiStackPosition));
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorChangeCoverPosition_Enter

// @f4 0x1411d0920  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorChangeCoverStance_Enter {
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
class CombatBehaviorChangeCoverStance {
public:
    // The data it keeps on the behavior stack (4 bytes).  src: reasoned
    struct Context {
    };

    // CombatBehaviorChangeCoverStance::Enter  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorChangeCoverStance_Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorChangeCoverStance>::Enter(CombatBehaviorThread* apThread)
{
    apThread->stack.Allocate<CombatBehaviorChangeCoverStance::Context>();
    apThread->GetObject<CombatBehaviorChangeCoverStance>()->CombatBehaviorChangeCoverStance_Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorChangeCoverStance_Enter

// @f4 0x1411d0960  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCoverAdvance_Enter {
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

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// A behavior that advances from cover to cover.  src: RTTI (name); layout src: reasoned
class CombatBehaviorCoverAdvance {
public:
    CombatBehaviorCoverAdvance() : startTime(-FLT_MAX), endTime(-FLT_MAX), distance(-1.0f) {}

    // CombatBehaviorCoverAdvance::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorCoverAdvance_Enter();
    void Enter() { CombatBehaviorCoverAdvance_Enter(); }

    CombatPointer first;
    CombatPointer second;
    CombatPointer third;
    CombatPointer fourth;
    CombatPointer fifth;
    float startTime;
    float endTime;
    float distance;
    uint8_t pad34[4];  // src: reasoned (not set by the constructor)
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
void CombatBehaviorTreeNodeObject<CombatBehaviorCoverAdvance>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorCoverAdvance))) CombatBehaviorCoverAdvance;
    thread->GetObject<CombatBehaviorCoverAdvance>()->Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCoverAdvance_Enter

// @f4 0x1411d09d0  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCoverFlank_Enter {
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

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// A behavior that flanks from cover.  src: RTTI (name); layout src: reasoned
class CombatBehaviorCoverFlank {
public:
    CombatBehaviorCoverFlank() : startTime(-FLT_MAX), endTime(-FLT_MAX), distance(-1.0f) {}

    // CombatBehaviorCoverFlank::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorCoverFlank_Enter();
    void Enter() { CombatBehaviorCoverFlank_Enter(); }

    CombatPointer first;
    CombatPointer second;
    CombatPointer third;
    CombatPointer fourth;
    CombatPointer fifth;
    float startTime;
    float endTime;
    float distance;
    uint8_t pad34[4];  // src: reasoned (not set by the constructor)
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
void CombatBehaviorTreeNodeObject<CombatBehaviorCoverFlank>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorCoverFlank))) CombatBehaviorCoverFlank;
    thread->GetObject<CombatBehaviorCoverFlank>()->Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCoverFlank_Enter

// @f4 0x1411d0a40  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCoverPairedRush_Enter {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorCoverPairedRush_Enter(void* self);

struct CombatBehaviorTreeNodeObject_CombatBehaviorFallbackToRanged_Enter_Struct
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[0x22];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_CombatBehaviorCoverPairedRush_Enter(CombatBehaviorTreeNodeObject_CombatBehaviorFallbackToRanged_Enter_Struct* self, CombatBehaviorTreeNodeObject_CombatBehaviorFallbackToRanged_Enter_Struct* apThread)
{
    uint32_t newSize = apThread->unk0c + 0x10;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);
    uint32_t oldSize = apThread->unk0c;
    apThread->unk0c = newSize;
    uint8_t* slot = reinterpret_cast<uint8_t*>(apThread->unk00) + oldSize;
    if (slot != nullptr)
    {
        *reinterpret_cast<uint64_t*>(slot) = 0;
        *reinterpret_cast<uint32_t*>(slot + 8) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(slot + 0xc) = 0xff7fffff;
    }
    uint32_t offset = apThread->unk120;
    void* target = reinterpret_cast<uint8_t*>(apThread->unk00) + offset;
    CombatBehaviorCoverPairedRush_Enter(target);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCoverPairedRush_Enter

// @f4 0x1411d0aa0  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCoverRush_Enter {
struct Actor;

struct CombatBehaviorCoverRush
{
    Actor* primary;
    Actor* alternate;
    float CheckPathTimer_fStartTime;
    float CheckPathTimer_fTargetTime;

    CombatBehaviorCoverRush() throw()
    {
        CheckPathTimer_fStartTime = -FLT_MAX;
        CheckPathTimer_fTargetTime = -FLT_MAX;
        memset(&primary, 0, sizeof(primary));
        memset(&alternate, 0, sizeof(alternate));
    }
};

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;

    void CombatBehaviorStack_CheckBuffer(uint32_t requiredSize);

    void* Reserve(uint32_t size)
    {
        uint32_t newSize = Stack_uiSize + size;
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = Stack_uiSize;
        Stack_uiSize = newSize;
        return Stack_pBuffer + offset;
    }

    CombatBehaviorCoverRush* CurrentState() const
    {
        const size_t stateOffsetSlot = 0x120;
        const uint8_t* fields = reinterpret_cast<const uint8_t*>(this);
        return reinterpret_cast<CombatBehaviorCoverRush*>(Stack_pBuffer + *reinterpret_cast<const uint32_t*>(fields + stateOffsetSlot));
    }
};

void CombatBehaviorCoverRush_Enter(CombatBehaviorCoverRush* state);

struct BehaviorNode
{
    void CombatBehaviorTreeNodeObject_CombatBehaviorCoverRush_Enter(CombatBehaviorThread* arena);
};

void BehaviorNode::CombatBehaviorTreeNodeObject_CombatBehaviorCoverRush_Enter(CombatBehaviorThread* apThread)
{
    new (apThread->Reserve(sizeof(CombatBehaviorCoverRush))) CombatBehaviorCoverRush;
    return CombatBehaviorCoverRush_Enter(apThread->CurrentState());
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCoverRush_Enter

// @f4 0x1411d0b00  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFindCover_Enter {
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

// A time in the combat code; it starts as never.  src: reasoned
struct CombatTime {
    CombatTime() : time(-FLT_MAX) {}

    float time;
};

// A pointer that starts empty.  src: reasoned
struct CombatPointer {
    CombatPointer() : object(0) {}

    void* object;
};

// A behavior that finds cover.  src: RTTI (name); layout src: reasoned
class CombatBehaviorFindCover {
public:
    CombatBehaviorFindCover() : startTime(-FLT_MAX), endTime(-FLT_MAX), distance(-1.0f) {}

    // CombatBehaviorFindCover::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorFindCover_Enter();
    void Enter() { CombatBehaviorFindCover_Enter(); }

    CombatPointer first;
    CombatPointer second;
    CombatPointer third;
    CombatPointer fourth;
    CombatPointer fifth;
    float startTime;
    float endTime;
    float distance;
    uint8_t pad34[4];  // src: reasoned (not set by the constructor)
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
void CombatBehaviorTreeNodeObject<CombatBehaviorFindCover>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorFindCover))) CombatBehaviorFindCover;
    thread->GetObject<CombatBehaviorFindCover>()->Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFindCover_Enter

// @f4 0x1411d0b70  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorIgnoreFailure_Enter {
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

// A behavior that runs its child and ignores its failure.  src: RTTI (name); layout src: reasoned
class CombatBehaviorIgnoreFailure {
public:
    // Starts the behavior.  src: reasoned
    void Enter()
    {
        CombatBehaviorController_pCurrentThread->CombatBehaviorThread_Descend_uint(0);
    }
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
void CombatBehaviorTreeNodeObject<CombatBehaviorIgnoreFailure>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorIgnoreFailure))) CombatBehaviorIgnoreFailure;
    thread->GetObject<CombatBehaviorIgnoreFailure>()->Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorIgnoreFailure_Enter

// @f4 0x1411d0bc0  game/ai/combat/CombatBehaviorTreeNode.inl:95
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorLoop_Enter {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorSequence_Enter(void* self);

struct CombatBehaviorTreeNodeObject_CombatBehaviorLoop_Enter_Struct {
    uint8_t* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_CombatBehaviorLoop_Enter(CombatBehaviorTreeNodeObject_CombatBehaviorLoop_Enter_Struct* self, CombatBehaviorTreeNodeObject_CombatBehaviorLoop_Enter_Struct* apThread)
{
    uint32_t newSize = apThread->unk0c + 4;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);
    uint32_t oldOffset = apThread->unk0c;
    apThread->unk0c = newSize;
    uint32_t* slot = reinterpret_cast<uint32_t*>(apThread->data + oldOffset);
    if (slot != nullptr) {
        *slot = 0;
    }
    void* target = apThread->data + apThread->unk120;
    CombatBehaviorSequence_Enter(target);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorLoop_Enter

// @f4 0x1411d0cb0  game/ai/combat/CombatBehaviorTreeNode.inl:332
namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextCover {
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

// The context CombatBehaviorContextCover behaviors run in.  src: RTTI
class CombatBehaviorContextCover {
public:
    // CombatBehaviorContextCover::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorContextCover_Enter();
    void Enter() { CombatBehaviorContextCover_Enter(); }
    // CombatBehaviorContextCover::Update(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorContextCover_Update();
    void Update() { CombatBehaviorContextCover_Update(); }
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
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCover>::EnterContext(CombatBehaviorThread* apThread, CombatBehaviorStack::ObjectPtr apContextPtr)
{
    apThread->stack.Push(apThread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &apThread->stack, apThread->lastObjectOffset - 1 };
    apThread->context = newContext;
    void* node = apThread->activeNode;
    CombatBehaviorContextCover* context = apContextPtr.Get<CombatBehaviorContextCover>();
    context->Enter();
    if (node == apThread->activeNode) {
        context->Update();
        if (apThread->state != 1) {
            apThread->CombatBehaviorThread_Descend_uint(0);
        }
    }
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextCover

// @f4 0x1411d0d80  game/ai/combat/CombatBehaviorFlowControl.inl:329
namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorAttackFromCover_CombatActorHitEvent {
extern "C" void AutoSetCurrentCombatBehaviorThread_ctor(void* out, void* key);
extern "C" void* CombatPtr_GetObjectA(void* self);
extern "C" void CombatBehaviorAttackFromCover_ProcessEvent_CombatActorHitEvent(void* self, void* arg);
extern "C" void AutoSetCurrentCombatBehaviorThread_dtor(void* self);

extern "C" void CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorAttackFromCover_CombatActorHitEvent(void* self, void* arEvent)
{
    void* key = *reinterpret_cast<void**>(self);
    void* local;
    AutoSetCurrentCombatBehaviorThread_ctor(&local, key);
    void* obj = CombatPtr_GetObjectA(self);
    CombatBehaviorAttackFromCover_ProcessEvent_CombatActorHitEvent(obj, arEvent);
    AutoSetCurrentCombatBehaviorThread_dtor(&local);
}
}   // namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorAttackFromCover_CombatActorHitEvent

// @f4 0x1411d0dd0  game/ai/combat/CombatBehaviorFlowControl.inl:329
namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorAttackFromCover {
extern "C" void AutoSetCurrentCombatBehaviorThread_ctor(void* out, void* key);
extern "C" void* CombatPtr_GetObjectA(void* self);
extern "C" void CombatBehaviorAttackFromCover_ProcessEvent_CombatSuppressiveFireRequest(void* self, void* arg);
extern "C" void AutoSetCurrentCombatBehaviorThread_dtor(void* self);

extern "C" void CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorAttackFromCover(void* self, void* arEvent)
{
    void* key = *reinterpret_cast<void**>(self);
    void* local;
    AutoSetCurrentCombatBehaviorThread_ctor(&local, key);
    void* obj = CombatPtr_GetObjectA(self);
    CombatBehaviorAttackFromCover_ProcessEvent_CombatSuppressiveFireRequest(obj, arEvent);
    AutoSetCurrentCombatBehaviorThread_dtor(&local);
}
}   // namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorAttackFromCover

// @f4 0x1411d0e20  game/ai/combat/CombatBehaviorFlowControl.inl:329
namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorWaitBehindCover {
extern "C" void AutoSetCurrentCombatBehaviorThread_ctor(void* out, void* key);
extern "C" void* CombatPtr_GetObjectA(void* self);
extern "C" void CombatBehaviorWaitBehindCover_ProcessEvent(void* self, void* arg);
extern "C" void AutoSetCurrentCombatBehaviorThread_dtor(void* self);

extern "C" void CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorWaitBehindCover(void* self, void* arEvent)
{
    void* key = *reinterpret_cast<void**>(self);
    void* local;
    AutoSetCurrentCombatBehaviorThread_ctor(&local, key);
    void* obj = CombatPtr_GetObjectA(self);
    CombatBehaviorWaitBehindCover_ProcessEvent(obj, arEvent);
    AutoSetCurrentCombatBehaviorThread_dtor(&local);
}
}   // namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorWaitBehindCover

// @f4 0x1411d0e70  game/ai/combat/CombatBehaviorTreeNode.inl:297
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextCover_Exit {
struct CombatBehaviorThread;
struct Object2;
struct Object3;
struct Object4;

struct CombatBehaviorThread
{
    void* Stack_pBuffer;
    uint8_t pad8[0x4];
    volatile int mc;
    uint8_t pad10[0x118];
    Object3* ContextPtr_pThread;
    int ContextPtr_uiStackIndex;
};

struct Object2
{
    void* m0;
    void* m8;
};

struct Object3
{
    void* m0;
    uint8_t pad8[0x8];
    int m10;
    uint8_t pad14[0x4];
    void* m18;
};

struct Object4
{
    uint8_t pad0[0x18];
    int m18;
};

extern "C" void CombatBehaviorContextCover_Exit(void*, void*);
extern "C" Object4* BSTSingletonImplicit_QInstance_CombatBehaviorContextCover();
extern "C" void CombatBehaviorContextCover_dtor(void*);

void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextCover_Exit(void* apArg1, CombatBehaviorThread* apThread)
{
    auto t2 = apThread->mc;
    int offset = t2 + -0x10;
    Object2* sub = (Object2*)((uint8_t*)apThread->Stack_pBuffer + (int64_t)(uint32_t)offset);
    void* value2 = sub->m0;
    void* value3 = sub->m8;
    apThread->mc = offset;

    void* value4 = &apThread->ContextPtr_pThread->m18;
    if ((apThread->ContextPtr_pThread->m10 & 0x80000000) != 0)
    {
        value4 = &apThread->ContextPtr_pThread->m18;
    }
    else
    {
        value4 = *(void**)&apThread->ContextPtr_pThread->m18;
    }

    CombatBehaviorContextCover_Exit((uint8_t*)apThread->ContextPtr_pThread->m0 + ((uint64_t)(uint32_t)(*(int*)((uint8_t*)value4 + (((uint64_t)(uint32_t)apThread->ContextPtr_uiStackIndex) + ((uint64_t)(uint32_t)apThread->ContextPtr_uiStackIndex)) * 8 + 0x8))), apThread->ContextPtr_pThread);

    Object4* singleton = BSTSingletonImplicit_QInstance_CombatBehaviorContextCover();
    int aligned = (singleton->m18 + 3) & 0xfffffffc;
    int size = aligned + 0x28;
    int current = apThread->mc;
    CombatBehaviorContextCover_dtor((uint8_t*)apThread->Stack_pBuffer + (uint64_t)(uint32_t)(current - size));
    (&apThread->mc)[0] -= (size + 3) & 0xfffffffc;
    apThread->ContextPtr_pThread = (Object3*)value2;
    *(void**)&apThread->ContextPtr_uiStackIndex = value3;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextCover_Exit

// @f4 0x1411d0f20  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_RandomChoiceChildSelector {
// src: RTTI
// Virtual slot 3 of CombatBehaviorTreeNodeObjectBase (a CombatBehavior child selector):
// decrement the signed child counter held at +0xC of the node it is given by 4.
class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void CombatBehaviorTreeNodeObjectBase_Exit_RandomChoiceChildSelector(void* node);
};

void CombatBehaviorTreeNodeObjectBase::CombatBehaviorTreeNodeObjectBase_Exit_RandomChoiceChildSelector(void* apThread)
{
    int* counter = static_cast<int*>(apThread);
    counter[3] += -4;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_RandomChoiceChildSelector

// @f4 0x1411d0f30  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorFallbackSelector_RandomChanceChildSelector {
// The node stack a combat behavior tree pops from: a base pointer and a byte offset.
struct CombatBehaviorNodeStack {
    void* base;        // 0x00
    uint32_t unk08;    // 0x08
    uint32_t unk0C;    // 0x0c
};

class RandomChanceChildSelector;
template <class T> class CombatBehaviorFallbackSelector;

template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void CombatBehaviorTreeNodeObjectBase_Exit_RandomChanceChildSelector(CombatBehaviorNodeStack* stack);
};

// src: RTTI (virtual slot 3). Drops this node's bytes from the stack's byte offset.
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<RandomChanceChildSelector>>::CombatBehaviorTreeNodeObjectBase_Exit_RandomChanceChildSelector(CombatBehaviorNodeStack* apThread)
{
    apThread->unk0C -= 12;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorFallbackSelector_RandomChanceChildSelector

// @f4 0x1411d1060  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChangeCoverDirection_Exit {
class CombatBehaviorChangeCoverDirection;

// Stand-in for the behavior tree node base template (RTTI); only virtual slot 3 is needed here.
template <typename T>
class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void AdjustChildCount(void* node);
};

// Node data adjusted by AdjustChildCount; the child counter sits at +0x0C.
struct CombatBehaviorNodeData
{
    int unk00;
    int unk04;
    int unk08;
    int childCount;
};

static_assert(offsetof(CombatBehaviorNodeData, childCount) == 0x0C, "child counter offset");

// src: RTTI
// Virtual slot 3 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>:
// shrinks the child counter of the given node data by 8.
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>::AdjustChildCount(void* apThread)
{
    static_cast<CombatBehaviorNodeData*>(apThread)->childCount -= 8;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChangeCoverDirection_Exit

// @f4 0x1411d1070  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChangeCoverPosition_Exit {

template <class T>
struct NiPointer {
    T* ptr;
    ~NiPointer() throw()
    {
        if (ptr)
            ptr->DecRefCount();
    }
};

struct CombatBehaviorChangeCoverPosition {
    NiPointer<NiRefObject> destination;
    NiPointer<NiRefObject> approach;
    unsigned char state[16];

};

struct CombatBehaviorThread {
    char* stack;
    unsigned capacity;
    unsigned size;
    unsigned char stackState[0x110];
    unsigned frameOffset;
};

extern void CombatBehaviorChangeCoverPosition_Exit(CombatBehaviorChangeCoverPosition*);

class CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread*) const = 0;
    const char* Name;
    CombatBehaviorTreeNode* pParent;
    CombatBehaviorTreeNode** pChildArray;
    unsigned uiChildCount;
};

template<class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x1411d1070
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverPosition>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorChangeCoverPosition_Exit(reinterpret_cast<CombatBehaviorChangeCoverPosition*>(apThread->stack + apThread->frameOffset));
    const unsigned size = sizeof(CombatBehaviorChangeCoverPosition);
    CombatBehaviorChangeCoverPosition* frame = reinterpret_cast<CombatBehaviorChangeCoverPosition*>(apThread->stack + (apThread->size - size));
    frame->~CombatBehaviorChangeCoverPosition();
    apThread->size -= size;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChangeCoverPosition_Exit

// @f4 0x1411d10e0  game/ai/combat/CombatBehaviorTreeNode.inl:25
// add dword ptr [rdx + 0xc], -4. // src: reasoned name

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorChangeCoverStance_Exit(void* self, void* apThread, void* a3, void* a4)
{
    *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize += -4;
}

// @f4 0x1411d10f0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverAdvance_Exit {
// src: reasoned layout from this function: the behavior stack (byte data, capacity, used size; the frame offset at +0x120)
struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;          // 00
    uint32_t Stack_uiBufferSize;      // 08
    uint32_t Stack_uiSize;          // 0C
    uint8_t unk10[0x110];
    uint32_t uiStackPosition;         // 120
};

void CombatBehaviorFindCover_Exit(void* frame);     // finishes the current frame
void CombatBehaviorFindCover_dtor(void* entry);     // destroys the 0x38-byte top element

// src: the function's name is not known. Finishes the current frame, then destroys and pops the stack's top 0x38-byte
// element.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverAdvance_Exit(void* owner, CombatBehaviorThread* apThread)
{
    CombatBehaviorFindCover_Exit(apThread->Stack_pBuffer + apThread->uiStackPosition);
    CombatBehaviorFindCover_dtor(apThread->Stack_pBuffer + static_cast<uint32_t>(apThread->Stack_uiSize - 0x38));
    apThread->Stack_uiSize -= 0x38;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverAdvance_Exit

// @f4 0x1411d1120  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverFlank_Exit {
// src: reasoned layout from this function: the behavior stack (byte data, capacity, used size; the frame offset at +0x120)
struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;          // 00
    uint32_t Stack_uiBufferSize;      // 08
    uint32_t Stack_uiSize;          // 0C
    uint8_t unk10[0x110];
    uint32_t uiStackPosition;         // 120
};

void CombatBehaviorFindCover_Exit(void* frame);     // finishes the current frame
void CombatBehaviorFindCover_dtor(void* entry);     // destroys the 0x38-byte top element

// src: the function's name is not known. Finishes the current frame, then destroys and pops the stack's top 0x38-byte
// element.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverFlank_Exit(void* owner, CombatBehaviorThread* apThread)
{
    CombatBehaviorFindCover_Exit(apThread->Stack_pBuffer + apThread->uiStackPosition);
    CombatBehaviorFindCover_dtor(apThread->Stack_pBuffer + static_cast<uint32_t>(apThread->Stack_uiSize - 0x38));
    apThread->Stack_uiSize -= 0x38;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverFlank_Exit

// @f4 0x1411d1150  game/ai/combat/CombatBehaviorTreeNode.inl:25
// src: reasoned layout from this function: a 16-byte stack element, a reference-counted pointer first
struct PopStackElement16 {
    PopStackObject* object;  // 00
    uint8_t unk08[8];

    ~PopStackElement16() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack16 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 16-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverPairedRush_Exit(void* owner, PopStack16* stack)
{
    reinterpret_cast<PopStackElement16*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement16))))->~PopStackElement16();
    stack->size -= sizeof(PopStackElement16);
}

// @f4 0x1411d11f0  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindCover_Exit {
// src: reasoned layout from this function: the behavior stack (byte data, capacity, used size; the frame offset at +0x120)
struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;          // 00
    uint32_t Stack_uiBufferSize;      // 08
    uint32_t Stack_uiSize;          // 0C
    uint8_t unk10[0x110];
    uint32_t uiStackPosition;         // 120
};

void CombatBehaviorFindCover_Exit(void* frame);     // finishes the current frame
void CombatBehaviorFindCover_dtor(void* entry);     // destroys the 0x38-byte top element

// src: the function's name is not known. Finishes the current frame, then destroys and pops the stack's top 0x38-byte
// element.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindCover_Exit(void* owner, CombatBehaviorThread* apThread)
{
    CombatBehaviorFindCover_Exit(apThread->Stack_pBuffer + apThread->uiStackPosition);
    CombatBehaviorFindCover_dtor(apThread->Stack_pBuffer + static_cast<uint32_t>(apThread->Stack_uiSize - 0x38));
    apThread->Stack_uiSize -= 0x38;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindCover_Exit

// @f4 0x1411d1220  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIgnoreFailure_Exit {
class CombatBehaviorIgnoreFailure;

// Stand-in for the behavior tree node base template (RTTI); only virtual slot 3 is needed here.
template <typename T>
class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void AdjustChildCount(void* node);
};

// Node data adjusted by AdjustChildCount; the child counter sits at +0x0C.
struct CombatBehaviorNodeData
{
    int unk00;
    int unk04;
    int unk08;
    int childCount;
};

static_assert(offsetof(CombatBehaviorNodeData, childCount) == 0x0C, "child counter offset");

// src: RTTI
// Virtual slot 3 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>:
// shrinks the child counter of the given node data by four.
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>::AdjustChildCount(void* apThread)
{
    static_cast<CombatBehaviorNodeData*>(apThread)->childCount -= 4;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIgnoreFailure_Exit

// @f4 0x1411d1230  game/ai/combat/CombatBehaviorTreeNode.inl:25
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_Exit {
// Virtual function slot 3 of CombatBehaviorTreeNodeObjectBase<VCombatBehaviorLoop> (RTTI):
// decreases the signed 32-bit counter at +0x0C of the node it is given by 4.
// src: RTTI

class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void Exit(void* node);
};

void CombatBehaviorTreeNodeObjectBase::Exit(void* apThread)
{
    int* counter = static_cast<int*>(apThread);
    counter[3] += -4;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_Exit

// @f4 0x1411d1240  game/ai/combat/CombatBehaviorTreeNode.inl:25
extern "C" {
    void CombatBehaviorWaitBehindCover_dtor(void* param1);
}

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitBehindCover_Exit(void* param_self, void* param_arg1) {
    uint32_t* arg1_uint32 = (uint32_t*)param_arg1;
    uint32_t val = arg1_uint32[3];

    uint64_t* base_ptr = (uint64_t*)param_arg1;
    void* target_ptr = (void*)(base_ptr[0] + (val - 0x20));

    CombatBehaviorWaitBehindCover_dtor(target_ptr);

    arg1_uint32[3] -= 0x20;
}

// @f4 0x1411d1270  game/ai/combat/CombatBehaviorContext.inl:35
namespace ns_CombatBehaviorContext_CombatBehaviorContextCover_Fail {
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

void CombatBehaviorContext_CombatBehaviorContextCover_Fail(void* address)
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
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextCover_Fail

// @f4 0x1411d12e0  game/ai/combat/CombatBlackboard.inl:568
namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextCover {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FindCombatBlackboardMember(Entry* entry, void* key);

Entry* CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextCover(EntryArray* array, void* arName)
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
}   // namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextCover

// @f4 0x1411d1360  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel {
struct CombatPathingRequest {
    virtual void unk00();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual void SetupSearch();
    virtual void StartSearch();
    virtual bool check(void* state);
};

struct ComponentState {
    char unk00[0x170];
    CombatPathingRequest* handler;
    char unk178[0x50];
    int state;
    char unk1cc[0xc];
    void* result;
};

void CombatCoverSearch_FinishedSearch(void* result);

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel(ComponentState* state)
{
    if (!state->handler->check(state)) {
        state->state = 2;
    }
    CombatCoverSearch_FinishedSearch(state->result);
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel

// @f4 0x1411d13a0  game/ai/combat/CombatPathBuilder.inl:378
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard {
struct CombatPathingRequest {
    virtual void unk00();
    virtual void GetType();
    virtual void CopyTo();
    virtual void Write();
    virtual void Read();
    virtual void CheckValid();
    virtual void PrintDebugText();
    virtual void UpdateRequest();
    virtual void SetupSearch();
    virtual void StartSearch();
    virtual bool check(void* state);
};

struct ComponentState {
    char unk00[0x170];
    CombatPathingRequest* handler;
    char unk178[0x50];
    int state;
    char unk1cc[0xc];
    void* result;
};

void CombatCoverSearch_FinishedSearch(void* result);

void CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard(ComponentState* state)
{
    if (!state->handler->check(state)) {
        state->state = 2;
    }
    CombatCoverSearch_FinishedSearch(state->result);
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard

// @f4 0x1411d13e0  game/ai/combat/combatpathingrequestgeneric.inl:50
namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatPathingGoalPolicyFindFlankCover {
struct Object;

struct Object
{
	char pad00[0x170];
	unsigned __int64 u170;
};

void CombatPathingRequest_FinishedBuilding();
void CombatCoverSearch_FinishedPath(unsigned __int64);

void CombatPathingRequestGeneric_FinishedBuilding_CombatPathingGoalPolicyFindFlankCover(Object* apThis)
{
	CombatPathingRequest_FinishedBuilding();
	CombatCoverSearch_FinishedPath(apThis->u170);
}
}   // namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d1440  game/ai/combat/combatpathingrequestgeneric.h:62
void CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyFindFlankCover();

void CombatPathingRequestGeneric_GetBuilderType_CombatPathingGoalPolicyFindFlankCover(void)
{
    CombatPathBuilderUtilities_GetBuilderType_CombatPathingGoalPolicyFindFlankCover();
    return;
}

// @f4 0x1411d1450  game/ai/combat/CombatBehaviorContext.inl:48
// src: reasoned layout from this function: a 16-byte table entry (an offset at +8)
struct OffsetTableEntry {
    uint64_t unk00;    // 00
    uint32_t offset;   // 08
    uint32_t unk0C;    // 0C
};

// src: reasoned layout from this function: the table (a base, flags with 0x80000000 = entries stored in place at
// +0x18, else a pointer to them there)
struct OffsetTable {
    uint8_t* base;              // 00
    uint64_t unk08;             // 08
    uint32_t flags;             // 10
    uint32_t unk14;             // 14
    OffsetTableEntry* entries;  // 18
};

// src: reasoned layout from this function: the owner (the table at +0x128, the index at +0x130)
struct OffsetTableOwner {
    uint8_t unk000[0x128];
    OffsetTable* table;   // 128
    uint64_t index;       // 130
};

// src: the function's name is not known. Returns the table's base plus the offset of the owner's entry.
uint8_t* CombatBehaviorContext_CombatBehaviorContextCover_GetClass(OffsetTableOwner* owner)
{
    OffsetTable* table = owner->table;
    uint64_t index = owner->index;
    OffsetTableEntry* entries = (table->flags & 0x80000000) ? reinterpret_cast<OffsetTableEntry*>(&table->entries)
                                                            : table->entries;
    return table->base + entries[static_cast<uint32_t>(index)].offset;
}

// @f4 0x1411d1480  game/ai/combat/CombatBehaviorTreeNode.h:231
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_OpLessThan {

extern FixedString CombatBehaviorTreeConditionalNode_type_OpLessThan;
extern uint32_t CombatBehaviorTreeConditionalNode_local_static_guard_OpLessThan;
void atexit_CombatBehaviorTreeConditionalNode_type_OpLessThan();
FixedString* BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*cleanup)());

const FixedString* CombatBehaviorTreeConditionalNode_GetClassType_OpLessThan()
{
    if (!(CombatBehaviorTreeConditionalNode_local_static_guard_OpLessThan & 1))
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_OpLessThan |= 1;
        FixedString* typeName = &CombatBehaviorTreeConditionalNode_type_OpLessThan;
        BSFixedString_ctor_char(typeName, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_OpLessThan);
    }
    return &CombatBehaviorTreeConditionalNode_type_OpLessThan;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_OpLessThan

// @f4 0x1411d14e0  game/ai/combat/CombatBehaviorTreeNode.h:231
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorMemberFunc;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorMemberFunc_CombatBehaviorContextCover[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMemberFunc_CombatBehaviorContextCover();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorMemberFunc_CombatBehaviorContextCover()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorMemberFunc & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorMemberFunc = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorMemberFunc | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorMemberFunc_CombatBehaviorContextCover, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMemberFunc_CombatBehaviorContextCover);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorMemberFunc_CombatBehaviorContextCover;
}

// @f4 0x1411d1540  game/ai/combat/CombatBehaviorTreeNode.h:231
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorUnaryExpression {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorUnaryExpression_CombatBehaviorMemberFunc;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorUnaryExpression_CombatBehaviorContextCover[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorUnaryExpression();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorUnaryExpression()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorUnaryExpression_CombatBehaviorMemberFunc & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorUnaryExpression_CombatBehaviorMemberFunc = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorUnaryExpression_CombatBehaviorMemberFunc | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorUnaryExpression_CombatBehaviorContextCover, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorUnaryExpression);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorUnaryExpression_CombatBehaviorContextCover;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorUnaryExpression

// @f4 0x1411d15a0  game/ai/combat/CombatBehaviorTreeNode.h:199
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetClassType_CombatBehaviorContextCover {
extern int CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorContextCover;
extern unsigned char CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextCover[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextCover();

void* CombatBehaviorTreeNodeEvaluateFunction_GetClassType_CombatBehaviorContextCover()
{
    if ((CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorContextCover & 1) == 0)
    {
        CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorContextCover = CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorContextCover | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextCover, "CombatBehaviorTreeNodeEvaluateFunction");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextCover);
    }
    return CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextCover;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetClassType_CombatBehaviorContextCover

// @f4 0x1411d1600  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_RandomChoiceChildSelector {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_RandomChoiceChildSelector;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_RandomChoiceChildSelector[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_RandomChoiceChildSelector();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_RandomChoiceChildSelector()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_RandomChoiceChildSelector & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_RandomChoiceChildSelector = CombatBehaviorTreeNodeObjectBase_local_static_guard_RandomChoiceChildSelector | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_RandomChoiceChildSelector, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_RandomChoiceChildSelector);
    }
    return CombatBehaviorTreeNodeObjectBase_type_RandomChoiceChildSelector;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_RandomChoiceChildSelector

// @f4 0x1411d1660  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFallbackSelector {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFallbackSelector;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallbackSelector_RandomChanceChildSelector[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallbackSelector();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFallbackSelector()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFallbackSelector & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFallbackSelector = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFallbackSelector | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallbackSelector_RandomChanceChildSelector, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallbackSelector);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallbackSelector_RandomChanceChildSelector;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorFallbackSelector

// @f4 0x1411d16c0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorAttackFromCover {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAttackFromCover;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAttackFromCover[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAttackFromCover();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorAttackFromCover()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAttackFromCover & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAttackFromCover = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAttackFromCover | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAttackFromCover, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAttackFromCover);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAttackFromCover;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorAttackFromCover

// @f4 0x1411d1720  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorBlindFireFromCover {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBlindFireFromCover;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlindFireFromCover[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlindFireFromCover();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorBlindFireFromCover()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBlindFireFromCover & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBlindFireFromCover = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBlindFireFromCover | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlindFireFromCover, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlindFireFromCover);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlindFireFromCover;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorBlindFireFromCover

// @f4 0x1411d1780  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorChangeCoverDirection {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChangeCoverDirection;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverDirection[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverDirection();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorChangeCoverDirection()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChangeCoverDirection & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChangeCoverDirection = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChangeCoverDirection | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverDirection, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverDirection);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverDirection;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorChangeCoverDirection

// @f4 0x1411d17e0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorChangeCoverPosition {

extern BSFixedString CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverPosition;
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChangeCoverPosition; // initialisation flags of the function-local name object

void BSFixedString_ctor_char(BSFixedString* name, const char* text);
int atexit_atonexit(void (*function)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverPosition();

BSFixedString* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorChangeCoverPosition()
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChangeCoverPosition & 1))
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChangeCoverPosition |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverPosition, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverPosition);
    }
    return &CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverPosition;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorChangeCoverPosition

// @f4 0x1411d1840  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorChangeCoverStance {

extern BSFixedString CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverStance;
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChangeCoverStance;

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverStance();

BSFixedString* BSFixedString_ctor_char(BSFixedString* text, const char* value);
int atexit_atonexit(void (*cleanup)());

const BSFixedString* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorChangeCoverStance()
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChangeCoverStance & 1))
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChangeCoverStance |= 1;
        BSFixedString* name = &CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverStance;
        BSFixedString_ctor_char(name, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverStance);

    }
    return &CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverStance;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorChangeCoverStance

// @f4 0x1411d18a0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverAdvance_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCoverAdvance;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverAdvance[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverAdvance();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverAdvance_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCoverAdvance & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCoverAdvance = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCoverAdvance | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverAdvance, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverAdvance);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverAdvance;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverAdvance_GetClassType

// @f4 0x1411d1900  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverFlank_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCoverFlank;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverFlank[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverFlank();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverFlank_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCoverFlank & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCoverFlank = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCoverFlank | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverFlank, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverFlank);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverFlank;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverFlank_GetClassType

// @f4 0x1411d1960  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorCoverPairedRush {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCoverPairedRush;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverPairedRush[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverPairedRush();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorCoverPairedRush()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCoverPairedRush & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCoverPairedRush = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCoverPairedRush | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverPairedRush, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverPairedRush);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverPairedRush;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorCoverPairedRush

// @f4 0x1411d19c0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverRush_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCoverRush;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverRush[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverRush();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverRush_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCoverRush & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCoverRush = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCoverRush | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverRush, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverRush);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverRush;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverRush_GetClassType

// @f4 0x1411d1a20  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindCover_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindCover;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindCover[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindCover();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindCover_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindCover & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindCover = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindCover | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindCover, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindCover);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindCover;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindCover_GetClassType

// @f4 0x1411d1a80  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorIgnoreFailure {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorIgnoreFailure;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorIgnoreFailure[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorIgnoreFailure();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorIgnoreFailure()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorIgnoreFailure & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorIgnoreFailure = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorIgnoreFailure | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorIgnoreFailure, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorIgnoreFailure);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorIgnoreFailure;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorIgnoreFailure

// @f4 0x1411d1ae0  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorLoop;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLoop();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorLoop & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorLoop = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorLoop | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLoop);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_GetClassType

// @f4 0x1411d1b40  game/ai/combat/CombatBehaviorTreeNode.h:92
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorWaitBehindCover {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWaitBehindCover;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitBehindCover[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitBehindCover();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorWaitBehindCover()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWaitBehindCover & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWaitBehindCover = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWaitBehindCover | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitBehindCover, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitBehindCover);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitBehindCover;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorWaitBehindCover

// @f4 0x1411d1ba0  game/ai/combat/CombatPath.h:488
extern void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatObjectBase_GenerateClassType(const char* name);
extern uint32_t CombatPathRequestGeneric_local_static_guard_CombatPathingGoalPolicyFindFlankCover;
extern uint32_t CombatPathRequestGeneric_uiclassType_CombatPathingGoalPolicyFindFlankCover;
extern uint32_t CombatPathingGoalPolicyFindFlankCover_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFindFlankCover_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;

// src: STRING "CombatPathRequestGeneric" (type id of CombatPathRequestGeneric combined with its goal and search policy name hashes: CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard)
uint32_t GetCombatPathRequestGenericTypeId()
{
    if (!(CombatPathRequestGeneric_local_static_guard_CombatPathingGoalPolicyFindFlankCover & 1)) {
        CombatPathRequestGeneric_local_static_guard_CombatPathingGoalPolicyFindFlankCover |= 1;
        uint32_t goalHash;
        uint32_t searchHash;
        if (!(CombatPathingGoalPolicyFindFlankCover_GetClassType_local_static_guard & 1)) {
            CombatPathingGoalPolicyFindFlankCover_GetClassType_local_static_guard |= 1;
            goalHash = 0;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&goalHash, "CombatPathingGoalPolicyFindFlankCover", BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathingGoalPolicyFindFlankCover_GetClassType_uiclassType = goalHash;
        }
        uint32_t goalPolicy = CombatPathingGoalPolicyFindFlankCover_GetClassType_uiclassType;
        if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
            CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
            searchHash = 0;
            BSCRC32_GenerateCRC_char_ForceCaseMode(&searchHash, "CombatPathingSearchPolicyStandard", BSCRC32::FORCE_CASE_NONE, 0);
            CombatPathingSearchPolicyStandard_GetClassType_uiclassType = searchHash;
        }
        uint32_t searchPolicy = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
        CombatPathRequestGeneric_uiclassType_CombatPathingGoalPolicyFindFlankCover = CombatObjectBase_GenerateClassType("CombatPathRequestGeneric") ^ searchPolicy ^ goalPolicy;
    }
    return CombatPathRequestGeneric_uiclassType_CombatPathingGoalPolicyFindFlankCover;
}

// @f4 0x1411d1c80  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatBehaviorUseCover {
extern uint32_t CombatPathT_local_static_guard_21;
extern uint32_t CombatPathT_uiclassType_6;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover();
uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatBehaviorUseCover()
{
    if ((CombatPathT_local_static_guard_21 & 1) == 0) {
        CombatPathT_local_static_guard_21 |= 1;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t base = CombatPathDestinationNone_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover() ^ CombatSharedPathT_CombatCoveredPath_GetClassType() ^ base;
        CombatPathT_uiclassType_6 = id;
        return id;
    }
    return CombatPathT_uiclassType_6;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorUseCover

// @f4 0x1411d1d10  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
extern uint32_t CombatPathT_local_static_guard_20;
extern uint32_t CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover();
uint32_t CombatSharedPathT_CombatPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover()
{
    if ((CombatPathT_local_static_guard_20 & 1) == 0) {
        CombatPathT_local_static_guard_20 |= 1;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t base = CombatPathDestinationNone_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover() ^ CombatSharedPathT_CombatPath_GetClassType() ^ base;
        CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover = id;
        return id;
    }
    return CombatPathT_uiclassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover;
}
}   // namespace ns_CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d1da0  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatCoveredPath_GetClassType_uiclassType;
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover;
extern uint32_t CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover;

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover()
{
    if ((CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover & 1) == 0) {
        CombatPathT_local_static_guard_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover |= 1;
        if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
            CombatCoveredPath_GetClassType_local_static_guard |= 1;
            CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
        }
        uint32_t value = CombatCoveredPath_GetClassType_uiclassType;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t value2 = CombatPathDestinationNone_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover;
}
}   // namespace ns_CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d1e50  game/ai/combat/CombatPath.h:260
namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPath_GetClassType_uiclassType;
extern uint32_t CombatPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover;
extern uint32_t CombatPathT_local_static_guard_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover;

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover()
{
    if ((CombatPathT_local_static_guard_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover & 1) == 0) {
        CombatPathT_local_static_guard_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover |= 1;
        if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
            CombatPath_GetClassType_local_static_guard |= 1;
            CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
        }
        uint32_t value = CombatPath_GetClassType_uiclassType;
        if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
            CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        }
        uint32_t value2 = CombatPathDestinationNone_GetClassType_uiclassType;
        CombatPathT_uiclassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover;
}
}   // namespace ns_CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d1f00  game/ai/combat/combatpathingrequestgeneric.h:72
namespace ns_CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* src, uint32_t mode, uint32_t seed);
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);

extern uint32_t CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyFindFlankCover;
extern uint32_t CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyFindFlankCover;
extern uint32_t CombatPathingGoalPolicyFindFlankCover_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFindFlankCover_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
extern "C" const char str_CombatPathingGoalPolicyFindFlankCover[];
extern "C" const char str_CombatPathingSearchPolicyStandard[];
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
    if (!(CombatPathingGoalPolicyFindFlankCover_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFindFlankCover_GetClassType_local_static_guard |= 1;
        CombatPathingGoalPolicyFindFlankCover_GetClassType_uiclassType = StringHash(str_CombatPathingGoalPolicyFindFlankCover);
    }
    return CombatPathingGoalPolicyFindFlankCover_GetClassType_uiclassType;
}

inline uint32_t SearchPolicy()
{
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = StringHash(str_CombatPathingSearchPolicyStandard);
    }
    return CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

uint32_t CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover()
{
    if (!(CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyFindFlankCover & 1)) {
        CombatPathingRequestGeneric_local_static_guard_CombatPathingGoalPolicyFindFlankCover |= 1;
        uint64_t key = ((uint64_t)GoalPolicy() << 32) | SearchPolicy();
        CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyFindFlankCover = StringHash(str_CombatPathingRequestGeneric) ^ KeyHash(key);
    }
    return CombatPathingRequestGeneric_uiclassType_CombatPathingGoalPolicyFindFlankCover;
}
}   // namespace ns_CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d2010  game/ai/combat/CombatBehaviorUseCover.cpp:1607
namespace ns_CombatChangePositionPathController_GetClassType {
extern uint32_t CombatChangePositionPathController_GetClassType_local_static_guard, CombatChangePositionPathController_GetClassType_uiclassType;
extern const char str_CombatChangePositionPathController[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatChangePositionPathController; caches the registered type ID.
uint32_t CombatChangePositionPathController_GetClassType() {
    if (!(CombatChangePositionPathController_GetClassType_local_static_guard & 1)) {
        CombatChangePositionPathController_GetClassType_local_static_guard |= 1;
        return CombatChangePositionPathController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatChangePositionPathController);
    }
    return CombatChangePositionPathController_GetClassType_uiclassType;
}
}   // namespace ns_CombatChangePositionPathController_GetClassType

// @f4 0x1411d2050  game/ai/combat/CombatBehaviorUseCover.cpp:942
namespace ns_CombatFindCoverPathSpeedController_GetClassType {
extern uint32_t CombatFindCoverPathSpeedController_GetClassType_local_static_guard, CombatFindCoverPathSpeedController_GetClassType_uiclassType;
extern const char str_CombatFindCoverPathSpeedController[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatFindCoverPathSpeedController; caches the registered type ID.
uint32_t CombatFindCoverPathSpeedController_GetClassType() {
    if (!(CombatFindCoverPathSpeedController_GetClassType_local_static_guard & 1)) {
        CombatFindCoverPathSpeedController_GetClassType_local_static_guard |= 1;
        return CombatFindCoverPathSpeedController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatFindCoverPathSpeedController);
    }
    return CombatFindCoverPathSpeedController_GetClassType_uiclassType;
}
}   // namespace ns_CombatFindCoverPathSpeedController_GetClassType

// @f4 0x1411d2090  game/ai/combat/CombatBehaviorUseCover.cpp:1240
namespace ns_CombatPathingGoalPolicyFindFlankCover_GetClassType {
extern unsigned int CombatPathingGoalPolicyFindFlankCover_GetClassType_local_static_guard;
extern unsigned int CombatPathingGoalPolicyFindFlankCover_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* crc, const char* text, int mode, unsigned int seed);

// src: string (CRC32 of "CombatPathingGoalPolicyFindFlankCover", cached in a function-local static)
unsigned int GetTypeCRC_CombatPathingGoalPolicyFindFlankCover()
{
    if (!(CombatPathingGoalPolicyFindFlankCover_GetClassType_local_static_guard & 1))
    {
        CombatPathingGoalPolicyFindFlankCover_GetClassType_local_static_guard |= 1;
        unsigned int crc = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&crc, "CombatPathingGoalPolicyFindFlankCover", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyFindFlankCover_GetClassType_uiclassType = crc;
    }
    return CombatPathingGoalPolicyFindFlankCover_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingGoalPolicyFindFlankCover_GetClassType

// @f4 0x1411d2130  game/ai/combat/CombatBehaviorContext.inl:16
namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorContextCover {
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
char* GetThreadScopedEntryAddress()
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
}   // namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorContextCover

// @f4 0x1411d2180  game/ai/combat/CombatCoverUtilities.h:500
namespace ns_CombatCoverLocation_GetCoverEdgeOffset {
struct CombatCoverLocation;

struct CombatCoverLocation
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    void GetCoverEdgeOffset();
};

void CombatCoverEdge_GetOffset(void*);

void CombatCoverLocation::GetCoverEdgeOffset()
{
    CombatCoverEdge_GetOffset(&m10);
}
}   // namespace ns_CombatCoverLocation_GetCoverEdgeOffset

// @f4 0x1411d2190  game/ai/combat/CombatPathBuilder.inl:554
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t str_CombatPathingGoalPolicyFindFlankCover[];
extern uint32_t CombatPathingGoalPolicyFindFlankCover_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyFindFlankCover_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFindFlankCover(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingGoalPolicyFindFlankCover_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFindFlankCover_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&tmp, str_CombatPathingGoalPolicyFindFlankCover, BSCRC32::FORCE_CASE_NONE, 0);
        val = tmp;
        CombatPathingGoalPolicyFindFlankCover_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingGoalPolicyFindFlankCover_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 464;
    }
    return nullptr;
}

// @f4 0x1411d2210  game/ai/combat/CombatPathBuilder.inl:554
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard {
extern unsigned int CombatPathingGoalPolicyFindFlankCover_GetClassType_local_static_guard;
extern unsigned int CombatPathingGoalPolicyFindFlankCover_GetClassType_uiclassType;
extern void BSCRC32_GenerateCRC_char_ForceCaseMode(unsigned int* identifier, const char* name, unsigned int flags, unsigned int category);
// src: executable string CombatPathingGoalPolicyFindFlankCover identifies the queried policy.
void* QueryFindFlankCoverPolicy(void* object, unsigned int requestedType)
{
    unsigned int identifier;
    if (!(CombatPathingGoalPolicyFindFlankCover_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyFindFlankCover_GetClassType_local_static_guard |= 1;
        unsigned int resolved = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&resolved, "CombatPathingGoalPolicyFindFlankCover", BSCRC32::FORCE_CASE_NONE, 0);
        CombatPathingGoalPolicyFindFlankCover_GetClassType_uiclassType = resolved;
        identifier = resolved;
    } else {
        identifier = CombatPathingGoalPolicyFindFlankCover_GetClassType_uiclassType;
    }
    if (identifier == requestedType && object)
        return static_cast<char*>(object) + 0x1d0;
    return 0;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard

// @f4 0x1411d2290  game/ai/combat/CombatBlackboard.inl:733
namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextCover {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* BSTSingletonImplicit_QInstance_CombatBehaviorContextCover();

int CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextCover()
{
    Object* obj = BSTSingletonImplicit_QInstance_CombatBehaviorContextCover();
    return obj->field;
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextCover

// @f4 0x1411d2e80  game/ai/combat/CombatBehaviorContext.inl:67
namespace ns_CombatBehaviorContext_CombatBehaviorContextCover_GetObjectExtraSize {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorContextCover();

extern "C" uint32_t CombatBehaviorContext_CombatBehaviorContextCover_GetObjectExtraSize()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextCover();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    return val;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextCover_GetObjectExtraSize

// @f4 0x1411d2ea0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatBehaviorUseCover {
void CombatPathT_GetClassType_CombatBehaviorUseCover();

void CombatPathT_GetObjectType_CombatBehaviorUseCover(void)
{
    CombatPathT_GetClassType_CombatBehaviorUseCover();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorUseCover

// @f4 0x1411d2eb0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
void CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover();

void CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(void)
{
    CombatPathT_GetClassType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d2ec0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
void CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover();

void CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(void)
{
    CombatPathT_GetClassType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d2ed0  game/ai/combat/CombatPath.h:259
namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
void CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover();

void CombatPathT_GetObjectType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(void)
{
    CombatPathT_GetClassType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d2ee0  game/ai/combat/CombatBehaviorUseCover.cpp:1606
namespace ns_CombatChangePositionPathController_GetObjectType {
extern uint32_t CombatChangePositionPathController_GetClassType_local_static_guard, CombatChangePositionPathController_GetClassType_uiclassType;
extern const char str_CombatChangePositionPathController[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatChangePositionPathController; caches the registered type ID.
uint32_t CombatChangePositionPathController_GetObjectType() {
    if (!(CombatChangePositionPathController_GetClassType_local_static_guard & 1)) {
        CombatChangePositionPathController_GetClassType_local_static_guard |= 1;
        return CombatChangePositionPathController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatChangePositionPathController);
    }
    return CombatChangePositionPathController_GetClassType_uiclassType;
}
}   // namespace ns_CombatChangePositionPathController_GetObjectType

// @f4 0x1411d2f20  game/ai/combat/CombatBehaviorUseCover.cpp:941
extern uint32_t CombatFindCoverPathSpeedController_GetClassType_local_static_guard, CombatFindCoverPathSpeedController_GetClassType_uiclassType;
extern const char str_CombatFindCoverPathSpeedController[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatFindCoverPathSpeedController; caches the registered type ID.
uint32_t CombatFindCoverPathSpeedController_GetObjectType() {
    if (!(CombatFindCoverPathSpeedController_GetClassType_local_static_guard & 1)) {
        CombatFindCoverPathSpeedController_GetClassType_local_static_guard |= 1;
        return CombatFindCoverPathSpeedController_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatFindCoverPathSpeedController);
    }
    return CombatFindCoverPathSpeedController_GetClassType_uiclassType;
}

// @f4 0x1411d2f60  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatBehaviorUseCover {
extern const char str_CombatPathDestinationNone[]; // "CombatPathDestinationNone"
extern unsigned int CombatPathDestinationNone_GetClassType_uiclassType; // CombatPathDestinationNone::GetClassType class type
extern unsigned int CombatPathDestinationNone_GetClassType_local_static_guard; // CombatPathDestinationNone::GetClassType static guard

// CombatObjectBase::GenerateClassType
unsigned int CombatObjectBase_GenerateClassType(const char* apClassName);


// src: PDB 1.10.155
// CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<
// CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>
class CombatPathTFindFlankCover
{
public:
    char m_Path[0x108];
    CombatPathDestinationNone m_Destination;
};

CombatPathDestinationNone* CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatBehaviorUseCover(CombatPathTFindFlankCover* apThis, unsigned int auiType)
{
    unsigned int classType;

    if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        classType = CombatObjectBase_GenerateClassType(str_CombatPathDestinationNone);
        CombatPathDestinationNone_GetClassType_uiclassType = classType;
    }
    else
    {
        classType = CombatPathDestinationNone_GetClassType_uiclassType;
    }

    if (classType == auiType && apThis != nullptr)
        return &apThis->m_Destination;
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatCoveredPath_CombatBehaviorUseCover

// @f4 0x1411d2fd0  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatBehaviorUseCover {
extern int CombatPathDestinationNone_GetClassType_local_static_guard;
extern int CombatPathDestinationNone_GetClassType_uiclassType;
int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatBehaviorUseCover(void* self, int auiType)
{
    int& flag = CombatPathDestinationNone_GetClassType_local_static_guard;
    if ((flag & 1) == 0)
    {
        flag = flag | 1;
        int result = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
        CombatPathDestinationNone_GetClassType_uiclassType = result;
    }
    if (CombatPathDestinationNone_GetClassType_uiclassType == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0xd0;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatSharedPathT_CombatPath_CombatBehaviorUseCover

// @f4 0x1411d3040  game/ai/combat/CombatPath.inl:45
extern "C" {
uint32_t CombatObjectBase_GenerateClassType(const void* s);
extern const uint8_t str_CombatPathDestinationNone[];
extern uint32_t CombatPathDestinationNone_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationNone_GetClassType_uiclassType;
}

void* CombatPathT_GetPathDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathDestinationNone_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationNone_GetClassType_local_static_guard |= 1;
        val = CombatObjectBase_GenerateClassType(str_CombatPathDestinationNone);
        CombatPathDestinationNone_GetClassType_uiclassType = val;
    } else {
        val = CombatPathDestinationNone_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 176;
    }
    return nullptr;
}

// @f4 0x1411d30b0  game/ai/combat/CombatPath.inl:45
namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
extern int CombatPathDestinationNone_GetClassType_local_static_guard;
extern int CombatPathDestinationNone_GetClassType_uiclassType;

int CombatObjectBase_GenerateClassType(const char*);

void* CombatPathT_GetPathDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(void* self, int auiType)
{
    if ((CombatPathDestinationNone_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathDestinationNone_GetClassType_local_static_guard = CombatPathDestinationNone_GetClassType_local_static_guard | 1;
        CombatPathDestinationNone_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationNone");
    }

    if (CombatPathDestinationNone_GetClassType_uiclassType != auiType || self == nullptr)
    {
        return nullptr;
    }

    return reinterpret_cast<uint8_t*>(self) + 0x78;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d3120  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorUseCover {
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

uint32_t CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover(SomeObject* object);

// Hands out the sub-object when the object reports the wanted kind.
SubObject* CombatPathT_GetPathRequest_CombatBehaviorUseCover(SomeObject* object, uint32_t auiType)
{
    if (CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover(object) == auiType && object != 0)
        return &object->target;
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorUseCover

// @f4 0x1411d3160  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
int CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover(void* a1);

void* CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(void* self, int auiType)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover(self);
    if (result == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0x98;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d31a0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
int CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover(void* a1);

void* CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(void* self, int auiType)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover(self);
    if (result == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0x78;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d31e0  game/ai/combat/CombatPath.inl:36
namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
int CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover(void* a1);

void* CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(void* self, int auiType)
{
    int result = CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover(self);
    if (result == auiType && self != nullptr)
    {
        return static_cast<char*>(self) + 0x40;
    }
    return nullptr;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d3220  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatBehaviorUseCover {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatBehaviorUseCover(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorUseCover

// @f4 0x1411d3230  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d3240  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char str_CombatCoveredPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCoveredPath);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d3280  game/ai/combat/CombatPath.h:262
namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char str_CombatPath[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatPath);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d32d0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatBehaviorUseCover {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatBehaviorUseCover(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatCoveredPath_CombatBehaviorUseCover

// @f4 0x1411d32e0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatBehaviorUseCover {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatBehaviorUseCover(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatSharedPathT_CombatPath_CombatBehaviorUseCover

// @f4 0x1411d32f0  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    void* unk78;
};

void* CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d3300  game/ai/combat/CombatPath.h:275
namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d3310  game/ai/combat/CombatPath.h:293
__int64 CombatPathRequest_GetRequest_CombatPathingGoalPolicyFindFlankCover(const __int64* value)
{
    return *value;
}

// @f4 0x1411d3320  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatBehaviorUseCover {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* CombatPathT_GetRequest_CombatBehaviorUseCover(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorUseCover

// @f4 0x1411d3330  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
struct Object {
    uint8_t pad0[0x98];
    void* field;
};

void* CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(Object* obj)
{
    return obj->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d3340  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    void* unk78;
};

void* CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(UnkObject* self) {
    return self->unk78;
}
}   // namespace ns_CombatPathT_GetRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d3350  game/ai/combat/CombatPath.h:274
namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void* CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(UnkObject* self) {
    return self->unk40;
}
}   // namespace ns_CombatPathT_GetRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d3360  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatBehaviorUseCover {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover();

void CombatPathT_GetRequestType_CombatBehaviorUseCover(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorUseCover

// @f4 0x1411d3370  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover();

void CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d3380  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover();

void CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d3390  game/ai/combat/CombatPath.h:263
namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
void CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover();

void CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(void)
{
    CombatPathRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d33a0  game/ai/combat/CombatPathBuilder.inl:563
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t str_CombatPathingSearchPolicyStandard[];
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&tmp, str_CombatPathingSearchPolicyStandard, BSCRC32::FORCE_CASE_NONE, 0);
        val = tmp;
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 488;
    }
    return nullptr;
}

// @f4 0x1411d3420  game/ai/combat/CombatPathBuilder.inl:563
extern "C" {
void BSCRC32_GenerateCRC_char_ForceCaseMode(uint32_t* out, const void* s, uint32_t a, uint32_t b);
extern const uint8_t str_CombatPathingSearchPolicyStandard[];
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
}

void* CombatNavmeshSearchT_GetSearchPolicy_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard(uint8_t* obj, uint32_t id)
{
    uint32_t val;
    if (!(CombatPathingSearchPolicyStandard_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyStandard_GetClassType_local_static_guard |= 1;
        uint32_t tmp = 0;
        BSCRC32_GenerateCRC_char_ForceCaseMode(&tmp, str_CombatPathingSearchPolicyStandard, BSCRC32::FORCE_CASE_NONE, 0);
        val = tmp;
        CombatPathingSearchPolicyStandard_GetClassType_uiclassType = val;
    } else {
        val = CombatPathingSearchPolicyStandard_GetClassType_uiclassType;
    }
    if (val == id && obj) {
        return obj + 488;
    }
    return nullptr;
}

// @f4 0x1411d34d0  game/ai/combat/CombatBehaviorUseCover.h:86
namespace ns_CombatBehaviorContextCover_GetTimeInCover {
class CombatBehaviorContextCover
{
public:
    float GetTimeInCover() const;

    uint64_t unk00, unk08, unk10;
    float startTime;        // 0x18
};
extern float AITimer_fTimer;     // the current combat time

// Time since the start time stored in the context.
float CombatBehaviorContextCover::GetTimeInCover() const
{
    return AITimer_fTimer - startTime;
}
}   // namespace ns_CombatBehaviorContextCover_GetTimeInCover

// @f4 0x1411d34e0  game/ai/combat/CombatBehaviorTreeNode.h:230
namespace ns_CombatBehaviorTreeConditionalNode_GetType_OpLessThan {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_OpLessThan;
extern unsigned char CombatBehaviorTreeConditionalNode_type_OpLessThan[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_OpLessThan();

void* CombatBehaviorTreeConditionalNode_GetType_OpLessThan()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_OpLessThan & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_OpLessThan = CombatBehaviorTreeConditionalNode_local_static_guard_OpLessThan | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_OpLessThan, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_OpLessThan);
    }
    return CombatBehaviorTreeConditionalNode_type_OpLessThan;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_OpLessThan

// @f4 0x1411d3540  game/ai/combat/CombatBehaviorTreeNode.h:230
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorMemberFunc_CombatBehaviorContextCover {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorMemberFunc;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorMemberFunc_CombatBehaviorContextCover[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMemberFunc_CombatBehaviorContextCover();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorMemberFunc_CombatBehaviorContextCover()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorMemberFunc & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorMemberFunc = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorMemberFunc | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorMemberFunc_CombatBehaviorContextCover, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMemberFunc_CombatBehaviorContextCover);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorMemberFunc_CombatBehaviorContextCover;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorMemberFunc_CombatBehaviorContextCover

// @f4 0x1411d35a0  game/ai/combat/CombatBehaviorTreeNode.h:230
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorUnaryExpression_CombatBehaviorContextCover {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorUnaryExpression_CombatBehaviorMemberFunc;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorUnaryExpression_CombatBehaviorContextCover[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorUnaryExpression();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorUnaryExpression_CombatBehaviorContextCover()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorUnaryExpression_CombatBehaviorMemberFunc & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorUnaryExpression_CombatBehaviorMemberFunc = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorUnaryExpression_CombatBehaviorMemberFunc | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorUnaryExpression_CombatBehaviorContextCover, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorUnaryExpression);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorUnaryExpression_CombatBehaviorContextCover;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorUnaryExpression_CombatBehaviorContextCover

// @f4 0x1411d3600  game/ai/combat/CombatBehaviorTreeNode.h:198
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatBehaviorContextCover {
extern int CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorContextCover;
extern unsigned char CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextCover[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextCover();

void* CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatBehaviorContextCover()
{
    if ((CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorContextCover & 1) == 0)
    {
        CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorContextCover = CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_CombatBehaviorContextCover | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextCover, "CombatBehaviorTreeNodeEvaluateFunction");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextCover);
    }
    return CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextCover;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatBehaviorContextCover

// @f4 0x1411d3660  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_RandomChoiceChildSelector {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_RandomChoiceChildSelector;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_RandomChoiceChildSelector[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_RandomChoiceChildSelector();

void* CombatBehaviorTreeNodeObjectBase_GetType_RandomChoiceChildSelector()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_RandomChoiceChildSelector & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_RandomChoiceChildSelector = CombatBehaviorTreeNodeObjectBase_local_static_guard_RandomChoiceChildSelector | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_RandomChoiceChildSelector, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_RandomChoiceChildSelector);
    }
    return CombatBehaviorTreeNodeObjectBase_type_RandomChoiceChildSelector;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_RandomChoiceChildSelector

// @f4 0x1411d36c0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorFallbackSelector_RandomChanceChildSelector {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFallbackSelector;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallbackSelector_RandomChanceChildSelector[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallbackSelector();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorFallbackSelector_RandomChanceChildSelector()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFallbackSelector & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFallbackSelector = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFallbackSelector | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallbackSelector_RandomChanceChildSelector, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallbackSelector);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallbackSelector_RandomChanceChildSelector;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorFallbackSelector_RandomChanceChildSelector

// @f4 0x1411d3720  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackFromCover_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAttackFromCover;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAttackFromCover[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAttackFromCover();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackFromCover_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAttackFromCover & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAttackFromCover = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorAttackFromCover | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAttackFromCover, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAttackFromCover);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAttackFromCover;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackFromCover_GetType

// @f4 0x1411d3780  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorBlindFireFromCover {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBlindFireFromCover;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlindFireFromCover[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlindFireFromCover();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorBlindFireFromCover()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBlindFireFromCover & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBlindFireFromCover = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorBlindFireFromCover | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlindFireFromCover, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlindFireFromCover);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlindFireFromCover;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorBlindFireFromCover

// @f4 0x1411d37e0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorChangeCoverDirection {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChangeCoverDirection;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverDirection[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverDirection();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorChangeCoverDirection()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChangeCoverDirection & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChangeCoverDirection = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChangeCoverDirection | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverDirection, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverDirection);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverDirection;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorChangeCoverDirection

// @f4 0x1411d3840  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorChangeCoverPosition {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChangeCoverPosition;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverPosition[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverPosition();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorChangeCoverPosition()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChangeCoverPosition & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChangeCoverPosition = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChangeCoverPosition | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverPosition, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverPosition);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverPosition;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorChangeCoverPosition

// @f4 0x1411d38a0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChangeCoverStance_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChangeCoverStance;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverStance[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverStance();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorChangeCoverStance_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChangeCoverStance & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChangeCoverStance = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorChangeCoverStance | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverStance, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverStance);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverStance;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChangeCoverStance_GetType

// @f4 0x1411d3900  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverAdvance_GetType {
// The C runtime's exit-handler registration; used to destroy a static object.
extern "C" int atexit_atonexit(void (__cdecl* function)(void));

// Builds a fixed string from a literal.  src: reasoned name
extern "C" void BSFixedString_ctor_char(BSFixedString* self, const char* name);

// The one-time "CombatBehaviorTreeNodeObject" name, its construction flag and
// the destructor the exit handler runs.
extern "C" BSFixedString CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverAdvance;
extern "C" uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCoverAdvance;
extern "C" char atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverAdvance;

// Returns the shared name of a node object, building it on first use.  src: RTTI
BSFixedString* CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverAdvance_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCoverAdvance & 1) == 0) {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCoverAdvance |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverAdvance, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(reinterpret_cast<void (__cdecl*)(void)>(&atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverAdvance));
    }
    return &CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverAdvance;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverAdvance_GetType

// @f4 0x1411d3960  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverFlank_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCoverFlank;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverFlank[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverFlank();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverFlank_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCoverFlank & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCoverFlank = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCoverFlank | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverFlank, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverFlank);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverFlank;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverFlank_GetType

// @f4 0x1411d39c0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverPairedRush_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCoverPairedRush;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverPairedRush[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverPairedRush();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverPairedRush_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCoverPairedRush & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCoverPairedRush = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCoverPairedRush | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverPairedRush, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverPairedRush);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverPairedRush;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverPairedRush_GetType

// @f4 0x1411d3a20  game/ai/combat/CombatBehaviorTreeNode.h:91
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCoverRush;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverRush[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverRush();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverRush_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCoverRush & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCoverRush = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorCoverRush | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverRush, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverRush);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverRush;
}

// @f4 0x1411d3a80  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindCover_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindCover;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindCover[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindCover();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindCover_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindCover & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindCover = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorFindCover | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindCover, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindCover);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindCover;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindCover_GetType

// @f4 0x1411d3ae0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIgnoreFailure_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorIgnoreFailure;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorIgnoreFailure[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorIgnoreFailure();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorIgnoreFailure_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorIgnoreFailure & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorIgnoreFailure = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorIgnoreFailure | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorIgnoreFailure, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorIgnoreFailure);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorIgnoreFailure;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIgnoreFailure_GetType

// @f4 0x1411d3b40  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorLoop;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLoop();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorLoop & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorLoop = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorLoop | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLoop);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_GetType

// @f4 0x1411d3ba0  game/ai/combat/CombatBehaviorTreeNode.h:91
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitBehindCover_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWaitBehindCover;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitBehindCover[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitBehindCover();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitBehindCover_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWaitBehindCover & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWaitBehindCover = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorWaitBehindCover | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitBehindCover, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitBehindCover);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitBehindCover;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitBehindCover_GetType

// @f4 0x1411d3c00  game/ai/combat/combatpathingrequestgeneric.h:71
namespace ns_CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyFindFlankCover {
void CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover();

void CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyFindFlankCover(void)
{
    CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_GetType_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d3c10  game/ai/combat/CombatBehaviorTreeNode.h:283
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorContextCover_bool {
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
// src: PC_PDB_2019 0x1411d3c10
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, bool (CombatBehaviorContextCover::*)() const> > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorContextCover>()->*Value.Expression.Function)();
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorContextCover_bool

// @f4 0x1411d3c70  game/ai/combat/CombatBehaviorTreeNode.h:283
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_float_CombatBehaviorContextCover {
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
// src: PC_PDB_2019 0x1411d3c70
template<>
float CombatBehaviorTreeValueNodeT<float, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextCover, float (CombatBehaviorContextCover::*)() const> > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorContextCover>()->*Value.Expression.Function)();
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_float_CombatBehaviorContextCover

// @f4 0x1411d3eb0  game/ai/combat/CombatBehaviorFlowControl.inl:124
namespace ns_CombatBehaviorFallbackSelector_RandomChanceChildSelector_LoadGame {
extern "C" void RandomChanceChildSelector_LoadGame(void* self);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* dst, void* src, uint32_t size, uint32_t count);

extern "C" void CombatBehaviorFallbackSelector_RandomChanceChildSelector_LoadGame(void* self, void* apLoadGameBuffer)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    RandomChanceChildSelector_LoadGame(p + 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, p + 8, 4, 4);
}
}   // namespace ns_CombatBehaviorFallbackSelector_RandomChanceChildSelector_LoadGame

// @f4 0x1411d3fe0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_RandomChoiceChildSelector {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame_RandomChoiceChildSelector(void* apArg1, void* apThread)
{
    int offset = *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize;
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apThread, offset);
    *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_RandomChoiceChildSelector

// @f4 0x1411d4010  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFallbackSelector_RandomChanceChildSelector {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void RandomChanceChildSelector_LoadGame(void* dst, void* src);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* dst, void* src, uint32_t size, uint32_t align);

struct Buffer {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFallbackSelector_RandomChanceChildSelector(Buffer* self, Buffer* apThread, void* apLoadGameBuffer)
{
    uint32_t newSize = apThread->size + 0xc;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);
    uint32_t oldSize = apThread->size;
    apThread->size = newSize;
    uint8_t* slot = apThread->data + oldSize;
    if (slot != nullptr) {
        *(uint32_t*)(slot + 4) = 0;
        *(uint32_t*)(slot + 8) = 0xFFFFFFFF;
    }
    uint8_t* entry = apThread->data + apThread->unk120;
    RandomChanceChildSelector_LoadGame(entry + 4, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, entry + 8, 4, 4);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorFallbackSelector_RandomChanceChildSelector

// @f4 0x1411d4090  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackFromCover_LoadGame {
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t AITimer_LoadGame(uint64_t, uint64_t);
uint64_t CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};
uint64_t CombatBehaviorEventSink_ctor_CombatBehaviorAttackFromCover_CombatSuppressiveFireRequest(uint64_t);
uint64_t CombatBehaviorEventSink_ctor_CombatActorHitEvent(uint64_t);

struct CombatBehaviorThread {
    uint64_t Stack_pBuffer;
    uint8_t unknown8[4];
    uint32_t Stack_uiSize;
    uint8_t unknown10[272];
    uint32_t uiStackPosition;
};

uint64_t CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackFromCover_LoadGame(uint64_t self, CombatBehaviorThread* typed2, uint64_t apLoadGameBuffer)
{
    const uint32_t value151 = typed2->Stack_uiSize;
    CombatBehaviorStack_CheckBuffer(reinterpret_cast<uintptr_t>(typed2), (value151 + 0x20));
    const uint32_t value371 = typed2->Stack_uiSize;
    typed2->Stack_uiSize = (value151 + 0x20);
    const uint64_t value451 = typed2->Stack_pBuffer;
    if (!((static_cast<uint64_t>(value371) + value451) == 0)) {
        CombatBehaviorEventSink_ctor_CombatBehaviorAttackFromCover_CombatSuppressiveFireRequest((static_cast<uint64_t>(value371) + value451) + 0x1);
        CombatBehaviorEventSink_ctor_CombatActorHitEvent((static_cast<uint64_t>(value371) + value451) + 0x2);
        *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value371) + value451) + 0x4) = 0xff7fffffu;
        *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value371) + value451) + 0x8) = 0xff7fffffu;
        *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value371) + value451) + 0xc) = 0xff7fffffu;
        *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value371) + value451) + 0x10) = 0xff7fffffu;
        *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value371) + value451) + 0x18) = 0;
    }
    const uint32_t value1041 = typed2->uiStackPosition;
    const uint64_t value1131 = typed2->Stack_pBuffer;
    AITimer_LoadGame((static_cast<uint64_t>(value1041) + value1131) + 0x4, apLoadGameBuffer);
    AITimer_LoadGame((static_cast<uint64_t>(value1041) + value1131) + 0xc, apLoadGameBuffer);
    const uint64_t callResult1401 = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    const uint64_t value1451 = *reinterpret_cast<const uint64_t*>((static_cast<uint64_t>(value1041) + value1131) + 0x18);
    if (!(value1451 == callResult1401)) {
        if (!(callResult1401 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult1401)->value);
        }
        *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value1041) + value1131) + 0x18) = callResult1401;
        if (!(value1451 == 0)) {
            const uint32_t atomicValue1721 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value1451)->value));
            if (!(atomicValue1721 != 0)) {
                const uint64_t value1781 = *reinterpret_cast<const uint64_t*>(value1451);
                const uint64_t callResult1811 = reinterpret_cast<NiRefObject*>(value1451)->DeleteThis();
                return callResult1811;
            } else {
                return callResult1401;
            }
        } else {
            return callResult1401;
        }
    } else {
        return callResult1401;
    }
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackFromCover_LoadGame

// @f4 0x1411d4160  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorBlindFireFromCover {
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t AITimer_LoadGame(uint64_t, uint64_t);
uint64_t CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class NiRefObject {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t DeleteThis() = 0;
};
uint64_t CombatBehaviorEventSink_ctor_CombatBehaviorAttackFromCover_CombatSuppressiveFireRequest(uint64_t);
uint64_t CombatBehaviorEventSink_ctor_CombatActorHitEvent(uint64_t);

struct CombatBehaviorThread {
    uint64_t Stack_pBuffer;
    uint8_t unknown8[4];
    uint32_t Stack_uiSize;
    uint8_t unknown10[272];
    uint32_t uiStackPosition;
};

uint64_t CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorBlindFireFromCover(uint64_t self, CombatBehaviorThread* typed2, uint64_t apLoadGameBuffer)
{
    const uint32_t value151 = typed2->Stack_uiSize;
    CombatBehaviorStack_CheckBuffer(reinterpret_cast<uintptr_t>(typed2), (value151 + 0x20));
    const uint32_t value371 = typed2->Stack_uiSize;
    typed2->Stack_uiSize = (value151 + 0x20);
    const uint64_t value451 = typed2->Stack_pBuffer;
    if (!((static_cast<uint64_t>(value371) + value451) == 0)) {
        CombatBehaviorEventSink_ctor_CombatBehaviorAttackFromCover_CombatSuppressiveFireRequest((static_cast<uint64_t>(value371) + value451) + 0x1);
        CombatBehaviorEventSink_ctor_CombatActorHitEvent((static_cast<uint64_t>(value371) + value451) + 0x2);
        *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value371) + value451) + 0x4) = 0xff7fffffu;
        *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value371) + value451) + 0x8) = 0xff7fffffu;
        *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value371) + value451) + 0xc) = 0xff7fffffu;
        *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value371) + value451) + 0x10) = 0xff7fffffu;
        *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value371) + value451) + 0x18) = 0;
    }
    const uint32_t value1041 = typed2->uiStackPosition;
    const uint64_t value1131 = typed2->Stack_pBuffer;
    AITimer_LoadGame((static_cast<uint64_t>(value1041) + value1131) + 0x4, apLoadGameBuffer);
    AITimer_LoadGame((static_cast<uint64_t>(value1041) + value1131) + 0xc, apLoadGameBuffer);
    const uint64_t callResult1401 = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(apLoadGameBuffer);
    const uint64_t value1451 = *reinterpret_cast<const uint64_t*>((static_cast<uint64_t>(value1041) + value1131) + 0x18);
    if (!(value1451 == callResult1401)) {
        if (!(callResult1401 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(callResult1401)->value);
        }
        *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value1041) + value1131) + 0x18) = callResult1401;
        if (!(value1451 == 0)) {
            const uint32_t atomicValue1721 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value1451)->value));
            if (!(atomicValue1721 != 0)) {
                const uint64_t value1781 = *reinterpret_cast<const uint64_t*>(value1451);
                const uint64_t callResult1811 = reinterpret_cast<NiRefObject*>(value1451)->DeleteThis();
                return callResult1811;
            } else {
                return callResult1401;
            }
        } else {
            return callResult1401;
        }
    } else {
        return callResult1401;
    }
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorBlindFireFromCover

// @f4 0x1411d4230  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorChangeCoverDirection {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void AITimer_LoadGame(void* dst, void* src);

struct CombatBehaviorThread {
    uint8_t* Stack_pBuffer;
    uint32_t Stack_uiBufferSize;
    uint32_t Stack_uiSize;
    uint8_t unk10[0x110];
    uint32_t uiStackPosition;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorChangeCoverDirection(void* self, CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    uint32_t newSize = apThread->Stack_uiSize + 8;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);
    uint32_t oldSize = apThread->Stack_uiSize;
    apThread->Stack_uiSize = newSize;
    uint8_t* p = apThread->Stack_pBuffer + oldSize;
    if (p != nullptr) {
        *(uint32_t*)p = 0xff7fffff;
        *(uint32_t*)(p + 4) = 0xff7fffff;
    }
    void* dst = apThread->Stack_pBuffer + apThread->uiStackPosition;
    AITimer_LoadGame(dst, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorChangeCoverDirection

// @f4 0x1411d4290  game/ai/combat/CombatBehaviorTreeNode.inl:70
// A 32-byte record with two bounds that start at -FLT_MAX.
struct CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorChangeCoverPosition_Record
{
    CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorChangeCoverPosition_Record() throw() : unk00(0), unk08(0), minA(-3.402823466e+38f), minB(-3.402823466e+38f) {}
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    float    minA; // 0x14
    float    minB; // 0x18
    uint32_t unk1C;
};

// Reasoned: a byte buffer that records are appended to.
struct CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorChangeCoverPosition_Buffer
{
    void CombatBehaviorStack_CheckBuffer(uint32_t size); // reserves

    uint8_t* data;    // 0x00
    uint32_t unk08;
    uint32_t size;    // 0x0c
    uint8_t  unk10[0x110];
    uint32_t current; // 0x120
};

void CombatBehaviorChangeCoverPosition_LoadGame(void* record, void* value);

// The handler does not use its own state: it appends an empty record, then fills the current one.
struct CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorChangeCoverPosition_Handler
{
    void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorChangeCoverPosition(CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorChangeCoverPosition_Buffer* buffer, void* value);
};

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorChangeCoverPosition_Handler::CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorChangeCoverPosition(CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorChangeCoverPosition_Buffer* buffer, void* value)
{
    uint32_t newSize = buffer->size + sizeof(CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorChangeCoverPosition_Record);
    buffer->CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t offset = buffer->size;
    buffer->size = newSize;
    new (buffer->data + offset) CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorChangeCoverPosition_Record();
    CombatBehaviorChangeCoverPosition_LoadGame(buffer->data + buffer->current, value);
}

// @f4 0x1411d4300  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorChangeCoverStance {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorChangeCoverStance(void* apArg1, void* apThread)
{
    int offset = *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize;
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apThread, offset);
    *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorChangeCoverStance

// @f4 0x1411d4330  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverAdvance_LoadGame {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorFindCover_LoadGame(void* pointer, void* context);

struct Element
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint8_t unknown020[8];
    uint32_t unknown028;
    uint32_t unknown02c;
    uint32_t unknown030;
};

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint8_t unknown008[4];
    uint32_t Stack_uiSize;
    uint8_t unknown010[0x110];
    uint32_t uiStackPosition;
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverAdvance_LoadGame(void* context, CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    uint32_t nextOffset = apThread->Stack_uiSize + 0x38;
    CombatBehaviorStack_CheckBuffer(apThread, nextOffset);
    uint32_t currentOffset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = nextOffset;
    Element* element = (Element*)(apThread->Stack_pBuffer + currentOffset);
    if (element != nullptr)
    {
        element->unknown028 = 0xff7fffff;
        element->unknown02c = 0xff7fffff;
        element->unknown000 = 0;
        element->unknown008 = 0;
        element->unknown010 = 0;
        element->unknown018 = 0;
        element->unknown030 = 0xbf800000;
        element->unknown020[0] = 0;
        element->unknown020[1] = 0;
        element->unknown020[2] = 0;
        element->unknown020[3] = 0;
        element->unknown020[4] = 0;
        element->unknown020[5] = 0;
        element->unknown020[6] = 0;
        element->unknown020[7] = 0;
    }
    CombatBehaviorFindCover_LoadGame(apThread->Stack_pBuffer + apThread->uiStackPosition, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverAdvance_LoadGame

// @f4 0x1411d43b0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverFlank_LoadGame {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorFindCover_LoadGame(void* pointer, void* context);

struct Element
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint8_t unknown020[8];
    uint32_t unknown028;
    uint32_t unknown02c;
    uint32_t unknown030;
};

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint8_t unknown008[4];
    uint32_t Stack_uiSize;
    uint8_t unknown010[0x110];
    uint32_t uiStackPosition;
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverFlank_LoadGame(void* context, CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    uint32_t nextOffset = apThread->Stack_uiSize + 0x38;
    CombatBehaviorStack_CheckBuffer(apThread, nextOffset);
    uint32_t currentOffset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = nextOffset;
    Element* element = (Element*)(apThread->Stack_pBuffer + currentOffset);
    if (element != nullptr)
    {
        element->unknown028 = 0xff7fffff;
        element->unknown02c = 0xff7fffff;
        element->unknown000 = 0;
        element->unknown008 = 0;
        element->unknown010 = 0;
        element->unknown018 = 0;
        element->unknown030 = 0xbf800000;
        element->unknown020[0] = 0;
        element->unknown020[1] = 0;
        element->unknown020[2] = 0;
        element->unknown020[3] = 0;
        element->unknown020[4] = 0;
        element->unknown020[5] = 0;
        element->unknown020[6] = 0;
        element->unknown020[7] = 0;
    }
    CombatBehaviorFindCover_LoadGame(apThread->Stack_pBuffer + apThread->uiStackPosition, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverFlank_LoadGame

// @f4 0x1411d44d0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverRush_LoadGame {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorCoverRush_LoadGame(void* self, void* param);

struct Container {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverRush_LoadGame(Container* self, Container* apThread, void* apLoadGameBuffer)
{
    uint32_t newSize = apThread->unk0c + 0x18;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);
    uint32_t oldSize = apThread->unk0c;
    apThread->unk0c = newSize;
    uint8_t* entry = (uint8_t*)apThread->unk00 + oldSize;
    if (entry != nullptr) {
        *(uint32_t*)(entry + 0x10) = 0xff7fffff;
        *(uint32_t*)(entry + 0x14) = 0xff7fffff;
        *(uint64_t*)(entry + 0) = 0;
        *(uint64_t*)(entry + 8) = 0;
    }
    uint8_t* target = (uint8_t*)apThread->unk00 + apThread->unk120;
    CombatBehaviorCoverRush_LoadGame(target, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverRush_LoadGame

// @f4 0x1411d4540  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindCover_LoadGame {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorFindCover_LoadGame(void* pointer, void* context);

struct Element
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint8_t unknown020[8];
    uint32_t unknown028;
    uint32_t unknown02c;
    uint32_t unknown030;
};

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint8_t unknown008[4];
    uint32_t Stack_uiSize;
    uint8_t unknown010[0x110];
    uint32_t uiStackPosition;
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindCover_LoadGame(void* context, CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    uint32_t nextOffset = apThread->Stack_uiSize + 0x38;
    CombatBehaviorStack_CheckBuffer(apThread, nextOffset);
    uint32_t currentOffset = apThread->Stack_uiSize;
    apThread->Stack_uiSize = nextOffset;
    Element* element = (Element*)(apThread->Stack_pBuffer + currentOffset);
    if (element != nullptr)
    {
        element->unknown028 = 0xff7fffff;
        element->unknown02c = 0xff7fffff;
        element->unknown000 = 0;
        element->unknown008 = 0;
        element->unknown010 = 0;
        element->unknown018 = 0;
        element->unknown030 = 0xbf800000;
        element->unknown020[0] = 0;
        element->unknown020[1] = 0;
        element->unknown020[2] = 0;
        element->unknown020[3] = 0;
        element->unknown020[4] = 0;
        element->unknown020[5] = 0;
        element->unknown020[6] = 0;
        element->unknown020[7] = 0;
    }
    CombatBehaviorFindCover_LoadGame(apThread->Stack_pBuffer + apThread->uiStackPosition, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindCover_LoadGame

// @f4 0x1411d45c0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIgnoreFailure_LoadGame {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorIgnoreFailure_LoadGame(void* apArg1, void* apThread)
{
    int offset = *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize;
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apThread, offset);
    *(int *)&((fields::CombatBehaviorThread *)apThread)->Stack_uiSize = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIgnoreFailure_LoadGame

// @f4 0x1411d45f0  game/ai/combat/CombatBehaviorTreeNode.inl:70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_LoadGame {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorSequence_LoadGame(void* self, void* arg);

struct Cls {
    uint8_t* data;
    uint8_t unk08[4];
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_LoadGame(Cls* self, Cls* apThread, void* apLoadGameBuffer)
{
    uint32_t newSize = apThread->size + 4;
    CombatBehaviorStack_CheckBuffer(apThread, newSize);
    uint32_t oldSize = apThread->size;
    apThread->size = newSize;
    uint32_t* slot = reinterpret_cast<uint32_t*>(apThread->data + oldSize);
    if (slot != nullptr) {
        *slot = 0;
    }
    void* target = apThread->data + apThread->offset120;
    CombatBehaviorSequence_LoadGame(target, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_LoadGame

// @f4 0x1411d4770  game/ai/combat/CombatPath.inl:207
namespace ns_CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyFindFlankCover {
// A save game being read.  src: f4decomp_symbols.json (BGSLoadGameBuffer::LoadDataEndian)
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);
};


class CombatCoverSearch;
class CombatPathingRequest;


// Goal policy: find cover.  src: PC_PDB_2019 CombatPathingGoalPolicyFindCover
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    NiPointer<CombatCoverSearch> spCoverSearch;
};

// Goal policy: find flanking cover.  src: PC_PDB_2019 CombatPathingGoalPolicyFindFlankCover
class CombatPathingGoalPolicyFindFlankCover : public CombatPathingGoalPolicyFindCover {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathingGoalPolicyFindCover::LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadDataEndian(&fThreatHeading, sizeof(fThreatHeading), sizeof(fThreatHeading));
    }

    float fThreatHeading;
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

template <class GoalPolicy, class SearchPolicy>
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
template <class GoalPolicy, class SearchPolicy>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<GoalPolicy, SearchPolicy> > {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    GoalPolicy GoalData;
    SearchPolicy SearchData;
};

// Reads the request, its goal and its search state from a save game.  src: PC_PDB_2019 0x1411d4770
template <>
void CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard> >::LoadGame(apLoadGameBuffer);
    GoalData.LoadGame(apLoadGameBuffer);
    SearchData.LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatPathRequestGeneric_LoadGame_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d47d0  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};




void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void vf04();
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void vf08();
    virtual void vf09();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void vf0d();
    virtual void vf0e();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;    // the combat path manager

// src: PC_PDB_2019 (CombatCoveredPath)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the covered path)
    int32_t GetState() const { return m_coveredState; }

    int32_t m_coveredState;         // 40
    uint8_t pad44[0x78 - 0x44];
};

// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the shared path)
    int32_t GetState() const { return m_sharedState; }

    uint8_t padShared[0x40];
    int32_t m_sharedState;          // +40
    uint8_t padShared44[0x58 - 0x44];
};


// src: symbol map (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover : public CombatPathingGoalPolicyFindCover
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathingGoalPolicyFindCover::LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadDataEndian(&fFlankAngle, sizeof(fFlankAngle), sizeof(fFlankAngle));
    }

    float fFlankAngle;    // 10 (reasoned name)
    uint8_t pad14[0x4];
};


// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};

// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1411d47d0
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatSharedPathT<CombatCoveredPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d4970  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};




void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void vf04();
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void vf08();
    virtual void vf09();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void vf0d();
    virtual void vf0e();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;    // the combat path manager

// src: PC_PDB_2019 (CombatSharedPathT<T>)
template <class T>
class CombatSharedPathT : public T
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the shared path)
    int32_t GetState() const { return m_sharedState; }

    uint8_t padShared[0x40];
    int32_t m_sharedState;          // +40
    uint8_t padShared44[0x58 - 0x44];
};


// src: symbol map (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover : public CombatPathingGoalPolicyFindCover
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathingGoalPolicyFindCover::LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadDataEndian(&fFlankAngle, sizeof(fFlankAngle), sizeof(fFlankAngle));
    }

    float fFlankAngle;    // 10 (reasoned name)
    uint8_t pad14[0x4];
};


// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};

// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1411d4970
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatSharedPathT<CombatPath>, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_LoadGame_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d4b10  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};




void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void vf04();
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void vf08();
    virtual void vf09();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void vf0d();
    virtual void vf0e();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;    // the combat path manager

// src: PC_PDB_2019 (CombatCoveredPath)
class CombatCoveredPath : public CombatPath
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    // src: reasoned name (the request state of the covered path)
    int32_t GetState() const { return m_coveredState; }

    int32_t m_coveredState;         // 40
    uint8_t pad44[0x78 - 0x44];
};


// src: symbol map (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover : public CombatPathingGoalPolicyFindCover
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathingGoalPolicyFindCover::LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadDataEndian(&fFlankAngle, sizeof(fFlankAngle), sizeof(fFlankAngle));
    }

    float fFlankAngle;    // 10 (reasoned name)
    uint8_t pad14[0x4];
};


// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};

// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1411d4b10
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatCoveredPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_LoadGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d4ca0  game/ai/combat/CombatPath.inl:73
namespace ns_CombatPathT_LoadGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
// src: symbol map (BGSLoadGameBuffer)
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};




void MemoryManager_UpdateInitState(MemoryManager* instance, uint32_t* state);     // UpdateInitState: creates the singleton
extern MemoryManager MemoryManager_Instance_cbuffer;                               // the memory manager singleton
extern uint32_t MemoryManager_Instance_uiinitFence;                                    // its initialization state (2 = ready)

__forceinline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019 (BSPathingSolution)
class BSPathingSolution
{
public:
    void BSPathingSolution_dtor();                                         // destructor

    // src: reasoned name (frees the object once its last reference is gone)
    void Destroy()
    {
        BSPathingSolution_dtor();
        GetMemoryManager().Deallocate(this, false);
    }

    volatile long m_refCount;   // 00
};

// src: symbol map (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : m_pointer(0) {}
    explicit BSTSmartPointer(T* pointer) : m_pointer(pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    // src: reasoned name (drops the reference without the destructor)
    void Release()
    {
        T* pointer = m_pointer;
        if (pointer && _InterlockedDecrement(&pointer->m_refCount) == 0)
            pointer->Destroy();
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
    // src: reasoned name (slot 14, reads a pathing solution smart pointer)
    virtual void ReadSolution(BSTSmartPointer<BSPathingSolution>& solution);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (CombatPath)
class CombatPath
{
public:
    virtual ~CombatPath();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void vf04();
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void vf08();
    virtual void vf09();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void vf0d();
    virtual void vf0e();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
    // src: reasoned name (slot 18, the pathing request of the path)
    virtual BSPathingRequest* GetPathingRequest() const;

    // src: reasoned name (the request state of the path)
    int32_t GetState() const { return eState; }

    uint8_t pad08[0x14 - 0x08];
    int32_t eState;                 // 14
    uint8_t pad18[0x40 - 0x18];
};

// src: PC_PDB_2019 (CombatPathManager)
class CombatPathManager
{
public:
    bool SetPath(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request, const BSTSmartPointer<BSPathingSolution>& solution);
    bool QueueRequest(const CombatPath* path, const BSTSmartPointer<BSPathingRequest>& request);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;    // the combat path manager


// src: symbol map (CombatPathingGoalPolicyFindFlankCover)
class CombatPathingGoalPolicyFindFlankCover : public CombatPathingGoalPolicyFindCover
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathingGoalPolicyFindCover::LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadDataEndian(&fFlankAngle, sizeof(fFlankAngle), sizeof(fFlankAngle));
    }

    float fFlankAngle;    // 10
    uint8_t pad14[0x4];
};


// src: PC_PDB_2019 (CombatPathDestinationNone)
class CombatPathDestinationNone
{
public:
    void LoadGame(BGSLoadGameBuffer*) {}
};
// src: symbol map (CombatPathingRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathingRequestGeneric
{
};

// src: symbol map (CombatPathRequest<T>)
template <class T>
class CombatPathRequest
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    void* m_request;                // 00
};

// src: PC_PDB_2019 (CombatPathRequestGeneric<Goal, Search>)
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> >::LoadGame(apLoadGameBuffer);
        GoalPolicy.LoadGame(apLoadGameBuffer);
        SearchPolicy.LoadGame(apLoadGameBuffer);
    }

    Goal GoalPolicy;                // 08
    Search SearchPolicy;            // 20
};

// src: PC_PDB_2019 (CombatPathT<Path, Request, Destination>)
template <class Path, class Request, class Destination>
class CombatPathT : public Path, public Request, public Destination
{
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1411d4ca0
template <class Path, class Request, class Destination>
void CombatPathT<Path, Request, Destination>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    Path::LoadGame(apLoadGameBuffer);
    Request::LoadGame(apLoadGameBuffer);
    Destination::LoadGame(apLoadGameBuffer);
    if (this->GetState() == 8) {
        PathingStreamLoadGame stream;
        stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
        BSTSmartPointer<BSPathingSolution> sppath;
        stream.Stream().ReadSolution(sppath);
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->SetPath(this, request, sppath);
        request.Release();
        sppath.Release();
        stream.PathingStreamLoadGame_dtor();
    } else if (this->GetState() == 7) {
        BSTSmartPointer<BSPathingRequest> request(this->GetPathingRequest());
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->QueueRequest(this, request);
        request.Release();
    }
}

template class CombatPathT<CombatPath, CombatPathRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>, CombatPathDestinationNone>;
}   // namespace ns_CombatPathT_LoadGame_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d4e30  game/ai/combat/combatpathingrequestgeneric.inl:73
namespace ns_CombatPathingRequestGeneric_LoadGame_CombatPathingGoalPolicyFindFlankCover {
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



// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatCoverSearch)
class CombatCoverSearch : public CombatObject {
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


// Goal policy: find cover.  src: PC_PDB_2019 CombatPathingGoalPolicyFindCover
class CombatPathingGoalPolicyFindCover : public CombatPathingGoalPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    NiPointer<CombatCoverSearch> spCoverSearch;
};

// Goal policy: find flanking cover.  src: PC_PDB_2019 CombatPathingGoalPolicyFindFlankCover
class CombatPathingGoalPolicyFindFlankCover : public CombatPathingGoalPolicyFindCover {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathingGoalPolicyFindCover::LoadGame(apLoadGameBuffer);
        apLoadGameBuffer->LoadDataEndian(&fThreatHeading, sizeof(fThreatHeading), sizeof(fThreatHeading));
    }

    float fThreatHeading;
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

// Reads the request, its goal and its search state from a save game.  src: PC_PDB_2019 0x1411d4e30
template <>
void CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathingRequest::LoadGame(apLoadGameBuffer);
    GoalData.LoadGame(apLoadGameBuffer);
    SearchData.LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatPathingRequestGeneric_LoadGame_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d4e90  game/ai/combat/CombatBlackboard.inl:644
namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorContextCover {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance_CombatBehaviorContextCover(void*);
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
    void CombatStaticBlackboard_LoadGame_CombatBehaviorContextCover(void* arg2);
};

void Context::CombatStaticBlackboard_LoadGame_CombatBehaviorContextCover(void* apLoadGameBuffer)
{
    void* arg1 = this;
    uint64_t memberName;
    ShapeList* list = (ShapeList*)BSTSingletonImplicit_QInstance_CombatBehaviorContextCover(arg1);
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
}   // namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorContextCover

// @f4 0x1411d4fa0  game/ai/combat/CombatBehaviorUseCover.cpp:1604
namespace ns_CombatChangePositionPathController_LoadGame {
struct Stream;

// src: RTTI (CombatChangePositionPathController, virtual slot 4)
class CombatChangePositionPathController
{
public:
    virtual void v0();
    virtual void DeleteThis();
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame(Stream* stream);

    char pad08[0x18 - 0x8];
    uint32_t value;   // 0x18
};

void CombatPathController_LoadGame(CombatChangePositionPathController* self, Stream* stream);
void BGSLoadGameBuffer_LoadDataEndian(Stream* stream, void* data, uint32_t size, uint32_t count);

void CombatChangePositionPathController::LoadGame(Stream* apLoadGameBuffer)
{
    CombatPathController_LoadGame(this, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &value, 4, 4);
}
}   // namespace ns_CombatChangePositionPathController_LoadGame

// @f4 0x1411d50b0  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextCover {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextCover();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray {
    SingletonArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long BSTSingletonImplicit_initBarrier_CombatBehaviorContextCover;
extern uint32_t BSTSingletonImplicit_local_static_guard_CombatBehaviorContextCover;
extern SingletonArray BSTSingletonImplicit_instance_CombatBehaviorContextCover;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray* GetSingletonArray()
{
    long state = BSTSingletonImplicit_initBarrier_CombatBehaviorContextCover;
    if (state != 2) {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_initBarrier_CombatBehaviorContextCover, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = BSTSingletonImplicit_initBarrier_CombatBehaviorContextCover;
            } while (state == 1);
        }
    }
    if (!(BSTSingletonImplicit_local_static_guard_CombatBehaviorContextCover & 1)) {
        BSTSingletonImplicit_local_static_guard_CombatBehaviorContextCover |= 1;
        BSTSingletonImplicit_instance_CombatBehaviorContextCover.SingletonArray::SingletonArray();
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorContextCover);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_CombatBehaviorContextCover = 2;
    }
    return &BSTSingletonImplicit_instance_CombatBehaviorContextCover;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextCover

// @f4 0x1411d5210  game/ai/combat/CombatPath.inl:112
namespace ns_CombatPathRequest_Queue_CombatPathingGoalPolicyFindFlankCover {
struct CombatPathingRequest;
struct Holder {
    CombatPathingRequest* target;
};

extern "C" void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern "C" bool CombatPathManager_QueuePath(void* a1, void* a2, CombatPathingRequest** a3);
extern "C" long _InterlockedIncrement(volatile long* addend);
extern "C" long _InterlockedDecrement(volatile long* addend);

struct CombatPathingRequest {
    volatile long refCount;   // +8 (vtable pointer is implicit at +0)
    virtual void Release(int destroy) = 0;
};

struct RefPtr {
    CombatPathingRequest* ptr;
    RefPtr(CombatPathingRequest* p);
    ~RefPtr();
};

inline RefPtr::RefPtr(CombatPathingRequest* p) : ptr(p)
{
    if (ptr)
        _InterlockedIncrement(&ptr->refCount);
}

inline RefPtr::~RefPtr()
{
    CombatPathingRequest* p = ptr;
    if (p) {
        if (_InterlockedDecrement(&p->refCount) == 0)
            p->Release(1);
    }
}

bool CombatPathRequest_Queue_CombatPathingGoalPolicyFindFlankCover(Holder* self, void* apPath)
{
    RefPtr tmp(self->target);
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, apPath, &tmp.ptr);
    return result;
}
}   // namespace ns_CombatPathRequest_Queue_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d5260  game/ai/combat/CombatPath.h:272
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

uint8_t CombatPathT_QueueRequest_CombatBehaviorUseCover(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 208);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}

// @f4 0x1411d52c0  game/ai/combat/CombatPath.h:272
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

uint8_t CombatPathT_QueueRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 152);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}

// @f4 0x1411d5320  game/ai/combat/CombatPath.h:272
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

uint8_t CombatPathT_QueueRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 120);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}

// @f4 0x1411d5380  game/ai/combat/CombatPath.h:272
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
}

uint8_t CombatPathT_QueueRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 64);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}

// @f4 0x1411d5420  game/ai/combat/CombatBehaviorFlowControl.inl:113
namespace ns_CombatBehaviorFallbackSelector_RandomChanceChildSelector_SaveGame {
extern "C" void RandomChanceChildSelector_SaveGame(void* self);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Cls {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct BGSSaveFormBuffer {
    uint8_t unk00[8];
    uint8_t* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
};

extern "C" void CombatBehaviorFallbackSelector_RandomChanceChildSelector_SaveGame(Cls* self, BGSSaveFormBuffer* apSaveGameBuffer)
{
    RandomChanceChildSelector_SaveGame(&self->unk04);
    uint32_t value = self->unk08;
    uint32_t newCount = apSaveGameBuffer->iBufferPosition + 4;
    if (newCount > apSaveGameBuffer->iBufferSize) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newCount);
    }
    uint32_t pos = apSaveGameBuffer->iBufferPosition;
    uint8_t* data = apSaveGameBuffer->Buffer;
    *reinterpret_cast<uint32_t*>(data + pos) = value;
    apSaveGameBuffer->iBufferPosition = newCount;
}
}   // namespace ns_CombatBehaviorFallbackSelector_RandomChanceChildSelector_SaveGame

// @f4 0x1411d5480  game/ai/combat/CombatBehaviorTreeNode.inl:357
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct LookupSource
{
    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    void* unk0d0;   // 0x0d0
    void* unk0d8;   // 0x0d8
    void* unk0e0;   // 0x0e0
    void* unk0e8;   // 0x0e8
    void* unk0f0;   // 0x0f0
    void* unk0f8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    uint32_t unk120;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void CombatBehaviorContextCover_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextCover_SaveGame(void* unused, LookupSource* source, void* arg)
{
    CombatBehaviorContextCover_SaveGame(static_cast<char*>(source->unk000) + source->unk120, arg);
}

// @f4 0x1411d54a0  game/ai/combat/CombatBehaviorTreeNode.inl:59
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_RandomChoiceChildSelector()
{
}

// @f4 0x1411d54b0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFallbackSelector_RandomChanceChildSelector {
extern "C" void RandomChanceChildSelector_SaveGame(void* self, void* src);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Cls {
    uint8_t unk00[0x08];
    void* data;
    uint32_t unk10;
    uint32_t size;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFallbackSelector_RandomChanceChildSelector(void* self, Cls* apThread, Cls* apSaveGameBuffer)
{
    uint32_t offset = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(apThread) + 0x120);
    uint8_t* base = static_cast<uint8_t*>(*reinterpret_cast<void**>(apThread)) + offset;
    RandomChanceChildSelector_SaveGame(base + 4, apSaveGameBuffer);
    uint32_t value = *reinterpret_cast<uint32_t*>(base + 8);
    uint32_t newSize = apSaveGameBuffer->size + 4;
    if (newSize > apSaveGameBuffer->unk10) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, newSize);
    }
    uint32_t pos = apSaveGameBuffer->size;
    *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(apSaveGameBuffer->data) + pos) = value;
    apSaveGameBuffer->size = newSize;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorFallbackSelector_RandomChanceChildSelector

// @f4 0x1411d5510  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackFromCover_SaveGame {
extern "C" void AITimer_SaveGame(void* self, void* arg);
extern "C" void CombatObjectT_Save_CombatObject(void* self, void* arg);

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackFromCover_SaveGame(void* self, void* apThread, void* apSaveGameBuffer)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(apThread)));
    uint32_t offset = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(apThread) + 0x120);
    uint8_t* obj = base + offset;
    AITimer_SaveGame(obj + 4, apSaveGameBuffer);
    AITimer_SaveGame(obj + 0xC, apSaveGameBuffer);
    void* value = *reinterpret_cast<void**>(obj + 0x18);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackFromCover_SaveGame

// @f4 0x1411d5560  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorBlindFireFromCover {
extern "C" void AITimer_SaveGame(void* self, void* arg);
extern "C" void CombatObjectT_Save_CombatObject(void* self, void* arg);

extern "C" void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorBlindFireFromCover(void* self, void* apThread, void* apSaveGameBuffer)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(apThread)));
    uint32_t offset = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(apThread) + 0x120);
    uint8_t* obj = base + offset;
    AITimer_SaveGame(obj + 4, apSaveGameBuffer);
    AITimer_SaveGame(obj + 0xC, apSaveGameBuffer);
    void* value = *reinterpret_cast<void**>(obj + 0x18);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorBlindFireFromCover

// @f4 0x1411d55b0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorChangeCoverDirection {
struct Context;
struct Arg;

void AITimer_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorChangeCoverDirection(Context* context, Blob* apThread, Arg* apSaveGameBuffer)
{
    AITimer_SaveGame(apThread->base + apThread->offset, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorChangeCoverDirection

// @f4 0x1411d55d0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorChangeCoverPosition {
struct Context;
struct Arg;

void CombatBehaviorChangeCoverPosition_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorChangeCoverPosition(Context* context, Blob* apThread, Arg* apSaveGameBuffer)
{
    CombatBehaviorChangeCoverPosition_SaveGame(apThread->base + apThread->offset, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorChangeCoverPosition

// @f4 0x1411d55f0  game/ai/combat/CombatBehaviorTreeNode.inl:59
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorChangeCoverStance()
{
}

// @f4 0x1411d5600  game/ai/combat/CombatBehaviorTreeNode.inl:59
struct Context;
struct Arg;

void CombatBehaviorFindCover_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverAdvance_SaveGame(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorFindCover_SaveGame(blob->base + blob->offset, arg);
}

// @f4 0x1411d5620  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverFlank_SaveGame {
struct Context;
struct Arg;

void CombatBehaviorFindCover_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverFlank_SaveGame(Context* context, Blob* apThread, Arg* apSaveGameBuffer)
{
    CombatBehaviorFindCover_SaveGame(apThread->base + apThread->offset, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverFlank_SaveGame

// @f4 0x1411d5640  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverPairedRush_SaveGame {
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
class CombatBehaviorCoverPairedRush {
public:
    CombatObject* combatObject00;
    AITimer aiTimer08;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorCoverPairedRush's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>::SaveGame(CombatBehaviorThread* apThread, BGSSaveFormBuffer* apSaveGameBuffer)
{
    CombatBehaviorCoverPairedRush* object = apThread->GetObject<CombatBehaviorCoverPairedRush>();
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save_CombatObject(apSaveGameBuffer, object->combatObject00);
    object->aiTimer08.AITimer_SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverPairedRush_SaveGame

// @f4 0x1411d5680  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverRush_SaveGame {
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
// class key unknown (no RTTI)
// src: RTTI (class key)
class CombatSharedObject;

// Saves and loads combat objects by id.  src: modding community (Buffout 4 PDB)
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    // CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save  // src: modding community (Buffout 4 PDB)
    static void CombatObjectT_Save_CombatObject(BGSSaveGameBuffer* buffer, CombatObject* object);
};

template <>
class CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    // CombatObjectT<CombatSharedObject,CombatObjectSharedSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save  // src: modding community (Buffout 4 PDB)
    static void Save(BGSSaveGameBuffer* buffer, CombatSharedObject* object);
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
class CombatBehaviorCoverRush {
public:
    CombatObject* combatObject00;
    CombatSharedObject* combatSharedObject08;
    AITimer aiTimer10;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorCoverRush's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverRush>::SaveGame(CombatBehaviorThread* apThread, BGSSaveFormBuffer* apSaveGameBuffer)
{
    CombatBehaviorCoverRush* object = apThread->GetObject<CombatBehaviorCoverRush>();
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save_CombatObject(apSaveGameBuffer, object->combatObject00);
    CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(apSaveGameBuffer, object->combatSharedObject08);
    object->aiTimer10.AITimer_SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverRush_SaveGame

// @f4 0x1411d56d0  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindCover_SaveGame {
struct Context;
struct Arg;

void CombatBehaviorFindCover_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindCover_SaveGame(Context* context, Blob* apThread, Arg* apSaveGameBuffer)
{
    CombatBehaviorFindCover_SaveGame(apThread->base + apThread->offset, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindCover_SaveGame

// @f4 0x1411d56f0  game/ai/combat/CombatBehaviorTreeNode.inl:59
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorIgnoreFailure_SaveGame()
{
}

// @f4 0x1411d5700  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_SaveGame {
struct Context;
struct Arg;

void CombatBehaviorSequence_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_SaveGame(Context* context, Blob* apThread, Arg* apSaveGameBuffer)
{
    CombatBehaviorSequence_SaveGame(apThread->base + apThread->offset, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_SaveGame

// @f4 0x1411d5720  game/ai/combat/CombatBehaviorTreeNode.inl:59
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitBehindCover_SaveGame {
extern "C" void AITimer_SaveGame(void* self, void* arg);
extern "C" void CombatObjectT_Save_CombatObject(void* self, void* arg);

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitBehindCover_SaveGame(void* self, void* apThread, void* apSaveGameBuffer)
{
    uint8_t* base = *reinterpret_cast<uint8_t**>(apThread);
    uint32_t offset = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(apThread) + 0x120);
    uint8_t* obj = base + offset;

    AITimer_SaveGame(obj + 0x18, apSaveGameBuffer);
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(obj + 0x10));
    CombatObjectT_Save_CombatObject(apSaveGameBuffer, *reinterpret_cast<void**>(obj + 0x8));
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitBehindCover_SaveGame

// @f4 0x1411d5770  game/ai/combat/CombatPath.inl:175
namespace ns_CombatPathRequest_SaveGame_CombatPathingGoalPolicyFindFlankCover {
struct CombatPathingRequest {
    virtual void* DeleteThis(uint32_t flags);
    long uiRefCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, CombatPathingRequest** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    CombatPathingRequest* reference;
};

void PathingStreamSaveGame_ctor(Handler* handler);
void PathingStreamSaveGame_dtor(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void CombatPathRequest_SaveGame_CombatPathingGoalPolicyFindFlankCover(Holder* holder)
{
    Handler stream;
    PathingStreamSaveGame_ctor(&stream);
    CombatPathingRequest* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->uiRefCount);
    stream.vtable->invoke(&stream, &reference);
    CombatPathingRequest* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->uiRefCount) == 0)
            object->DeleteThis(1);
    }
    PathingStreamSaveGame_dtor(&stream);
}
}   // namespace ns_CombatPathRequest_SaveGame_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d5890  game/ai/combat/CombatPath.inl:53
extern "C" {
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindFlankCover(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatCoveredPath_CombatPathingGoalPolicyFindFlankCover(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindFlankCover(self + 208, arg);
    if (*reinterpret_cast<uint32_t*>(self + 184) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}

// @f4 0x1411d5960  game/ai/combat/CombatPath.inl:53
extern "C" {
void CombatSharedPathT_CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindFlankCover(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatSharedPathT_CombatPathingGoalPolicyFindFlankCover(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindFlankCover(self + 152, arg);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}

// @f4 0x1411d5a30  game/ai/combat/CombatPath.inl:53
namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
// The covered combat path's save step: writes the path's own data, then the
// destination block, and for pathing format 8 also hands the pathing object
// that belongs to this path to a save-game stream wrapper.
// src: RTTI (?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindFlankCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@,
// virtual function slot 3; slot 4 is the matching load).



// A stream writer that also remembers the write stream it serialises into.
// src: RTTI (??_7PathingStreamSaveGame@@6B@ over ??_7BSPathingStreamWrite@@6B@)
class BGSSaveGameBuffer;
struct PathingStreamSaveGame {
    void** vtable;      // +0x00 ??_7PathingStreamSaveGame@@6B@
    BGSSaveGameBuffer* stream;       // +0x08 the BSPathingStreamWrite it was made from
};

// A ref-counted pathing object held by the pathing manager.
// src: reasoned (the object the manager keeps per combat path)
struct PathingObject {
    long refCount;      // +0x00

    void Release();
};

void BSPathingSolution_dtor(PathingObject* object);
void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

// Drops one reference and frees the object with the heap guard once the count
// reaches zero.  src: reasoned (the release the neighbouring pathing code performs)
inline void PathingObject::Release()
{
    if (_InterlockedDecrement(&refCount) == 0) {
        BSPathingSolution_dtor(this);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
}

// The covered combat path.  src: RTTI (??_7?$CombatPathT@VCombatCoveredPath@@...@@6B@)
class CombatPathT {
public:
    void Save(BSPathingStreamWrite* stream);

private:
    void* vtable;                       // +0x00
    uint64_t unk08;                     // +0x08
    uint32_t unk10;                     // +0x10
    uint32_t unk14;                     // +0x14
    uint32_t unk18;                     // +0x18
    uint32_t unk1C;                     // +0x1C
    void* unk20;                        // +0x20
    uint64_t unk28;                     // +0x28
    void* unk30;                        // +0x30
    uint64_t unk38;                     // +0x38
    uint32_t mode;                      // +0x40 the path state; 8 asks for the pathing object
    uint32_t unk44;                     // +0x44
    void* unk48;                        // +0x48
    void* unk50;                        // +0x50
    void* unk58;                        // +0x58
    void* unk60;                        // +0x60
    void* unk68;                        // +0x68
    uint64_t unk70;                     // +0x70
    CombatPathDestination destination;  // +0x78
};

void CombatCoveredPath_SaveGame(CombatPathT* path, BSPathingStreamWrite* stream);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindFlankCover(CombatPathDestination* destination, BSPathingStreamWrite* stream);
void PathingStreamSaveGame_ctor(PathingStreamSaveGame* saveGame, BSPathingStreamWrite* stream);
void PathingStreamSaveGame_dtor(PathingStreamSaveGame* saveGame);
bool CombatPathManager_GetPath(void* manager, CombatPathT* path, PathingObject** object);

// The pathing manager.
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;

typedef void (*PathingSaveGameWrite)(PathingStreamSaveGame* saveGame, PathingObject** object);

void CombatPathT::Save(BSPathingStreamWrite* apSaveGameBuffer)
{
    CombatCoveredPath_SaveGame(this, apSaveGameBuffer);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindFlankCover(&this->destination, apSaveGameBuffer);

    if (this->mode != 8)
        return;

    PathingStreamSaveGame stream;
    PathingStreamSaveGame_ctor(&stream, apSaveGameBuffer);

    PathingObject* sppath = 0;
    CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, this, &sppath);
    // Slot 13 (+0x68) of the save-game stream hands the pathing object to the stream.
    ((PathingSaveGameWrite)stream.vtable[13])(&stream, &sppath);

    if (sppath)
        sppath->Release();

    PathingStreamSaveGame_dtor(&stream);
}
}   // namespace ns_CombatPathT_SaveGame_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d5b00  game/ai/combat/CombatPath.inl:53
extern "C" {
void CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindFlankCover(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_CombatPathManager;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatPathingGoalPolicyFindFlankCover_CombatPathDestinationNone(uint8_t* self, void* arg)
{
    CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatPathingGoalPolicyFindFlankCover(self + 64, arg);
    if (*reinterpret_cast<uint32_t*>(self + 20) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath(BSTSingletonSDMBase_pinstanceS_CombatPathManager, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}

// @f4 0x1411d5bd0  game/ai/combat/combatpathingrequestgeneric.inl:62
namespace ns_CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyFindFlankCover {
// src: PDB 1.10.155

class BGSSaveGameBuffer;
extern "C" void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buf, uint32_t req);
extern "C" void CombatPathingRequest_SaveGame(const void* self, BGSSaveGameBuffer* buf);
extern "C" void CombatPathingGoalPolicyFindCover_SaveGame(const void* goal, BGSSaveGameBuffer* buf);
extern "C" void CombatPathingSearchPolicyStandard_SaveGame(const void* search, BGSSaveGameBuffer* buf);

class BGSSaveGameBuffer {
public:
    uint8_t unk00[0x08];
    uint8_t* data;
    uint32_t capacity;
    uint32_t pos;
    __forceinline void WriteFloat(float v) {
        uint32_t nextPos = pos + sizeof(float);
        if (nextPos > capacity) {
            BGSSaveGameBuffer_ExpandBuffer(this, nextPos);
        }
        *reinterpret_cast<float*>(data + pos) = v;
        pos = nextPos;
    }
};

class CombatPathingGoalPolicyFindFlankCover {
public:
    uint8_t base[0x10];
    float dist;
    uint32_t unk14;
    __forceinline void SaveGame(BGSSaveGameBuffer* buf) const {
        CombatPathingGoalPolicyFindCover_SaveGame(base, buf);
        buf->WriteFloat(dist);
    }
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t base[0x18];
    __forceinline void SaveGame(BGSSaveGameBuffer* buf) const {
        CombatPathingSearchPolicyStandard_SaveGame(base, buf);
    }
};

template <class GoalT, class SearchT>
class CombatPathingRequestGeneric {
public:
    uint8_t unk00[0x160];
    GoalT goalPolicy;
    SearchT searchPolicy;

    virtual void LocalSaveGame(BGSSaveGameBuffer* buf) const;
};

template <>
void CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::LocalSaveGame(BGSSaveGameBuffer* apSaveGameBuffer) const {
    CombatPathingRequest_SaveGame(this, apSaveGameBuffer);
    goalPolicy.SaveGame(apSaveGameBuffer);
    searchPolicy.SaveGame(apSaveGameBuffer);
}
}   // namespace ns_CombatPathingRequestGeneric_SaveGame_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d5c50  game/ai/combat/CombatBlackboard.inl:623
namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextCover {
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

EntryList* BSTSingletonImplicit_QInstance_CombatBehaviorContextCover(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(BGSSaveGameBuffer* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(BGSSaveGameBuffer* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveGameBuffer* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(BGSSaveGameBuffer* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame_CombatBehaviorContextCover(Owner* owner, BGSSaveGameBuffer* apSaveGameBuffer)
{
    EntryList* list = BSTSingletonImplicit_QInstance_CombatBehaviorContextCover(owner);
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
}   // namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextCover

// @f4 0x1411d5d10  game/ai/combat/CombatBehaviorUseCover.cpp:1603
namespace ns_CombatChangePositionPathController_SaveGame {
uint64_t CombatPathController_SaveGame();
uint64_t BGSSaveGameBuffer_ExpandBuffer(uint64_t, uint32_t);

uint64_t CombatChangePositionPathController_SaveGame(uint64_t self, uint64_t apSaveGameBuffer)
{
    CombatPathController_SaveGame();
    const uint32_t value261 = *reinterpret_cast<const uint32_t*>(self + 0x18);
    const uint32_t value291 = *reinterpret_cast<const uint32_t*>(apSaveGameBuffer + 0x14);
    const uint32_t value351 = *reinterpret_cast<const uint32_t*>(apSaveGameBuffer + 0x10);
    if (!((value291 + 4) <= value351)) {
        BGSSaveGameBuffer_ExpandBuffer(apSaveGameBuffer, (value291 + 4));
    }
    const uint32_t value501 = *reinterpret_cast<const uint32_t*>(apSaveGameBuffer + 0x14);
    const uint64_t value531 = *reinterpret_cast<const uint64_t*>(apSaveGameBuffer + 0x8);
    *reinterpret_cast<uint32_t*>(static_cast<uint64_t>(value501) + value531) = value261;
    *reinterpret_cast<uint32_t*>(apSaveGameBuffer + 0x14) = (value291 + 4);
    return value531;
}
}   // namespace ns_CombatChangePositionPathController_SaveGame

// @f4 0x1411d5d60  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

class CombatCoverSearch {
public:
    uint8_t unk00[0x148];
    int32_t eState;        // +0x148
    NiPoint3 GoalLocation; // +0x14c

    void StartedSearch();
    void FinishedSearch();
};

class BSNavmesh;
struct BSFastNavmeshTriLocation {
    BSNavmesh* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t pNavMesh;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_0d7a2012(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_0d7a2012(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_0d7a2012(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyFindFlankCover {
public:
    uint8_t unk00[8];
    CombatCoverSearch* pCoverSearch;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};


template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1411d5d60
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
            if (bStarted) {
                this->pCoverSearch->StartedSearch();
            }
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->pCoverSearch->GoalLocation;
                if (this->pCoverSearch->eState == 0x15) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING) {
        if (!spRequest->CheckSearchCompleted(this)) {
            eState = STATE_FAILED;
        }
        this->pCoverSearch->FinishedSearch();
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel

// @f4 0x1411d6030  game/ai/combat/CombatPathBuilder.inl:305
namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

class CombatCoverSearch {
public:
    uint8_t unk00[0x148];
    int32_t eState;        // +0x148
    NiPoint3 GoalLocation; // +0x14c

    void StartedSearch();
    void FinishedSearch();
};

struct BSFastNavmeshTriLocation {
    BSNavmesh* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};


class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_0d7a2012(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_0d7a2012(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_0d7a2012(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyFindFlankCover {
public:
    uint8_t unk00[8];
    CombatCoverSearch* pCoverSearch;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1411d6030
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
            if (bStarted) {
                this->pCoverSearch->StartedSearch();
            }
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->pCoverSearch->GoalLocation;
                if (this->pCoverSearch->eState == 0x15) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING) {
        if (!spRequest->CheckSearchCompleted(this)) {
            eState = STATE_FAILED;
        }
        this->pCoverSearch->FinishedSearch();
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard

// @f4 0x1411d65c0  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatBehaviorUseCover {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatBehaviorUseCover(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 264, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatBehaviorUseCover

// @f4 0x1411d65d0  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d65e0  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 176, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d65f0  game/ai/combat/CombatPath.h:269
namespace ns_CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
// src: reasoned name

void* CombatPathDestinationNone_SetupRequest(void*, void*);

void* CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(char* rcx)
{
    return CombatPathDestinationNone_SetupRequest(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_SetupDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d6600  game/ai/combat/CombatPath.h:302
// Does nothing (an empty override or callback).
void CombatPathRequest_SetupRequest_CombatPathingGoalPolicyFindFlankCover()
{
}

// @f4 0x1411d6610  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatBehaviorUseCover()
{
}

// @f4 0x1411d6620  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover()
{
}

// @f4 0x1411d6630  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover()
{
}

// @f4 0x1411d6640  game/ai/combat/CombatPath.h:270
// Does nothing (an empty override or callback).
void CombatPathT_SetupRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover()
{
}

// @f4 0x1411d6650  game/ai/combat/combatpathingrequestgeneric.inl:30
namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyFindFlankCover {
// src: PDB 1.10.155

class CombatNavmeshSearch;
struct CombatCoverSearch {
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;
};
struct SmartPtr {
    CombatCoverSearch* ptr;
    SmartPtr& operator=(const SmartPtr& rhs) {
        CombatCoverSearch* oldObj = ptr;
        CombatCoverSearch* newObj = rhs.ptr;
        if (oldObj != newObj) {
            if (newObj) {
                _InterlockedIncrement(&newObj->refCount);
            }
            ptr = newObj;
            if (oldObj) { long cnt = _InterlockedDecrement(&oldObj->refCount); if (cnt == 0) {
                oldObj->DeleteThis();
            } }
        }
        return *this;
    }
};
struct CombatPathingGoalPolicyFindFlankCover {
    uint64_t pSearch;
    SmartPtr spCoverSearch;
    uint32_t fThreatHeading;
};
extern "C" bool CombatPathingRequest_SetupSearch(void* self, CombatNavmeshSearch* search);
extern "C" CombatPathingGoalPolicyFindFlankCover* CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFindFlankCover(CombatNavmeshSearch* search);
extern "C" CombatPathingSearchPolicyStandard* CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(CombatNavmeshSearch* search);

struct SetupReq {
    uint8_t unk00[0x168];
    CombatPathingGoalPolicyFindFlankCover goal;
    CombatPathingSearchPolicyStandard searchPol;

    bool SetupSearch(CombatNavmeshSearch* search);
};

bool SetupReq::SetupSearch(CombatNavmeshSearch* apSearch) {
    bool ok = CombatPathingRequest_SetupSearch(this, apSearch);
    if (ok) {
        CombatPathingGoalPolicyFindFlankCover* dstGoal = CombatNavmeshSearch_GetGoalPolicy_CombatPathingGoalPolicyFindFlankCover(apSearch);
        if (dstGoal) {
            *dstGoal = goal;
        }
        CombatPathingSearchPolicyStandard* dstSearch = CombatNavmeshSearch_GetSearchPolicy_CombatPathingSearchPolicyStandard(apSearch);
        if (dstSearch) {
            *dstSearch = searchPol;
        }
    }
    return ok;
}
}   // namespace ns_CombatPathingRequestGeneric_SetupSearch_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d6800  game/ai/combat/CombatPath.h:271
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyFindFlankCover(void*, void*);

void* CombatPathT_StartRequest_CombatBehaviorUseCover(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyFindFlankCover(rcx + 208, rcx);
}

// @f4 0x1411d6810  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyFindFlankCover(void*, void*);

void* CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyFindFlankCover(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d6820  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyFindFlankCover(void*, void*);

void* CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyFindFlankCover(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d6830  game/ai/combat/CombatPath.h:271
namespace ns_CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyFindFlankCover(void*, void*);

void* CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyFindFlankCover(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d6840  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel {
class AttachOwner;

// src: reasoned name. The object asked whether the owner may attach (virtual slot 9).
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
    virtual bool Accepts(AttachOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. The owner: an attached object at +0x118, the checker at +0x170, a listener at +0x1d8.
struct AttachOwnerView {
    char unk000[0x118];
    void* attached;            // 118
    char unk120[0x50];
    CombatPathingRequest* checker;    // 170
    char unk178[0x60];
    void* listener;            // 1D8
};

void CombatCoverSearch_StartedSearch(void* listener);  // tells the listener

// Whether the owner already has its attached object.
inline bool HasAttached(AttachOwnerView* owner)
{
    return owner->attached != 0;
}

// src: reasoned name (one instance of a template). True when the owner already has its object; otherwise, when the
// checker accepts the owner, tells the listener and returns true.
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel(AttachOwnerView* owner)
{
    bool has = HasAttached(owner);
    if (!has && owner->checker->Accepts(reinterpret_cast<AttachOwner*>(owner))) {
        CombatCoverSearch_StartedSearch(owner->listener);
        has = true;
    }
    return has;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyTunnel

// @f4 0x1411d68a0  game/ai/combat/CombatPathBuilder.inl:361
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard {
class AttachOwner;

// src: reasoned name. The object asked whether the owner may attach (virtual slot 9).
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
    virtual bool Accepts(AttachOwner* owner);  // 09 (reasoned name)
};

// src: reasoned name. The owner: an attached object at +0x118, the checker at +0x170, a listener at +0x1d8.
struct AttachOwnerView {
    char unk000[0x118];
    void* attached;            // 118
    char unk120[0x50];
    CombatPathingRequest* checker;    // 170
    char unk178[0x60];
    void* listener;            // 1D8
};

void CombatCoverSearch_StartedSearch(void* listener);  // tells the listener

// Whether the owner already has its attached object.
inline bool HasAttached(AttachOwnerView* owner)
{
    return owner->attached != 0;
}

// src: reasoned name (one instance of a template). True when the owner already has its object; otherwise, when the
// checker accepts the owner, tells the listener and returns true.
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard(AttachOwnerView* owner)
{
    bool has = HasAttached(owner);
    if (!has && owner->checker->Accepts(reinterpret_cast<AttachOwner*>(owner))) {
        CombatCoverSearch_StartedSearch(owner->listener);
        has = true;
    }
    return has;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyFindFlankCover_CombatPathingSearchPolicyStandard

// @f4 0x1411d6900  bscore/BSTArray.inl:1300
namespace ns_BSTArray_Swap_CombatConnectedCoverLocation {
class CombatCoverLocation;

static_assert(sizeof(CombatConnectedCoverLocation) == 0x10, "connected cover location stride");

namespace BSTArrayInternal {
    void SwapElements(void* first, void* second, void* scratch, uint32_t size);
}

template <unsigned Bytes>
class BSTSmallArrayHeapAllocator {
    uint32_t capacity : 31;
    uint32_t usesLocalStorage : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };

protected:
    void* GetData()
    {
        return usesLocalStorage ? local : heap;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    T& operator[](uint32_t index) { return static_cast<T*>(this->GetData())[index]; }

public:
    void Swap(uint32_t first, uint32_t second);
};

// src: PC_PDB_2019 0x1411d6900
template <>
void BSTArray<CombatConnectedCoverLocation, BSTSmallArrayHeapAllocator<256> >::Swap(uint32_t aiIndex1, uint32_t aiIndex2)
{
    unsigned char scratch[sizeof(CombatConnectedCoverLocation)];
    BSTArrayInternal::SwapElements(&(*this)[aiIndex1], &(*this)[aiIndex2], scratch, sizeof(scratch));
}
}   // namespace ns_BSTArray_Swap_CombatConnectedCoverLocation

// @f4 0x1411d6950  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_CombatConnectedCoverLocation_16_Swap {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_CombatConnectedCoverLocation_16_Swap(Arg* apItem1, Arg* apItem2)
{
    Scratch tempBuffer;
    BSTArrayInternal_SwapElements(apItem1, apItem2, &tempBuffer, 16);
}
}   // namespace ns_BSTArrayInternal_SwapItems_CombatConnectedCoverLocation_16_Swap

// @f4 0x1411d6970  game/ai/combat/CombatBehaviorFlowControl.inl:97
namespace ns_CombatBehaviorFallbackSelector_RandomChanceChildSelector_Update {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. The part of the state object this test reads (+0x148).
struct ThreadStateMode {
    char unk000[0x148];
    uint32_t mode;  // 148
};

void CombatBehaviorThread_SetFailed(ThreadState* state, bool flag);  // the first step
void CombatBehaviorThread_Ascend(ThreadState* state);  // the second step
void CombatBehaviorFallbackSelector_RandomChanceChildSelector_Enter(void* object);  // the follow-up in mode 1

// src: reasoned name (one instance of a template). In mode 1 runs the first step (false) and hands the object to
// 0x14086ed10; otherwise runs the second step on the state.
void CombatBehaviorFallbackSelector_RandomChanceChildSelector_Update(void* object)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    if (reinterpret_cast<ThreadStateMode*>(state)->mode != 1) {
        CombatBehaviorThread_Ascend(state);
    } else {
        CombatBehaviorThread_SetFailed(state, false);
        CombatBehaviorFallbackSelector_RandomChanceChildSelector_Enter(object);
    }
}
}   // namespace ns_CombatBehaviorFallbackSelector_RandomChanceChildSelector_Update

// @f4 0x1411d69c0  game/ai/combat/CombatBehaviorTreeNode.inl:181
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_Update_CombatBehaviorContextCover {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: PC_PDB_2019 0x1411d69c0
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
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_Update_CombatBehaviorContextCover

// @f4 0x1411d6a50  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_RandomChoiceChildSelector {
struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// Makes the current node's parent the running thread's current node.
void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent.
void CombatBehaviorTreeNodeObjectBase_Update_RandomChoiceChildSelector(void* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_RandomChoiceChildSelector

// @f4 0x1411d6a80  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFallbackSelector_RandomChanceChildSelector {
// CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFallbackSelector_RandomChanceChildSelector: looks at the record at a byte buffer's current offset: when the thread's current context is in state
// 1 it runs CombatBehaviorThread_SetFailed on the context and hands the record to CombatBehaviorFallbackSelector_RandomChanceChildSelector_Enter, otherwise it runs CombatBehaviorThread_Ascend on
// the context. The context is a thread-local placeholder global; the buffer, the context and the caller are private
// stand-ins in own words.

struct ThreadContext
{
    uint8_t unknown000[0x148];
    int32_t state;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

struct CombatBehaviorThread
{
    uint8_t* Stack_pBuffer;
    uint8_t unknown008[0x118];
    uint32_t uiStackPosition;
};

void CombatBehaviorThread_SetFailed(ThreadContext* context, bool flag);
void CombatBehaviorThread_Ascend(ThreadContext* context);
void CombatBehaviorFallbackSelector_RandomChanceChildSelector_Enter(void* record);

struct RecordVisitor
{
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFallbackSelector_RandomChanceChildSelector(CombatBehaviorThread* buffer);
};

void RecordVisitor::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFallbackSelector_RandomChanceChildSelector(CombatBehaviorThread* apThread)
{
    void* record = apThread->Stack_pBuffer + apThread->uiStackPosition;
    ThreadContext* context = CombatBehaviorController_pCurrentThread;
    if (context->state != 1)
    {
        CombatBehaviorThread_Ascend(context);
    }
    else
    {
        CombatBehaviorThread_SetFailed(context, false);
        CombatBehaviorFallbackSelector_RandomChanceChildSelector_Enter(record);
    }
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorFallbackSelector_RandomChanceChildSelector

// @f4 0x1411d6ae0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackFromCover_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorAttackFromCover_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackFromCover_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackFromCover_Update(BehaviorThread* apThread)
{
    CombatBehaviorAttackFromCover_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackFromCover_Update

// @f4 0x1411d6af0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlindFireFromCover_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorBlindFireFromCover_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlindFireFromCover_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlindFireFromCover_Update(BehaviorThread* apThread)
{
    CombatBehaviorBlindFireFromCover_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBlindFireFromCover_Update

// @f4 0x1411d6b00  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorChangeCoverDirection {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorChangeCoverDirection_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorChangeCoverDirection(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorChangeCoverDirection(BehaviorThread* apThread)
{
    CombatBehaviorChangeCoverDirection_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorChangeCoverDirection

// @f4 0x1411d6b10  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorChangeCoverPosition {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorChangeCoverPosition_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorChangeCoverPosition(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorChangeCoverPosition(BehaviorThread* apThread)
{
    CombatBehaviorChangeCoverPosition_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorChangeCoverPosition

// @f4 0x1411d6b20  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChangeCoverStance_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorChangeCoverStance_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorChangeCoverStance_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorChangeCoverStance_Update(BehaviorThread* apThread)
{
    CombatBehaviorChangeCoverStance_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChangeCoverStance_Update

// @f4 0x1411d6b30  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverAdvance_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFindCover_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverAdvance_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverAdvance_Update(BehaviorThread* apThread)
{
    CombatBehaviorFindCover_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverAdvance_Update

// @f4 0x1411d6b40  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverFlank_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorCoverFlank_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverFlank_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverFlank_Update(BehaviorThread* apThread)
{
    CombatBehaviorCoverFlank_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverFlank_Update

// @f4 0x1411d6b50  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverPairedRush_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorCoverPairedRush_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverPairedRush_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverPairedRush_Update(BehaviorThread* apThread)
{
    CombatBehaviorCoverPairedRush_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverPairedRush_Update

// @f4 0x1411d6b60  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverRush_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorCoverRush_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverRush_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverRush_Update(BehaviorThread* apThread)
{
    CombatBehaviorCoverRush_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverRush_Update

// @f4 0x1411d6b70  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindCover_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorFindCover_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindCover_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindCover_Update(BehaviorThread* apThread)
{
    CombatBehaviorFindCover_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindCover_Update

// @f4 0x1411d6b80  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIgnoreFailure_Update {
uint64_t CombatBehaviorThread_SetFailed(uint64_t, uint32_t);
uint64_t CombatBehaviorThread_Ascend(uint64_t);

extern __declspec(thread) uint64_t CombatBehaviorController_pCurrentThread;

uint64_t CombatBehaviorTreeNodeObjectBase_CombatBehaviorIgnoreFailure_Update()
{
    const uint64_t value321 = CombatBehaviorController_pCurrentThread;
    CombatBehaviorThread_SetFailed(value321, 0);
    return CombatBehaviorThread_Ascend(value321);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIgnoreFailure_Update

// @f4 0x1411d6bc0  game/ai/combat/CombatBehaviorTreeNode.inl:38
void CombatBehaviorLoop_Update(void *adjusted);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_Update(void *, void *object) {
  char *bytes = static_cast<char *>(object);
  uint32_t offset = *reinterpret_cast<const uint32_t *>(bytes + 0x120);
  char *base = static_cast<char *>(*reinterpret_cast<void **>(object));
  CombatBehaviorLoop_Update(base + offset);
}

// @f4 0x1411d6bd0  game/ai/combat/CombatBehaviorTreeNode.inl:38
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitBehindCover_Update {
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorWaitBehindCover_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitBehindCover_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitBehindCover_Update(BehaviorThread* apThread)
{
    CombatBehaviorWaitBehindCover_Update(apThread->stack + apThread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitBehindCover_Update

// @f4 0x1411d6be0  game/ai/combat/CombatBehaviorFlowControl.h:435
namespace ns_CombatBehaviorIgnoreFailure_Update {
uint64_t CombatBehaviorThread_SetFailed(uint64_t, uint32_t);
uint64_t CombatBehaviorThread_Ascend(uint64_t);

extern __declspec(thread) uint64_t CombatBehaviorController_pCurrentThread;

uint64_t CombatBehaviorIgnoreFailure_Update()
{
    const uint64_t value321 = CombatBehaviorController_pCurrentThread;
    CombatBehaviorThread_SetFailed(value321, 0);
    return CombatBehaviorThread_Ascend(value321);
}
}   // namespace ns_CombatBehaviorIgnoreFailure_Update

// @f4 0x1411d6e20  game/ai/combat/CombatBehaviorTreeNode.inl:271
namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextCover {
extern __declspec(thread) void* CombatBehaviorController_pCurrentThread; // the thread's current combat behaviour node

void CombatBehaviorContextCover_Update(void* context);

// src: RTTI (CombatBehaviorTreeCreateContextNode<CombatBehaviorContextCover>)
struct CreateCoverContextNode
{
    void CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextCover(void* node, void* context);
};

// Virtual slot 10: runs the context update with the node as the thread's current node.
void CreateCoverContextNode::CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextCover(void* apThread, void* apContext)
{
    void* previous = CombatBehaviorController_pCurrentThread;
    CombatBehaviorController_pCurrentThread = apThread;
    CombatBehaviorContextCover_Update(apContext);
    CombatBehaviorController_pCurrentThread = previous;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextCover

// @f4 0x1411d6e70  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatCoveredPath_CombatBehaviorUseCover {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatSharedPathT_CombatCoveredPath_CombatBehaviorUseCover(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatCoveredPath_CombatBehaviorUseCover

// @f4 0x1411d6ea0  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatBehaviorUseCover {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatBehaviorUseCover(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatBehaviorUseCover

// @f4 0x1411d6ed0  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d6f00  game/ai/combat/CombatPath.inl:21
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyFindFlankCover

// @f4 0x1411d6f30  game/ai/combat/CombatBehaviorFlowControl.inl:65
namespace ns_CombatBehaviorChildSelector_RandomChoiceChildSelector_Validate {
bool CombatBehaviorNode_Validate(void* apThis);
bool RandomChoiceChildSelector_Validate(void* apThis);

bool CombatBehaviorChildSelector_RandomChoiceChildSelector_Validate(void* apNode)
{
	bool bA = CombatBehaviorNode_Validate(apNode);
	if (!RandomChoiceChildSelector_Validate(apNode))
		bA = false;
	return bA;
}
}   // namespace ns_CombatBehaviorChildSelector_RandomChoiceChildSelector_Validate

// @f4 0x1411d6f70  game/ai/combat/CombatBehaviorFlowControl.h:73
namespace ns_CombatBehaviorFallbackSelector_RandomChanceChildSelector_Validate {
bool CombatBehaviorNode_Validate(void* apThis);
bool RandomChanceChildSelector_Validate(void* apThis);

bool CombatBehaviorFallbackSelector_RandomChanceChildSelector_Validate(void* apNode)
{
	bool bA = CombatBehaviorNode_Validate(apNode);
	if (!RandomChanceChildSelector_Validate(apNode))
		bA = false;
	return bA;
}
}   // namespace ns_CombatBehaviorFallbackSelector_RandomChanceChildSelector_Validate

// @f4 0x1411d6fb0  game/ai/combat/CombatBehaviorTreeNode.inl:231
namespace ns_CombatBehaviorTreeConditionalNode_Validate_OpLessThan {

struct Object {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeConditionalNode_Validate_OpLessThan(const CombatBehaviorTreeNode* a_other);
};

bool Object::CombatBehaviorTreeConditionalNode_Validate_OpLessThan(const CombatBehaviorTreeNode* apNode)
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_OpLessThan

// @f4 0x1411d6fc0  game/ai/combat/CombatBehaviorTreeNode.inl:231
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorMemberFunc_CombatBehaviorContextCover {

struct Object {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorMemberFunc_CombatBehaviorContextCover(const CombatBehaviorTreeNode* a_other);
};

bool Object::CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorMemberFunc_CombatBehaviorContextCover(const CombatBehaviorTreeNode* apNode)
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorMemberFunc_CombatBehaviorContextCover

// @f4 0x1411d6fd0  game/ai/combat/CombatBehaviorTreeNode.inl:231
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorUnaryExpression_CombatBehaviorContextCover {

struct Object {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorUnaryExpression_CombatBehaviorContextCover(const CombatBehaviorTreeNode* a_other);
};

bool Object::CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorUnaryExpression_CombatBehaviorContextCover(const CombatBehaviorTreeNode* apNode)
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorUnaryExpression_CombatBehaviorContextCover

// @f4 0x1411d6fe0  game/ai/combat/CombatBehaviorTreeNode.inl:319
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextCover_Validate {

struct Object {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeCreateContextNode_CombatBehaviorContextCover_Validate(const CombatBehaviorTreeNode* a_other);
};

bool Object::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextCover_Validate(const CombatBehaviorTreeNode* apNode)
{
    return apNode->uiChildCount == 1;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextCover_Validate

// @f4 0x1411d6ff0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_RandomChoiceChildSelector {
// src: PDB 1.10.155
extern "C" bool CombatBehaviorNode_Validate(const void* apNode);
// src: PDB 1.10.155
extern "C" bool RandomChoiceChildSelector_Validate(const void* apNode);

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorChildSelector<RandomChoiceChildSelector> >::Validate  // src: PDB 1.10.155
bool CombatBehaviorTreeNodeObjectBase_Validate_RandomChoiceChildSelector(const void* unusedThis, const void* apNode)
{
    bool nodeValid = CombatBehaviorNode_Validate(apNode);
    bool childValid = RandomChoiceChildSelector_Validate(apNode);
    bool result = nodeValid;
    if (!childValid)
        return false;
    return result;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_RandomChoiceChildSelector

// @f4 0x1411d7030  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFallbackSelector_RandomChanceChildSelector {
// CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFallbackSelector_RandomChanceChildSelector: a filter's test of an object: true when both CombatBehaviorNode_Validate and RandomChanceChildSelector_Validate accept it (both are
// always asked). The filter's own fields are not used. The filter and the object are private stand-ins in own words.

struct TestedObject;

bool CombatBehaviorNode_Validate(TestedObject* object);
bool RandomChanceChildSelector_Validate(TestedObject* object);

struct ObjectFilter
{
    bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFallbackSelector_RandomChanceChildSelector(TestedObject* object);
};

bool ObjectFilter::CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFallbackSelector_RandomChanceChildSelector(TestedObject* apNode)
{
    bool accepted = CombatBehaviorNode_Validate(apNode);
    if (!RandomChanceChildSelector_Validate(apNode))
        accepted = false;
    return accepted;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorFallbackSelector_RandomChanceChildSelector

// @f4 0x1411d7070  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackFromCover_Validate {
class CombatBehaviorAttackFromCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackFromCover>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackFromCover_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackFromCover>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackFromCover_Validate

// @f4 0x1411d7080  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorBlindFireFromCover {
class CombatBehaviorBlindFireFromCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlindFireFromCover>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorBlindFireFromCover(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBlindFireFromCover>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorBlindFireFromCover

// @f4 0x1411d7090  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChangeCoverDirection {
class CombatBehaviorChangeCoverDirection;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChangeCoverDirection(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverDirection>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChangeCoverDirection

// @f4 0x1411d70a0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChangeCoverPosition {
class CombatBehaviorChangeCoverPosition;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverPosition>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChangeCoverPosition(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverPosition>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChangeCoverPosition

// @f4 0x1411d70b0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChangeCoverStance {
class CombatBehaviorChangeCoverStance;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverStance>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChangeCoverStance(CombatBehaviorTreeNodeObjectBase<CombatBehaviorChangeCoverStance>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorChangeCoverStance

// @f4 0x1411d70c0  game/ai/combat/CombatBehaviorTreeNode.h:89
class CombatBehaviorCoverAdvance;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverAdvance>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverAdvance_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverAdvance>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}

// @f4 0x1411d70d0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverFlank_Validate {
class CombatBehaviorCoverFlank;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverFlank>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverFlank_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverFlank>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverFlank_Validate

// @f4 0x1411d70e0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverPairedRush_Validate {
class CombatBehaviorCoverPairedRush;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverPairedRush_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverPairedRush_Validate

// @f4 0x1411d70f0  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverRush_Validate {
class CombatBehaviorCoverRush;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverRush>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverRush_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverRush>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverRush_Validate

// @f4 0x1411d7100  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindCover_Validate {
class CombatBehaviorFindCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindCover>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindCover_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorFindCover>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindCover_Validate

// @f4 0x1411d7110  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIgnoreFailure_Validate {
class CombatBehaviorIgnoreFailure;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorBranch_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 1

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 1.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorIgnoreFailure_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorIgnoreFailure>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorBranch_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIgnoreFailure_Validate

// @f4 0x1411d7120  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_Validate {
class CombatBehaviorLoop;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorNode_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is above 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is above 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorLoop>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorNode_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_Validate

// @f4 0x1411d7130  game/ai/combat/CombatBehaviorTreeNode.h:89
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitBehindCover_Validate {
class CombatBehaviorWaitBehindCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitBehindCover>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitBehindCover_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitBehindCover>* node, CombatBehaviorThread* apNode)
{
    return CombatBehaviorAction_Validate(apNode);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitBehindCover_Validate

// @f4 0x142abfa50  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorUseCover {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorUseCover();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorUseCover() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorUseCover);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorUseCover

// @f4 0x142abfa80  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorUseCover()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142abfa90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorUseCover {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorUseCover();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorUseCover()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorUseCover);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorUseCover

// @f4 0x142abfaa0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorUseCover {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorUseCover();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorUseCover()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorUseCover);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorUseCover

// @f4 0x142abfab0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorUseCover {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorUseCover();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorUseCover()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorUseCover);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorUseCover

// @f4 0x142abfac0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorUseCover {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorUseCover();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorUseCover()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorUseCover);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorUseCover

// @f4 0x142abfad0  game/ai/combat/CombatEvent.inl:23
namespace ns_init_CombatEventT_CombatActorHitEvent_uiEventID_CombatBehaviorUseCover {
extern "C" uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern "C" uint32_t CombatEventT_CombatActorHitEvent_uiEventID;

extern "C" uint32_t init_CombatEventT_CombatActorHitEvent_uiEventID_CombatBehaviorUseCover()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatActorHitEvent_uiEventID = value;
    value++;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value;

    return value;
}
}   // namespace ns_init_CombatEventT_CombatActorHitEvent_uiEventID_CombatBehaviorUseCover

// @f4 0x142abfaf0  game/ai/combat/CombatEvent.inl:23
namespace ns_init_CombatEventT_CombatMovementEvent_uiEventID_CombatBehaviorUseCover {
extern "C" uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern "C" uint32_t CombatEventT_CombatMovementEvent_uiEventID;

extern "C" uint32_t init_CombatEventT_CombatMovementEvent_uiEventID_CombatBehaviorUseCover()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatMovementEvent_uiEventID = value;
    value++;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value;

    return value;
}
}   // namespace ns_init_CombatEventT_CombatMovementEvent_uiEventID_CombatBehaviorUseCover

// @f4 0x142abfb10  game/ai/combat/CombatEvent.inl:23
extern "C" uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern "C" uint32_t CombatEventT_CombatSuppressiveFireRequest_uiEventID;

extern "C" uint32_t init_CombatEventT_CombatSuppressiveFireRequest_uiEventID_CombatBehaviorUseCover()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatSuppressiveFireRequest_uiEventID = value;
    value++;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value;

    return value;
}

// @f4 0x142abfb30  game/ai/combat/CombatBehaviorUseCover.cpp:148
namespace ns_init_CoverFlankRestrictionTimerKey {
extern char str_CoverFlankRestrictionTimer;

extern KeyObject CoverFlankRestrictionTimerKey;
extern char CombatBlackboardKey_AITimer_vftable;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_CoverFlankRestrictionTimerKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CoverFlankRestrictionTimerKey() {
    CombatBlackboardMemberBase_ctor(&CoverFlankRestrictionTimerKey, &str_CoverFlankRestrictionTimer);
    CoverFlankRestrictionTimerKey.vtable = &CombatBlackboardKey_AITimer_vftable;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &CoverFlankRestrictionTimerKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_CoverFlankRestrictionTimerKey);
}
}   // namespace ns_init_CoverFlankRestrictionTimerKey

// @f4 0x142abfbb0  game/ai/combat/CombatBehaviorUseCover.cpp:147
namespace ns_init_CoverSearchFailedTimerKey {
extern char str_CoverSearchFailedTimer;

extern KeyObject CoverSearchFailedTimerKey;
extern char CombatBlackboardKey_AITimer_vftable;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_CoverSearchFailedTimerKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CoverSearchFailedTimerKey() {
    CombatBlackboardMemberBase_ctor(&CoverSearchFailedTimerKey, &str_CoverSearchFailedTimer);
    CoverSearchFailedTimerKey.vtable = &CombatBlackboardKey_AITimer_vftable;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &CoverSearchFailedTimerKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_CoverSearchFailedTimerKey);
}
}   // namespace ns_init_CoverSearchFailedTimerKey

// @f4 0x142abfc30  bscore/bscoremath.h:47
namespace ns_init_DEG_15_CombatBehaviorUseCover {
extern float DEG_1_CombatBehaviorUseCover;
extern float DEG_15_CombatBehaviorUseCover;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorUseCover()
{
    DEG_15_CombatBehaviorUseCover = DEG_1_CombatBehaviorUseCover * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorUseCover

// @f4 0x142abfc50  bscore/bscoremath.h:56
namespace ns_init_DEG_180_CombatBehaviorUseCover {
extern float DEG_1_CombatBehaviorUseCover;
extern float DEG_180_CombatBehaviorUseCover;

// Derives one global setting from another at startup.
void init_DEG_180_CombatBehaviorUseCover()
{
    DEG_180_CombatBehaviorUseCover = DEG_1_CombatBehaviorUseCover * 180.0f;
}
}   // namespace ns_init_DEG_180_CombatBehaviorUseCover

// @f4 0x142abfc70  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatBehaviorUseCover {
extern float DEG_TO_RAD_CombatBehaviorUseCover;
extern float DEG_1_CombatBehaviorUseCover;

void init_DEG_1_CombatBehaviorUseCover()
{
    DEG_1_CombatBehaviorUseCover = DEG_TO_RAD_CombatBehaviorUseCover;
}
}   // namespace ns_init_DEG_1_CombatBehaviorUseCover

// @f4 0x142abfc90  bscore/bscoremath.h:48
namespace ns_init_DEG_30_CombatBehaviorUseCover {
extern float DEG_1_CombatBehaviorUseCover;
extern float DEG_30_CombatBehaviorUseCover;

// Derives one global setting from another at startup.
void init_DEG_30_CombatBehaviorUseCover()
{
    DEG_30_CombatBehaviorUseCover = DEG_1_CombatBehaviorUseCover * 30.0f;
}
}   // namespace ns_init_DEG_30_CombatBehaviorUseCover

// @f4 0x142abfcb0  bscore/bscoremath.h:52
namespace ns_init_DEG_90_CombatBehaviorUseCover {
extern float DEG_1_CombatBehaviorUseCover;
extern float DEG_90_CombatBehaviorUseCover;

// Derives one global setting from another at startup.
void init_DEG_90_CombatBehaviorUseCover()
{
    DEG_90_CombatBehaviorUseCover = DEG_1_CombatBehaviorUseCover * 90.0f;
}
}   // namespace ns_init_DEG_90_CombatBehaviorUseCover

// @f4 0x142abfcd0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatBehaviorUseCover[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorUseCover()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorUseCover, 0);
}

// @f4 0x142abfce0  game/ai/combat/CombatBehaviorUseCover.cpp:224
namespace ns_init_MoveInCoverTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorMoveInCover {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorMoveInCover MoveInCoverTree;
// vtable of CombatBehaviorMoveInCover (src: RTTI)
extern const void* const CombatBehaviorMoveInCover_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_MoveInCoverTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "MoveInCover": dynamic initializer of the global CombatBehaviorMoveInCover
void InitCombatBehaviorMoveInCover()
{
    CombatBehaviorTree_ctor(&MoveInCoverTree, "MoveInCover");
    MoveInCoverTree.vtable = CombatBehaviorMoveInCover_vftable;
    atexit_atonexit(atexit_MoveInCoverTree);
}
}   // namespace ns_init_MoveInCoverTree

// @f4 0x142abfd20  game/ai/combat/CombatBehaviorUseCover.cpp:183
namespace ns_init_UseCoverTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeUseCover {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeUseCover UseCoverTree;
// vtable of CombatBehaviorTreeUseCover (src: RTTI)
extern const void* const CombatBehaviorTreeUseCover_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_UseCoverTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "UseCover": dynamic initializer of the global CombatBehaviorTreeUseCover
void InitCombatBehaviorTreeUseCover()
{
    CombatBehaviorTree_ctor(&UseCoverTree, "UseCover");
    UseCoverTree.vtable = CombatBehaviorTreeUseCover_vftable;
    atexit_atonexit(atexit_UseCoverTree);
}
}   // namespace ns_init_UseCoverTree

// @f4 0x142abfd60  game/ai/combat/CombatBehaviorUseCover.cpp:1613
namespace ns_init_autoRegisterCombatChangePositionPathController {
struct GlobalObject;
extern GlobalObject autoRegisterCombatChangePositionPathController;
void AutoRegisterCombatObject_CombatChangePositionPathController_ctor(GlobalObject* object);
void atexit_autoRegisterCombatChangePositionPathController();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_autoRegisterCombatChangePositionPathController()
{
    AutoRegisterCombatObject_CombatChangePositionPathController_ctor(&autoRegisterCombatChangePositionPathController);
    return atexit_atonexit(atexit_autoRegisterCombatChangePositionPathController);
}
}   // namespace ns_init_autoRegisterCombatChangePositionPathController

// @f4 0x142abfd80  game/ai/combat/CombatBehaviorUseCover.cpp:1290
namespace ns_init_autoRegisterCombatPathingRequestFindFlankCover {
struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover();
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindFlankCover(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFindFlankCover(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindFlankCover(StaticSlot* slot);
int atexit_atonexit(void (*callback)());
void atexit_autoRegisterCombatPathingRequestFindFlankCover();

extern StaticSlot autoRegisterCombatPathingRequestFindFlankCover;
extern StaticSlot autoRegisterCombatPathingRequestFindFlankCover_at_8;
extern StaticSlot autoRegisterCombatPathingRequestFindFlankCover_at_10;
extern StaticSlot autoRegisterCombatPathingRequestFindFlankCover_at_18;
extern StaticSlot autoRegisterCombatPathingRequestFindFlankCover_at_20;
extern StaticSlot autoRegisterCombatPathingRequestFindFlankCover_at_28;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_81;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_82;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindFlankCover_CombatPath;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_83;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_84;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_85;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingRequestFindFlankCover() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyFindFlankCover(&autoRegisterCombatPathingRequestFindFlankCover, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyFindFlankCover(&autoRegisterCombatPathingRequestFindFlankCover_at_8, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyFindFlankCover());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyFindFlankCover(&autoRegisterCombatPathingRequestFindFlankCover_at_10);
    autoRegisterCombatPathingRequestFindFlankCover.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_81;
    autoRegisterCombatPathingRequestFindFlankCover_at_8.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_82;
    autoRegisterCombatPathingRequestFindFlankCover_at_10.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyFindFlankCover_CombatPath;
    autoRegisterCombatPathingRequestFindFlankCover_at_18.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_83;
    autoRegisterCombatPathingRequestFindFlankCover_at_20.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_84;
    autoRegisterCombatPathingRequestFindFlankCover_at_28.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_85;
    atexit_atonexit(atexit_autoRegisterCombatPathingRequestFindFlankCover);
}
}   // namespace ns_init_autoRegisterCombatPathingRequestFindFlankCover

// @f4 0x142abfe20  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorUseCover {
extern float fHk2BSScaleSC_CombatBehaviorUseCover;
extern float fBS2HkScaleSC_CombatBehaviorUseCover;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorUseCover()
{
    fBS2HkScaleSC_CombatBehaviorUseCover = 1.0f / fHk2BSScaleSC_CombatBehaviorUseCover;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorUseCover

// @f4 0x142abfe40  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorUseCover {
extern float DEG_15_CombatBehaviorUseCover;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorUseCover;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorUseCover()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorUseCover = DEG_15_CombatBehaviorUseCover;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorUseCover

// @f4 0x142abfe60  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorUseCover {
extern float DEG_15_CombatBehaviorUseCover;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorUseCover;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorUseCover()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorUseCover = DEG_15_CombatBehaviorUseCover;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorUseCover

// @f4 0x142abfe80  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorUseCover {
extern float DEG_1_CombatBehaviorUseCover;
extern float fSmallAngleS_CombatBehaviorUseCover;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorUseCover()
{
    fSmallAngleS_CombatBehaviorUseCover = DEG_1_CombatBehaviorUseCover;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorUseCover

// @f4 0x142abfea0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorUseCover {
extern float DEG_1_CombatBehaviorUseCover;
extern float fSmallAngleSpeedS_CombatBehaviorUseCover;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorUseCover()
{
    fSmallAngleSpeedS_CombatBehaviorUseCover = DEG_1_CombatBehaviorUseCover;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorUseCover

// @f4 0x142abfec0  game/ai/combat/CombatBehaviorUseCover.cpp:945
namespace ns_init_registerCombatFindCoverPathSpeedController {
struct GlobalObject;
extern GlobalObject registerCombatFindCoverPathSpeedController;
void AutoRegisterCombatObject_CombatFindCoverPathSpeedController_ctor(GlobalObject* object);
void atexit_registerCombatFindCoverPathSpeedController();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_registerCombatFindCoverPathSpeedController()
{
    AutoRegisterCombatObject_CombatFindCoverPathSpeedController_ctor(&registerCombatFindCoverPathSpeedController);
    return atexit_atonexit(atexit_registerCombatFindCoverPathSpeedController);
}
}   // namespace ns_init_registerCombatFindCoverPathSpeedController

// @f4 0x142abfee0  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_CombatBehaviorUseCover;
extern float vBS2HkScaleSC_CombatBehaviorUseCover;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorUseCover;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorUseCover;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorUseCover()
{
	vBS2HkScaleSC_CombatBehaviorUseCover = fBS2HkScaleSC_CombatBehaviorUseCover;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorUseCover = fBS2HkScaleSC_CombatBehaviorUseCover;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorUseCover = fBS2HkScaleSC_CombatBehaviorUseCover;
}

// @f4 0x142abff10  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorUseCover {
extern float fHk2BSScaleSC_CombatBehaviorUseCover;
extern float vHk2BSScaleSC_CombatBehaviorUseCover;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorUseCover;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorUseCover;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorUseCover()
{
	vHk2BSScaleSC_CombatBehaviorUseCover = fHk2BSScaleSC_CombatBehaviorUseCover;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorUseCover = fHk2BSScaleSC_CombatBehaviorUseCover;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorUseCover = fHk2BSScaleSC_CombatBehaviorUseCover;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorUseCover

// @f4 0x142bed3e0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorUseCover {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorUseCover()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorUseCover

// @f4 0x142bed440
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorUseCover {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorUseCover()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorUseCover

// @f4 0x142bed450
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorUseCover {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorUseCover()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorUseCover

// @f4 0x142bed460
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorUseCover {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorUseCover()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorUseCover

// @f4 0x142bed470
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorUseCover {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorUseCover()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorUseCover

// @f4 0x142bed480
namespace ns_atexit_CoverFlankRestrictionTimerKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CoverFlankRestrictionTimerKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_CoverFlankRestrictionTimerKey() { CombatBlackboardMemberBase_dtor(&CoverFlankRestrictionTimerKey); }
}   // namespace ns_atexit_CoverFlankRestrictionTimerKey

// @f4 0x142bed490
namespace ns_atexit_CoverSearchFailedTimerKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CoverSearchFailedTimerKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_CoverSearchFailedTimerKey() { CombatBlackboardMemberBase_dtor(&CoverSearchFailedTimerKey); }
}   // namespace ns_atexit_CoverSearchFailedTimerKey

// @f4 0x142bed4a0
namespace ns_atexit_MoveInCoverTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char MoveInCoverTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_MoveInCoverTree() { CombatBehaviorTree_dtor(&MoveInCoverTree); }
}   // namespace ns_atexit_MoveInCoverTree

// @f4 0x142bed4b0
namespace ns_atexit_UseCoverTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UseCoverTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_UseCoverTree() { CombatBehaviorTree_dtor(&UseCoverTree); }
}   // namespace ns_atexit_UseCoverTree

// @f4 0x142bed4c0
namespace ns_atexit_autoRegisterCombatChangePositionPathController {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* autoRegisterCombatChangePositionPathController;

void atexit_autoRegisterCombatChangePositionPathController()
{
    autoRegisterCombatChangePositionPathController = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_autoRegisterCombatChangePositionPathController

// @f4 0x142bed4d0
namespace ns_atexit_autoRegisterCombatPathingRequestFindFlankCover {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IPathBuilderFactoryBase_vftable[];
extern unsigned char IBSTCreator_BSPathingRequest_vftable[];
extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* autoRegisterCombatPathingRequestFindFlankCover;
extern void* autoRegisterCombatPathingRequestFindFlankCover_at_8;
extern void* autoRegisterCombatPathingRequestFindFlankCover_at_10;
extern void* autoRegisterCombatPathingRequestFindFlankCover_at_18;
extern void* autoRegisterCombatPathingRequestFindFlankCover_at_20;
extern void* autoRegisterCombatPathingRequestFindFlankCover_at_28;

void* atexit_autoRegisterCombatPathingRequestFindFlankCover()
{
    autoRegisterCombatPathingRequestFindFlankCover_at_28 = IBSTCreator_CombatObjectBase_vftable;
    autoRegisterCombatPathingRequestFindFlankCover_at_20 = IBSTCreator_CombatObjectBase_vftable;
    autoRegisterCombatPathingRequestFindFlankCover_at_18 = IBSTCreator_CombatObjectBase_vftable;
    autoRegisterCombatPathingRequestFindFlankCover_at_10 = IBSTCreator_CombatObjectBase_vftable;
    autoRegisterCombatPathingRequestFindFlankCover_at_8 = IPathBuilderFactoryBase_vftable;
    autoRegisterCombatPathingRequestFindFlankCover = IBSTCreator_BSPathingRequest_vftable;
    return IBSTCreator_BSPathingRequest_vftable;
}
}   // namespace ns_atexit_autoRegisterCombatPathingRequestFindFlankCover

// @f4 0x142bed510
namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorContextCover {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSTSingletonImplicit_instance_CombatBehaviorContextCover;
void BSTArray_DestructItems_CombatStaticBlackboardMemberBase(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextCover()
{
    if (BSTSingletonImplicit_instance_CombatBehaviorContextCover.heap.data) {
        BSTArray_DestructItems_CombatStaticBlackboardMemberBase(&BSTSingletonImplicit_instance_CombatBehaviorContextCover, 0, BSTSingletonImplicit_instance_CombatBehaviorContextCover.base.size);
        BSTSingletonImplicit_instance_CombatBehaviorContextCover.heap.Deallocate();
        BSTSingletonImplicit_instance_CombatBehaviorContextCover.base.size = 0;
    }
    BSTArrayBase_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextCover.base);
    BSTArrayHeapAllocator_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextCover.heap);
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorContextCover

// @f4 0x142bed570
namespace ns_atexit_registerCombatFindCoverPathSpeedController {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatFindCoverPathSpeedController;

void atexit_registerCombatFindCoverPathSpeedController()
{
    registerCombatFindCoverPathSpeedController = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatFindCoverPathSpeedController

// @f4 0x142bed580
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_OpLessThan {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_OpLessThan;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_OpLessThan() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_OpLessThan); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_OpLessThan

// @f4 0x142bed590
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMemberFunc_CombatBehaviorContextCover {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_CombatBehaviorMemberFunc_CombatBehaviorContextCover;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMemberFunc_CombatBehaviorContextCover() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_CombatBehaviorMemberFunc_CombatBehaviorContextCover); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorMemberFunc_CombatBehaviorContextCover

// @f4 0x142bed5a0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_CombatBehaviorUnaryExpression_CombatBehaviorContextCover;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorUnaryExpression() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_CombatBehaviorUnaryExpression_CombatBehaviorContextCover); }

// @f4 0x142bed5b0
namespace ns_atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextCover {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextCover;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextCover() { BSFixedString_dtor(&CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextCover); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextCover

// @f4 0x142bed5c0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_RandomChoiceChildSelector {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_RandomChoiceChildSelector;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_RandomChoiceChildSelector() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_RandomChoiceChildSelector); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_RandomChoiceChildSelector

// @f4 0x142bed5d0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallbackSelector {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallbackSelector_RandomChanceChildSelector;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallbackSelector() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallbackSelector_RandomChanceChildSelector); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFallbackSelector

// @f4 0x142bed5e0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAttackFromCover {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAttackFromCover;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAttackFromCover() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAttackFromCover); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAttackFromCover

// @f4 0x142bed5f0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlindFireFromCover {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlindFireFromCover;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlindFireFromCover() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlindFireFromCover); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorBlindFireFromCover

// @f4 0x142bed600
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverDirection {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverDirection;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverDirection() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverDirection); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverDirection

// @f4 0x142bed610
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverPosition {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverPosition;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverPosition() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverPosition); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverPosition

// @f4 0x142bed620
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverStance {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverStance;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverStance() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverStance); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChangeCoverStance

// @f4 0x142bed630
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverAdvance {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverAdvance;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverAdvance() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverAdvance); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverAdvance

// @f4 0x142bed640
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverFlank {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverFlank;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverFlank() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverFlank); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverFlank

// @f4 0x142bed650
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverPairedRush {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverPairedRush;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverPairedRush() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverPairedRush); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverPairedRush

// @f4 0x142bed660
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverRush {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverRush;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverRush() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverRush); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorCoverRush

// @f4 0x142bed670
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindCover {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindCover;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindCover() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindCover); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorFindCover

// @f4 0x142bed680
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorIgnoreFailure {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorIgnoreFailure;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorIgnoreFailure() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorIgnoreFailure); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorIgnoreFailure

// @f4 0x142bed690
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLoop {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLoop() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLoop

// @f4 0x142bed6a0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitBehindCover;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitBehindCover() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorWaitBehindCover); }
