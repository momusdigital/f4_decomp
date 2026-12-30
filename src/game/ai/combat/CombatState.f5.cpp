// Functions of game/ai/combat/CombatState in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "Setting.h"
#include "NiPoint3.h"
#include "BSHandleRefObject.h"
#include "OBJ_REFR.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "AITimeStamp.h"
#include "shared/CombatEvent.h"
#include "BSTSingletonImplicit.h"
#include "shared/HandleManager.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "shared/CombatEventT.h"
#include "Actor.h"
#include "types/CombatBlackboard.h"
#include "types/CombatInventory.h"
#include "types/BGSWorldLocation.h"

// @f4 0x14108e230  game/ai/combat/CombatState.cpp:410
namespace ns_CombatState_UpdateThreatRatio {
class ActorValueInfo;

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
};

class ActorValue
{
public:
    unsigned char pad00[0x10];
    ActorValueInfo* pAggression;
};



class Actor
{
public:
    unsigned char pad00[0x20];
    BSHandleRefObject refObj;
    unsigned char pad30[0x28];
    ActorValueOwner avOwner;
};

bool Actor_IsPathing(Actor* apActor);


template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPtr);
};

template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;
    BSPointerHandle<T> hObject;

    CombatHandlePtrProxy(T* apCached, const BSPointerHandle<T>& arHandle)
        : pObject(apCached)
        , hObject(apCached ? BSUntypedPointerHandle_21_5_hNull : arHandle)
    {}
};

template <class T>
struct CombatHandlePair
{
    NiPointer<T> spObject;
    T* pObject;
};

template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePair<T> m_pair;

    static CombatHandlePair<T> Resolve(const CombatHandlePtrProxy<T>& arProxy)
    {
        CombatHandlePair<T> pair;
        pair.spObject.m_pObject = 0;
        if (arProxy.hObject.uiHandle != 0)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, pair.spObject);
            pair.pObject = pair.spObject.m_pObject;
        }
        else
        {
            pair.pObject = arProxy.pObject;
        }
        return pair;
    }

    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
        : m_pair(Resolve(arProxy))
    {}

    ~CombatHandlePtr()
    {
        if (m_pair.spObject.m_pObject)
            m_pair.spObject.m_pObject->refObj.DecRefCount();
    }

    T* get() const { return m_pair.pObject; }
    T* operator->() const { return m_pair.pObject; }
};

class CombatGroup
{
public:
    unsigned char pad00[0x88];
    float fTargetStrength;
    unsigned char pad8c[0x8];
    float fGroupStrength;

    void UpdateCombatStrength();

    float GetTargetStrength()
    {
        UpdateCombatStrength();
        return fTargetStrength;
    }

    float GetGroupStrength()
    {
        UpdateCombatStrength();
        return fGroupStrength;
    }
};

class CombatController
{
public:
    unsigned char pad00[0x40];
    CombatGroup* pCombatGroup;
    unsigned char pad48[0x20];
    ActorHandle hAttacker;
    unsigned char pad6c[0x10c];
    NiPointer<Actor> spCachedAttacker;

    ActorHandle GetAttackerHandle() const { return hAttacker; }
    CombatGroup* GetCombatGroup() const { return pCombatGroup; }

    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker.m_pObject, GetAttackerHandle());
    }
};

extern float AITimer_fTimer;

class CombatState
{
public:
    unsigned char pad00[0x18];
    CombatController* pCombatController;
    unsigned char pad20[0x3c];
    float fLastAttackedTimeStamp;
    unsigned char pad60[0xd];
    bool bFleeing;
    unsigned char pad6e[0x2];
    float fThreatRatio;

    void UpdateThreatRatio();
};

// src: PC_PDB_2019 0x14108e230
void CombatState::UpdateThreatRatio()
{
    CombatHandlePtr<Actor> spattacker(pCombatController->GetAttacker());
    if (bFleeing && Actor_IsPathing(spattacker.get()))
        return;

    fThreatRatio = 100.0f;

    if (!(AITimer_fTimer - fLastAttackedTimeStamp >= 120.0f))
    {
        ActorValue& av = BSTSingletonImplicit<ActorValue>::QInstance();
        if (spattacker->avOwner.GetActorValue(*av.pAggression) != 3.0f)
        {
            CombatGroup* pGroup = pCombatController->GetCombatGroup();
            float fTargetStrength = pGroup->GetTargetStrength();
            float fGroupStrength = pGroup->GetGroupStrength();
            if (fTargetStrength >= 0.0f && fGroupStrength > 0.0f)
                fThreatRatio = fTargetStrength / fGroupStrength;
        }
    }
}
}   // namespace ns_CombatState_UpdateThreatRatio

// @f4 0x14108e4d0  game/ai/combat/CombatState.cpp:483
namespace ns_CombatState_CheckShouldHide {



// CombatUtilities::CalculateAttackRange (not bound in the symbol map)
float CombatUtilities_CalculateAttackRange(const Actor* apAttacker, const Actor* apTarget);

class CombatUtilities
{
public:
    static float GetAttackerTargetExtents(const TESObjectREFR* apAttacker, const TESObjectREFR* apTarget);
    static float CalculateDistanceSquared(const TESObjectREFR* apAttacker, const TESObjectREFR* apTarget);

    class CheckDistanceProxy
    {
    public:
        CheckDistanceProxy(float afDistanceSquared, float afExtents) : fDistanceSquared(afDistanceSquared), fExtents(afExtents) {}

        bool operator<(float afRange) const
        {
            float fMaxDistance = afRange + fExtents;
            return fDistanceSquared < fMaxDistance * fMaxDistance;
        }

        float fDistanceSquared;
        float fExtents;
    };
};

float MapRangeClamped(float afValue, float afMinIn, float afMaxIn, float afMinOut, float afMaxOut);


template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arRhs) : uiHandle(arRhs.uiHandle) {}
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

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
    T* m_pObject;
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int uiBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            unsigned int uiIndex = uiHandle & Handle::INDEX_MASK;
            unsigned int uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (arspObject.m_pObject->m_uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject.m_pObject != 0;
    }
};

template <class T>
class CombatHandlePtrProxy
{
public:
    T* pObject;
    BSPointerHandle<T> hObject;

    CombatHandlePtrProxy(T* apCached, const BSPointerHandle<T>& arHandle)
        : pObject(apCached)
        , hObject(apCached ? BSUntypedPointerHandle_21_5_hNull : arHandle)
    {}
};

// Keeps the object of a CombatHandlePtrProxy alive while it is used (the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.uiHandle != 0)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject.m_pObject;
        }
        else
        {
            pObject = arProxy.pObject;
        }
    }

    T* get() const { return pObject; }
    T* operator->() const { return pObject; }

    NiPointer<T> spObject;  // +00
    T* pObject;             // +08
};



class CombatController
{
public:
    unsigned char pad00[0x50];
    CombatInventory* pCombatInventory;
    CombatBlackboard* pCombatBlackboard;
    unsigned char pad60[0x8];
    ActorHandle hAttacker;
    ActorHandle hTarget;
    unsigned char pad70[0x108];
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;

    ActorHandle GetAttackerHandle() const { return hAttacker; }
    ActorHandle GetTargetHandle() const { return hTarget; }

    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker.m_pObject, GetAttackerHandle());
    }

    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget.m_pObject, GetTargetHandle());
    }
};

extern unsigned int HidingBlackboardFlag_uiFlag;
extern float AITimer_fTimer;
extern SettingT<GameSettingCollection> fCombatHideAttackedTimeThreshold;
extern SettingT<GameSettingCollection> fCombatRangedDistance;
extern const float DEG_45_CombatState;   // DEG_45
extern SettingT<GameSettingCollection> fCombatHideCheckViewConeDistanceMin;
extern SettingT<GameSettingCollection> fCombatHideCheckViewConeDistanceMax;

class CombatState
{
public:
    unsigned char pad00[0x18];
    CombatController* pCombatController;
    unsigned char pad20[0x3c];
    float fLastAttackedTimeStamp;

    bool CheckShouldHide() const;
};

// src: PC_PDB_2019 0x14108e4d0
bool CombatState::CheckShouldHide() const
{
    bool bShouldHide = false;
    CombatHandlePtr<Actor> spattacker(pCombatController->GetAttacker());
    CombatHandlePtr<Actor> sptarget(pCombatController->GetTarget());

    if ((pCombatController->pCombatBlackboard->uiFlags & HidingBlackboardFlag_uiFlag) > 0)
    {
        bShouldHide = true;
    }
    else
    {
        CombatInventory* pInv = pCombatController->pCombatInventory;
        if (pInv->fMaximumOptimalOffensiveRange + pInv->fActorExtents <= pInv->fMinimumRange + 0.0001f)
        {
            if (AITimer_fTimer - fLastAttackedTimeStamp < fCombatHideAttackedTimeThreshold.uValue.f)
            {
                bShouldHide = true;
            }
            else
            {
                float fMinRange = fCombatRangedDistance.uValue.f;
                if (CombatUtilities_CalculateAttackRange(sptarget.get(), spattacker.get()) > fMinRange)
                {
                    float fViewDelta = sptarget->CalculateViewDelta(spattacker->data.Location);
                    if (fViewDelta < DEG_45_CombatState)
                    {
                        float fHideDist = MapRangeClamped(
                            fViewDelta, 0.0f, DEG_45_CombatState, fCombatHideCheckViewConeDistanceMax.uValue.f, fCombatHideCheckViewConeDistanceMin.uValue.f);
                        if (CombatUtilities::CheckDistanceProxy(
                                CombatUtilities::CalculateDistanceSquared(sptarget.get(), spattacker.get()),
                                CombatUtilities::GetAttackerTargetExtents(sptarget.get(), spattacker.get())) < fHideDist)
                            bShouldHide = true;
                    }
                }
            }
        }
    }

    return bShouldHide;
}
}   // namespace ns_CombatState_CheckShouldHide

// @f4 0x14108e9c0  game/ai/combat/CombatState.cpp:752
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_CombatState_ModifyUnreachableTargetDistance {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14108e9c0 (function name and parameter names)
// src: PDB 1.10.155 (class, member, method and parameter names, bases and layouts of the stand-in types)


// src: PDB 1.10.155 (the handle class template, its zeroing default constructor, its copy constructor and the bits member)
template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahObject) : iBits(ahObject.iBits) {}

    unsigned int iBits;
};

class Actor;

// src: PDB 1.10.155 (the smart pointer: members, the constructor, the destructor, the assignment from a pointer,
// the conversion and the dereference, getPtr)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* getPtr() const { return m_pObject; }

protected:
    T* Acquire(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(T* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    T* m_pObject;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// src: PDB 1.10.155 (base, the size, 0x490)
class Actor : public TESForm, public BSHandleRefObject
{
public:
    ActorHandle GetActorHandle();

    uint8_t unknown110[0x380];
};

// src: PDB 1.10.155 (the class template, its nested class Entry: the members, IsValid, QAge and IsInUse)
template <class TUntyped>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
// the handle table of BSPointerHandleManager<BSUntypedPointerHandle<21,5> > (src: PDB 1.10.155): one instance of a
// class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
// src: PDB 1.10.155 (the interface and GetSmartPointer with its parameters); the body shown is the game's own copy
// of this instantiation: the handle's entry gives the object, kept only while the entry is in use, of the handle's
// age, and still names that entry
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rEntry.spPointer.getPtr());
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// the null handle a proxy falls back on when it already carries its object (src: PDB 1.10.155,
// BSUntypedPointerHandle<21,5>::hNull): a global with no name in the shared map
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

// src: PDB 1.10.155 (members, the constructor from an object and a handle and its parameters): a cached pointer,
// or the handle to look it up by when there is no cached pointer
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}

    T* pObject;                                              // +00
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > hObject;  // +08
};

// src: PDB 1.10.155 (members and the constructor from a proxy): holds the object of a proxy alive while it is used
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.iBits)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        }
        else
        {
            pObject = arProxy.pObject;
        }
    }

    NiPointer<T> spObject;  // +00
    T* pObject;             // +08
};


// src: PDB 1.10.155 (class, members, QTarget, QDistance and SetLocation with their parameters; the size, 0x28)
class CombatUnreachableTarget
{
public:
    ActorHandle QTarget() const { return hTarget; }
    float QDistance() const { return fDistance; }
    void SetLocation(const BGSWorldLocation& arTargetLocation, float afDistance)
    {
        TargetLocation.Point = arTargetLocation.Point;
        TargetLocation.pSpace = arTargetLocation.pSpace;
        fDistance = afDistance;
    }
    ActorHandle hTarget;
    BGSWorldLocation TargetLocation;
    float fDistance;
    AITimeStamp fTimeStamp;
};


// src: PDB 1.10.155 (class, members and the constructor with its parameters; the size, 0x10)
class CombatUnreachableTargetAddedEvent : public CombatEventT<CombatUnreachableTargetAddedEvent>
{
public:
    CombatUnreachableTargetAddedEvent(Actor* apAttacker, Actor* apUnreachableTarget) : pAttacker(apAttacker), pUnreachableTarget(apUnreachableTarget) {}

    Actor* pAttacker;
    Actor* pUnreachableTarget;
};

// src: PDB 1.10.155 (class template, the allocator and base bases, operator[] and its parameter, the member
// template Add and Remove with their parameters)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return this->QBuffer()[auiIndex]; }

    template <class TFirst, class TSecond, class TThird>
    unsigned int Add(TFirst aP0, TSecond aP1, TThird aP2);

    void Remove(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PDB 1.10.155 (class, the public Notify wrapper and the protected NotifyInternal with their parameters)
class CombatEventSource
{
public:
    template <class Event>
    bool Notify(const Event& arEvent)
    {
        return NotifyInternal<Event const>(arEvent);
    }
protected:
    template <class Event>
    bool NotifyInternal(const Event& arEvent);
    uint8_t unknown000[0x40];
};

// src: PDB 1.10.155 (the timer members and SetTargetTime with its parameter; the size, 0x8)
class AITimer
{
public:
    void SetTargetTime(float afTargetTime) { fTargetTime = afTargetTime; }
    float fStartTime;
    float fTargetTime;
};
// src: PDB 1.10.155 (class, the size, 0x1f8)
class CombatInventory
{
public:
    uint8_t unknown000[0x1a8];
    AITimer UpdateTimer;
    uint8_t unknown1b0[0x48];
};

// src: PDB 1.10.155 (base, members, GetAttacker, GetTarget and QTargetHandle; the size, 0x190)
class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }
    CombatHandlePtrProxy<Actor> GetTarget() const { return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget); }
    ActorHandle QTargetHandle() const { return hTarget; }

    uint8_t unknown040[0x10];
    CombatInventory* pCombatInventory;
    uint8_t unknown058[0x10];
    ActorHandle hAttacker;
    ActorHandle hTarget;
    uint8_t unknown070[0x108];
    NiPointer<Actor> spCachedAttacker;
    NiPointer<Actor> spCachedTarget;
    uint8_t unknown188[0x8];
};

// src: PDB 1.10.155 (class and members; the size, 0xc0)
class CombatState
{
public:
    void ModifyUnreachableTargetDistance(Actor* apTarget, const BGSWorldLocation& arTargetWorldLoc, float afDistance, bool abMax);

    BSTArray<CombatUnreachableTarget, BSTArrayHeapAllocator> UnreachableTargetArray;  // +00
    CombatController* pCombatController;                                             // +18
};

// src: PC_PDB_2019 0x14108e9c0
void CombatState::ModifyUnreachableTargetDistance(Actor* apTarget, const BGSWorldLocation& arTargetWorldLoc, float afDistance, bool abMax)
{
    ActorHandle hTarget = apTarget ? apTarget->GetActorHandle() : pCombatController->hTarget;

    unsigned int uiIndex = (unsigned int)-1;
    for (unsigned int i = 0; i < UnreachableTargetArray.size && uiIndex == (unsigned int)-1; ++i)
    {
        if (UnreachableTargetArray[i].QTarget().iBits == hTarget.iBits)
            uiIndex = i;
    }

    if (uiIndex >= (unsigned int)-1)
    {
        if (afDistance > 0.0f)
        {
            UnreachableTargetArray.Add(hTarget, arTargetWorldLoc, afDistance);
            pCombatController->Notify(CombatUnreachableTargetAddedEvent(
                CombatHandlePtr<Actor>(pCombatController->GetAttacker()).pObject,
                apTarget ? apTarget : CombatHandlePtr<Actor>(pCombatController->GetTarget()).pObject));
        }
    }
    else
    {
        float fDistance = (abMax && UnreachableTargetArray[uiIndex].QDistance() > afDistance) ? UnreachableTargetArray[uiIndex].QDistance() : afDistance;
        bool bChanged = fDistance != UnreachableTargetArray[uiIndex].QDistance();
        if (fDistance > 0.0f)
        {
            UnreachableTargetArray[uiIndex].SetLocation(arTargetWorldLoc, fDistance);
        }
        else
        {
            UnreachableTargetArray.Remove(uiIndex, 1);
        }
        if (!bChanged)
            return;
    }

    if (hTarget.iBits == pCombatController->QTargetHandle().iBits)
        pCombatController->pCombatInventory->UpdateTimer.SetTargetTime(-1.0f);
}
}   // namespace ns_CombatState_ModifyUnreachableTargetDistance
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
