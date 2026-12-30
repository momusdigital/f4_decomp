// src/f4staging/f4blk_1411b0000_f_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x1411bf540
namespace f4m_1411bf540 {
// src: PC_PDB_2019 0x1411bf540
// CombatBehaviorCoverPairedRush::Update
// Unit: Game/AI/Combat/CombatBehaviorUseCover.cpp (CombatBehaviorUseCover.obj)
//
// One step of the paired rush out of cover: run the path, and react to the state it reports.  A
// failed path, or a target that changed, fails the behaviour thread; a path that found no cover
// stamps the cover search delay on both partners' blackboards under the partner lock and aborts
// the thread.  The path is restarted whenever the previous state was the searching one and the
// current one is none of the running states, and on the check timer the rush is stopped once the
// attacker has come inside its optimal range of the target's last suspected location.

// gamebryo/corelibs/nimain/nirefobject.h
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    unsigned int m_uiRefCount;
};

// The reference counted object behind a pointer handle: the low bits of the count are the count,
// the rest belongs to the handle manager.
class BSHandleRefObject : public NiRefObject
{
public:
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
    NiPointer() { }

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

// src: PC_PDB_2019 NiPoint3  (gamebryo/corelibs/nimain/nipoint3.h)
class NiPoint3
{
public:
    NiPoint3() { }
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) { }
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
// AITimer::fTimer, the AI clock the timers are stamped from, is a static member of AITimer; its
// address is not in the shared symbol map, so it keeps its placeholder name.
extern float DAT_145ac7a08;

class AITimer
{
public:
    void Reset(float afTargetTime)
    {
        fStartTime = DAT_145ac7a08;
        fTargetTime = afTargetTime;
    }

    bool CheckExpired() const
    {
        return DAT_145ac7a08 - fStartTime >= fTargetTime;
    }

    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 AITimeStamp  (game/ai/aitimer.h)
class AITimeStamp
{
public:
    float fTimeStamp;
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t unk008;
    uint64_t unk010;
};

class IMovementState
{
public:
    virtual ~IMovementState();
};

// src: PC_PDB_2019 ActorState  (game/ai/actorstate.h)
class ActorState : public IMovementState
{
public:
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;

    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
};

class CombatController;

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    CombatController* pCombatController;    // +0x328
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

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer under the placeholder
// name the pack resolves by address: the resolve only reads the handle it is given and writes
// the smart pointer it is handed, and it publishes neither to global state.
__declspec(noalias) bool FUN_140023870(const ActorHandle& arHandle, NiPointer<Actor>& arspOut);

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle DAT_1438cce04;
// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer, the overload that takes
// the handle by non-const reference, under the placeholder name the pack resolves by address.
__declspec(noalias) bool FUN_140023740(ActorHandle& arHandle, NiPointer<Actor>& arspOut);

// src: PC_PDB_2019 CombatHandlePtr<Actor>  (game/ai/combat/combatdefs.h)
// An object held for the length of one step: the smart pointer that keeps the resolved object
// alive, and the pointer to use.
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr() { }

    __forceinline void Set(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
    {
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject = arHandle;
        spObject.m_pObject = 0;
        FUN_140023740(hObject, spObject);
        pObject = spObject.m_pObject;
    }

    __forceinline void Reset()
    {
        pObject = 0;
        spObject = 0;
    }

    NiPointer<T> spObject;      // +0x00
    T* pObject;                 // +0x08

private:
    CombatHandlePtr(const CombatHandlePtr&);
    CombatHandlePtr& operator=(const CombatHandlePtr&);
};

class BSSpinLock;

// src: PC_PDB_2019 CombatAutoSwapSpinlocks  (game/ai/combat/combatevent.h)
struct CombatAutoSwapSpinlocks
{
    BSSpinLock* pSpinLock1;     // +0x00
    BSSpinLock* pSpinLock2;     // +0x08
};

// src: PC_PDB_2019 AcquirePartnerLock  (game/ai/combat/combatsharedpath.inl)
// Both partners' combat locks, taken in a fixed order; the destructor releases whatever it holds.
class AcquirePartnerLock : public CombatAutoSwapSpinlocks
{
public:
    __forceinline AcquirePartnerLock(
        const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& arActor,
        const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& arPartner)
    {
        pSpinLock1 = 0;
        pSpinLock2 = 0;
        spActor.Set(arActor);
        spPartner.Set(arPartner);
    }

    __declspec(noalias) ~AcquirePartnerLock();                  // 0x1408631e0
    __declspec(noalias) bool Lock();                            // 0x140878bf0

    // Both actors resolved and still in combat, or nothing held at all.
    __forceinline bool Setup(const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& arActor,
                             const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& arPartner)
    {
        spActor.Set(arActor);
        spPartner.Set(arPartner);

        if (!spActor.pObject || !spPartner.pObject ||
            !spActor.pObject->pCombatController || !spPartner.pObject->pCombatController)
        {
            spPartner.Reset();
            spActor.Reset();
            return false;
        }

        return true;
    }

    CombatHandlePtr<Actor> spActor;         // +0x10
    CombatHandlePtr<Actor> spPartner;       // +0x20

private:
    AcquirePartnerLock(const AcquirePartnerLock&);
    AcquirePartnerLock& operator=(const AcquirePartnerLock&);
};

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) { }

    T Flags;
};

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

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


class CombatPathController;

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public CombatObject
{
public:
    virtual void Start();                                                   // 0x1411d91a0
    virtual void Unk_008();
    virtual bool GetRushDestination(BSPathingLocation& arDestination) const;

    void Stop();                                                            // 0x1411d9300

    __forceinline bool QDestinationUnreachable() const
    {
        return ((static_cast<unsigned int>(Flags.Flags) >> 1) & 1) != 0;
    }

    ActorHandle hActor;                              // +0x10
    unsigned int eState;                             // +0x14
    unsigned int eLastState;                         // +0x18
    unsigned int eSpeed;                             // +0x1c
    AITimer RetryTimer;                              // +0x20
    AITimer WaitTimer;                               // +0x28
    NiPointer<CombatPathController> spPathController; // +0x30
    CombatFlagsT<int> Flags;                         // +0x38
};

// src: PC_PDB_2019 CombatSharedObject  (game/ai/combat/combattacticalutilities.h)
class CombatSharedObject : public NiRefObject
{
};

// src: PC_PDB_2019 CombatSuppressiveFireBehavior  (game/ai/combat/combattacticalutilities.h)
class CombatSuppressiveFireBehavior : public CombatSharedObject
{
public:
    bool CheckReady() const;                         // 0x1409b4fc0

    NiPoint3 ThreatLocation;                         // +0x10
    ActorHandle hSuppressor;                         // +0x1c
    ActorHandle hRequester;                          // +0x20
    AITimer WaitTimer;                               // +0x24
    unsigned int eType;                              // +0x2c
    CombatFlagsT<int> Flags;                         // +0x30
};

// src: PC_PDB_2019 CombatState  (game/ai/combat/combatstate.h)
class CombatState
{
public:
    bool GetTargetLastSuspectedLocation(NiPoint3& arLocation) const;   // 0x14108d640
};

// src: PC_PDB_2019 CombatBlackboardKey<T>  (game/ai/combat/combatblackboard.h)
class CombatBlackboardMemberBase;

template <class T>
class CombatBlackboardKey
{
public:
    const CombatBlackboardMemberBase* pMember;
};

// src: PC_PDB_2019 CombatBlackboard  (game/ai/combat/combatblackboard.h)
class CombatBlackboard
{
public:
    template <class T>
    __declspec(noalias) void Set(const CombatBlackboardKey<T>& arKey,
                                const T& arValue);                     // 0x1409bb070
};

// The blackboard key the cover search delay is stamped under; the shared symbol map has no name
// for it, so it keeps its placeholder name.
extern const CombatBlackboardKey<AITimer> DAT_145ada218;

class CombatInventory;
class CombatBehaviorController;
class TESCombatStyle;

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    uint64_t EventSource[8];                         // +0x000
    uint64_t pCombatGroup;                           // +0x040
    CombatState* pCombatState;                       // +0x048
    CombatInventory* pCombatInventory;               // +0x050
    CombatBlackboard* pCombatBlackboard;             // +0x058
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int eCurrentStance;                     // +0x074
    unsigned int eDesiredStance;                     // +0x078
    unsigned int unk07c;
    TESCombatStyle* pCurrentCombatStyle;             // +0x080
    AITimer UpdateTimer;                             // +0x088
    float fLowMovementDelta;                         // +0x090
    unsigned int unk094;
    uint64_t AimControllerArray[3];                  // +0x098
    uint64_t pActiveAimController;                   // +0x0b0
    uint64_t pCurrentAimController;                  // +0x0b8
    uint64_t ViewControllerArray[3];                 // +0x0c0
    uint64_t pActiveViewController;                  // +0x0d8
    uint64_t CombatAreaArray[3];                     // +0x0e0
    uint64_t pActiveCombatArea;                      // +0x0f8
    uint64_t TargetSelectorArray[3];                 // +0x100
    uint64_t spDefaultTargetSelector;                // +0x118
    uint64_t pActiveTargetSelector;                  // +0x120
    uint64_t CombatObjectArray[3];                   // +0x128
    uint64_t BehaviorTreeMap[6];                     // +0x140
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;               // +0x178
    NiPointer<Actor> spCachedTarget;                 // +0x180
    bool bFirstUpdate;                               // +0x188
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
    unsigned int uiSize;
};

class CombatBehaviorTreeNode;

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };

    static CombatBehaviorThread* GetCurrentThread();

    void SetFailed(bool abFailed);      // 0x1410c7fd0
    void Ascend();                      // 0x1410c7be0
    void Abort();                       // 0x1410c7e40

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

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

inline CombatBehaviorThread* CombatBehaviorThread::GetCurrentThread()
{
    return DAT_146a8c8f0;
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

// An actor held for the length of one step: the smart pointer that keeps a resolved actor alive,
// and the pointer to use (the resolved one, or the controller's cached one).
struct CombatActorPtr
{
    NiPointer<Actor> spActor;
    Actor* pActor;
};

class CombatBehaviorAccessors
{
public:
    static CombatController* GetCombatController()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
    }
    static CombatState* GetCombatState() { return GetCombatController()->pCombatState; }

    static void CopyHandle(ActorHandle* apOut, const ActorHandle& arHandle)
    {
        apOut->iBits = arHandle.iBits;
    }

    // src: PC_PDB_2019 0x1410ecfd0
    static ActorHandle GetAttackerHandle()
    {
        ActorHandle hAttacker;
        CopyHandle(&hAttacker, GetCombatController()->hAttacker);
        return hAttacker;
    }
    static Actor* GetCachedAttacker()
    {
        return GetCombatController()->spCachedAttacker.m_pObject;
    }

    // The attacker for the length of one expression: the controller's cached pointer when it has
    // one, otherwise resolved from its handle, which the resolve's own reference is released at
    // once because the controller keeps the actor alive for the step either way.
    __forceinline static Actor* GetAttacker()
    {
        CombatActorPtr kAttacker;
        Actor* pHeldAttacker;
        Actor* pAttacker;
        const ActorHandle hController = GetAttackerHandle();
        CombatActorRef kRef;
        kRef.pActor = GetCachedAttacker();
        kRef.hActor = kRef.pActor ? DAT_1438cce04 : hController;
        kAttacker.spActor.m_pObject = 0;
        pHeldAttacker = 0;
        pAttacker = kRef.pActor;
        if (kRef.hActor.iBits)
        {
            FUN_140023870(kRef.hActor, kAttacker.spActor);
            pHeldAttacker = kAttacker.spActor.m_pObject;
            pAttacker = pHeldAttacker;
            kAttacker.pActor = pAttacker;
        }
        else
        {
            kAttacker.pActor = pAttacker;
        }

        if (pHeldAttacker)
            pHeldAttacker->DecRefCount();

        return kAttacker.pActor;
    }
};

// bsmath/nimath.h
template <class T>
__forceinline T Square(T aValue)
{
    return aValue * aValue;
}

class CombatUtilities
{
public:
    // src: PC_PDB_2019 0x1410b6b10
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const NiPoint3& arLocation);
};

class CombatAIFormulas
{
public:
    // src: PC_PDB_2019 0x141241830
    static float CalcOptimalMaxRange(Actor& arActor, const NiPoint3& arLocation);
};

// src: PC_PDB_2019 CombatBehaviorContextFindAttackLocation
// (game/ai/combat/combatbehaviorfindattacklocation.h)
class CombatBehaviorContextFindAttackLocation
{
public:
    static bool CheckTargetVisible();                 // 0x1411079c0
};

class CombatCoverLocation;

// src: PC_PDB_2019 CombatBehaviorContextCover  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorContextCover
{
public:
    // src: PC_PDB_2019 0x1411bc0d0
    bool RequestSuppressiveFire(const NiPoint3& arDestination,
                                NiPointer<CombatSuppressiveFireBehavior>& arspBehavior) const;

    NiPointer<CombatCoverLocation> spCoverLocation;                     // +0x00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior; // +0x08
    AITimer UpdateTimer;                                                // +0x10
    AITimeStamp fEnteredCoverTimeStamp;                                 // +0x18
    AITimeStamp fAttackedFromCoverTimeStamp;                            // +0x1c
    unsigned char ucAttackFromCoverFailedCount;                         // +0x20
    bool bAttackLocationThreatened;                                     // +0x21
    bool bAttackLocationInvalid;                                        // +0x22
};

// game/ai/combat/combatbehavior.h
class CombatBehavior : public CombatBehaviorAccessors
{
protected:
    bool CheckTargetChanged();              // 0x1410bf000
};

// game/ai/combat/combatbehaviorcontext.h
class CombatBehaviorAction : public CombatBehavior
{
};

template <class TContext, class TParent>
class CombatBehaviorContextChild : public TParent
{
public:
    TContext* GetContext() const;       // 0x1411d2130
};

template <class TContext>
class CombatBehaviorContextAction
    : public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};
// The partner the shared path was built for.
namespace CombatSharedPath
{
    ActorHandle GetPartner(const CombatPath& arPath);        // 0x1409b4350
}

// How long the paired rush waits between path checks, how long it waits for the first one, and
// how long it waits before searching for cover again once the path found none.
extern SettingT<GameSettingCollection> fCombatCoverPairedRushUpdateTime;
extern SettingT<GameSettingCollection> fCombatCoverPairedRushInitialUpdateTime;
extern SettingT<GameSettingCollection> fCombatCoverPairedRushCoverSearchDelayTime;

// The states the rush path reports while it is still running.
__forceinline bool CheckStateNotRunning(unsigned int eState)
{
    return eState != 1 && eState != 3 && eState != 7 && eState != 9;
}

// src: PC_PDB_2019 CombatBehaviorCoverPairedRush  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorCoverPairedRush : public CombatBehaviorContextAction<CombatBehaviorContextCover>
{
public:
    void Update();

protected:
    void StartPath();                                        // 0x1411bfa50

public:
    NiPointer<CombatPath> spPath;                            // +0x00
    AITimer CheckPathTimer;                                  // +0x08
};

// src: PC_PDB_2019 0x1411bf540
void CombatBehaviorCoverPairedRush::Update()
{
    spPath->Update();

    if (spPath->eState == 6 || CheckTargetChanged())
    {
        CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
        pThread->SetFailed(true);
        pThread->Ascend();
    }
    else
    {
    const CombatPath* const pPath = spPath.m_pObject;

    if (spPath->eState == 5)
    {
        {
            AITimer kCoverSearchDelay;
            kCoverSearchDelay.Reset(fCombatCoverPairedRushCoverSearchDelayTime.uValue.f);
            GetCombatController()->pCombatBlackboard->Set(DAT_145ada218, kCoverSearchDelay);
        }
        CombatBehaviorThread::GetCurrentThread()->Abort();

        AcquirePartnerLock partnerLock(GetAttackerHandle(),
                                       CombatSharedPath::GetPartner(*spPath.m_pObject));

        if (partnerLock.spActor.pObject && partnerLock.spPartner.pObject &&
            partnerLock.spActor.pObject->pCombatController &&
            partnerLock.spPartner.pObject->pCombatController)
        {
            partnerLock.Lock();

            if (partnerLock.spActor.pObject && partnerLock.spPartner.pObject)
            {
                CombatController* const pPartnerController =
                    partnerLock.spPartner.pObject->pCombatController;
                AITimer kPartnerCoverSearchDelay;
                kPartnerCoverSearchDelay.Reset(
                    fCombatCoverPairedRushCoverSearchDelayTime.uValue.f);
                pPartnerController->pCombatBlackboard->Set(
                    DAT_145ada218, kPartnerCoverSearchDelay);
            }
        }
        else
        {
            if ((reinterpret_cast<uintptr_t>(this) & 1) != 0)
                partnerLock.spPartner.Reset();
            else
                partnerLock.spPartner.Reset();

            partnerLock.spActor.Reset();
        }
    }
    else if (pPath->eLastState == 7 && CheckStateNotRunning(pPath->eState))
    {
        CheckPathTimer.Reset(fCombatCoverPairedRushInitialUpdateTime.uValue.f);
        StartPath();
    }
    else if (-3.402823466e+38F < CheckPathTimer.fTargetTime && CheckPathTimer.CheckExpired())
    {
        NiPoint3 targetLocation;
        if (GetCombatState()->GetTargetLastSuspectedLocation(targetLocation))
        {
            Actor* const pRangeAttacker = GetAttacker();

            const float fDistanceSquared =
                CombatUtilities::CalculateDistanceSquared(GetAttacker(), targetLocation);

            if (fDistanceSquared <
                    Square(CombatAIFormulas::CalcOptimalMaxRange(*pRangeAttacker,
                                                                 targetLocation)) &&
                CombatBehaviorContextFindAttackLocation::CheckTargetVisible())
            {
                spPath->Stop();
            }
        }

        CheckPathTimer.Reset(fCombatCoverPairedRushUpdateTime.uValue.f);
    }
    }
}
}   // namespace f4m_1411bf540
