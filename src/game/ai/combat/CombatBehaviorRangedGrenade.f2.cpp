// Functions of game/ai/combat/CombatBehaviorRangedGrenade in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "shared/CombatBehaviorAction.h"
#include "shared/CombatBehaviorContext.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "shared/BGSEquipIndex.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "shared/CombatBlackboardKey.h"
#include "shared/CombatInventory.h"
#include "shared/CombatBehaviorStack.h"
#include "shared/TESObjectWEAP.h"
#include "shared/BGSObjectInstanceT.h"
#include "shared/CombatBehaviorEventSink.h"
#include "Actor.h"
#include "types/CombatUnreachableTarget.h"
#include "types/CombatBehaviorTreeNode.h"
#include "types/CombatSuppressiveFireRequest.h"

// @f4 0x140887fb0  game/ai/combat/CombatBehaviorRangedGrenade.cpp:318
namespace ns_CombatBehaviorGrenadeFlushTarget_Enter {
// src: PC_PDB_2019 0x140887fb0
// CombatBehaviorGrenadeFlushTarget::Enter
// Unit: Game/AI/Combat/CombatBehaviorRangedGrenade.cpp (CombatBehaviorRangedGrenade.obj)
//
// Entering the behaviour that throws a grenade to flush a target out of cover.  It is worth a
// grenade only while the target is obstructed, the last throw is old enough, the target was seen
// recently, that sighting is newer than the last throw, and the group's blackboard says the last
// group grenade is old enough.  Then the attacker throws, if it can throw at all and its aim
// controller agrees about the range and the explosion radius.  A behaviour that does not get its
// throw started fails and the thread ascends.


// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() { }

    T* m_pObject;
};




// The current AI time, published once per AI update.
extern const float AITimer_fTimer;

// src: PC_PDB_2019 AITimeStamp  (game/ai/aitimer.h)
// A moment in game time, compared against the current time the AI update publishes.
class AITimeStamp
{
public:
    AITimeStamp() { }
    AITimeStamp(float afTimeStamp) : fTimeStamp(afTimeStamp) { }

    // src: PC_PDB_2019 0x14002a890
    float ElapsedTime() const { return AITimer_fTimer - fTimeStamp; }

    float fTimeStamp;
};

inline bool operator>(AITimeStamp aLeft, AITimeStamp aRight)
{
    return aLeft.fTimeStamp > aRight.fTimeStamp;
}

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

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

class CombatController;

// src: PC_PDB_2019 CombatState  (game/ai/combat/combatstate.h)
class CombatState
{
public:
    AITimeStamp GetTargetLastSeenTime() const { return fTargetLastSeenTimeStamp; }

    uint64_t UnreachableTargetArray[3];             // +0x000
    CombatController* pCombatController;            // +0x018
    bool bTargetDetected;                           // +0x020
    bool bTargetLost;                               // +0x021
    bool bTargetKnown;                              // +0x022
    bool bTargetSuspected;                          // +0x023
    bool bTargetInvestigated;                       // +0x024
    bool bTargetConfirmed;                          // +0x025
    bool bTargetLOS;                                // +0x026
    bool bTarget360LOS;                             // +0x027
    bool bTargetObstructed;                         // +0x028
    uint32_t eTargetLOSLocation;                    // +0x02c
    float TargetLastSeenLocation[3];                // +0x030
    float TargetLastVisibleLocation[3];             // +0x03c
    AITimeStamp fTargetLastSeenTimeStamp;           // +0x048
    AITimeStamp fTargetLastDetectedTimeStamp;       // +0x04c
};


// src: PC_PDB_2019 CombatBlackboard  (game/ai/combat/combatblackboard.h)
class CombatBlackboard
{
public:
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& arKey) const;

    uint64_t Map[6];                                // +0x000
    uint64_t Stack[2];                              // +0x030
    uint64_t Lock;                                  // +0x040
    unsigned int uiFlags;                           // +0x048
};

// The key the grenade behaviours share for the time the group last threw one.
extern const CombatBlackboardKey<AITimeStamp> LastGrenadeThrowTimeStampKey;

// src: PC_PDB_2019 CombatGroup  (game/ai/combat/combatgroup.h)
class CombatGroup
{
public:
    uint64_t unk000[15];                            // +0x000
    CombatBlackboard* pCombatBlackboard;            // +0x078
};

class CombatBehaviorController;

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    uint64_t EventSource[8];                        // +0x000
    CombatGroup* pCombatGroup;                      // +0x040
    CombatState* pCombatState;                      // +0x048
    CombatInventory* pCombatInventory;              // +0x050
    CombatBlackboard* pCombatBlackboard;            // +0x058
    CombatBehaviorController* pBehaviorController;  // +0x060
    ActorHandle hAttacker;                          // +0x068
    ActorHandle hTarget;                            // +0x06c
    ActorHandle hLastTarget;                        // +0x070
    uint32_t eCurrentStance;                        // +0x074
    uint64_t unk078[31];                            // +0x078
    unsigned int uiCacheCount;                      // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;              // +0x178
    NiPointer<Actor> spCachedTarget;                // +0x180
    bool bFirstUpdate;                              // +0x188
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


// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : iFlags(aFlags) { }

    T iFlags;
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

class CombatBehaviorAccessors
{
public:
    static CombatController* GetCombatController()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
    }
    static CombatState* GetCombatState() { return GetCombatController()->pCombatState; }
    static CombatBlackboard* GetCombatBlackboard()
    {
        return GetCombatController()->pCombatGroup->pCombatBlackboard;
    }
    static ActorHandle GetAttackerHandle() { return GetCombatController()->hAttacker; }
    static Actor* GetCachedAttacker()
    {
        return GetCombatController()->spCachedAttacker.m_pObject;
    }

    // src: PC_PDB_2019 0x140870280
    static void Fail()
    {
        CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
        pThread->SetFailed(true);
        pThread->Ascend();
    }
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
    Actor* pActor;
};

// src: PC_PDB_2019 CombatProjectileAimController  (game/ai/combat/combataimcontroller.h)
class CombatProjectileAimController : public NiRefObject
{
public:
    virtual void GetObjectType();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void Fn05();
    virtual void Fn06();
    virtual void Fn07();
    virtual void Fn08();
    virtual void Fn09();
    virtual bool CheckExplosionRadius(float afRadius);

    bool CheckRange();
};





// src: PC_PDB_2019 CombatBehaviorContextGrenade  (game/ai/combat/combatbehaviorrangedgrenade.h)
class CombatBehaviorContextGrenade :
    public CombatBehaviorContext<CombatBehaviorContextGrenade>,
    public CombatBehaviorEventSink<CombatBehaviorContextGrenade, CombatSuppressiveFireRequest>
{
public:
    bool StartThrow();

    AITimeStamp GetLastThrowTime() const { return fLastThrowTimeStamp; }

    NiPointer<CombatProjectileAimController> spAimController;           // +0x08
    BGSObjectInstanceT<TESObjectWEAP> Weapon;                           // +0x10
    BGSEquipIndex EquipIndex;                                           // +0x20
    float fExplosionRadius;                                             // +0x24
    AITimeStamp fLastThrowTimeStamp;                                    // +0x28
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

// src: PC_PDB_2019 CombatBehaviorGrenadeThrow  (game/ai/combat/combatbehaviorrangedgrenade.h)
class CombatBehaviorGrenadeThrow : public CombatBehaviorContextAction<CombatBehaviorContextGrenade>
{
};

// src: PC_PDB_2019 CombatBehaviorGrenadeFlushTarget
// (game/ai/combat/combatbehaviorrangedgrenade.h)
class CombatBehaviorGrenadeFlushTarget : public CombatBehaviorGrenadeThrow
{
public:
    void Enter();
};

// How long the behaviour waits between flushing throws, how fresh the sighting must be, how old
// the group's last grenade must be, and the radius the aim controller checks.
extern const float fCombatRangedGrenadeFlushTargetDelay_uValue_str;
extern const float fCombatRangedGrenadeFlushTargetLastSeenTime_uValue_str;
extern const float fCombatRangedGrenadeFlushTargetGroupDelay_uValue_str;
extern const float fCombatRangedGrenadeProjectileFiringArc_uValue_str;

// src: PC_PDB_2019 0x140887fb0
void CombatBehaviorGrenadeFlushTarget::Enter()
{
    bool bThrowing = false;
    CombatBehaviorContextGrenade& rContext = GetContext();
    const CombatState* const pCombatState = CombatBehaviorAccessors::GetCombatState();

    if (pCombatState->bTargetObstructed
        && rContext.GetLastThrowTime().ElapsedTime() > fCombatRangedGrenadeFlushTargetDelay_uValue_str
        && pCombatState->GetTargetLastSeenTime().ElapsedTime() < fCombatRangedGrenadeFlushTargetLastSeenTime_uValue_str
        && pCombatState->GetTargetLastSeenTime() > rContext.GetLastThrowTime())
    {
        const float fGroupThrowDelay = fCombatRangedGrenadeFlushTargetGroupDelay_uValue_str;
        if (CombatBehaviorAccessors::GetCombatBlackboard()
                ->GetValue<AITimeStamp>(LastGrenadeThrowTimeStampKey).ElapsedTime() >= fGroupThrowDelay)
        {
            CombatActorPtr spattacker;
            Actor* pHeldAttacker;
            Actor* pattacker;
            {
                const ActorHandle hController = CombatBehaviorAccessors::GetAttackerHandle();
                CombatActorRef kAttacker;
                kAttacker.pActor = CombatBehaviorAccessors::GetCachedAttacker();
                kAttacker.hActor = kAttacker.pActor ? BSUntypedPointerHandle_21_5_hNull : hController;
                pHeldAttacker = 0;
                spattacker.spActor.m_pObject = 0;
                pattacker = kAttacker.pActor;
                if (kAttacker.hActor.iBits)
                {
                    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
                        kAttacker.hActor, spattacker.spActor);
                    pHeldAttacker = spattacker.spActor.m_pObject;
                    pattacker = pHeldAttacker;
                    spattacker.pActor = pattacker;
                }
                else
                {
                    spattacker.pActor = pattacker;
                }
            }

            if (pattacker->CanThrow(rContext.EquipIndex)
                && (!rContext.spAimController.m_pObject
                    || rContext.spAimController.m_pObject->CheckRange())
                && (!rContext.spAimController.m_pObject
                    || rContext.spAimController.m_pObject->CheckExplosionRadius(fCombatRangedGrenadeProjectileFiringArc_uValue_str)))
                bThrowing = rContext.StartThrow();

            if (pHeldAttacker)
                pHeldAttacker->DecRefCount();
        }
    }

    if (!bThrowing)
        CombatBehaviorAccessors::Fail();
}
}   // namespace ns_CombatBehaviorGrenadeFlushTarget_Enter

// @f4 0x140888e40  game/ai/combat/CombatBehaviorRangedGrenade.cpp:367
struct Vec3 { float x; float y; float z; };
struct ValueHolder { float value; };
struct RadiusObj {
    void* unk00; int unk08; int unk0c; int unk10; int unk14; int unk18; int unk1c; int unk20; float radius;
};
struct Target { ValueHolder* p00; Vec3* p08; RadiusObj** p10; void* p18; };
void CombatUtilities_CalculateAnticipatedLocation(void* obj, float value, Vec3* out);
void BSTArray_Add_NiPointer_NiPoint3(void* array, void* ctx, Vec3* out);
int CombatBehaviorRangedGrenade_lambda_e926cdb3_operator_call(Target* self, void* ctx)
{
    Vec3 pos;
    CombatUtilities_CalculateAnticipatedLocation(ctx, self->p00->value, &pos);
    RadiusObj** holder = self->p10; float px=pos.x, py=pos.y, pz=pos.z;
    RadiusObj* ro = *holder; float r = ro->radius; Vec3* center = self->p08;
    float dx=center->x-px, dy=center->y-py, dz=center->z-pz; float r2=r*r, d2=dx*dx+dy*dy+dz*dz;
    if (d2 < r2) { Vec3 hit; hit.x=px; hit.y=py; hit.z=pz; BSTArray_Add_NiPointer_NiPoint3(self->p18, ctx, &hit); }

    return 1;
}

// @f4 0x14088d800  game/ai/combat/CombatBlackboard.inl:470
// src: reasoned name (std::max on floats, written out; the first parameter is unused). Keeps the larger of the two
// values in the first.
void CombatBlackboardMember_MergeObjects_CombatBlackboardMemberBase_AITimeStamp(void* owner, float* value, const float* other)
{
    const float* larger = (*value < *other) ? other : value;
    *value = *larger;
}
