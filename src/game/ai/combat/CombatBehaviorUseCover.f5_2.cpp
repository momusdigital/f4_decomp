// Functions of game/ai/combat/CombatBehaviorUseCover in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MagicTarget.h"
#include "AITimeStamp.h"
#include "NiPoint3.h"
#include "Actor.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "Setting.h"
#include <intrin.h>
#include "shared/CombatBehaviorAction.h"
#include "shared/CombatBehaviorEventSink.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "IMovementState.h"
#include "ActorState.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "shared/BGSSaveGameBuffer.h"
#include "shared/CombatBehaviorStack.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/CombatCoverEdge.h"
#include "types/CombatCoverEdgeSegment.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatSuppressiveFireRequest.h"
#include "types/CombatActorHitEvent.h"

// @f4 0x1411c0b20  game/ai/combat/CombatBehaviorUseCover.cpp:1823
namespace ns_CombatBehaviorAttackFromCover_Enter {
// src: PC_PDB_2019 0x1411c0b20
// CombatBehaviorAttackFromCover::Enter
// Unit: Game/AI/Combat/CombatBehaviorUseCover.cpp (CombatBehaviorUseCover.obj)
//
// Entering the attack-from-cover behaviour: take the combat attacker (the controller's cached
// pointer when it has one, otherwise resolved from its actor handle into a smart pointer that is
// held for the length of the step), and while the actor is not in a sit or sleep stance, path it
// from its cover location to its attack location.  Then arm the wait timer with the attack wait
// time (the shorter failed-attack setting once an attack from cover has failed) and ask the cover
// context to start the attack; a context that refuses fails the behaviour thread.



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

    T* operator->() const { return m_pObject; }

    T* m_pObject;

private:
    NiPointer(NiPointer&);
};

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
// AITimer::fTimer, the AI clock the timers are stamped from, is a static member of AITimer; its
// address is not in the shared symbol map, so it keeps its placeholder name.
extern float AITimer_fTimer;

class AITimer
{
public:
    void Reset(float afTargetTime)
    {
        const float fCurrentTime = AITimer_fTimer;
        fTargetTime = afTargetTime;
        fStartTime = fCurrentTime;
    }

    float fStartTime;
    float fTargetTime;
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


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;


template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                NiPointer<T>& arspOut);
};

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer under the placeholder
// name the pack resolves by address: the resolve only reads the handle it is given and writes
// the smart pointer it is handed, and it publishes neither to global state.
__declspec(noalias) bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& arHandle, NiPointer<Actor>& arspOut);

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) { }

    T Flags;
};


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
public:
    virtual void Start();      // 0x1411d91a0
};


// src: PC_PDB_2019 CombatCoverLocation  (game/ai/combat/combatcoverutilities.h)
class CombatCoverLocation : public CombatObject
{
public:
    uint64_t CoverEdge[11];              // +0x010  CombatCoverEdge
    uint64_t CoverEdgeSegment[3];        // +0x068  CombatCoverEdgeSegment
    NiPoint3 CoverLocation;              // +0x080
    NiPoint3 AttackLocation;             // +0x08c
    NiPoint3 ThreatLocation;             // +0x098
    ActorHandle hActor;                  // +0x0a4
    int eActorStance;                    // +0x0a8
    CombatFlagsT<int> Flags;             // +0x0ac
    float fCoverOffset;                  // +0x0b0
    float fAttackOffset;                 // +0x0b4
    unsigned char ucMinHeight;           // +0x0b8
    unsigned char ucMaxHeight;           // +0x0b9
};

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatBehaviorController;

class CombatController
{
public:
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t Map_pTerminator;
    uint64_t unk020;
    uint64_t Map_pTable;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t pCombatGroup;
    uint64_t pCombatState;
    uint64_t pCombatInventory;
    uint64_t pCombatBlackboard;
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int eCurrentStance;
    uint64_t unk078;
    uint64_t pCurrentCombatStyle;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t AimControllerArray_pBuffer;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t pActiveAimController;
    uint64_t pCurrentAimController;
    uint64_t ViewControllerArray_pBuffer;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t pActiveViewController;
    uint64_t CombatAreaArray_pBuffer;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t pActiveCombatArea;
    uint64_t TargetSelectorArray_pBuffer;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t spDefaultTargetSelector_m_pObject;
    uint64_t pActiveTargetSelector;
    uint64_t CombatObjectArray_pBuffer;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t BehaviorTreeMap_pTerminator;
    uint64_t unk160;
    uint64_t BehaviorTreeMap_pTable;
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;               // +0x178
    NiPointer<Actor> spCachedTarget;                 // +0x180
    bool bFirstUpdate;                               // +0x188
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
    Actor* volatile pActor;
};

class CombatBehaviorAccessors
{
public:
    // src: PC_PDB_2019 0x1410ecfd0
    static ActorHandle GetAttackerHandle()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController->hAttacker;
    }

    static Actor* GetCachedAttacker()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController
            ->spCachedAttacker.m_pObject;
    }

    static Actor* GetAttacker(CombatActorPtr& arAttacker)
    {
        const ActorHandle hContext = GetAttackerHandle();
        CombatActorRef kRef;
        kRef.pActor = GetCachedAttacker();
        kRef.hActor = kRef.pActor ? BSUntypedPointerHandle_21_5_hNull : hContext;

        Actor* pAttacker = kRef.pActor;
        if (kRef.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                kRef.hActor, arAttacker.spActor);
            pAttacker = arAttacker.spActor.m_pObject;
        }
        arAttacker.pActor = pAttacker;
        return pAttacker;
    }

    // src: PC_PDB_2019 0x140870280
    static void Fail()
    {
        CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
        pThread->SetFailed(true);
        pThread->Ascend();
    }
};

class CombatPathUtilities
{
public:
    // src: PC_PDB_2019 0x1411f7920
    static CombatPath* CreatePath(Actor* apActor, const NiPoint3& arLocation, float afDistance,
                                  CombatFlagsT<__int64> aFlags);
};

class CombatSuppressiveFireBehavior;

// src: PC_PDB_2019 CombatBehaviorContextCover  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorContextCover
{
public:
    bool StartAttackFromCover();                                       // 0x1411bbc10

    NiPointer<CombatCoverLocation> spCoverLocation;                    // +0x00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior; // +0x08
    AITimer UpdateTimer;                                               // +0x10
    AITimeStamp fEnteredCoverTimeStamp;                                // +0x18
    AITimeStamp fAttackedFromCoverTimeStamp;                           // +0x1c
    unsigned char ucAttackFromCoverFailedCount;                        // +0x20
    bool bAttackLocationThreatened;                                    // +0x21
    bool bAttackLocationInvalid;                                       // +0x22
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


// The attack wait times: the second one once an attack from cover has already failed.
extern SettingT<GameSettingCollection> fCombatCoverAttackMaxWaitTime;
extern SettingT<GameSettingCollection> fCombatCoverAttackFailedMaxWaitTime;

// src: PC_PDB_2019 CombatBehaviorAttackFromCover  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorAttackFromCover
    : public CombatBehaviorContextAction<CombatBehaviorContextCover>,
      public CombatBehaviorEventSink<CombatBehaviorAttackFromCover, CombatSuppressiveFireRequest>,
      public CombatBehaviorEventSink<CombatBehaviorAttackFromCover, const CombatActorHitEvent>
{
public:
    void Enter();

    AITimer WaitTimer;                       // +0x04
    AITimer AttackTimer;                     // +0x0c
    NiPointer<CombatPath> spPath;            // +0x18
};

// src: PC_PDB_2019 0x1411c0b20
void CombatBehaviorAttackFromCover::Enter()
{
    CombatBehaviorController* const pController =
        CombatBehaviorThread::GetCurrentThread()->pController;
    CombatActorPtr spattacker;
    CombatController* const pCombatController = pController->pCombatController;
    const ActorHandle hContext = pCombatController->hAttacker;
    CombatActorRef kRef;
    kRef.pActor = pCombatController->spCachedAttacker.m_pObject;
    kRef.hActor = kRef.pActor ? BSUntypedPointerHandle_21_5_hNull : hContext;
    Actor* pAttacker = kRef.pActor;
    if (kRef.hActor.iBits)
    {
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(kRef.hActor, spattacker.spActor);
        pAttacker = spattacker.spActor.m_pObject;
    }
    spattacker.pActor = pAttacker;

    CombatBehaviorContextCover& rContext =
        (reinterpret_cast<uintptr_t>(this) & 1) != 0 ? GetContext() : GetContext();

    // Stances 2 to 5 are the sit and sleep states: no path is started from one of those.
    const unsigned int uiStance = pAttacker->nStance - 2;
    if (uiStance > 3)
    {
        if (rContext.spCoverLocation->CoverLocation.x !=
                rContext.spCoverLocation->AttackLocation.x ||
            rContext.spCoverLocation->CoverLocation.y !=
                rContext.spCoverLocation->AttackLocation.y ||
            rContext.spCoverLocation->CoverLocation.z !=
                rContext.spCoverLocation->AttackLocation.z)
        {
            spPath = CombatPathUtilities::CreatePath(
                pAttacker, rContext.spCoverLocation->AttackLocation, -1.0f, 2);
            spPath->Start();
        }
    }

    WaitTimer.Reset(rContext.ucAttackFromCoverFailedCount > 0
                        ? fCombatCoverAttackFailedMaxWaitTime.uValue.f
                        : fCombatCoverAttackMaxWaitTime.uValue.f);

    if (!GetContext().StartAttackFromCover())
        CombatBehaviorAccessors::Fail();
}
}   // namespace ns_CombatBehaviorAttackFromCover_Enter
