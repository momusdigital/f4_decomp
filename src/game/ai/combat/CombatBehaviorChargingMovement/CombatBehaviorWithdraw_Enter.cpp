// src: PC_PDB_2019 0x1408494e0
// CombatBehaviorWithdraw::Enter
// Unit: Game/AI/Combat/CombatBehaviorChargingMovement.cpp (CombatBehaviorChargingMovement.obj)
//
// Entering the withdraw behaviour: take the combat attacker (the controller's cached pointer when
// it has one, otherwise resolved from its actor handle into a smart pointer held for the length of
// the step) and drop any path the behaviour was following.  An actor whose movement is animation
// driven cannot be withdrawn, so the thread fails unless the behaviour is relenting; otherwise the
// withdraw is initialised.  Then the actor's actions are disabled for the length of the behaviour
// and the charging-movement context is pointed at the combat target.
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "shared/BGSSaveGameBuffer.h"
#include "shared/CombatBehaviorAction.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatActorHitEvent.h"

inline void* operator new(size_t, void* apWhere) { return apWhere; }
inline void operator delete(void*, void*) { }


// The reference counted object behind a pointer handle: the low bits of the count are the count,
// the rest belongs to the handle manager.
class BSHandleRefObject : public NiRefObject
{
public:
    unsigned int GetRefCount() const { return m_uiRefCount & 0x3ff; }

    unsigned int DecRefCount()
    {
        const unsigned int uiCount = static_cast<unsigned int>(
            _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));

        if ((uiCount & 0x3ff) == 0)
            DeleteThis();

        return uiCount;
    }
};

// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) { }

    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOldObject = m_pObject;
        if (pOldObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();

            m_pObject = apObject;

            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    // The owner of a pointer that is still needed after the assignment re-reads it in both arms:
    // the interlocked counts are barriers, so the value cannot be carried across them.
    template <class U, class S>
    void AssignThen(T* apObject, U*& arpOut, S& arSource)
    {
        T* pOldObject = m_pObject;
        if (pOldObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRefCount();
                arpOut = arSource.pActor;
            }

            m_pObject = apObject;

            if (pOldObject)
            {
                pOldObject->DecRefCount();
                arpOut = arSource.pActor;
            }
        }
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;

private:
    NiPointer(NiPointer&);
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019 0x140d89f00
class Actor : public TESObjectREFR
{
public:
    bool IsMovementAnimationDriven() const;
};

// src: PC_PDB_2019 BSUntypedPointerHandle<21,5>  (bscore/bspointerhandlemanager.h)
template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() { }
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) { }
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    unsigned int iBits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() { }
    BSPointerHandle(const BSPointerHandle& arHandle) : H(arHandle) { }
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        H::operator=(arHandle);
        return *this;
    }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class HandleManager;

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut);
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObject);

    // An object that is not reference counted any more cannot be handled: it gets the null handle.
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > GetHandle(T* apObject);
};

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

template <class T, class M>
inline BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >
BSPointerHandleManagerInterface<T, M>::GetHandle(T* apObject)
{
    if (apObject != 0 && apObject->GetRefCount() == 0)
        return BSUntypedPointerHandle_21_5_hNull;

    return CreateHandle(apObject);
}

// src: PC_PDB_2019 MemoryManager  (bsmain/memorymanager.h)
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    void* Allocate(size_t auiSize, unsigned int auiAlignment, bool abAlignmentRequired);

    static MemoryManager& GetSingleton();

protected:
    static void UpdateInitState(char* apManager, unsigned int* apuiInitState);
};

extern MemoryManager MemoryManager_Instance_cbuffer;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Instance_cbuffer;
}


// src: PC_PDB_2019 CombatObject  (game/ai/combat/combatobject.h)
class CombatObject : public NiRefObject
{
public:
    virtual int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
};

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public CombatObject
{
};

// src: PC_PDB_2019 CombatAimController  (game/ai/combat/combataimcontroller.h)
class CombatAimController : public CombatObject
{
};

// src: PC_PDB_2019 CombatDisableActionController  (game/ai/combat/combatbehaviormisc.h)
class CombatDisableActionController : public CombatObject
{
public:
    CombatDisableActionController(Actor* apActor);      // 0x14116f990

    ActorHandle hActor;                                 // +0x10
};

// src: PC_PDB_2019 CombatBehaviorStack  (game/ai/combat/combatbehaviorstack.h)
class CombatBehaviorStack
{
public:
    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

// src: PC_PDB_2019 BSTTuple<T1,T2>  (bscore/bsttuple.h)
template <class T1, class T2>
class BSTTuple
{
public:
    T1 First;
    T2 Second;
};

// The small array's block: its own storage while the capacity fits, a heap block after that.
template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    T* QBuffer() const
    {
        return bLocal ? reinterpret_cast<T*>(const_cast<char*>(aLocal)) : pHeap;
    }

    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad;
    union
    {
        T* pHeap;
        char aLocal[N * sizeof(T)];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>
{
public:
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }

    unsigned int uiSize;
};

class CombatBehaviorTreeNode;
class CombatBehaviorController;

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) { }

    T Flags;
};

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        unsigned char* GetObject() const;

        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };

    static CombatBehaviorThread* GetCurrentThread();

    void SetFailed(bool abFailed);      // 0x1410c7fd0
    void Ascend();                      // 0x1410c7be0

    CombatBehaviorStack Stack;                                                      // +0x000
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
        StackFrameArray;                                                            // +0x010
    unsigned int uiStackPosition;                                                   // +0x120
    unsigned int unk124;
    ObjectPtr ContextPtr;                                                           // +0x128
    const CombatBehaviorTreeNode* pCurrentNode;                                     // +0x138
    const CombatBehaviorTreeNode* pPreviousNode;                                    // +0x140
    int eStatus;                                                                    // +0x148
    int eState;                                                                     // +0x14c
    CombatFlagsT<int> Flags;                                                        // +0x150
    unsigned int uiThreadID;                                                        // +0x154
    CombatBehaviorController* pController;                                          // +0x158
    CombatBehaviorThread* pParentThread;                                            // +0x160
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;                       // +0x168
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

inline CombatBehaviorThread* CombatBehaviorThread::GetCurrentThread()
{
    return CombatBehaviorController_pCurrentThread;
}

inline unsigned char* CombatBehaviorThread::ObjectPtr::GetObject() const
{
    return pThread->Stack.pBuffer + pThread->StackFrameArray[uiStackIndex].Second;
}

class CombatController;

// src: PC_PDB_2019 CombatBehaviorController  (game/ai/combat/combatbehaviorcontroller.h)
class CombatBehaviorController
{
public:
    uint64_t ResourceMap[6];                     // +0x000
    uint64_t ThreadArray[3];                     // +0x030
    uint64_t CurrentThreadStack[3];              // +0x048
    CombatBehaviorThread* pDefaultThread;        // +0x060
    CombatController* pCombatController;         // +0x068
    unsigned int uiNextThreadID;                 // +0x070
};

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    uint64_t spAimController_m_pObject[12];                             // +0x000
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int eCurrentStance;
    uint64_t unk078[31];                             // +0x078
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;               // +0x178
    NiPointer<Actor> spCachedTarget;                 // +0x180
    bool bFirstUpdate;                               // +0x188
};

// The same intrusive pointer without the release in its destructor: the target reference of a
// withdraw is let go by hand, once the context has been given its move target.
template <class T>
class NiPointerValue
{
public:
    NiPointerValue() : m_pObject(0) { }

    T* m_pObject;

private:
    NiPointerValue(NiPointerValue&);
};

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& arHandle, NiPointerValue<Actor>& arspOut);

// An actor named by the combat controller: its cached pointer, and the handle to resolve when
// there is none.
struct CombatActorRef
{
    Actor* pActor;
    ActorHandle hActor;
};

// An actor held for the length of a behaviour step: the smart pointer that keeps a resolved actor
// alive, and the pointer to use (the resolved one, or the controller's cached one).
struct CombatActorPtr
{
    NiPointer<Actor> spActor;
    Actor* pActor;
};

struct CombatActorValuePtr
{
    NiPointerValue<Actor> spActor;
    Actor* pActor;
};

class CombatBehaviorAccessors
{
public:
    // src: PC_PDB_2019 0x140870280
    static void Fail()
    {
        CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
        pThread->SetFailed(true);
        pThread->Ascend();
    }
};

class CombatTargetLocation;
class CombatTargetSelectorPreferred;
class CombatMeleeAttackEvent;
class CombatNonSupportContactEvent;

template <class TClass, class TEvent>
class CombatBehaviorEventSink
{
};

// src: PC_PDB_2019 CombatBehaviorContextCloseMovement  (game/ai/combat/combatbehaviorclosemovement.h)
class CombatBehaviorContextCloseMovement
{
public:
    uint64_t spAimController_m_pObject;
    uint64_t spTargetLocation_m_pObject;
};

// src: PC_PDB_2019 CombatBehaviorContextChargingMovement
// (game/ai/combat/combatbehaviorchargingmovement.h)
class CombatBehaviorContextChargingMovement
    : public CombatBehaviorContextCloseMovement,
      public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement,
                                     const CombatActorHitEvent>,
      public CombatBehaviorEventSink<CombatBehaviorContextChargingMovement,
                                     const CombatMeleeAttackEvent>
{
public:
    // src: PC_PDB_2019 0x1408482d0
    void SetMoveTarget(Actor* apTarget)
    {
        hMoveTarget = BSPointerHandleManagerInterface<Actor, HandleManager>::GetHandle(apTarget);
    }

    NiPointer<CombatTargetLocation> spChargeTargetLocation;         // +0x18
    ActorHandle hMoveTarget;                                        // +0x20
    NiPointer<CombatTargetSelectorPreferred> spPriorityTarget;      // +0x28
};


template <class TContext, class TParent>
class CombatBehaviorContextChild : public TParent
{
public:
    TContext& GetContext() const
    {
        return *reinterpret_cast<TContext*>(
            CombatBehaviorThread::GetCurrentThread()->ContextPtr.GetObject());
    }
};

template <class TContext>
class CombatBehaviorContextAction
    : public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

// src: PC_PDB_2019 CombatPath::SPEED  (game/ai/combat/combatpath.h)
enum CombatPathSpeed
{
    kSpeedDefault = 0
};

// src: PC_PDB_2019 CombatBehaviorWithdraw  (game/ai/combat/combatbehaviorchargingmovement.h)
class CombatBehaviorWithdraw
    : public CombatBehaviorContextAction<CombatBehaviorContextChargingMovement>,
      public CombatBehaviorEventSink<CombatBehaviorWithdraw, const CombatNonSupportContactEvent>
{
public:
    void Enter();
    void Initialize();                                          // 0x1408499f0

    CombatPathSpeed eSpeed;                                     // +0x04
    CombatPathSpeed eGoalSpeed;                                 // +0x08
    NiPointer<CombatPath> spPath;                               // +0x10
    NiPointer<CombatAimController> spAimController;             // +0x18
    NiPointer<CombatDisableActionController>
        spDisableActionController;                              // +0x20
    bool bRelentMode;                                           // +0x28
};

// src: PC_PDB_2019 0x1408494e0
void CombatBehaviorWithdraw::Enter()
{
    CombatBehaviorController* const pController =
        CombatBehaviorThread::GetCurrentThread()->pController;
    CombatController* const pCombatController = pController->pCombatController;
    const ActorHandle hContext = pCombatController->hAttacker;
    CombatActorRef kRef;
    kRef.pActor = pCombatController->spCachedAttacker.m_pObject;
    kRef.hActor = kRef.pActor ? BSUntypedPointerHandle_21_5_hNull : hContext;
    CombatActorPtr spattacker;
    Actor* pResolved = kRef.pActor;
    if (kRef.hActor.iBits)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
            kRef.hActor, spattacker.spActor);
        pResolved = spattacker.spActor.m_pObject;
    }
    spattacker.pActor = pResolved;

    spPath = 0;

    Actor* const pAttacker = spattacker.pActor;
    if (!pAttacker->IsMovementAnimationDriven())
    {
        if ((reinterpret_cast<uintptr_t>(pAttacker) & 1) != 0)
            Initialize();
        else
            Initialize();
    }
    else if (!bRelentMode)
    {
        CombatBehaviorAccessors::Fail();
        return;
    }

    CombatActorValuePtr sptarget;
    CombatController* const pTargetController =
        CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
    const ActorHandle hTargetContext = pTargetController->hTarget;
    CombatActorRef kTargetRef;
    kTargetRef.pActor = pTargetController->spCachedTarget.m_pObject;
    kTargetRef.hActor = kTargetRef.pActor ? BSUntypedPointerHandle_21_5_hNull : hTargetContext;
    Actor* pResolvedTarget = kTargetRef.pActor;
    if (kTargetRef.hActor.iBits)
    {
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(kTargetRef.hActor, sptarget.spActor);
        pResolvedTarget = sptarget.spActor.m_pObject;
    }
    sptarget.pActor = pResolvedTarget;

    void* const pStorage = MemoryManager::GetSingleton().Allocate(
        sizeof(CombatDisableActionController), 0, false);

    spDisableActionController.AssignThen(pStorage != 0
        ? new (pStorage) CombatDisableActionController(pAttacker)
        : 0, pResolvedTarget, sptarget);

    CombatBehaviorContextChargingMovement& rContext = GetContext();
    const ActorHandle hMoveTarget = BSPointerHandleManagerInterface<Actor, HandleManager>::
        GetHandle(pResolvedTarget);

    Actor* const pTargetRef = sptarget.spActor.m_pObject;
    rContext.hMoveTarget = hMoveTarget;

    if (pTargetRef)
        pTargetRef->DecRefCount();
}
