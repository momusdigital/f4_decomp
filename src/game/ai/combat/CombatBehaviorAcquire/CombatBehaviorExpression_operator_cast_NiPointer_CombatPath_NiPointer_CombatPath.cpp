#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "shared/CombatBehaviorStackFrame.h"
#include "NiPointer.h"


struct CombatBehaviorStack
{
    char* pDataBuffer;
    uint64_t unk08;
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk14;
    union
    {
        CombatBehaviorStackFrame* pHeap;
        CombatBehaviorStackFrame kLocal[1];
    };

    CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }
};

struct ObjectPtr
{
    CombatBehaviorStack* pStack;
    uint32_t uiIndex;

    template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
};

class CombatBehaviorThread
{
public:
    ObjectPtr GetCurrentObject() const { return kCurrentObject; }

    uint8_t pad00[0x128];
    ObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatPathRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount() { unsigned int uiCount = _InterlockedDecrement((long*)&m_uiRefCount); if (!uiCount) DeleteThis(); }
};

class CombatPath : public CombatPathRefObject
{
};


class CombatBehaviorContextAcquireObject
{
public:
    NiPointer<CombatPath> GetPath();
};

template <class T, class F>
class CombatBehaviorMemberFunc
{
public:
    template <class R> operator R() const
    {
        return (CombatBehaviorController_pCurrentThread->GetCurrentObject().Get<T>()->*pFunc)();
    }

    F pFunc;
};

template <class F>
class CombatBehaviorExpression
{
public:
    template <class R> operator R() const
    {
        return kFunc;
    }

    F kFunc;
};

// src: PC_PDB_2019 0x1410d2c10
template CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, NiPointer<CombatPath> (CombatBehaviorContextAcquireObject::*)()> >::operator NiPointer<CombatPath>() const;
