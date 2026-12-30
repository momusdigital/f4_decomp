#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSReadWriteLock.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "IMovementState.h"
#include "MagicTarget.h"
#include "OBJ_REFR.h"
#include "BSExtraData.h"
#include "BSIntrusiveRefCounted.h"
#include <type_traits>
#include <new>
#include "shared/BSTArrayIterator.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BaseExtraList.h"

// src: PC_PDB_2019 0x140ebf4a0 (function name, parameter and locals)
// src: PDB 1.10.155 (class, struct, member, method, enumeration, parameter and layout of the stand-in types; template
// parameter names (TObject, TUntyped, T, Manager, TElement, TArrayAllocator, TAllocator, TEvent, TOperation, TTraits,
// HandleManagerInterface) are ours; untouched ranges are gaps named by their offset)

class Actor;
class BGSInventoryList;
struct LOADED_REF_DATA;
class TESObjectCELL;
class ExtraFollower;
class HandleManager;
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent
{
    struct Event;
}
namespace ActorValueEvents
{
    struct ActorValueChangedEvent;
}

// src: PDB 1.10.155 (enumerators)
enum ACTOR_STANCE
{
    STANCE_NORMAL = 0,
    STANCE_SNEAKING = 1,
    STANCE_COVER_VERY_LOW = 2,
    STANCE_COVER_LOW = 3,
    STANCE_COVER_MID = 4,
    STANCE_COVER_HIGH = 5,
    STANCE_COUNT = 6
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

        unsigned int iHandleEntryBits;          // 00
        NiPointer<BSHandleRefObject> spPointer; // 08
    };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries (src: PDB 1.10.155), the handle table: one
// instance of a class-template static the shared map does not name, read through its placeholder
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (the interface: the typedefs, GetSmartPointer and its parameters); GetSmartPointer as the engine's
// header defines it, with the bodies of the game's own copies of this instance (0x140023740 and 0x140023870): the
// handle's entry gives the object, kept only while the entry is in use, of the handle's age, and still names that
// entry; the non-const overload also clears a stale handle
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > H;

    static bool GetSmartPointer(H& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rentry.spPointer));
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

    static bool GetSmartPointer(const H& aHandle, NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits != 0)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rentry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = (static_cast<BSHandleRefObject*>(rentry.spPointer));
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

// src: PDB 1.10.155 (the class template, base, the typedefs ObjectType and H, the constructors from a handle and their
// parameter)
template <class HandleManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename HandleManagerInterface::ObjectType>
{
public:
    typedef typename HandleManagerInterface::ObjectType ObjectType;
    typedef typename HandleManagerInterface::H H;

    BSPointerHandleSmartPointer(const H& ahHandle) { HandleManagerInterface::GetSmartPointer(ahHandle, *this); }
    BSPointerHandleSmartPointer(H& ahHandle) { HandleManagerInterface::GetSmartPointer(ahHandle, *this); }
};

// src: PDB 1.10.155 (class template BSTArrayConstIterator: the member, the protected constructor the array uses, the
// destructor, the comparison, the dereference and the increment)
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


// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: the constructors and their parameters,
// the destructor, begin, end, operator[], AddUninitialized, Add, Clear and InitialReserve)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    BSTArray(unsigned int aiReserveSize) { InitialReserve(aiReserveSize); }
    ~BSTArray() { Clear(true); }

    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : this->QBuffer()); }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : this->QBuffer() + size);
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

    bool InitialReserve(unsigned int aiReserveSize)
    {
        return BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<TAllocator>(this), aiReserveSize, sizeof(T));
    }
};

// BSScrapArrayAllocator is the shared header's scrap-heap allocator (BSScrapArray.h).

// src: PDB 1.10.155 (class template BSScrapArray: the base, the constructors and their parameter)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
    BSScrapArray(unsigned int auiReserveSize) : BSTArray<T, BSScrapArrayAllocator>(auiReserveSize) {}
};



// src: PDB 1.10.155 (policy tag template parameter and BSTSmartPointer)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155 (member, GetPtr and operator->)
template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* GetPtr() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};


// src: PDB 1.10.155 (class, base, GetFollowerExtra, members; the size, 0x28)
class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    ExtraFollower* GetFollowerExtra();

    BaseExtraList ExtraData;    // 0x08
    BSReadWriteLock ExtraRWLock; // 0x20
};

// src: PDB 1.10.155 (class, base, member, the nested struct FollowerInfo with its members; the size, 0x30)
class ExtraFollower : public BSExtraData
{
public:
    struct FollowerInfo
    {
        BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor; // 0x00
        float fIntendedFollowDistance;                                 // 0x04
    };

    BSTArray<FollowerInfo, BSTArrayHeapAllocator> ActorFollowerArray; // 0x18
};

// src: PDB 1.10.155 (class template over its event: Notify)
template <class TEvent>
class BSTEventSource
{
public:
    // src: PC_PDB_2019 0x140164320 (Notify over PickRefStateChangedEvent)
    void Notify(const TEvent& arEvent);

    BSSpinLock mLock;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<TEvent>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
};

// src: PDB 1.10.155 (class template, the buffer, the flag, the constructors and their parameter, the accessors)
template <class T>
class BSTOptional
{
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(T&& arValue) : hasValue(false)
    {
        new (&AlignedBuffer) T(static_cast<T&&>(arValue));
        hasValue = true;
    }

    bool QHasValue() const { return hasValue; }
    T& QValue() { return *&AlignedBuffer; }
    const T& QValue() const { return *&AlignedBuffer; }

    std::_Align_type<char, sizeof(T)> AlignedBuffer; // 00
    bool hasValue;                                 // 01 for bool
};

// src: PDB 1.10.155 (class template over its value: the optional member and its constructors)
template <class T>
class BSTValueEvent
{
public:
    BSTValueEvent() {}
    BSTValueEvent(T&& arEventValue) : OptionalValue(static_cast<T&&>(arEventValue)) {}

    BSTOptional<T> OptionalValue; // 00
};

// src: PDB 1.10.155 (class, the value-event base, the default constructor)
struct PickRefStateChangedEvent : public BSTValueEvent<bool>
{
    PickRefStateChangedEvent() : BSTValueEvent<bool>(true) {}
};

// src: PDB 1.10.155 (struct BSTSingletonSDMOpStaticBuffer: the static-buffer operation the singleton is parameterised on)
template <class T>
struct BSTSingletonSDMOpStaticBuffer
{
};

// src: PDB 1.10.155 (struct BSTSDMTraits: the singleton's type and its operation)
template <class T, class TOperation>
struct BSTSDMTraits
{
    typedef T Type;
    typedef TOperation Operation;
};

// src: PDB 1.10.155 (struct BSTSingletonSDMBase: the traits base and the private operation base)
template <class TTraits>
struct BSTSingletonSDMBase : public TTraits, private TTraits::Operation
{
    static typename TTraits::Type*& QInstancePtr();
    static bool QInitialized() { return QInstancePtr() != 0; }
    template <class TArg>
    static void InitSDM(TArg aArg1);
    static typename TTraits::Type& QInstance() { return *QInstancePtr(); }
};

// src: PDB 1.10.155 (struct BSTSingletonSDM: the singleton base, its lazy construction InitSDM and its instance accessor
// QInstance; their bodies for the one instance this text uses follow the externs)
template <class T, template <class> class TOperations>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, TOperations<T> > >
{
    template <class TArg>
    static void InitSDM(TArg aArg1)
    {
        BSTSingletonSDMBase<BSTSDMTraits<T, TOperations<T> > >::InitSDM(aArg1);
    }

    static T& QInstance() { return BSTSingletonSDMBase<BSTSDMTraits<T, TOperations<T> > >::QInstance(); }
};

// src: PDB 1.10.155 (class, the nested KillSDMEventSource and EventSource, member EventSourceSDMKiller; the size, 0x68)
class BSTGlobalEvent : public BSTSingletonSDM<BSTGlobalEvent, BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~BSTGlobalEvent();

    struct KillSDMEvent
    {
    };

    class KillSDMEventSource : public BSTEventSource<KillSDMEvent>
    {
    };

    KillSDMEventSource EventSourceSDMKiller; // 10

    template <class TEvent>
    class EventSource : public BSTSingletonSDM<EventSource<TEvent>, ::BSTSingletonSDMOpStaticBuffer>,
                        public BSTEventSink<KillSDMEvent>,
                        public BSTEventSource<TEvent>
    {
    public:
        // src: PDB 1.10.155 (the constructor and its parameter)
        EventSource(KillSDMEventSource* apKiller);
    };
};

extern BSTGlobalEvent* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern BSTGlobalEvent::EventSource<PickRefStateChangedEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;
extern BSTGlobalEvent::EventSource<PickRefStateChangedEvent> BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent;

// src: PDB 1.10.155 (the static pointer and storage for the event source used here)
template <class TTraits>
inline typename TTraits::Type*& BSTSingletonSDMBase<TTraits>::QInstancePtr()
{
    return BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;
}

template <class TTraits>
template <class TArg>
inline void BSTSingletonSDMBase<TTraits>::InitSDM(TArg aArg1)
{
    if (!QInitialized())
        QInstancePtr() = new (&BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PickRefStateChangedEvent) typename TTraits::Type(aArg1);
}

// src: PDB 1.10.155 (class, the bases up to 0xb8 in the PDB's order, the members; the size, 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;     // 0xb8
    OBJ_REFR data;                  // 0xc0
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    BGSInventoryList* pInventoryList; // 0xf8
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList; // 0x100
    unsigned short usRefScale;   // 0x108
    unsigned char eModelState;   // 0x10a
    bool bPredestroyed;          // 0x10b
};

// src: PDB 1.10.155 (class, base, the bit fields, GetStance and DoGetMoveModeBits with its parameter; the size, 0x10)
class ActorState : public IMovementState
{
public:
    unsigned int nMoveMode : 14;        // 0x08, bit 0
    unsigned int nFlyState : 3;         // bit 14
    unsigned int nLifeState : 4;        // bit 17
    unsigned int nKnockState : 4;       // bit 21
    unsigned int nMeleeAttackState : 3; // bit 25
    unsigned int bTalkingToPlayer : 1;  // bit 28
    unsigned int bForceRun : 1;         // bit 29
    unsigned int bForceSneak : 1;       // bit 30
    unsigned int bHeadTracking : 1;     // bit 31
    unsigned int bReanimating : 1;      // 0x0c, bit 0
    unsigned int nWeaponState : 3;      // bit 1
    unsigned int bWantBlocking : 1;     // bit 4
    unsigned int bFlightBlocked : 1;    // bit 5
    unsigned int nRecoil : 2;           // bit 6
    unsigned int bAllowFlying : 1;      // bit 8
    unsigned int bStaggered : 1;        // bit 9
    unsigned int bInWrongProcessLevel : 1; // bit 10
    unsigned int nStance : 3;           // bit 11
    unsigned int nGunState : 4;         // bit 14
    unsigned int nInteractingState : 2; // bit 18
    unsigned int bHeadTrackRotation : 1; // bit 20
    unsigned int bInSyncAnim : 1;       // bit 21

    bool GetSneaking() const { return GetStance() == STANCE_SNEAKING; }
    bool GetSwimming() const { return DoGetMoveModeBits(0x400); }
    ACTOR_STANCE GetStance() const { return static_cast<ACTOR_STANCE>(nStance); }

protected:
    bool DoGetMoveModeBits(unsigned short asBits) const;
};

// src: PDB 1.10.155 (class, bases, the members used; the size, 0x490)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    // src: PC_PDB_2019 0x140db85b0 (SetSneaking with its parameter)
    virtual bool SetSneaking(bool abSneaking);
    // src: PC_PDB_2019 0x140024370 (IsOnMount)
    bool IsOnMount() const;
    bool IsSneaking() const;
    // src: PC_PDB_2019 0x140d7f980 (EvaluatePackage with its parameters)
    void EvaluatePackage(bool abImmediate, bool abResetAI);
};

namespace PowerArmor
{
    // src: PC_PDB_2019 0x1409cc980 (QActorInPowerArmor with its parameter)
    bool QActorInPowerArmor(const Actor& arActor);
}

// src: PC_PDB_2019 0x1400243e0
inline bool Actor::IsSneaking() const
{
    return (GetSneaking() && (!GetSwimming() || PowerArmor::QActorInPowerArmor(*this)) && !IsOnMount()) ? true : false;
}

// src: PDB 1.10.155 (class, bases; the size, 0xe10)
class PlayerCharacter : public Actor
{
protected:
    // src: PC_PDB_2019 0x140ebf4a0 (SetSneaking with its parameter)
    virtual bool SetSneaking(bool abSneaking);

public:
    // src: PC_PDB_2019 0x140eb2ea0 (ShowStealthMeter with its parameter)
    void ShowStealthMeter(float afDelta);
};

bool PlayerCharacter::SetSneaking(bool abSneaking)
{
    bool bSneakingChanged = abSneaking != IsSneaking();
    bool bResult = Actor::SetSneaking(abSneaking);

    if (bSneakingChanged)
    {
        BSScrapArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > > followerArrayA(2);

        {
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> readLock(spExtraList->ExtraRWLock);
            ExtraFollower* pFollowerExtra = spExtraList->GetFollowerExtra();
            if (pFollowerExtra)
            {
                for (auto& rFollowerInfo : pFollowerExtra->ActorFollowerArray)
                    followerArrayA.Add(rFollowerInfo.hActor);
            }
        }

        for (auto& rFollowerHandle : followerArrayA)
        {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spfollower(rFollowerHandle);
            if (spfollower)
                spfollower->EvaluatePackage(false, false);
        }
    }

    // Q14: the pick-ref state event (value true) is a named local; the PDB lists no local for it.
    PickRefStateChangedEvent pickRefStateChangedEvent;
    if (!BSTGlobalEvent::EventSource<PickRefStateChangedEvent>::QInitialized())
        BSTGlobalEvent::EventSource<PickRefStateChangedEvent>::InitSDM(&BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->EventSourceSDMKiller);
    BSTGlobalEvent::EventSource<PickRefStateChangedEvent>::QInstance().Notify(pickRefStateChangedEvent);

    ShowStealthMeter(0.0f);
    return bResult;
}
