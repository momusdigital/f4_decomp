// Functions of game/ai/combat/CombatBehaviorUseCover in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MagicTarget.h"
#include "AITimer.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include <intrin.h>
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
#include "types/CombatState.h"
#include "types/CombatBehaviorTreeNode.h"

// @f4 0x1411bc0d0  game/ai/combat/CombatBehaviorUseCover.cpp:785
namespace ns_CombatBehaviorContextCover_RequestSuppressiveFire {
// src: PC_PDB_2019 0x1411bc0d0
// CombatBehaviorContextCover::RequestSuppressiveFire
// Unit: Game/AI/Combat/CombatBehaviorUseCover.cpp (CombatBehaviorUseCover.obj)
//
// Ask for a suppressive fire behaviour on a destination: take the combat attacker (the controller's
// cached pointer when it has one, otherwise resolved from its actor handle into a smart pointer held
// for the length of the call), and when the attacker may request suppressive fire at all and the
// destination is further away than the minimum range, build a suppressive fire request for it -
// marked as a first request while no cover attack has been made recently - and hand it to the
// tactical utilities, storing the behaviour it returns.  The attacker's own suppressive fire bit is
// cleared across the request and put back afterwards.  The call reports whether a behaviour is held.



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


// src: PC_PDB_2019 AITimeStamp  (game/ai/aitimer.h)
class AITimeStamp
{
public:
    float GetElapsedTime() const { return AITimer_fTimer - fTimeStamp; }

    float fTimeStamp;
};





// The actor's own flag word at +0x43c: bit 20 is the suppressive fire bit a request must not see.
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    unsigned char unk138[0x304];

    unsigned int unk43c_00 : 20;
    unsigned int bSuppressiveFire : 1;
    unsigned int unk43c_21 : 11;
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
    CombatState* pCombatState;                       // +0x048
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

    static CombatController* GetCombatController()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
    }
    static CombatState* GetCombatState() { return GetCombatController()->pCombatState; }
};

// The engine's dynamic array on the shared bases.  The base and allocator destructors are the
// game's own out-of-line ones, under the placeholder names the pack resolves by address.
void BSTArrayBase_dtor(BSTArrayBase* apBase);                 // BSTArrayBase::~BSTArrayBase
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data)
        {
            this->Deallocate();
            this->size = 0;
        }

        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class CombatSuppressiveFireBehavior : public NiRefObject
{
};

// src: PC_PDB_2019 CombatSuppressiveFireRequest  (game/ai/combat/combatsuppressivefire.h)
// Built out of line by the game; only its members' destruction is this unit's code.
class CombatSuppressiveFireRequest
{
public:
    CombatSuppressiveFireRequest(Actor& arAttacker, const NiPoint3& arTargetLocation,
                                 const NiPoint3& arDestination, CombatFlagsT<int> aFlags);

    BSTArray<ActorHandle> ActorArray;              // +0x00
    Actor* pAttacker;                              // +0x18
    NiPoint3 kTargetLocation;                      // +0x20
    NiPoint3 kDestination;                         // +0x2c
    CombatFlagsT<int> Flags;                       // +0x38
    unsigned int unk3c;
    NiPointer<CombatCoverLocation> spCoverLocation; // +0x40
    float fRadius;                                 // +0x48
    unsigned int Flags_Flags;

private:
    CombatSuppressiveFireRequest(const CombatSuppressiveFireRequest&);
    CombatSuppressiveFireRequest& operator=(const CombatSuppressiveFireRequest&);
};

class CombatTacticalUtilities
{
public:
    static bool CanRequestSuppressiveFire(Actor* apActor);                             // 0x1409b5b90
    static CombatSuppressiveFireBehavior* RequestSuppressiveFireBehavior(
        CombatSuppressiveFireRequest& arRequest);                                      // 0x1409b5c40
};

class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef,
                                          const NiPoint3& arPoint);                    // 0x1410b6b10
};

// The suppressive fire settings: the minimum range a request needs, and the time an attack from
// cover keeps a request from counting as the first one.  Neither address is in the shared symbol
// map, so both keep their placeholder names.
extern float fCombatCoverSuppressiveFireMinTravelDistance_uValue_str;
extern float fCombatCoverAttackedFromCoverRecently_uValue_str;

// src: PC_PDB_2019 CombatBehaviorContextCover  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorContextCover
{
public:
    bool RequestSuppressiveFire(const NiPoint3& arDestination,
                                NiPointer<CombatSuppressiveFireBehavior>& arspBehavior) const;

    NiPointer<CombatCoverLocation> spCoverLocation;                     // +0x00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;  // +0x08
    AITimer UpdateTimer;                                                // +0x10
    AITimeStamp fEnteredCoverTimeStamp;                                 // +0x18
    AITimeStamp fAttackedFromCoverTimeStamp;                            // +0x1c
    unsigned char ucAttackFromCoverFailedCount;                         // +0x20
    bool bAttackLocationThreatened;                                     // +0x21
    bool bAttackLocationInvalid;                                        // +0x22
};

// src: PC_PDB_2019 0x1411bc0d0
bool CombatBehaviorContextCover::RequestSuppressiveFire(
    const NiPoint3& arDestination,
    NiPointer<CombatSuppressiveFireBehavior>& arspBehavior) const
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

    if (CombatTacticalUtilities::CanRequestSuppressiveFire(pAttacker))
    {
        const float fMinRange = fCombatCoverSuppressiveFireMinTravelDistance_uValue_str;

        if (CombatUtilities::CalculateDistanceSquared(pAttacker, arDestination) >
            fMinRange * fMinRange)
        {
            const bool bSuppressiveFire = pAttacker->bSuppressiveFire != 0;
            pAttacker->bSuppressiveFire = 0;

            CombatSuppressiveFireRequest request(
                *pAttacker, CombatBehaviorAccessors::GetCombatState()->GetTargetLocation(), arDestination,
                !spCoverLocation.m_pObject ||
                    fAttackedFromCoverTimeStamp.GetElapsedTime() < fCombatCoverAttackedFromCoverRecently_uValue_str);

            arspBehavior = CombatTacticalUtilities::RequestSuppressiveFireBehavior(request);

            if (bSuppressiveFire)
                pAttacker->bSuppressiveFire = 1;
            else
                pAttacker->bSuppressiveFire = 0;
        }
    }

    return arspBehavior.m_pObject != 0;
}
}   // namespace ns_CombatBehaviorContextCover_RequestSuppressiveFire
