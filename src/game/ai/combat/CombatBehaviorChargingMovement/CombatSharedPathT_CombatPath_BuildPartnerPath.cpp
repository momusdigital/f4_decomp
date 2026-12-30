#include "f4_common.h"
#include "Actor.h"
#include "AITimer.h"
#include "BSHandleRefObject.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPathingLocation.h"
#include "BSPointerHandle.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTSmallArrayHeapAllocator_112.h"
#include "MemoryManager.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include <new>
#include "shared/CombatPathController.h"
#include "shared/MovementMessage.h"
#include "shared/HandleManager.h"
#include "shared/BSPathingSearchParameters.h"
#include "shared/BSPathingActorAttributes.h"
#include "types/BSPathingGoal.h"
#include "types/BSPathingSearchAreaRestrictions.h"
#include "types/BSPathingRestrictions.h"

// A handle to an Actor: the untyped pointer handle the engine stores.
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T> struct CombatFlagsT
{
    T Flags;
};

class BSVirtualPathingNode;
class AcquirePartnerLock;

template <class T> class CombatSharedPathT;

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer

// One slot of the handle table: the handle bits (age, in-use flag) and the object.
struct BSHandleEntry
{
    unsigned int iBits;              // 0x0
    BSHandleRefObject* pObject;      // 0x8
};
// the handle table of the handle manager
extern "C" BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    // @f4-second-body 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspPointer)
    {
        const unsigned int uiBits = ahHandle.iBits;
        if (uiBits != 0)
        {
            const unsigned int uiIndex = uiBits & 0x1FFFFF;
            const unsigned int uiAge = uiBits & 0x3E00000;
            BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspPointer = rEntry.pObject ? static_cast<T*>(rEntry.pObject) : nullptr;
            if (!(rEntry.iBits & 0x4000000) || (rEntry.iBits & 0x3E00000) != uiAge
                || ((static_cast<T*>(aspPointer))->m_uiRefCount >> 11) != uiIndex)
            {
                ahHandle.iBits = 0;
                aspPointer = nullptr;
            }
        }
        else
        {
            aspPointer = nullptr;
        }
        return aspPointer != nullptr;
    }
};
// CombatSharedPathT<CombatPath>::BeginPath
extern "C" void CombatSharedPathT_CombatPath_BeginPath(void* apThis) throw();
// CombatSharedPathT<CombatPath>::ClearCurrentPartner
extern "C" void CombatSharedPathT_CombatPath_ClearCurrentPartner(void* apThis) throw();

// The intrusive smart pointer of the engine, as far as its layout goes.
template <class T0> struct BSTSmartPointerIntrusiveRefCount
{
};
template <class T0> class BSTSmartPointer<T0, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    T0* pPtr;
};

// ---- pathing request (bssystem/bspathingrequest.h)  // src: PDB 1.10.155 ----

struct BSPathingStart
{
    BSPathingLocation Location;
    float Tangent;
};



class BSPathingAvoidNodeArray;



struct BSPathingRequest
{
    unsigned int uiRefCount;
    void* pVTable;
    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
};

class CombatPathingRequest : public BSPathingRequest
{
public:
    ActorHandle hActor;
    CombatFlagsT<int> Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
};

// ---- pathing solution (bssystem/bspathingsolution.h)  // src: PDB 1.10.155 ----

// One node of a built path: a location, the action there and its tangent.
class BSPathingNode : public BSPathingLocation
{
public:
    MovementMessage* pActionAtNode;   // 0x30
    NiPoint3 Tangent;                 // 0x38
};

class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> > VirtualPathingNodes;   // 0x08
    int iFirstLoadedVirtualNodeIndex;                                                       // 0x88
    int iLastLoadedVirtualNodeIndex;                                                        // 0x8c
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;                    // 0x90
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
};

// The element accessors of the path node array.
inline BSPathingNode* QFirst(BSTArray<BSPathingNode, BSTArrayHeapAllocator>& arNodes)
{
    if (arNodes.size)
        return static_cast<BSPathingNode*>(arNodes.data);
    return 0;
}
inline BSPathingNode* QLast(BSTArray<BSPathingNode, BSTArrayHeapAllocator>& arNodes)
{
    if (arNodes.size == 0)
        return 0;
    return static_cast<BSPathingNode*>(arNodes.data) + (arNodes.size - 1);
}

// ---- combat path (game/ai/combat/combatpath.h)  // src: PDB 1.10.155 ----

class CombatPath : public NiRefObject
{
public:
    enum STATE
    {
        STATE_NONE = 0,
        STATE_RUNNING,
        STATE_DONE
    };
    enum SPEED
    {
        SPEED_NONE = 0,
        SPEED_WALK,
        SPEED_RUN
    };

    // the virtual table slots after NiRefObject's two, in the game's order
    virtual unsigned int GetObjectType();
    virtual void SaveGame(void* apBuffer);
    virtual void LoadGame(void* apBuffer);
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void* GetPathDestination(unsigned int aiIndex);
    virtual bool GetPathDestination(BSPathingLocation* apLocation);
    virtual bool GetPathDistance(float* apDistance);
    virtual bool CheckFinalPathSegment();
    virtual bool CalculatePathLocation(float afDistance, NiPoint3* apLocation);
    virtual void SetSpeed(float afSpeed);
    virtual void SetSpeed(SPEED aeSpeed);
    virtual void SetAccelerationDecelerationMult(float afAcceleration, float afDeceleration);
    virtual void* GetPathRequest(unsigned int aiIndex);
    virtual CombatPathingRequest* GetRequest();

    ActorHandle hActor;                                // 0x10
    STATE eState;                                      // 0x14
    STATE eLastState;                                  // 0x18
    SPEED eSpeed;                                      // 0x1c
    AITimer RetryTimer;                                // 0x20
    AITimer WaitTimer;                                 // 0x28
    NiPointer<CombatPathController> spPathController;  // 0x30
    CombatFlagsT<int> Flags;                           // 0x38
};

// ---- combat movement request (game/ai/combat/combatmovementrequest.h)  // src: PDB 1.10.155 ----

class CombatMovementRequest : public NiRefObject
{
public:
    // CombatAimController::PRIORITY
    enum PRIORITY
    {
        VERY_LOW = 0x1
    };

    CombatFlagsT<int> Flags;   // 0x10
};

class CombatMovementRequestFollowActor : public CombatMovementRequest
{
public:
    NiPointer<CombatPath> spPath;   // 0x18
    ActorHandle hActor;            // 0x20
    ActorHandle hTarget;           // 0x24
    float fDistance;               // 0x28

};

// ---- partner lock (game/ai/combat/combatbehavior.h)  // src: PDB 1.10.155 ----

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// The combat controller, as far as this file uses it: the lock that guards its data.
class CombatController
{
public:
    char Unknown00[0x30];
    BSSpinLock DataLock;   // 0x30
};

// An actor pointer with its cached handle reference.
class CombatHandlePtr
{
public:
    CombatHandlePtr(ActorHandle ahHandle) : spObject(0)
    {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(ahHandle, spObject);
        pObject = spObject;
    }

    NiPointer<Actor> spObject;   // 0x0
    Actor* pObject;              // 0x8
};

// Swaps two spin locks for as long as it lives.
class CombatAutoSwapSpinlocks
{
public:
    CombatAutoSwapSpinlocks() : pSpinLock1(0), pSpinLock2(0) {}
    ~CombatAutoSwapSpinlocks()
    {
        if (pSpinLock1 && pSpinLock2)
        {
            pSpinLock2->Unlock();
            pSpinLock1->Lock();
            pSpinLock1 = 0;
            pSpinLock2 = 0;
        }
    }
    BSSpinLock* pSpinLock1;   // 0x0
    BSSpinLock* pSpinLock2;   // 0x8
};

class AcquirePartnerLock : public CombatAutoSwapSpinlocks
{
public:
    AcquirePartnerLock(ActorHandle ahActor, ActorHandle ahTarget)
        : CombatAutoSwapSpinlocks(), spActor(ahActor), spPartner(ahTarget)
    {
    }
    // @f4-second-body 0x140878bf0
    bool Lock() throw()
    {
        BSSpinLock* pPartnerLock = &spPartner.pObject->pCombatController->DataLock;
        BSSpinLock* pActorLock = &spActor.pObject->pCombatController->DataLock;
        if (pActorLock->owningThread == GetCurrentThreadId())
        {
            pSpinLock1 = pActorLock;
            pSpinLock2 = pPartnerLock;
            pSpinLock1->Unlock();
            pSpinLock2->Lock();
        }
        return true;
    }

    CombatHandlePtr spActor;    // 0x10
    CombatHandlePtr spPartner;  // 0x20
};

// The null actor handle.
extern "C" unsigned char BSUntypedPointerHandle_21_5_hNull[];
// fCombatSharedPathPartnerFollowDistance
extern "C" float fCombatSharedPathPartnerFollowDistance_uValue_str;
// fCombatSharedPathPartnerSearchDistanceMult
extern "C" float fCombatSharedPathPartnerSearchDistanceMult_uValue_str;

// ---- the shared combat path (game/ai/combat/combatsharedpath.h)  // src: PDB 1.10.155 ----

template <class T> class CombatSharedPathT : public CombatPath
{
public:
    BSTSmartPointer<BSPathingSolution, ::BSTSmartPointerIntrusiveRefCount> spPath;   // 0x40
    NiPointer<CombatPath> spMeetPartnerPath;                                          // 0x48
    NiPointer<CombatPath> spPartnerPath;                                              // 0x50
    NiPointer<CombatPath> spPartnerFollowPath;                                        // 0x58
    NiPointer<CombatMovementRequest> spMovementRequest;                               // 0x60
    BSTArray<ActorHandle, BSTArrayHeapAllocator> PartnerArray;                        // 0x68
    CombatPath::STATE eInternalState;                                                 // 0x80
    CombatFlagsT<int> InternalFlags;                                                  // 0x84
    AITimer UpdateTimer;                                                              // 0x88
    float fPathLength;                                                                // 0x90
    float fFollowPathLength;                                                          // 0x94

protected:
    ActorHandle GetActorHandle() const { return hActor; }
    ActorHandle partner() const
    {
        return PartnerArray.size ? *reinterpret_cast<const ActorHandle*>(PartnerArray.data)
                                 : *reinterpret_cast<const ActorHandle*>(BSUntypedPointerHandle_21_5_hNull);
    }
    void BuildPartnerPath() throw();
    void ClearCurrentPartner() { CombatSharedPathT_CombatPath_ClearCurrentPartner(this); }
    void BeginPath() { CombatSharedPathT_CombatPath_BeginPath(this); }
};

// ---- external symbols ----

namespace CombatSharedPath
{
    // src: PC_PDB_2019 0x1409b40f0
    CombatPath* CreatePartnerPath(const Actor& arActor, Actor& arPartner, const CombatPathingRequest& arRequest,
                                  const BSPathingLocation& arStart, const BSPathingLocation& arDestination,
                                  float afSearchDistance) throw();
}
// CombatMovementRequestFollowActor::CombatMovementRequestFollowActor (the game passes each handle as a copy)
extern "C" CombatMovementRequestFollowActor* CombatMovementRequestFollowActor_ctor_CombatPath(CombatMovementRequestFollowActor* apThis,
                                                           const ActorHandle& ahActor, const ActorHandle& ahTarget,
                                                           float afDistance, CombatPath* apPath,
                                                           CombatMovementRequest::PRIORITY aePriority) throw();

template <>
__forceinline NiPointer<CombatPath>& NiPointer<CombatPath>::operator=(CombatPath* apNew)
{
    CombatPath* pOld = m_pObject;
    if (pOld != apNew)
    {
        m_pObject = Acquire(apNew);
        Release(pOld);
    }
    return *this;
}

// src: PC_PDB_2019 0x14086b570
template <> void CombatSharedPathT<CombatPath>::BuildPartnerPath() throw()
{
    if (!spPartnerPath)
    {
        float fRadius = spPartnerFollowPath->GetRequest()->ActorAttributes.fRadius;
        if (fRadius > GetRequest()->ActorAttributes.fRadius)
        {
            ActorHandle ahActor;
            ActorHandle ahPartner;
            ahPartner = partner();
            ahActor = hActor;
            ActorHandle* pActor = &ahActor;
            ActorHandle* pPartner = &ahPartner;
            AcquirePartnerLock partnerLock(*pActor, *pPartner);
            if (partnerLock.spActor.pObject != nullptr && partnerLock.spPartner.spObject != nullptr
                && partnerLock.spActor.pObject->pCombatController != nullptr
                && partnerLock.spPartner.spObject->pCombatController != nullptr)
            {
                partnerLock.Lock();
                if (partnerLock.spActor.pObject != nullptr)
                {
                    Actor* pPartner = partnerLock.spPartner.pObject;
                    if (pPartner != nullptr)
                    {
                        BSPathingNode* pDestination = QLast(spPath.pPtr->CurrentPathingNodes);
                        BSPathingNode* pStart = QFirst(spPath.pPtr->CurrentPathingNodes);

                        spPartnerPath = CombatSharedPath::CreatePartnerPath(*partnerLock.spActor.pObject, *pPartner, *GetRequest(),
                                                      *pStart, *pDestination, fCombatSharedPathPartnerSearchDistanceMult_uValue_str * fPathLength);
                        spPartnerPath->Queue();
                        return;
                    }
                }
            }
            else
            {
                partnerLock.spPartner.pObject = nullptr;
                partnerLock.spPartner.spObject = nullptr;
                partnerLock.spActor.pObject = nullptr;
                partnerLock.spActor.spObject = nullptr;
            }
            ClearCurrentPartner();
            return;
        }
    }

    CombatMovementRequestFollowActor* pMemory = static_cast<CombatMovementRequestFollowActor*>(
        MemoryManager::Instance().Allocate(sizeof(CombatMovementRequestFollowActor), 0, false));
    spMovementRequest =
        pMemory ? CombatMovementRequestFollowActor_ctor_CombatPath(pMemory, partner(), GetActorHandle(), fCombatSharedPathPartnerFollowDistance_uValue_str, spPartnerFollowPath,
                                CombatMovementRequest::VERY_LOW)
                : nullptr;
    BeginPath();
}
