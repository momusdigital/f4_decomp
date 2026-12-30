#include "f4_common.h"
#include "BSPointerHandle.h"
#include "shared/BGSSaveGameBuffer.h"
#include "types/BGSLoadGameBuffer.h"

class Actor;

// The engine's actor handle has a nontrivial copy constructor.
template <>
class BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > : public BSUntypedPointerHandle<21, 5>
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : BSUntypedPointerHandle<21, 5>(arOther) {}
};

#include "Actor.h"
#include "AITimer.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <intrin.h>
#include <new>

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 0x140003110
inline void operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

private:
    T* m_pObject;
};

class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    ~BSPathingSolution();
};

template <>
class BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer& operator=(BSPathingSolution* apObject)
    {
        if (pPtr != apObject)
        {
            if (apObject)
                _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount));
            BSPathingSolution* pOld = pPtr;
            pPtr = apObject;
            if (pOld && _InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
                delete pOld;
        }
        return *this;
    }

    BSPathingSolution* pPtr;
};

class HandleManager;

struct HandleEntry
{
    unsigned int uiUnknown00;  // meaning unknown
    BSHandleRefObject* pUnknown08;  // meaning unknown
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023740
    // @f4-second-body 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle, NiPointer<T>& aspObject)
    {
        if (ahHandle.iBits)
        {
            const unsigned int uiIndex = ahHandle.iBits & 0x1fffff;
            const unsigned int uiAge = ahHandle.iBits & 0x3e00000;
            const HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pUnknown08);
            if (!(rEntry.uiUnknown00 & 0x4000000) ||
                (rEntry.uiUnknown00 & 0x3e00000) != uiAge ||
                (aspObject->BSHandleRefObject::GetRefCount() >> 11) != uiIndex)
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

    NiPointer<T> spObject;
    T* pObject;
};

template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) {}
    T Flags;
};


// CombatPath and CombatCoveredPath layouts follow their sibling PDB records.
class CombatObjectBase : public NiRefObject
{
public:
    virtual void UnknownVirtual10();
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
};

class CombatPath;
class CombatAimController;

class CombatPathController : public CombatObjectBase
{
public:
    CombatPathController* pUnknown10;  // meaning unknown
};

// Follow-controller layout follows its sibling PDB record.
class CombatFollowTargetPathController : public CombatPathController
{
public:
    CombatFollowTargetPathController(ActorHandle ahTarget, float afDistance, CombatFlagsT<int> aFlags);

    ActorHandle hTarget;                  // +0x18
    float fDistance;                                 // +0x1C
    AITimer UpdateTimer;                             // +0x20
    NiPointer<CombatAimController> spAimController;  // +0x28
    CombatFlagsT<int> Flags;                         // +0x30
};

class CombatObject : public CombatObjectBase {};

class CombatPath : public CombatObject
{
public:
    enum STATE : int {};
    enum SPEED : int {};

    virtual ~CombatPath();
    virtual void Update();
    virtual void Queue();
    virtual void Start();

    void AddPathController(CombatPathController* apController);

protected:
    bool UpdateCurrentRequest();
    void SetState(STATE aeState);

public:
    ActorHandle hActor;
    STATE eState;
    STATE eLastState;
    SPEED eSpeed;
    AITimer RetryTimer;
    AITimer WaitTimer;
    NiPointer<CombatPathController> spPathController;
    CombatFlagsT<int> Flags;
};

class CombatCoverLocation;
class CombatCoverSearchResult;
class CombatSuppressiveFireBehavior;

class CombatCoveredPath : public CombatPath
{
public:
    virtual ~CombatCoveredPath();

protected:
    bool StartQueuedPath();

public:
    STATE eInternalState;
    NiPointer<CombatPath> spCoveredPath;
    NiPointer<CombatCoverLocation> spCoverLocation;
    NiPointer<CombatCoverSearchResult> spCoverSearchResult;
    NiPointer<CombatAimController> spAimController;
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior;
    AITimer CoverTimer;
};

class CombatPathManager
{
public:
    void RemovePath(const CombatPath* apPath);
};

extern CombatPathManager* BSTSingletonSDMBase_pinstanceS_CombatPathManager;  // CombatPathManager::pinstanceS

class CombatPathUtilities
{
public:
    static float CalculateFollowDistance(const Actor&, const Actor&, float);
};

extern SettingT<GameSettingCollection> fCombatSharedPathPartnerFollowDistance;

class CombatMovementRequest;

template <class Path>
class CombatSharedPathT : public Path
{
protected:
    bool StartQueuedPath();

public:
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
    NiPointer<CombatPath> spMeetPartnerPath;
    NiPointer<CombatPath> spPartnerPath;
    NiPointer<CombatPath> spPartnerFollowPath;
    NiPointer<CombatMovementRequest> spMovementRequest;
    BSTArray<ActorHandle, BSTArrayHeapAllocator> PartnerArray;
    CombatPath::STATE eInternalState;
};

// src: PC_PDB_2019 0x14087e510
template <class Path>
bool CombatSharedPathT<Path>::StartQueuedPath()
{
    bool bStarted = false;
    if (spMeetPartnerPath)
    {
        spMeetPartnerPath->Start();
        BSTSingletonSDMBase_pinstanceS_CombatPathManager->RemovePath(this);
        bStarted = true;
    }
    else if (UpdateCurrentRequest())
    {
        bStarted = Path::StartQueuedPath();
    }

    if (bStarted)
    {
        SetState(CombatPath::STATE(2));
        eInternalState = CombatPath::STATE(2);
        spPath = 0;

        CombatHandlePtr<Actor> spactor(this->hActor);
        CombatHandlePtr<Actor> sppartner(
            PartnerArray.size ? *static_cast<const ActorHandle*>(PartnerArray.data) : BSUntypedPointerHandle_21_5_hNull);
        CombatPathController* pController;
        if (spactor && sppartner)
        {
            void* pMemory = MemoryManager::Instance().Allocate(sizeof(CombatFollowTargetPathController), 0, false);
            pController = 0;
            if (pMemory)
            {
                const CombatFlagsT<int>& flags = 1;
                pController = new (pMemory) CombatFollowTargetPathController(
                    PartnerArray.size ? *static_cast<const ActorHandle*>(PartnerArray.data) : BSUntypedPointerHandle_21_5_hNull,
                    CombatPathUtilities::CalculateFollowDistance(
                        *sppartner, *spactor, fCombatSharedPathPartnerFollowDistance.Float()),
                    flags);
            }
        }
        else
        {
            pController = 0;
        }
        AddPathController(pController);
    }
    return bStarted;
}

template bool CombatSharedPathT<CombatCoveredPath>::StartQueuedPath();
