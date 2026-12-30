#include "f4_common.h"
#include "TESForm.h"
#include "types/TBO_InstanceData.h"
#include "shared/BGSObjectInstance.h"

// addr: 0x14089b9f0
// src: PC_PDB_2019 0x14089b9f0
// src: public symbol name, PC_PDB_2019 0x14089b9f0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextThrow>::Enter

class LocalCombatBehaviorContextThrow;
class CombatBehaviorStack;
class CombatBehaviorThread;

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

struct LocalCombatStaticBlackboardMemberArray
{
    char pad00[0x18];
    unsigned int size;
};


// BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...> >::QInstance
LocalCombatStaticBlackboardMemberArray& BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow();
// CombatBehaviorStack::CheckBuffer
void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* stack, unsigned int size);
// CombatStaticBlackboard<...>::CombatStaticBlackboard
void* CombatStaticBlackboard_ctor_CombatBehaviorContextThrow(LocalCombatBehaviorContextThrow* board);
// BGSObjectInstance::BGSObjectInstance
void* BGSObjectInstance_ctor_TESForm(BGSObjectInstance* instance, void* form, void* data);
// CombatBehaviorThread::Descend
void CombatBehaviorThread_Descend_uint(CombatBehaviorThread* thread, unsigned int child);

struct BGSObjectInstanceInit : public BGSObjectInstance
{
    BGSObjectInstanceInit(void* form, void* data) throw() { BGSObjectInstance_ctor_TESForm(this, form, data); }
};

struct LocalCombatStaticBlackboard
{
    LocalCombatStaticBlackboard() throw() { CombatStaticBlackboard_ctor_CombatBehaviorContextThrow((LocalCombatBehaviorContextThrow*)this); }
};

class LocalCombatBehaviorContextThrow : public LocalCombatStaticBlackboard
{
public:
    LocalCombatBehaviorContextThrow() throw() : target(0), weapon(0, 0), handle(0xffffffff), time(-3.402823466e+38F) {}
    void* target;
    BGSObjectInstanceInit weapon;
    unsigned int handle;
    float time;
};

class CombatBehaviorStack
{
public:
    char* Allocate(unsigned int size)
    {
        unsigned int end = used + size;
        CombatBehaviorStack_CheckBuffer(this, end);
        unsigned int start = used;
        used = end;
        return pBuffer + start;
    }
    char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int used;
};

struct CombatBehaviorContextIndex
{
    CombatBehaviorContextIndex(unsigned int v) : value(v) {}
    unsigned int value;
    unsigned int reserved;
};

struct ObjectPtr
{
    ObjectPtr(CombatBehaviorThread* t, unsigned int i) : thread(t), index(i) {}
    CombatBehaviorThread* thread;
    CombatBehaviorContextIndex index;
};

class CombatBehaviorThread
{
public:
    CombatBehaviorStack Stack;
    char pad10[0x108];
    unsigned int StackFrameArray_iSize;
    char pad11c[0xc];
    ObjectPtr ContextPtr;
    char pad138[0x10];
    int eStatus;
};

class LocalCombatBehaviorTreeCreateContextNode
{
public:
    void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextThrow_Enter(CombatBehaviorThread* apThread) const;
};

// Pushes a fresh throw context and the previous context frame onto the thread stack, then descends.
void LocalCombatBehaviorTreeCreateContextNode::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextThrow_Enter(CombatBehaviorThread* apThread) const
{
    unsigned int size = (BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow().size + 3) & ~3;
    size = (size + sizeof(LocalCombatBehaviorContextThrow)) & ~3;
    new (apThread->Stack.Allocate(size)) LocalCombatBehaviorContextThrow;
    ObjectPtr* saved = (ObjectPtr*)apThread->Stack.Allocate(sizeof(ObjectPtr));
    saved->thread = apThread->ContextPtr.thread;
    saved->index = apThread->ContextPtr.index;
    apThread->ContextPtr = ObjectPtr(apThread, apThread->StackFrameArray_iSize - 1);
    if (apThread->eStatus != 1)
        CombatBehaviorThread_Descend_uint(apThread, 0);
}
