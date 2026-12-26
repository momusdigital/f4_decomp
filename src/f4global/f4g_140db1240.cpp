#include "f4_common.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "NiRefObject.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "ActorState.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <math.h>
#include <new>

// src: PC_PDB_2019 0x140db1240 (function name, parameters and locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts and
// template arguments of the stand-in types; untouched ranges are gaps named by their offset)

class HandleManager;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}
struct BSMovementDataChangedEvent;
struct BSTransformDeltaEvent;
struct BSSubGraphActivationUpdate;
struct bhkCharacterMoveFinishEvent;
struct bhkNonSupportContactEvent;
struct bhkCharacterStateChangeEvent;
struct MovementMessageUpdateRequestImmediate;
struct ActorCPMEvent;
namespace PerkValueEvents
{
    struct PerkValueChangedEvent;
    struct PerkEntryUpdatedEvent;
}

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (struct BSIntrusiveRefCounted: IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameters): the count is the object's reference-counted base
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, the constructors, the destructor, GetPtr and the dereference)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }

    T* pPtr;
};

// src: PDB 1.10.155 (member, the constructors, the destructor, the assignment from a pointer, the dereference,
// getPtr, the comparison with a pointer and the conversion, Acquire and Release); the bodies as the game's own
// copies of the reference instance have them
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arPtr) : m_pObject(arPtr.m_pObject) { m_pObject = Acquire(arPtr.m_pObject); }
    ~NiPointer() { Release(m_pObject); }

    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            TObject* pOldObject = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOldObject);
        }
        return *this;
    }

    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    bool operator!=(TObject* pObject) const { return m_pObject != pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (class, the member at its offset and the size, 0x18)
class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint8_t unknown008[0x8];
    unsigned char ucFlags; // 0x10
    uint8_t unknown011[0x7];
};

// src: PDB 1.10.155 (class template, the copy constructor)
template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

// src: PDB 1.10.155 (class template, its nested class Entry: the members, IsValid, QAge and IsInUse); the
// bodies as the game's own copies of the 21 / 5 instance have them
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

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// src: PDB 1.10.155 (the interface: GetSmartPointer and its parameters); GetSmartPointer as the engine's header
// defines it, with the bodies of the game's own copies of this instance (0x14000ab60 and 0x14000ac90): the handle's
// entry gives the object, kept only while the entry is in use, of the handle's age, and still names that entry; the
// non-const overload also clears a stale handle
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                aHandle.iBits = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = DAT_1438cd030[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(rentry.spPointer.getPtr());
            if (!rentry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (base over NiPointer<TESObjectREFR>, the constructor and its parameter)
template <class Manager>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        Manager::GetSmartPointer(ahHandle, *this);
    }
};

// src: PDB 1.10.155 (class template, member, the destructor, the comparison, the dereference and the increment)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class over the kit's allocator and base: the constructor, the destructor, begin, end,
// operator[], AddUninitialized, Add, Clear with its parameter and the member template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer())); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T*>(this->QBuffer()) + size);
    }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }

    template <class TFunctor>
    BSContainer::ForEachResult ForEach(const TFunctor& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (BSTArrayConstIterator<T> iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
        {
            eResult = arFunctor(*iter);
            if (eResult != BSContainer::Continue) break;
        }
        return eResult;
    }
};

// src: PDB 1.10.155 (members)
template <class TEvent>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
    uint8_t unknown051[0x7];
};

class Actor;
class TESBoundObject;
class TESObjectCELL;
class TESWorldSpace;
class AIProcess;
class ActorMover;
class DoorTeleportData;
class MovementMessageActivateDoor;
class MovementMessageWarpToLocation;
class ExtraDataList;
class ExtraInteraction;
class BGSInventoryList;
struct LOADED_REF_DATA;
enum FLY_STATE;
namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (enumeration DEFAULT_OBJECT, the enumerators the code passes)
enum DEFAULT_OBJECT
{
    DO_ACTION_ACTIVATE = 0x2b,
    DO_ACTION_SUMMONED_START = 0x52
};

// src: PDB 1.10.155 (base, the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (class, bases up to 0xb8 in the PDB's order, the members used and their methods; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    // src: PC_PDB_2019 0x140411410
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();
    // src: PC_PDB_2019 0x14047fc20
    DoorTeleportData* GetTeleport() const;
    // src: PC_PDB_2019 0x14040c750
    bool ActivateRef(TESObjectREFR* apActivator, TESBoundObject* apObject, int aiCount, bool abFlag1, bool abFlag2, bool abFlag3);
    // src: PC_PDB_2019 0x1403f74d0
    ExtraInteraction* GetInteractionExtra() const;
    // src: PC_PDB_2019 0x14040bd70
    void SetAngleOnReference(const NiPoint3& arAngle);
    // src: PC_PDB_2019 0x14040c060
    void SetLocationOnReference(const NiPoint3& arLocation);

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
    uint8_t unknown10c[0x4];
};

// src: PDB 1.10.155 (enumeration PROCESS_TYPE, the return type of the process-level query)
enum PROCESS_TYPE
{
};

// src: PDB 1.10.155 (base; the size, 0x490)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState,
    public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>,
    public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>,
    public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>,
    public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>,
    public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
    public BSTEventSource<ActorCPMEvent>
{
public:
    // src: PC_PDB_2019 0x140d77c50
    void WarpTo(const NiPoint3& arPos, float fHeading, float fPitch, TESObjectCELL* apInterior, TESWorldSpace* apWorld, bool abUpdateData, bool abFromMount, bool abIgnorePlayerFollowerWarpRestrictions);
    // src: PC_PDB_2019 0x140d852d0
    void WarpFollowers(const NiPoint3& aLocation, float afAngle, float afPitch, TESObjectCELL* apCell, TESWorldSpace* apWorldspace, bool abUseFollowerSpacing, bool abMoveFollowersEvenIfVisible);
    // src: PC_PDB_2019 0x140da7080
    bool IsEscortingPlayer();
    // src: PC_PDB_2019 0x140daeec0
    void ClearPath();
    PROCESS_TYPE GetProcessLevel() const;
    // src: PC_PDB_2019 0x1404de3d0
    bool IsBeingRidden() const;
    // src: PC_PDB_2019 0x140db4ff0
    bool IsBeingRiddenBy(Actor* apActor) const;
    // src: PC_PDB_2019 0x140dadfb0
    ActorMover* GetCurrentActorMover() const;
    // src: PC_PDB_2019 0x140db8230
    bool SetFlyState(FLY_STATE aeState);
    // src: PC_PDB_2019 0x140dc4f30
    void SetupGraphTweener(const NiPoint3& arTargetLocation, const NiPoint3& arTargetOrient);
    BSContainer::ForEachResult OnActivateDoor(const MovementMessageActivateDoor& arActivateDoor);

    uint8_t unknown2d0[0x30];
    AIProcess* pCurrentProcess;
    uint8_t unknown308[0x134];
    unsigned int uiFlags;
    uint8_t unknown440[0x50];
};


// src: PDB 1.10.155 (enumeration PACKAGE_PROCEDURE_TYPE, the enumerator the code tests)
enum PACKAGE_PROCEDURE_TYPE
{
    PACKAGE_PROCEDURE_WARN_TO_LEAVE = 0x31
};

// src: PDB 1.10.155 (class, the member at its offset; the size, 0xc8)
class TESPackage : public TESForm
{
public:
    uint8_t unknown020[0xa0];
    PACKAGE_PROCEDURE_TYPE ePROCEDURE_TYPE; // c0
    unsigned int uiRefCount;                // c4
};

// src: PDB 1.10.155 (class, members at their offsets, the methods used with their parameters; the size, 0xe8)
class AIProcess
{
public:
    uint8_t unknown000[0xb8];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFollowTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGenericLocation;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGenericSecondLocation;
    uint8_t unknown0c8[0xc];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPatrolLocation;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hIdleTarget;
    short sFormListNumb;
    unsigned char ucLowProcessFlags;
    unsigned char ucProcessLevel;
    bool bSkippedTimeStampForPathing;
    bool bIgnoringCombat;
    bool bEndAlarmOnActor;
    bool bEscortingPlayer;
    bool bUpdateEditorDeadModel;
    bool bEditorDeadActive;
    bool InitializingPosition;

    // src: PC_PDB_2019 0x140e492f0
    void SetApproachingAutoTeleportDoor(bool abApproaching);
    // AIProcess::GetRunOncePackage (src: PDB 1.10.155): the shared map has no name at this address.
    TESPackage* FUN_140e72bb0();
    // src: PC_PDB_2019 0x140e3cc90
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetDoorActivated() const;
    // src: PC_PDB_2019 0x140e352d0
    bool FindSpecialIdletoPlay(Actor& arActor, DEFAULT_OBJECT aeDefaultAction, TESBoundObject* apObject, TESObjectREFR* apRef);
    // src: PC_PDB_2019 0x140e3ccc0
    void SetDoorActivated(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahDoor, bool abActivated);
    // AIProcess::GetCurrentFurniture (src: PDB 1.10.155): the shared map's only name at this address is a placeholder.
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > FUN_140e75370() const;
    // src: PC_PDB_2019 0x140e7ac10
    void SetupAnimationForSitSleep(Actor& arActor, TESObjectREFR* apFurniture);
};

inline PROCESS_TYPE Actor::GetProcessLevel() const { return pCurrentProcess ? static_cast<PROCESS_TYPE>(pCurrentProcess->ucProcessLevel) : static_cast<PROCESS_TYPE>(-1); }

// src: PDB 1.10.155 (class; the size, 0xe10)
class PlayerCharacter : public Actor
{
public:
    // src: PC_PDB_2019 0x140e99520
    bool IsSleepingorResting();

    uint8_t unknown490[0x980];
};

// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> DAT_145aa4388;

// src: PDB 1.10.155 (base, the size, 0x10)
class BSPathingDoor : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingDoor();
    virtual unsigned int GetType() const = 0;
};

// src: PDB 1.10.155 (base, the members at their offsets, virtual slot 1, QDoor and the size, 0x78)
class PathingDoor : public BSPathingDoor
{
public:
    virtual ~PathingDoor();
    virtual unsigned int GetType() const;

    // PathingDoor::GetClassType (src: PDB 1.10.155): the shared map has no name at this address.
    static unsigned int FUN_140777a40();

    // src: PC_PDB_2019 0x1407789b0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QDoor() const;

    unsigned int DoorID;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDoor;
    uint8_t unknown018[0x60];
};

// src: PDB 1.10.155 (class, the size, 0x8)
class IPathFollowerAction
{
public:
    virtual ~IPathFollowerAction();
};

// src: PDB 1.10.155 (class, virtual slots 0 to 2, the size, 0x10)
class MovementMessage
{
public:
    virtual ~MovementMessage();
    virtual unsigned int GetMessageType() const;
    virtual unsigned int GetType() const = 0;

    uint8_t unknown008[0x8];
};

// src: PDB 1.10.155 (base, member, QDoor and the size, 0x18)
class MovementMessageDoor : public MovementMessage
{
public:
    virtual ~MovementMessageDoor();
    virtual unsigned int GetType() const = 0;

    // src: PDB 1.10.155 0x140def7f0
    const BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>& QDoor() const;

    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> spDoor;
};

// src: PDB 1.10.155 (class, bases and the size, 0x20)
class MovementMessageActivateDoor : public MovementMessageDoor, public IPathFollowerAction
{
public:
    virtual ~MovementMessageActivateDoor();
};

// src: PDB 1.10.155 (class, the flags member at its offset, QHidden and the size, 0x150)
class TESObjectDOOR : public TESBoundObject
{
public:
    bool QHidden() const { return (cFlags & 2) != 0; }

    uint8_t unknown068[0xc8];
    unsigned char cFlags;
    uint8_t unknown131[0x1f];
};

// src: PC_PDB_2019 0x140db1240
BSContainer::ForEachResult Actor::OnActivateDoor(const MovementMessageActivateDoor& arActivateDoor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;

    if (!pCurrentProcess)
        return eResult;
    pCurrentProcess->SetApproachingAutoTeleportDoor(false);
    TESPackage* pRunOncePackage = pCurrentProcess->FUN_140e72bb0();  // the run-once package, a call result used twice (the PDB lists no such local)
    if (!pRunOncePackage || pRunOncePackage->ePROCEDURE_TYPE != PACKAGE_PROCEDURE_WARN_TO_LEAVE)
    {
        BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> spDoor = arActivateDoor.spDoor;  // the pathing door reference, owned for the rest of the body (the PDB lists no such local)
        if (spDoor.GetPtr() && spDoor->GetType() == PathingDoor::FUN_140777a40())
        {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptesDoor(
                static_cast<PathingDoor*>(spDoor.GetPtr())->QDoor());
            if (pCurrentProcess->GetDoorActivated() == static_cast<PathingDoor*>(spDoor.GetPtr())->QDoor())
                return eResult;
            if (sptesDoor.getPtr())
            {
                if (GetProcessLevel() == 0 && !DAT_145aa4388->IsSleepingorResting())
                {
                    TESObjectDOOR* pDoorForm = static_cast<TESObjectDOOR*>(sptesDoor.getPtr()->data.pObjectReference);  // Q14: holds the door base form, kept for the bytes (613 B with it, 590 B without; the PDB lists no such local)
                    if (sptesDoor.getPtr()->GetTeleport() && !pDoorForm->QHidden() &&
                        pCurrentProcess->FindSpecialIdletoPlay(*this, DO_ACTION_ACTIVATE, sptesDoor.getPtr()->data.pObjectReference, sptesDoor.getPtr()))
                    {
                        pCurrentProcess->SetDoorActivated(sptesDoor.getPtr()->GetHandle(), false);
                    }
                    else
                    {
                        eResult = sptesDoor.getPtr()->ActivateRef(this, 0, 1, false, false, false) ? BSContainer::Continue : BSContainer::Stop;
                        if (eResult == BSContainer::Stop)
                            uiFlags |= 0x8000000;
                    }
                }
                else
                {
                    eResult = sptesDoor.getPtr()->ActivateRef(this, 0, 1, false, false, false) ? BSContainer::Continue : BSContainer::Stop;
                    if (eResult == BSContainer::Stop)
                        uiFlags |= 0x8000000;
                }
                if (sptesDoor.getPtr()->GetTeleport() && IsEscortingPlayer())
                {
                    ClearPath();
                    eResult = BSContainer::Stop;
                }
            }
        }
    }
    return eResult;
}
