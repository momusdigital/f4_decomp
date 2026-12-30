// Functions of shared/ai/BGSProcedureAcquire in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "shared/IPackageData.h"
#include "shared/IProcedureTreeExecState.h"
#include "shared/HandleManager.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "shared/IAIWorldLocation.h"
#include "shared/IBSTCreator.h"

// @f4 0x1406c1b60  shared/ai/BGSProcedureAcquire.cpp:89
namespace ns_BGSProcedureAcquire_InitExecState {




template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
     __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};


class TESQuest;
class BGSProcessParams
{
public:
    Actor& rActor;
    void* pTarget;
    void* pPackageParams;
};

class BGSProcessContext
{
public:
    void BGSProcessContext_SetNodeSucceeded();
    void SetNodeSucceeded() { BGSProcessContext_SetNodeSucceeded(); }
    void SetNodeFailed();

    BGSProcessParams& rParams;
    void* pExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class AITargetContext
{
public:
    AITargetContext() {}
    AITargetContext(Actor& arActor, void* apTarget) : pActor(&arActor), pTarget(apTarget) {}
    Actor* pActor;
    void* pTarget;
};

class IAITarget
{
public:
    virtual ~IAITarget();
    virtual void AllocateLocation();
    virtual void GetAsPackageLocation();
    virtual void IsRefAtLocation();
    virtual void GetRefOrContainer();
    virtual void GetObjectA();
    virtual void GetAcquireType();
    virtual void IsValidTarget();
    virtual bool HasNextTarget();
    virtual void NextTarget();
};

class BGSPackageDataTarget : public IAITarget, public IPackageData
{
};

class BGSPackageDataInt : public IPackageData
{
public:
    uint64_t uiFlags;
    int iValue;
};

class BGSPackageDataBool : public IPackageData
{
public:
    uint8_t : 1;
    uint8_t bValue : 1;
};

class BGSProcedureAcquireExecState
{
public:
    bool SetTargetIfValid(IAITarget& arTarget, AITargetContext& arContext, bool abA, bool abB, bool abC);

    void* pVTable;
    uint32_t uiCount;
    BSPointerHandle<TESObjectREFR> hAcquireRef;
    uint64_t uiData;
    TESObjectREFR* pAcquired;
};

class BGSProcedureBase
{
public:
    class ParameterArray
    {
    public:
        IPackageData* BGSProcedureBase_ParameterArray_GetParam_2(uint32_t auiIndex, void* apParams) const;
        IPackageData* GetParam(uint32_t auiIndex, void* apParams) const { return BGSProcedureBase_ParameterArray_GetParam_2(auiIndex, apParams); }

        uint64_t uiData[5];
    };

    virtual void InitExecState(BGSProcessContext& arContext) const;

    ParameterArray kParams;
};

class BGSProcedureAcquire : public BGSProcedureBase
{
public:
    virtual void InitExecState(BGSProcessContext& arContext) const;
};

// src: PC_PDB_2019 0x1406c1b60.
void BGSProcedureAcquire::InitExecState(BGSProcessContext& arContext) const
{
    BGSProcedureAcquireExecState& rExec = (BGSProcedureAcquireExecState&)*(BGSProcedureAcquireExecState*)arContext.pExecState;
    Actor& rActor = arContext.rParams.rActor;
    if (rExec.uiCount == 0x7fffffff) {
        uint32_t uiCount = 1;
        const BGSPackageDataInt* pCount = static_cast<const BGSPackageDataInt*>(kParams.GetParam(1, arContext.rParams.pPackageParams));
        if (pCount)
            uiCount = pCount->iValue;
        rExec.uiCount = uiCount;
    }
    if (rExec.uiCount > 0) {
        NiPointer<TESObjectREFR> spacquireRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rExec.hAcquireRef, spacquireRef);
        if (!rExec.pAcquired || !spacquireRef) {
            IAITarget* pTarget = static_cast<BGSPackageDataTarget*>(kParams.GetParam(0, arContext.rParams.pPackageParams));
            bool bValid = false;
            if (pTarget) {
                AITargetContext targContext;
                targContext.pTarget = arContext.rParams.pTarget;
                targContext.pActor = &rActor;
                const BGSPackageDataBool* pA = static_cast<const BGSPackageDataBool*>(kParams.GetParam(2, arContext.rParams.pPackageParams));
                const BGSPackageDataBool* pB = static_cast<const BGSPackageDataBool*>(kParams.GetParam(3, arContext.rParams.pPackageParams));
                const BGSPackageDataBool* pC = static_cast<const BGSPackageDataBool*>(kParams.GetParam(4, arContext.rParams.pPackageParams));
                bool bA = pA ? pA->bValue : false;
                bool bB = pB ? pB->bValue : false;
                bool bC = pC ? pC->bValue : false;
                do {
                    bValid = rExec.SetTargetIfValid(*pTarget, targContext, bA, bB, bC);
                    if (bValid)
                        break;
                } while (pTarget->HasNextTarget() ? (pTarget->NextTarget(), true) : false);
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rExec.hAcquireRef, spacquireRef);
                if (!bValid || !rExec.pAcquired || !spacquireRef)
                    arContext.SetNodeFailed();
            } else {
                arContext.SetNodeFailed();
            }
        }
    } else {
        arContext.SetNodeSucceeded();
    }
}
}   // namespace ns_BGSProcedureAcquire_InitExecState

// @f4 0x1406c1f20  shared/ai/BGSProcedureAcquire.cpp:458
namespace ns_BGSProcedureAcquire_ProcessHigh {
class Actor;
class AIProcess;
class TESObjectREFR;

template <class Base, int N>
struct VTableTag {};

template <class Base, int N>
class VTablePad : public VTablePad<Base, N - 1>
{
public:
    virtual void PadSlot(VTableTag<Base, N>*);
};

template <class Base>
class VTablePad<Base, 0> : public Base
{
};


template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

template <unsigned int UI_BITS, unsigned int UI_AGE_BITS>
class BSUntypedPointerHandle
{
public:
    uint32_t iBits;
};


template <class T, class ManagerT>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<T>& arPointer);
};

class TESObjectREFRBase : public VTablePad<TESForm, 118>, public BSHandleRefObject
{
};

class TESObjectREFR : public TESObjectREFRBase
{
public:
    virtual bool IsDead(bool abNotEssential) const;

    Actor* AsActor()
    {
        return (cFormType == 0x41) ? reinterpret_cast<Actor*>(this) : 0;
    }
};

class ScopedTargetRef
{
public:
    ScopedTargetRef(TESObjectREFR* apTarget) : m_pObject(apTarget) {}
    ~ScopedTargetRef()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    TESObjectREFR* m_pObject;
};

class ActorStateBase
{
public:
    virtual ~ActorStateBase();
};

class ActorState : public VTablePad<ActorStateBase, 35>
{
public:
    virtual uint32_t GetSitSleepState() const;
};

class Actor : public VTablePad<TESObjectREFR, 56>
{
public:
    virtual void StandUp();

    bool IsInSittingSleepingState(bool abIncludeWantTo);

    uint64_t unk30[31];
    ActorState actorState;
    uint64_t unk130[58];
    AIProcess* pCurrentProcess;
};

class AIProcess
{
public:
    bool EnterCombat(Actor* apActor, Actor* apTarget, Actor* apCombatTarget);
};

void* AIProcess_GetPackageThatIsRunning_2(AIProcess* apProcess);
void* PackageDataArray_GetAt_1406c09e0(void* apArray, unsigned int auiIndex, void* apPackageData);

class BGSProcessParams
{
public:
    Actor* pActor;
    uint64_t pQuest;
    void* pPackageData;

    void* GetPackageData() const { return pPackageData; }
};

class BGSProcedureAcquireExecState : public IProcedureTreeExecState
{
public:
    uint32_t uiAcquireCount;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    uint32_t eAcquireType;
    uint32_t unk14;
    uint64_t pTargetObj;
};

class BGSProcessContext
{
public:
    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class BGSPackageDataBool
{
public:
    void* vtbl;
    uint64_t uiFlags;

    bool GetBool() const
    {
        return (uiFlags & 2) != 0;
    }
};

class BGSProcedureAcquire
{
public:
    virtual ~BGSProcedureAcquire();

protected:
    void ProcessHigh(BGSProcessContext& arContext) const;
    void SubProcessActivate(BGSProcessContext& arContext) const;
    void SubProcessSneakAndActivate(BGSProcessContext& arContext) const;
    void SubProcedureComplete(BGSProcessContext& arContext, bool abSuccess) const;

    uint8_t paramArray[48];
};

// src: PC_PDB_2019 0x1406c1f20
void BGSProcedureAcquire::ProcessHigh(BGSProcessContext& arContext) const
{
    BGSProcedureAcquireExecState& rExecState = static_cast<BGSProcedureAcquireExecState&>(arContext.rExecState);
    Actor* pActor = arContext.rParams.pActor;

    if (rExecState.eAcquireType == 0 && rExecState.pTargetObj == 0)
    {
        return;
    }

    AIProcess* pProcess = pActor->pCurrentProcess;
    if (!pProcess || !AIProcess_GetPackageThatIsRunning_2(pProcess))
    {
        return;
    }

    NiPointer<TESObjectREFR> spTemp;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rExecState.hTarget, spTemp);
    ScopedTargetRef sptarget(spTemp.m_pObject);
    if (!sptarget.m_pObject)
    {
        return;
    }

    uint32_t uiSitSleep = pActor->actorState.GetSitSleepState();
    if (uiSitSleep != 3 && uiSitSleep != 7)
    {
        switch (rExecState.eAcquireType)
        {
        case 0:
            SubProcedureComplete(arContext, true);
            break;
        case 3:
        {
            BGSPackageDataBool* pAllowSteal = static_cast<BGSPackageDataBool*>(
                PackageDataArray_GetAt_1406c09e0(const_cast<uint8_t*>(paramArray), 2, arContext.rParams.GetPackageData()));
            if (pAllowSteal && pAllowSteal->GetBool())
            {
                SubProcessSneakAndActivate(arContext);
            }
            break;
        }
        case 4:
        case 5:
        {
            if (sptarget.m_pObject->AsActor() && !sptarget.m_pObject->IsDead(false))
            {
                BGSPackageDataBool* pAllowPickpocket = static_cast<BGSPackageDataBool*>(
                    PackageDataArray_GetAt_1406c09e0(const_cast<uint8_t*>(paramArray), 3, arContext.rParams.GetPackageData()));
                BGSPackageDataBool* pAllowKill = static_cast<BGSPackageDataBool*>(
                    PackageDataArray_GetAt_1406c09e0(const_cast<uint8_t*>(paramArray), 4, arContext.rParams.GetPackageData()));
                if (pAllowPickpocket && pAllowPickpocket->GetBool())
                {
                    SubProcessSneakAndActivate(arContext);
                }
                else if (pAllowKill && pAllowKill->GetBool())
                {
                    pProcess->EnterCombat(pActor, sptarget.m_pObject->AsActor(), 0);
                }
            }
            else
            {
                SubProcessActivate(arContext);
            }
            break;
        }
        default:
            SubProcessActivate(arContext);
            break;
        }
    }
    else if (pActor->IsInSittingSleepingState(false))
    {
        pActor->StandUp();
    }
}
}   // namespace ns_BGSProcedureAcquire_ProcessHigh

// @f4 0x1406c2130  shared/ai/BGSProcedureAcquire.cpp:379
namespace ns_BGSProcedureAcquire_SubProcessActivate {
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureActivateExecState;

class TESBoundObject;
class PackageTarget;
class BGSProcessParams;
class IAITarget;


class TESObjectREFR
{
public:
    void* unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject refObj;
};

template <int I1, int I2>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : m_handle(0) {}
    uint32_t m_handle;
};


bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle, TESObjectREFR*& arOut) throw();

inline bool GetTargetRef(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle, TESObjectREFR*& arOut)
{
    arOut = 0;
    return BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(arHandle, arOut);
}

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(T* apObj) : m_pObject(apObj) {}
    NiPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        T* result = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(arHandle, result);
        m_pObject = result;
    }
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->refObj.IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->refObj.DecRefCount();
    }
    T* m_pObject;
};

class TESQuest;
class BGSProcessParams
{
public:
    void* unk00;
    void* unk08;
    void* unk10;
};

class BGSProcessContext
{
public:
    BGSProcessContext(BGSProcessParams& arParams, IProcedureTreeExecState& arExecState)
        : rParams(arParams)
        , rExecState(arExecState)
        , bNodeDone(false)
        , bNodeSucceeded(false)
        , bSuccessCompletesPackage(false)
    {}

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class BGSProcedureActivateExecState : public IProcedureTreeExecState
{
public:
    void Init(IAITarget* apTarget, int aiActivationType, TESBoundObject* apObject, const IAIWorldLocation* apLocation, bool abFlag) throw();
    void Process(BGSProcessContext& arContext) throw();
};

class AITargetContext
{
public:
    AITargetContext(void* ap0, void* ap1) : unk00(ap0), unk08(ap1) {}
    void* unk00;
    void* unk08;
};

class AILocationContext
{
public:
    AILocationContext(void* ap0, void* ap1, void* ap2) : unk00(ap0), unk08(ap1), unk10(ap2) {}
    void* unk00;
    void* unk08;
    void* unk10;
};

class IAITarget
{
public:
    virtual ~IAITarget();
    virtual const IAIWorldLocation* ResolveLocation(const AILocationContext& arContext) throw();
};

class BGSProcedureAcquireExecState : public IProcedureTreeExecState
{
public:
    uint64_t unk08;
    uint64_t unk10;
    TESBoundObject* pBoundObject;
    BGSProcedureActivateExecState* pActivateState;
    IAITarget target;
    uint64_t unk30;
    uint64_t unk38;
    PackageTarget* pPackageTarget;
};

class PackageTarget
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetRef(AITargetContext& arContext) const throw();
};


void BSCRC32_GenerateCRC_uint64(uint32_t& arCRC, BSFixedString aKey, uint32_t aInit) throw();

template <class Key, class Value, int Size>
class BSTFactoryManager
{
public:
    struct Entry
    {
        Key key;
        Value* creator;
        Entry* next;
    };

    inline Entry* FindEntry(uint32_t aCRC, const Key& aKey)
    {
        if (!buckets)
            return 0;
        Entry* entry = &buckets[aCRC & (size - 1)];
        Entry* found = 0;
        if (entry && entry->next)
        {
            do
            {
                if (entry->key.pData == aKey.pData)
                    found = entry;
                else
                    entry = entry->next;
            } while (!found && entry && entry != sentinel);
        }
        return found;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t size;
    uint64_t unk10;
    Entry* sentinel;
    uint8_t buffer[0x1800];
    Entry* buckets;
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256> FactoryManager_ExecState;

class BGSPackageDataBase1
{
public:
    virtual ~BGSPackageDataBase1();
};

class BGSPackageDataBase2
{
public:
    virtual ~BGSPackageDataBase2();
};

class BGSPackageDataActivate : public BGSPackageDataBase1, public BGSPackageDataBase2
{
public:
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual int GetType() throw();
};

BGSPackageDataBase2* BGSProcedureBase_ParameterArray_GetParam_2(const void* apParams, uint32_t aIndex, void* apExtra) throw();

class BGSProcedureBase
{
public:
    virtual ~BGSProcedureBase();
    struct ParameterArray
    {
        void* GetParam(uint32_t aIndex, void* apExtra) const throw();
        uint8_t data[0x30];
    } parameterArray;
};

inline void* BGSProcedureBase::ParameterArray::GetParam(uint32_t aIndex, void* apExtra) const throw()
{
    return BGSProcedureBase_ParameterArray_GetParam_2(this, aIndex, apExtra);
}

class BGSProcedureAcquire : public BGSProcedureBase
{
protected:
    void SubProcessActivate(BGSProcessContext& arContext) const;
    void SubProcedureComplete(BGSProcessContext& arContext, bool abSucceeded) const;
};

FactoryManager_ExecState& BSTSingletonImplicit_QInstance_IProcedureTreeExecState() throw();

// src: PC_PDB_2019 0x1406c2130
void BGSProcedureAcquire::SubProcessActivate(BGSProcessContext& arContext) const
{
    void* pActor = arContext.rParams.unk00;
    BGSProcedureAcquireExecState* activateContext = static_cast<BGSProcedureAcquireExecState*>(&arContext.rExecState);
    if (!activateContext->pActivateState)
    {
        AITargetContext targetCtx(pActor, arContext.rParams.unk08);
        TESObjectREFR* pRef;
        GetTargetRef(activateContext->pPackageTarget->GetRef(targetCtx), pRef);
        NiPointer<TESObjectREFR> sptargetRef(pRef);
        if (!sptargetRef.m_pObject)
            return;

        AILocationContext locContext(pActor, arContext.rParams.unk10, arContext.rParams.unk08);
        const IAIWorldLocation* pLocation = activateContext->target.ResolveLocation(locContext);

        BGSProcedureActivateExecState* pNewState = 0;
        FactoryManager_ExecState& manager = BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
        uint32_t crc;
        BSCRC32_GenerateCRC_uint64(crc, BGSTypedItem_TypeName_BGSProcedureActivateExecState, 0);
        FactoryManager_ExecState::Entry* found = manager.FindEntry(crc, BGSTypedItem_TypeName_BGSProcedureActivateExecState);
        if (found && found->creator)
            pNewState = static_cast<BGSProcedureActivateExecState*>(found->creator->Create());
        activateContext->pActivateState = pNewState;

        BGSPackageDataActivate* pData = static_cast<BGSPackageDataActivate*>(static_cast<BGSPackageDataBase2*>(parameterArray.GetParam(0, arContext.rParams.unk10)));
        activateContext->pActivateState->Init(&activateContext->target, pData->GetType(), activateContext->pBoundObject, pLocation, false);
    }

    BGSProcessContext targContext(arContext.rParams, *activateContext->pActivateState);
    activateContext->pActivateState->Process(targContext);
    if (targContext.bNodeDone)
        SubProcedureComplete(arContext, targContext.bNodeSucceeded);
}
}   // namespace ns_BGSProcedureAcquire_SubProcessActivate

// @f4 0x1406c36c0  bssystem/bstcreatefactory.h:110
namespace ns_BSTDerivedCreator_BGSProcedureAcquire_IProcedure_Create {
extern int32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
BSTArrayHeapAllocator* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* base);

struct UnkArray
{
    UnkArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ParameterArray
{
    ParameterArray() { bPointerMode = false; }

    UnkArray ParametersA;
    bool bPointerMode;
};

class BGSProcedureBase
{
public:
    void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }
    void operator delete(void* memory);

    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase();

    ParameterArray unk08;
    uint32_t uiFlags;
    uint64_t pFlagOverrides;
};

class BGSProcedureAcquire : public BGSProcedureBase
{
public:
    virtual ~BGSProcedureAcquire();
};

BGSProcedureBase* BSTDerivedCreator_BGSProcedureAcquire_IProcedure_Create()
{
    return new BGSProcedureAcquire();
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureAcquire_IProcedure_Create
