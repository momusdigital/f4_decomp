#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Actor.h"
#include "AITimer.h"
#include "BSFixedString.h"
#include "IMovementInterface.h"
#include <float.h>
#include "shared/HandleManager.h"
#include "shared/CombatPathController.h"
#include "NiPointer.h"
#include "shared/BGSSaveGameBuffer.h"
#include "types/BGSLoadGameBuffer.h"
class BSPathingRequest;
// src: reasoned layout (an entry of the HandleManager table: handle bits, then the object), as in the verified 0x14000aef0
class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    // @f4-second-body 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.iBits;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(entry.m_pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge
                || (arSmartPointer->NiRefObject::GetRefCount() >> 11) != uiIndex)
            {
                arHandle.iBits = 0;
                arSmartPointer = 0;
            }
        }
        else
        {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};
template<class T> class CombatHandlePtr
{
public:
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > Handle;
    explicit CombatHandlePtr(Handle ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
        pObject = spObject;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
private:
    NiPointer<T> spObject;  // 00 (src: the verified CombatHandlePtr<Actor> layout, matched 0x14100a0f0)
    T* pObject;             // 08
};
// src: PC_PDB_2019 struct BSIntrusiveRefCounted (uiRefCount at 0); DecRef inline, the body of its kept copy 0x140003ed0
class BSIntrusiveRefCounted
{
public:
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int uiRefCount;
};
class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();
};
template<class T> struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr) { _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount)); }
    static void Release(T* apPtr)
    {
        if (apPtr->DecRef() == 0)
            delete apPtr;
    }
};
template<class T, template<class> class Policy> class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            Policy<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            Policy<T>::Release(pObject);
    }
    T* pPtr;
};
class IMovementQueryPathingState : public IMovementInterface
{
public:
    // src: reasoned names (numbered stand-ins: the PDB names of the query results are not known)
    enum { RESULT_0 = 0, RESULT_1 = 1, RESULT_3 = 3, RESULT_MINUS_1 = -1 };
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual int UnknownVirtual40(const BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& arRequest) const;
};
class MovementControllerAI
{
public:
    virtual ~MovementControllerAI();
    virtual void UnknownVirtual08();
    virtual IMovementInterface* GetInterface(const BSFixedString& arName);
    virtual const IMovementInterface* GetInterface(const BSFixedString& arName) const;
};
class MovementControllerNPC : public MovementControllerAI {};
// Actor::QMovementControllerNPC (not declared in the shared Actor.h)
BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& Actor_QMovementControllerNPC(Actor* apActor);
extern const BSFixedString IMovementQueryPathingState_TypeString;
class CombatObjectBase : public NiRefObject {};
class CombatObjectSaveLoadManager;
class CombatObject;
template<class T, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT : public CombatObjectBase {};
class CombatObject : public CombatObjectT<CombatObject, CombatObjectSaveLoadManager,
                                         BGSSaveGameBuffer, BGSLoadGameBuffer> {};
class CombatPathStateChangeEvent;
class CombatEventSource
{
    friend class CombatPath;
protected:
    template<class T> bool NotifyInternal(T& arEvent);
};
class CombatController : public CombatEventSource {};
template<class T> class CombatFlagsT
{
public:
    T Flags;
};
class CombatPath : public CombatObject
{
public:
    // src: reasoned names (numbered stand-ins: the PDB names of the path states are not known)
    enum STATE { STATE_0 = 0, STATE_1 = 1, STATE_2 = 2, STATE_5 = 5 };
    enum SPEED {};
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual void UnknownVirtual48();
    virtual void UnknownVirtual50();
    virtual void UnknownVirtual58();
    virtual void UnknownVirtual60();
    virtual void UnknownVirtual68();
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual BSPathingRequest* UnknownVirtual90() const;
protected:
    void RetryPath();
    void RestartInterruptedPath();
    void SetState(STATE aeState);
    void UpdatePathState();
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
    CombatPathStateChangeEvent(Actor* apActor, CombatPath* apPath, CombatPath::STATE aeOldState,
                               CombatPath::STATE aeNewState)
        : pActor(apActor), pPath(apPath), eOldState(aeOldState), eNewState(aeNewState) {}
    // src: reasoned names (the constructor arguments, in order)
    Actor* pActor;                 // 00
    CombatPath* pPath;             // 08
    CombatPath::STATE eOldState;   // 10
    CombatPath::STATE eNewState;   // 14
};
// src: PC_PDB_2019 0x1411db430
void CombatPath::UpdatePathState()
{
    CombatHandlePtr<Actor> spactor(hActor);
    typedef IMovementQueryPathingState Query;
    const Query* pQuery;
    // Q14: one conditional expression (the nested if form with a result local is 140 rows)
    const int eResult = spactor &&
        (pQuery = static_cast<const Query*>(Actor_QMovementControllerNPC(spactor).pPtr->GetInterface(IMovementQueryPathingState_TypeString)))
        ? pQuery->UnknownVirtual40(BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>(UnknownVirtual90()))
        : Query::RESULT_0;
    if (eResult == Query::RESULT_0)
        RetryPath();
    else if (eResult == Query::RESULT_MINUS_1)
        RestartInterruptedPath();
    else if (eResult == Query::RESULT_3)
    {
        // Q14: the flag read as a shifted byte gives the game's shr/test al,1 (a mask test is 22 rows)
        const unsigned char ucFlags = static_cast<unsigned char>(static_cast<unsigned int>(Flags.Flags) >> 3);
        SetState((ucFlags & 1) != 0 ? STATE_2 : STATE_5);
    }
    else if (eResult == Query::RESULT_1)
    {
        STATE eOldState = eState;
        if (eOldState != STATE_1)
        {
            eState = static_cast<STATE>(eResult);
            CombatHandlePtr<Actor> spActor(hActor);
            if (spActor)
            {
                Actor* pActor = spActor;
                // Q14: shifted-byte flag test (shr/test al,1), as above
                if (pActor->pCombatController && (static_cast<unsigned char>(static_cast<unsigned int>(Flags.Flags) >> 4) & 1) == 0)
                    pActor->pCombatController->NotifyInternal<const CombatPathStateChangeEvent>(
                        CombatPathStateChangeEvent(pActor, this, eOldState, eState));
            }
        }
    }
    else if (eState == STATE_1)
    {
        eState = STATE_2;
        RetryTimer.fStartTime = -FLT_MAX;
        CombatHandlePtr<Actor> spActor(hActor);
        if (spActor)
        {
            Actor* pActor = spActor;
            // Q14: shifted-byte flag test (shr/test al,1), as above
            if (pActor->pCombatController && (static_cast<unsigned char>(static_cast<unsigned int>(Flags.Flags) >> 4) & 1) == 0)
                pActor->pCombatController->NotifyInternal<const CombatPathStateChangeEvent>(
                    CombatPathStateChangeEvent(pActor, this, STATE_1, eState));
        }
    }
}
