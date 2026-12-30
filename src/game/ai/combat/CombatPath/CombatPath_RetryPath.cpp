#include "f4_common.h"
#include "Actor.h"
#include "AITimer.h"
#include "BSIntrusiveRefCounted.h"
#include "Setting.h"
#include "shared/HandleManager.h"
#include "NiPointer.h"

class CombatPathController;

// The path's timers are measured against the current time, a global the engine keeps.
extern float AITimer_fTimer;

class PathTimer : public AITimer
{
public:
    static float Time() { return AITimer_fTimer; }
    // A target time of -FLT_MAX marks a timer that was never set.
    bool IsUnset() const { return fTargetTime <= -3.4028234663852886e+38f; }
    bool IsStarted() const { return -3.4028234663852886e+38f < fStartTime; }
    bool Check() const { return Time() - fStartTime >= fTargetTime; }
    void Restart() { fStartTime = Time(); }
    void Start(float afDuration) { fStartTime = Time(); fTargetTime = afDuration; }
};

extern SettingT<GameSettingCollection> fCombatPathingRetryWaitTime;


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
        NONE = 0,
        BUILDING = 1,
        FOLLOWING = 2,
        RETRYING = 3,
        PAUSED = 4,
        COMPLETED = 5,
        FAILED = 6,
        QUEUED = 7,
        BUILT = 8,
        REQUEUING = 9
    };
    enum SPEED {};

    void Repath();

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

    bool CanRetryPath() const;
    void SetState(STATE aeState);
    void RetryPath();
    void Fail();
    bool StartRetryWaitTimer();

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    STATE eState;
    STATE eLastState;
    SPEED eSpeed;
    PathTimer RetryTimer;
    PathTimer WaitTimer;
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

// @f4-second-body 0x1411dc520
void CombatPath::SetState(STATE aeState)
{
    STATE eOldState = eState;
    if (eOldState == aeState)
        return;

    eState = aeState;

    switch (aeState)
    {
    case FOLLOWING:
        RetryTimer.fStartTime = -3.4028234663852886e+38f;
        break;
    case COMPLETED:
        for (CombatPathController* pController = spPathController; pController;)
        {
            CombatPathController* pNext = pController->spNextController;
            pController->Finish(this);
            pController = pNext;
        }
        break;
    case FAILED:
        for (CombatPathController* pController = spPathController; pController;)
        {
            CombatPathController* pNext = pController->spNextController;
            pController->Fail(this);
            pController = pNext;
        }
        break;
    default:
        break;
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

// @f4-second-body 0x1411dbea0
bool CombatPath::StartRetryWaitTimer()
{
    if (RetryTimer.IsUnset())
        return false;
    if (RetryTimer.IsStarted() && RetryTimer.Check())
        return false;
    if (!RetryTimer.IsStarted())
        RetryTimer.Restart();
    WaitTimer.Start(fCombatPathingRetryWaitTime.uValue.f);
    return true;
}


// src: PC_PDB_2019 0x1411dbf00
void CombatPath::RetryPath()
{
    if (eState == RETRYING || eState == REQUEUING || CanRetryPath())
    {
        if (eState == BUILDING || eState == QUEUED)
        {
            SetState(StartRetryWaitTimer() ? (eState == QUEUED ? REQUEUING : RETRYING) : FAILED);
            return;
        }
        if (WaitTimer.Check())
            Repath();
        return;
    }

    SetState(FAILED);
}
