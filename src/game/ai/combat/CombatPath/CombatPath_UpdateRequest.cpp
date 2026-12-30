#include "f4_common.h"
#include "Actor.h"
#include "AITimer.h"
#include "BSIntrusiveRefCounted.h"
#include "shared/HandleManager.h"
#include "NiPointer.h"
#include "types/BSPathingRequest.h"
#include "types/CombatPathingRequest.h"



template <class T, template <class> class Policy>
class BSTSmartPointer
{
public:
    explicit BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (apObject)  // Q14: testing the parameter gives the original register allocation.
            _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount));
    }

    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, Policy>& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&arOther.pPtr->uiRefCount));
    }

    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && !_InterlockedDecrement(reinterpret_cast<long*>(&pObject->uiRefCount)))
            delete pObject;
    }

    T* pPtr;
};

// Typed view of IMovementState slot 25 (+0xc8), which IMovementState.h leaves as void unresolved_vfunc_25().
struct MovementStatePathingView
{
    virtual ~MovementStatePathingView();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds();
    virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius();
    virtual void DoMakeDefaultMovementParameters();
    virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState();
    virtual void DoGetUseVelocityObstacles();
    virtual void DoGetCollisionFilter();
    virtual void DoCanRotate();
    virtual bool DoUpdatePathingRequest(
        const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest) const;
};

class CombatPathController;


struct HandleEntry
{
    uint32_t uiHandleEntryBits;
    BSHandleRefObject* pPointer;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::HandleEntries

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    // @f4-second-body 0x140023740
    static bool GetSmartPointer(
        BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle,
        NiPointer<T>& aspObject)
    {
        uint32_t uiHandle = ahHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pPointer);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiHandleEntryBits & 0x4000000) || (rEntry.uiHandleEntryBits & 0x3e00000) != uiAge
                || (aspObject->NiRefObject::GetRefCount() >> 11) != uiIndex)
            {
                ahHandle.iBits = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

template <class T>
class CombatHandlePtr
{
public:
    explicit CombatHandlePtr(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahObject, spObject);
        pObject = spObject;
    }

    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

private:
    NiPointer<T> spObject;
    T* pObject;  // Q14: matches the 16-byte stack slot of each CombatHandlePtr local in the game.
};

class CombatObject : public NiRefObject
{
protected:
    virtual unsigned int GetObjectType() const = 0;
    virtual void SaveGame(void*) const = 0;
    virtual void LoadGame(void*) = 0;
};

class CombatPath;

class CombatPathController : public CombatObject
{
public:
    virtual void Init(CombatPath*);
    virtual void Start(CombatPath*);
    virtual void Update(CombatPath*) = 0;
    virtual void Finish(CombatPath*);
    virtual void Fail(CombatPath* apPath);

    NiPointer<CombatPathController> spNextController;
};

class CombatPathStateChangeEvent;

class CombatEventSource
{
protected:
    template <class Event>
    bool NotifyInternal(Event& arEvent);
};

class CombatController : public CombatEventSource
{
public:
    using CombatEventSource::NotifyInternal;
};

template <class T>
class CombatFlagsT
{
public:
    T Flags;
};

class CombatPath : public CombatObject
{
public:
    enum STATE
    {
        FAILED = 6
    };
    enum SPEED {};

protected:
    virtual void Update();
    virtual void Queue();
    virtual void Start();
    virtual void Slot08();
    virtual void Slot09();
    virtual void GetPathDistance();
    virtual void CheckFinalPathSegment();
    virtual void CalculatePathLocation();
    virtual void Slot13();
    virtual void Slot14();
    virtual void SetAccelerationDecelerationMult();
    virtual void GetPathRequest();
    virtual void GetRequest();
    virtual void GetPathingRequest();
    virtual void GetPathType();
    virtual void GetRequestType();
    virtual void BuildRequest();
    virtual void UpdateDestination();
    virtual void SetupDestination();
    virtual void SetupRequest();
    virtual void StartRequest();
    virtual void QueueRequest();
    virtual void BuildPath();
    virtual void CreateRequest();
    virtual CombatPathingRequest* CloneRequest();

    void UpdateRequest();

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    STATE eState;
    STATE eLastState;
    SPEED eSpeed;
    AITimer RetryTimer;
    AITimer WaitTimer;
    NiPointer<CombatPathController> spPathController;
    CombatFlagsT<int> Flags;
};

class CombatPathStateChangeEvent
{
public:
    Actor* pAttacker;
    CombatPath* pPath;
    CombatPath::STATE eOldState;
    CombatPath::STATE eNewState;
};

// src: PC_PDB_2019 0x1411dba90
void CombatPath::UpdateRequest()
{
    CombatHandlePtr<Actor> spactor(hActor);
    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest(CloneRequest());

    if (!spactor || !reinterpret_cast<const MovementStatePathingView*>(
            static_cast<const IMovementState*>(static_cast<Actor*>(spactor)))->DoUpdatePathingRequest(spRequest))
    {
        STATE eOldState = eState;
        if (eOldState == FAILED)
            return;

        eState = FAILED;
        for (CombatPathController* pController = spPathController; pController;)
        {
            CombatPathController* pNext = pController->spNextController;
            pController->Fail(this);
            pController = pNext;
        }

        CombatHandlePtr<Actor> spActor(hActor);
        if (Actor* pActor = spActor)
        {
            CombatController* pCombatController = pActor->pCombatController;
            if (pCombatController && (static_cast<unsigned char>(static_cast<unsigned int>(Flags.Flags) >> 4) & 1) == 0)  // Q14: retain the byte-sized flag test.
            {
                CombatPathStateChangeEvent event = { pActor, this, eOldState, eState };
                pCombatController->NotifyInternal<const CombatPathStateChangeEvent>(event);
            }
        }
    }
}
