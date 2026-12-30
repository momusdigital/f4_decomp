#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <windows.h>
#include <new>
#include <xmmintrin.h>
#include "ActorValueOwner.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "ACTOR_CRITICAL_STAGE.h"
#include "AITimeStamp.h"
#include "ActorState.h"
#include "ActorValueStorage.h"
#include "BSNonReentrantSpinLock.h"
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"
#include "BSTSmallArray_SpellItem_1.h"
#include "BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount.h"
#include "BSTSmartPointer_MovementControllerNPC_BSTSmartPointerIntrusiv_ceab66.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "MagicTarget.h"
#include "Modifiers.h"
#include "AIProcess.h"
#include "shared/IMovementPlayerControlsFilter.h"
#include "types/ActorMagicCaster.h"
#include "types/ActorMover.h"
#include "types/BGSDialogueBranch.h"
#include "types/BGSKeyword.h"
#include "types/BGSActorCellEvent.h"
#include "types/BGSInstancedQuestObjective.h"
#include "types/BGSLocation.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "enums/PLAYER_ACTION.h"

// Private copies of NiPoint3A, OBJ_REFR, TESObjectREFR and Actor (include/NiPoint3A.h has no 16-byte alignment; the
// PDB layouts align it: OBJ_REFR is 16-aligned and PlayerCharacter pads before each NiPoint3A member).
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    // the engine copies its aligned points as one 16-byte SSE move
    NiPoint3A& operator=(const NiPoint3A& aRhs) { _mm_store_ps(&x, _mm_load_ps(&aRhs.x)); return *this; }

    unsigned char pad_000c[0x4];
};

class TESBoundObject;

struct __declspec(align(16)) OBJ_REFR
{
    NiPoint3A Angle;   // 0x0
    NiPoint3A Location;   // 0x10
    TESBoundObject* pObjectReference;   // 0x20
};

namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}
class BGSInventoryList;
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
class ExtraDataList;
struct LOADED_REF_DATA;
class TESObjectCELL;
namespace BGSInventoryListEvent {
    struct Event;
}
template<class T0, template<class> class T1> class BSTSmartPointer;
template<class T0> struct BSTSmartPointerIntrusiveRefCount;

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    // virtual list not emitted: no vftable symbol for TESObjectREFR in the symbol map
    TESObjectCELL* pParentCell;   // 0xb8
    OBJ_REFR data;   // 0xc0
    LOADED_REF_DATA* pLoadedData;   // 0xf0
    BGSInventoryList* pInventoryList;   // 0xf8
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;   // 0x100
    unsigned short usRefScale;   // 0x108
    unsigned char eModelState;   // 0x10a
    bool bPredestroyed;   // 0x10b
    unsigned char pad_010c[0x4];
};

struct ActorCPMEvent;
struct BSMovementDataChangedEvent;
struct BSSubGraphActivationUpdate;
class BSTransformDeltaEvent;
class BipedAnim;
struct CastPowerItem;
class CombatController;
class MagicItem;
class MovementControllerNPC;
class MovementMessageUpdateRequestImmediate;
class Perks;
class SpellItem;
class TESFaction;
class TESForm;
class TESPackage;
class TESRace;
class bhkCharacterMoveFinishEvent;
class bhkCharacterStateChangeEvent;
class bhkNonSupportContactEvent;
namespace PerkValueEvents {
    struct PerkEntryUpdatedEvent;
    struct PerkValueChangedEvent;
}
template<class T0, int V1> class BSTSmallArray;
template<class T0, template<class> class T1> class BSTSmartPointer;
template<class T0> struct BSTSmartPointerIntrusiveRefCount;
template<int V0, int V1> class BSUntypedPointerHandle;

class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>, public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>, public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>, public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>, public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
public:
    // virtual list not emitted: no vftable symbol for Actor in the symbol map
    __declspec(align(4)) unsigned char m_uFlags[0x4];   // 0x2d0: NiTFlags<unsigned int,Actor> (bytes: its template argument names a nested type of this class, a definition cycle)
    float fUpdateTargetTimer;   // 0x2d4
    NiPoint3 EditorLocCoord;   // 0x2d8
    NiPoint3 EditorLocRot;   // 0x2e4
    TESForm* pEditorLocForm;   // 0x2f0
    BGSLocation* pEditorLocation;   // 0x2f8
    AIProcess* pCurrentProcess;   // 0x300
    ActorMover* pActorMover;   // 0x308
    BGSKeyword* pSpeakingAnimArchType;   // 0x310
    BSTSmartPointer<MovementControllerNPC, ::BSTSmartPointerIntrusiveRefCount> spMovementController;   // 0x318
    TESPackage* pInitialPackage;   // 0x320
    CombatController* pCombatController;   // 0x328
    TESFaction* pVendorFaction;   // 0x330
    ActorValueStorage AVStorage;   // 0x338
    BGSDialogueBranch* pExclusiveBranch;   // 0x370
    ACTOR_CRITICAL_STAGE eCriticalStage;   // 0x378
    BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > hDialogueItemTarget;   // 0x37c
    BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > hCurrentCombatTarget;   // 0x380
    BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> > hMyKiller;   // 0x384
    float fCheckMyDeadBodyTimer;   // 0x388
    float fVoiceTimer;   // 0x38c
    float fVoiceLengthTotal;   // 0x390
    float fUnderWaterTimer;   // 0x394
    int iThiefCrimeStamp;   // 0x398
    int iActionValue;   // 0x39c
    float fTimeronAction;   // 0x3a0
    AITimeStamp fCalculateVendorFactionTimer;   // 0x3a4
    unsigned int iIntimidateBribeDayStamp;   // 0x3a8
    float fEquippedWeight;   // 0x3ac
    BSTSmallArray<SpellItem *,1> AddedSpellsA;   // 0x3b0
    ActorMagicCaster* pMagicCastersA[4];   // 0x3c8
    MagicItem* pSelectedSpell[4];   // 0x3e8
    CastPowerItem* pCastPowerItems;   // 0x408
    TESForm* pSelectedPower;   // 0x410
    TESRace* pRace;   // 0x418
    Perks* pPerks;   // 0x420
    BSTSmartPointer<BipedAnim, ::BSTSmartPointerIntrusiveRefCount> spBiped;   // 0x428
    BSNonReentrantSpinLock AddingToOrRemovingFromScene;   // 0x430
    BSReadWriteLock PerkArrayLock;   // 0x434
    unsigned int uiFlags;   // 0x43c
    unsigned int uiMoreFlags;   // 0x440
    Modifiers HealthModifiers;   // 0x444
    Modifiers ActionPointsModifiers;   // 0x450
    Modifiers StaminaModifiers;   // 0x45c
    Modifiers RadsModifiers;   // 0x468
    float fLastUpdate;   // 0x474
    unsigned int iLastSeenTime;   // 0x478
    float fArmorRating;   // 0x47c
    float fArmorBaseFactorSum;   // 0x480
    unsigned int nVisFlags : 4;   // 0x484
    bool bRaceSwitchPending : 1;   // 0x488
    char cSoundCallBackSet;   // 0x489
    bool bTrespassing;   // 0x48a
    unsigned char pad_048b[0x5];
};

#include "AITimeStamp.h"
#include "BSPointerHandle.h"
#include "BSScrapArray.h"
#include "BSSimpleList.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "MemoryManager.h"
#include "NiPoint3.h"



class TESClass : public TESForm {};
class TESQuest;
class TESQuestStage;
class TESQuestStageItem;
class TESFaction : public TESForm {};
class TESWorldSpace : public TESForm {};
class TESRace;
class BGSTextureSet : public TESForm {};
class BGSScene : public TESForm {};
class TESObjectWEAP : public TESForm {};
class TESActorBase : public TESForm {};
class TeleportPath;
class CombatGroup;
class Crime;
class DialoguePackage;
class NiAVObject;
class PlayerAutoAimActorEvent;
class PlayerCommandTypeEvent;
class BGSActorDeathEvent;
class PositionPlayerEvent;
class PickRefUpdateEvent;
class MenuOpenCloseEvent;
class MenuModeChangeEvent;
class UserEventEnabledEvent;
class OtherEventEnabledEvent;
class TESHitEvent;

class TESQuestStage
{
public:
    TESQuestStageItem* GetStageItem(unsigned char aucIndex) const;
};

class TESQuest : public TESForm
{
public:
    TESQuestStage* GetStage(unsigned short ausStage) const;
};

class TESNPC : public TESActorBase
{
public:
    void ReplaceInvalidFacePresets(bool abForce);
    void RemoveInvalidHeadParts(bool abForce, bool abRemoveInvalid, bool abReplace);
};

namespace BGSCharacterTint
{
    namespace Template
    {
        class Groups;
    }
    class Entries
    {
    public:
        void LoadGame(const Template::Groups* apGroups, BGSLoadFormBuffer* apBuffer, unsigned int auiVersion);
    };
}

struct FaceRelatedData
{
    BGSCharacterTint::Template::Groups* pTintGroups;
};

class TESRace : public TESForm
{
public:
    unsigned char pad_0020[0x678];
    FaceRelatedData* pFaceRelatedData[2];   // 0x698
};

class PLAYER_TARGET_LOC
{
public:
    void LoadData(BGSLoadFormBuffer* apBuffer);
    unsigned char pad_0000[0x60];
};


class EquippedItem
{
public:
    void LoadGame(BGSLoadFormBuffer* apBuffer);
    unsigned char pad_0000[0x28];
};

template <class T1, class T2> struct BSTTuple
{
    BSTTuple() {}
    BSTTuple(const T1& aFirst, const T2& aSecond) : first(aFirst), second(aSecond) {}
    BSTTuple(const BSTTuple& aRhs) : first(aRhs.first), second(aRhs.second) {}
    T1 first;
    T2 second;
};

template <> class BSTArray<BSTTuple<NiPoint3, AITimeStamp>, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
};

template <> class BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(BGSInstancedQuestObjective* apItem) : pItem(apItem) {}
        ~iterator() {}
        bool operator!=(const iterator& aRhs) const { return pItem != aRhs.pItem; }
        BGSInstancedQuestObjective* operator->() const { return pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        BGSInstancedQuestObjective* pItem;
    };

    bool SetSize(unsigned int auiSize);
    BGSInstancedQuestObjective* GetData() { return static_cast<BGSInstancedQuestObjective*>(data); }
    BGSInstancedQuestObjective& operator[](unsigned int auiIndex) { return GetData()[auiIndex]; }
    iterator begin() { return iterator(!size ? nullptr : GetData()); }
    iterator end() { return iterator(!size ? nullptr : GetData() + size); }
    iterator erase(const iterator& aIter)
    {
        unsigned int uiIndex = static_cast<unsigned int>(aIter.pItem - GetData());
        if (size == 1) {
            if (data) {
                size = 0;
                return iterator(nullptr);   // Q14: the cleared array returns its null end at once (the game jumps straight back to the loop)
            }
        } else {
            MoveItems(data, uiIndex, uiIndex + 1, size - uiIndex - 1, sizeof(BGSInstancedQuestObjective));
            --size;
        }
        return iterator(!size ? nullptr : GetData() + uiIndex);
    }
};

template <> class BSTArray<EquippedItem, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
};

template <> class BSTArray<unsigned int, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    unsigned int& operator[](unsigned int auiIndex) { return static_cast<unsigned int*>(data)[auiIndex]; }
    void SetSize(unsigned int auiSize)
    {
        if (auiSize && auiSize != size && auiSize > capacity) {
            bool bOk = !capacity ? Allocate(auiSize, sizeof(unsigned int)) : Reallocate(auiSize, size, 0, 0, sizeof(unsigned int));
            if (!bOk)
                return;
        }
        size = auiSize;
    }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// The engine's handle class has a user-provided copy constructor; the shared header leaves its copy implicit.
struct CopiedRefHandle : public ObjectRefHandle
{
    CopiedRefHandle() {}
    CopiedRefHandle(const ObjectRefHandle& aRhs) { iBits = aRhs.iBits; }
    CopiedRefHandle(const CopiedRefHandle& aRhs) { iBits = aRhs.iBits; }
};
typedef BSTTuple<CopiedRefHandle, float> ExpiringRef;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned int auiData, unsigned int auiStart);
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiStart);
}

template <class K, class V> struct BSTScatterTableDefaultKVStorage;

template <class K, class V, template <class, class> class S> struct BSTScatterTableEntry
{
    BSTScatterTableEntry(const K& aKey, const V& aValue, BSTScatterTableEntry* apNext) : key(aKey), value(aValue), pNext(apNext) {}
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K> struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(K aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey, 0);
        return uiHash;
    }
};

template <class K> struct BSTScatterTableDefaultHashPolicy<K*>
{
    unsigned int operator()(K* aKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(aKey), 0);
        return uiHash;
    }
};

template <class E> struct BSTScatterTableHeapAllocator
{
    unsigned __int64 uiPad00;
    E* pEntries;
};

template <class K, class V, template <class, class> class S, class H, class A, unsigned int N> struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V value_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef H hash_type;
    typedef A allocator_type;
};

template <class Traits> class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    unsigned int uiPad00;
    unsigned int uiSize;        // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiLastFree;    // 0x0c
    entry_type* pSentinel;      // 0x10
    typename Traits::allocator_type Allocator;   // 0x18

    bool Insert(key_type aKey, const value_type& aValue);
    bool InsertKeyRef(const key_type& aKey, const value_type& aValue);   // Q14: the unsigned int tables take the key by reference; by value the call is not inlined
    bool InsertHashed(const key_type& aKey, unsigned int auiHash, const value_type& aValue);   // Q14: the faction tables hash the loaded pointer and take a copy of it as the key

private:
    void Rehash();
};

template <class Traits> class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    // Q14: SetAt is split into GetFreeEntry and InsertCollision so that Visual C++ 2012 inlines it
    entry_type* GetFreeEntry(entry_type* apEntries, unsigned int auiMask)
    {
        entry_type* pFree = nullptr;
        unsigned int uiFreeCount = this->uiFree;
        if (!uiFreeCount)
            return pFree;
        do {
            this->uiLastFree = (this->uiLastFree - 1) & auiMask;
            if (!apEntries[this->uiLastFree].pNext)
                pFree = &apEntries[this->uiLastFree];
        } while (!pFree);
        this->uiFree = uiFreeCount - 1;
        return pFree;
    }

    void InsertCollision(entry_type* apEntries, entry_type* apEntry, entry_type* apFree, const key_type& aKey, const value_type& aValue)
    {
        entry_type* pHome = &apEntries[typename Traits::hash_type()(apEntry->key) & (this->uiSize - 1)];
        if (apEntry == pHome) {
            new (apFree) entry_type(aKey, aValue, apEntry->pNext);
            apEntry->pNext = apFree;
        } else {
            entry_type* pPrev = pHome;
            while (pPrev->pNext != apEntry)
                pPrev = pPrev->pNext;
            memcpy_s(apFree, sizeof(entry_type), apEntry, sizeof(entry_type));
            pPrev->pNext = apFree;
            new (apEntry) entry_type(aKey, aValue, this->pSentinel);
        }
    }

    template <class F> bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& aKey, const value_type& aValue, F& aFunctor)
    {
        if (!apEntries)
            return false;
        unsigned int uiMask = this->uiSize - 1;
        entry_type* pEntry = &apEntries[auiHash & uiMask];
        if (!pEntry->pNext) {
            new (pEntry) entry_type(aKey, aValue, this->pSentinel);
            --this->uiFree;
            return true;
        }
        entry_type* pIter = pEntry;
        do {
            if (pIter->key == aKey) {
                pIter->value = aValue;
                return true;
            }
            pIter = pIter->pNext;
        } while (pIter != this->pSentinel);
        entry_type* pFree = GetFreeEntry(apEntries, this->uiSize - 1);
        if (!pFree)
            return false;
        InsertCollision(apEntries, pEntry, pFree, aKey, aValue);
        return true;
    }
};

template <class Traits> inline bool BSTScatterTableBase<Traits>::InsertKeyRef(const key_type& aKey, const value_type& aValue)
{
    BSTScatterTableKernel<Traits>* pKernel = static_cast<BSTScatterTableKernel<Traits>*>(this);
    typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor functor;
    unsigned int uiHash = typename Traits::hash_type()(aKey);
    while (!pKernel->SetAt(Allocator.pEntries, uiHash, aKey, aValue, functor))
        Rehash();
    return true;
}

template <class Traits> inline bool BSTScatterTableBase<Traits>::InsertHashed(const key_type& aKey, unsigned int auiHash, const value_type& aValue)
{
    BSTScatterTableKernel<Traits>* pKernel = static_cast<BSTScatterTableKernel<Traits>*>(this);
    typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor functor;
    while (!pKernel->SetAt(Allocator.pEntries, auiHash, aKey, aValue, functor))
        Rehash();
    return true;
}

template <class Traits> inline bool BSTScatterTableBase<Traits>::Insert(key_type aKey, const value_type& aValue)
{
    BSTScatterTableKernel<Traits>* pKernel = static_cast<BSTScatterTableKernel<Traits>*>(this);
    typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor functor;
    unsigned int uiHash = typename Traits::hash_type()(aKey);
    while (!pKernel->SetAt(Allocator.pEntries, uiHash, aKey, aValue, functor))
        Rehash();
    return true;
}

template <class K, class V> struct BSTDefaultScatterTable
{
    typedef BSTScatterTableKernel<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > type;
};

template <class K, class V, template <class, class> class T> class BSTHashMap
{
public:
    unsigned __int64 uiPad00;
    typename T<K, V>::type Table;   // 0x08
};

struct CrimeGoldStruct
{
    CrimeGoldStruct() : fNonViolentCur(0), fViolentCur(0), fNonViolentInfamy(0), fViolentInfamy(0) {}


    float fNonViolentCur;
    float fViolentCur;
    float fNonViolentInfamy;
    float fViolentInfamy;
};

struct StolenItemValueStruct
{
    StolenItemValueStruct() : iStolenValueNoCrime(0), iStolenValueCrime(0) {}
    int iStolenValueNoCrime;
    int iStolenValueCrime;
};

struct FriendshipFactionsStruct
{

    unsigned short usFriendCounts[4];
};

struct SayOnceTimeStampStruct
{
    SayOnceTimeStampStruct() : uiTimeStamp(0), fExpiration(0) {}
    unsigned int uiTimeStamp;
    float fExpiration;
};

// Q14: the const TESFaction* instances of SetAt are declared only, so their calls stay out of line
typedef BSTDefaultScatterTable<const TESFaction*, CrimeGoldStruct>::type CrimeGoldKernel;
typedef BSTDefaultScatterTable<const TESFaction*, StolenItemValueStruct>::type StolenItemKernel;
typedef BSTDefaultScatterTable<const TESFaction*, FriendshipFactionsStruct>::type FriendshipKernel;
template <> template <> bool CrimeGoldKernel::SetAt<CrimeGoldKernel::NoOpPreviousValueFunctor>(entry_type*, unsigned int, const key_type&, const value_type&, NoOpPreviousValueFunctor&);
template <> template <> bool StolenItemKernel::SetAt<StolenItemKernel::NoOpPreviousValueFunctor>(entry_type*, unsigned int, const key_type&, const value_type&, NoOpPreviousValueFunctor&);
template <> template <> bool FriendshipKernel::SetAt<FriendshipKernel::NoOpPreviousValueFunctor>(entry_type*, unsigned int, const key_type&, const value_type&, NoOpPreviousValueFunctor&);

// The game inlines the lock acquisition here; the shared BSSpinLock header declares BSSpinLock::Lock out of line.
// The spin-then-sleep wait of the engine's spin locks: yields for the first 10000 tries, then sleeps a millisecond per try.
struct SpinWait
{
    unsigned int uiSleepCount;

    SpinWait() : uiSleepCount(0) {}

    void Wait()
    {
        if (uiSleepCount < 10000) {
            ++uiSleepCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

inline void AcquireSpinLock(BSSpinLock& aLock)
{
    unsigned int uiThread = GetCurrentThreadId();
    if (aLock.owningThread == uiThread) {
        _InterlockedIncrement((&aLock.lockCount));
    } else {
        SpinWait wait;
        while (_InterlockedCompareExchange((&aLock.lockCount), 1, 0) != 0)
            wait.Wait();
        aLock.owningThread = uiThread;
        _mm_mfence();
    }
}

struct SpinLockGuard
{
    explicit SpinLockGuard(BSSpinLock& aLock) : pLock(&aLock) { AcquireSpinLock(aLock); }
    ~SpinLockGuard() { pLock->Unlock(); }
    BSSpinLock* pLock;
};

inline bool operator==(const ActorHandle& aLeft, const ActorHandle& aRight) { return aLeft.iBits == aRight.iBits; }

template <class T> class BSTValueEventSource
{
public:
    virtual ~BSTValueEventSource();
    void BroadcastEvent();

    ActorHandle Value;   // 0x08
    bool bHasValue;      // 0x0c
    BSSpinLock Lock;     // 0x10

    bool IsValue(const ActorHandle& aValue) const { return bHasValue && Value == aValue; }

    bool SetValueIfDifferent(const ActorHandle& aValue)
    {
        SpinLockGuard guard(Lock);
        bool bDifferent = !IsValue(aValue);
        if (bDifferent) {
            Value = aValue;
            if (!bHasValue)
                bHasValue = true;
        }
        if (bDifferent)
            BroadcastEvent();
        return bDifferent;
    }
};


class TaskQueueInterface
{
public:
    void QueueShow1stPerson(bool abShow);
};
class PlayerRegionState
{
public:
    void LoadGame(BGSLoadFormBuffer* apBuffer);
};
class PlayerCamera
{
public:
    void LoadGame(BGSLoadFormBuffer* apBuffer);
};
class CombatManager
{
public:
    CombatGroup* GetCombatGroup(unsigned int auiGroupID);
};
namespace PackageNS
{
    enum CRIME_TYPE
    {
        CRIME_NONE = -1
    };
}
class ProcessLists
{
public:
    Crime* GetCrimeByIndex(PackageNS::CRIME_TYPE aeType, unsigned short ausIndex);
};
class TESDataHandler
{
public:
    bool CheckModsLoaded(bool abShowError);
};
namespace RadioManager
{
    void TunePlayerRadio(float afFrequency, bool abForce);
}
void SetCameraShakeData(float afMult, float afCurrentTime);

extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern PlayerRegionState* BSTSingletonSDMBase_pinstanceS_PlayerRegionState;
extern CombatManager* BSTSingletonSDMBase_pinstanceS_CombatManager;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern bool bStartPipboyLight;
extern bool RadioEnableQueued;
extern ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;

// Real names, not declared in the shared headers yet
TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);                                   // TESForm::GetFormByNumericID
void Actor_LoadGame(Actor* apThis, BGSLoadFormBuffer* apBuffer);                   // Actor::LoadGame
TESActorBase* Actor_GetActorBase(const Actor* apThis);                                 // Actor::GetActorBase
unsigned int Actor_GetSex(const Actor* apThis);                                  // Actor::GetSex
void Actor_Reset3D(Actor* apThis, bool abA, unsigned int auiB, bool abC, unsigned int auiD);   // Actor::Reset3D
ObjectRefHandle* BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ObjectRefHandle* apResult, TESObjectREFR* apRef);  // BSPointerHandleManagerInterface<TESObjectREFR>::CreateHandle (returns through apResult)
ActorHandle* BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(ActorHandle* apResult, Actor* apActor);                 // BSPointerHandleManagerInterface<Actor>::CreateHandle (returns through apResult)
void SetMapMarkerHelper(const NiPoint3& aLoc, TESForm* apForm, ObjectRefHandle& ahMarker, TeleportPath*& apPath);   // SetMapMarkerHelper
void ActorMagicCaster_LoadReticuleController(BGSLoadFormBuffer* apBuffer);                                  // ActorMagicCaster::LoadReticuleController
void AITimeStamp_LoadGame(AITimeStamp* apThis, BGSLoadGameBuffer* apBuffer);              // AITimeStamp::LoadGame
void TESObjectREFR_LoadInventory(TESObjectREFR* apThis, BGSLoadFormBuffer* apBuffer);          // TESObjectREFR::LoadInventory

template <class T> inline unsigned int BSTArrayAdd(BSTArray<T, BSTArrayHeapAllocator>& aArray, const T& aItem)
{
    unsigned int uiIndex;
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&aArray);
        uiIndex = aArray.AddUninitialized(functor, aArray.capacity, sizeof(T));
    }
    if (uiIndex != 0xffffffff) {
        T* pSlot = &static_cast<T*>(aArray.data)[uiIndex];
        if (pSlot)
            new (pSlot) T(aItem);
    }
    return uiIndex;
}

template <class T> inline void BSTArrayReserve(BSTArray<T, BSTArrayHeapAllocator>& aArray, unsigned int auiSize)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&aArray);
    aArray.SetAllocSize(functor, aArray.capacity, auiSize, sizeof(T));
}

// Quest log node with a class operator new on the engine heap; new checks the result for null before constructing.
struct QuestLogNode : public BSSimpleList<TESQuestStageItem*>
{
    QuestLogNode(TESQuestStageItem* apItem)
    {
        m_item = apItem;
        m_pkNext = nullptr;
    }
    static void* operator new(size_t auiSize) throw() { return MemoryManager::Instance().Allocate(auiSize, 0, false); }   // Q14: throw(), so new tests the block for null before constructing, as the game does
    static void operator delete(void*) {}
};

template <class T> inline T* LoadFormPointer(BGSLoadFormBuffer* apBuffer)
{
    unsigned int uiFormID = 0;
    apBuffer->LoadFormID(uiFormID);
    return dynamic_cast<T*>(TESForm_GetFormByNumericID(uiFormID));
}

inline bool LoadBool(BGSLoadFormBuffer* apBuffer)
{
    bool b;
    apBuffer->LoadDataEndian(&b, 1, 1);
    return b;
}
template <class T> inline T LoadValue(BGSLoadFormBuffer* apBuffer)
{
    T value;
    apBuffer->LoadDataEndian(&value, sizeof(T), sizeof(T));
    return value;
}

inline ObjectRefHandle GetRefHandle(TESObjectREFR* apRef)
{
    ObjectRefHandle hResult;
    if (apRef && !(apRef->m_uiRefCount & 0x3ff))
        hResult = BSUntypedPointerHandle_21_5_hNull;
    else
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&hResult, apRef);
    return hResult;
}

inline ActorHandle GetActorHandle(Actor* apActor)
{
    ActorHandle hResult;
    if (apActor && !(apActor->m_uiRefCount & 0x3ff))
        hResult.iBits = BSUntypedPointerHandle_21_5_hNull.iBits;
    else
        BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&hResult, apActor);
    return hResult;
}

class BSPathingSolution;
class ImageSpaceModifierInstanceDOF;
class BGSNote;
class NiNode;
class AlchemyItem;
class BSLight;
class NiLight;
class PlayerCharacter : public Actor,
                        public BSTEventSink<MenuOpenCloseEvent>,
                        public BSTEventSink<MenuModeChangeEvent>,
                        public BSTEventSink<UserEventEnabledEvent>,
                        public BSTEventSink<OtherEventEnabledEvent>,
                        public BSTEventSink<TESHitEvent>,
                        public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>,
                        public IMovementPlayerControlsFilter,
                        public BSTEventSource<BGSActorCellEvent>,
                        public BSTEventSource<BGSActorDeathEvent>,
                        public BSTEventSource<PositionPlayerEvent>,
                        public BSTEventSource<PickRefUpdateEvent>
{
public:
    struct PlayerActionObject
    {
        float fTimer;
        ObjectRefHandle hRef;
        int eNext;
    };

    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    // TESObjectREFR and Actor slots 74-139, not modelled in the shared headers yet
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual NiAVObject* Get3D() const;   // slot 140 (+0x460); name inferred: a non-null result is followed by Reset3D
    void SetLastUsedPowerArmor(const ObjectRefHandle& ahPowerArmor);

    BSSpinLock ActorToDisplayOnHUDLock;   // 0x628
    BSSpinLock QuestTargetLock;   // 0x630
    BSTHashMap<const TESFaction*, CrimeGoldStruct, BSTDefaultScatterTable> CrimeGoldMap;   // 0x638
    BSTHashMap<const TESFaction*, StolenItemValueStruct, BSTDefaultScatterTable> StolenItemValueMap;   // 0x668
    unsigned char CoverData[0x2c];   // 0x698
    ObjectRefHandle hCommandWaitMarker;   // 0x6c4
    BSTHashMap<const TESFaction*, FriendshipFactionsStruct, BSTDefaultScatterTable> FactionOwnerFriendsMap;   // 0x6c8
    unsigned char pad_06f8[0x8];
    NiPoint3A LastKnownGoodPosition;   // 0x700
    NiPoint3A LastKnownGoodNavmeshPosition;   // 0x710
    NiPoint3 BulletAutoAim;   // 0x720
    NiPoint3 CachedVelocity;   // 0x72c
    BSTArray<ObjectRefHandle, BSTArrayHeapAllocator> CurrentMapMarkers;   // 0x738
    BSTArray<BSTTuple<NiPoint3, AITimeStamp>, BSTArrayHeapAllocator> VelocityArray;   // 0x750
    unsigned char RunesCast[0x18];   // 0x768
    unsigned char pAnimationImageSpaceModifierA[0x18];   // 0x780
    unsigned char pAnimationImageSpaceInstanceA[0x18];   // 0x798
    unsigned char PlayerLights[0x18];   // 0x7b0
    BSSimpleList<TESQuestStageItem*> listQuestLog;   // 0x7c8
    BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> listObjectives;   // 0x7d8
    unsigned char QuestTargets[0x30];   // 0x7f0
    BSTHashMap<unsigned int, SayOnceTimeStampStruct, BSTDefaultScatterTable> CurrentSayOnceInfosMap;   // 0x820
    BSTHashMap<unsigned int, SayOnceTimeStampStruct, BSTDefaultScatterTable> CurrentSpeechRepeatMap;   // 0x850
    BSSimpleList<ObjectRefHandle> DroppedRefList;   // 0x880
    unsigned char RandomDoorSpaceMap[0x20];   // 0x890
    TESWorldSpace* pCachedWorldspace;   // 0x8b0
    NiPoint3 ExteriorPosition;   // 0x8b8
    unsigned char pad_08c4[0x4];
    unsigned char PipboyAnimSubGraph[0x20];   // 0x8c8
    PLAYER_TARGET_LOC kQueuedTargetLoc;   // 0x8e8
    PLAYER_TARGET_LOC QueuedFlightLoc;   // 0x948
    unsigned char pad_09a8[0x8];
    NiPoint3A FlightGridCenter;   // 0x9b0
    BSPathingSolution* pFlightMountPathingSolution;   // 0x9c0
    const TESObjectCELL* pFlightMountPreloadCell;   // 0x9c8
    unsigned __int64 MagicFailureSound;   // 0x9d0
    BSTArray<unsigned int, BSTArrayHeapAllocator> RumorTopicInfoList;   // 0x9d8
    unsigned int TestChallangeInfoID;   // 0x9f0
    DialoguePackage* pClosestConversation;   // 0x9f8
    DialoguePackage* pAIConversationRunning;   // 0xa00
    int iNumberofStealWarnings;   // 0xa08
    float fStealWarningTimer;   // 0xa0c
    int iNumberofPickpocketWarnings;   // 0xa10
    float fPickPocketWarningTimer;   // 0xa14
    AITimeStamp WarnToLeaveTimeStamp;   // 0xa18
    AITimeStamp UsingTeleportDoorTimeStamp;   // 0xa1c
    ImageSpaceModifierInstanceDOF* spIronsightsDOFInstance;   // 0xa20
    TESFaction* pCurrentPrisonFaction;   // 0xa28
    unsigned int iJailSentence;   // 0xa30
    NiAVObject* spAutoAimDebugSphere;   // 0xa38
    BGSNote* pCurrHolotape;   // 0xa40
    unsigned __int64 soundHand;   // 0xa48
    int iVampireFeedDetection;   // 0xa50
    unsigned int uiMapMarkerIterator;   // 0xa54
    ObjectRefHandle hForceActivateRef;   // 0xa58
    ObjectRefHandle hLoopingActivateRef;   // 0xa5c
    unsigned int uiDialogueCameraLastSceneID;   // 0xa60
    PlayerActionObject PlayerActionObjectsA[15];   // 0xa64
    int eMostRecentAction;   // 0xb18
    ActorHandle hActorDoingPlayerCommand;   // 0xb1c
    unsigned char PlayerCurrentCommandType[0x18];   // 0xb20
    unsigned char GrabSpringA[0x18];   // 0xb38
    NiPoint3 GrabUserRotation;   // 0xb50
    ObjectRefHandle hGrabbedObject;   // 0xb5c
    float fGrabObjectWeight;   // 0xb60
    float fGrabDistance;   // 0xb64
    unsigned int uiSecondsToSleepPerUpdate;   // 0xb68
    unsigned int uiSleepSeconds;   // 0xb6c
    BipedAnim* sp1stPersonBipedAnim;   // 0xb70
    NiNode* sp1stPerson3D;   // 0xb78
    NiAVObject* p1stPersonTorso;   // 0xb80
    NiAVObject* p1stPersonEye;   // 0xb88
    float fEyeHeight;   // 0xb90
    float fGreetTimer;   // 0xb94
    float fEncumberedTimer;   // 0xb98
    float fPowerAttackTimer;   // 0xb9c
    float fAutoReloadTimer;   // 0xba0
    float fPivotToFaceCamera;   // 0xba4
    int ihourstosleep;   // 0xba8
    int iAmountStolenSold;   // 0xbac
    unsigned int uiValueStolen;   // 0xbb0
    ActorHandle hLastRiddenMount;   // 0xbb4
    ActorHandle hLightTarget;   // 0xbb8
    float fSortActorDistanceTimer;   // 0xbbc
    float fSitHeadingDelta;   // 0xbc0
    ObjectRefHandle hPlayerMapMarker;   // 0xbc4
    TeleportPath* pPlayerMarkerPath;   // 0xbc8
    unsigned int uiSkillTrainingsThisLevel;   // 0xbd0
    TESClass* pDefaultClass;   // 0xbd8
    unsigned int pCrimeCounts[7];   // 0xbe0
    AlchemyItem* pPendingPoison;   // 0xc00
    unsigned __int64 iLastPlayingTimeUpdate;   // 0xc08
    unsigned __int64 iTotalPlayingTime;   // 0xc10
    unsigned int iCharacterSeed;   // 0xc18
    TESForm* pLastKnownGoodLocation;   // 0xc20
    BSLight* sp1stPersonLight;   // 0xc28
    BSLight* sp3rdPersonLight;   // 0xc30
    BSLight* spPipboyLight;   // 0xc38
    NiLight* spNiPipboyLight;   // 0xc40
    float fDropAngleMod;   // 0xc48
    float fLastDropAngleMod;   // 0xc4c
    BSTValueEventSource<PlayerAutoAimActorEvent> hAutoAimActor;   // 0xc50
    ObjectRefHandle hHomingTarget;   // 0xc68
    float fHomingTargetTimer;   // 0xc6c
    NiAVObject* spTargeted3D;   // 0xc70
    CombatGroup* pCombatGroup;   // 0xc78
    unsigned char ActorsToDisplayOnTheHUDArray[0x18];   // 0xc80
    BSTArray<EquippedItem, BSTArrayHeapAllocator> LastOneHandItemArray;   // 0xc98
    unsigned int iTeammateCount;   // 0xcb0
    float fCombatTimer;   // 0xcb4
    float fYieldTimer;   // 0xcb8
    float fChaseTimer;   // 0xcbc
    float fDrawSheatheSafetyTimer;   // 0xcc0
    unsigned int uiActiveCombatantCount;   // 0xcc4
    BGSLocation* pCurrentLocation;   // 0xcc8
    AITimeStamp fCachedVelocityTimeStamp;   // 0xcd0
    float fTelekinesisDistance;   // 0xcd4
    float fCommandTimer;   // 0xcd8
    float fDialogueCameraChangeRate;   // 0xcdc
    float fFireWeaponEventTimer;   // 0xce0
    int aeAnimationObjectAction;   // 0xce4
    int eGrabType;   // 0xce8
    ActorHandle hAssumedIdentity;   // 0xcec
    unsigned char ucByte_cf0;   // 0xcf0
    unsigned char ucByte_cf1;   // 0xcf1
    unsigned char ucByte_cf2;   // 0xcf2
    Crime* pCurrentCrime;   // 0xcf8
    BGSCharacterTint::Entries* pTintingEntries;   // 0xd00
    BGSTextureSet* pTextureSet;   // 0xd08
    TESRace* pCharGenRace;   // 0xd10
    unsigned char pad_0d18[0x10];
    TESObjectREFR* pRef_d28;   // 0xd28
    unsigned char pad_0d30[0x18];
    unsigned int uiValue_d48;   // 0xd48
    unsigned int uiValue_d4c;   // 0xd4c
    unsigned int uiValue_d50;   // 0xd50
    unsigned int uiValue_d54;   // 0xd54
    unsigned char pad_0d58[0x10];
    ObjectRefHandle hRef_d68;   // 0xd68
    ActorHandle hActor_d6c;   // 0xd6c
    BGSScene* pScene;   // 0xd70
    ActorHandle hActor_d78;   // 0xd78
    TESObjectREFR* pInventoryRef;   // 0xd80
    unsigned char pad_0d88[0x18];
    TESObjectWEAP* pWeapon_da0;   // 0xda0
    unsigned char pad_0da8[0x8];
    BSTArray<ExpiringRef, BSTArrayHeapAllocator> ExpiringRefs;   // 0xdb0
    unsigned char pad_0dc8[0x2c];
    unsigned char ucByte_df4;   // 0xdf4
    unsigned int uiValue_df8;   // 0xdf8
    bool bFlagC0 : 1;   // 0xdfc
    bool bFlagC1 : 1;
    bool bFlagC2 : 1;
    bool bFlagC3 : 1;
    bool bFlagC4 : 1;
    bool bFlagC5 : 1;
    bool bFlagC6 : 1;
    bool bFlagC7 : 1;
    bool bFlagD0 : 1;   // 0xdfd
    bool bFlagD1 : 1;
    bool bFlagD2 : 1;
    bool bFlagD3 : 1;
    bool bFlagD4 : 1;
    bool bFlagD5 : 1;
    bool bFlagD6 : 1;
    bool bFlagD7 : 1;
    bool bFlagE0 : 1;   // 0xdfe
    bool bFlagE1 : 1;
    bool bFlagE2 : 1;
    bool bFlagE3 : 1;
    bool bFlagE4 : 1;
    bool bFlagE5 : 1;
    bool bFlagE6 : 1;
    bool bFlagE7 : 1;
    bool bFlagF0 : 1;   // 0xdff
    bool bFlagF1 : 1;
    bool bFlagF2 : 1;
    bool bFlagF3 : 1;
    bool bFlagF4 : 1;
    bool bFlagF5 : 1;
    bool bFlagF6 : 1;
    bool bFlagF7 : 1;
    bool bFlagG0 : 1;   // 0xe00
    bool bFlagG1 : 1;
    bool bFlagG2 : 1;
    bool bFlagG3 : 1;
    bool bFlagG4 : 1;
    bool bFlagG5 : 1;
    bool bFlagG6 : 1;
    bool bFlagG7 : 1;
    bool bFlagH0 : 1;   // 0xe01
    bool bFlagH1 : 1;
    bool bFlagH2 : 1;
    bool bFlagH3 : 1;
    bool bFlagH4 : 1;
    bool bFlagH5 : 1;
    bool bFlagH6 : 1;
    bool bFlagH7 : 1;
    bool bFlagI0 : 1;   // 0xe02
    bool bFlagI1 : 1;
    bool bFlagI2 : 1;
    bool bFlagI3 : 1;
    bool bFlagI4 : 1;
    bool bFlagI5 : 1;
    bool bFlagI6 : 1;
    bool bFlagI7 : 1;
};

// src: PC_PDB_2019 0x140ea9650
void PlayerCharacter::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    Actor_LoadGame(this, apLoadGameBuffer);

    bool btemp;
    apLoadGameBuffer->LoadDataEndian(&btemp, 1, 1);
    TaskQueueInterface_pInstance->QueueShow1stPerson(!btemp);
    apLoadGameBuffer->LoadDataEndian(&uiSleepSeconds, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&btemp, 1, 1);
    bFlagD3 = btemp;
    apLoadGameBuffer->LoadDataEndian(&btemp, 1, 1);
    bFlagD4 = btemp;
    apLoadGameBuffer->LoadDataEndian(&fGreetTimer, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&ihourstosleep, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&ucByte_cf0, 1, 1);
    apLoadGameBuffer->LoadDataEndian(&iAmountStolenSold, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&btemp, 1, 1);
    bFlagD5 = btemp;
    if (apLoadGameBuffer->GetVersion() < 1) {
        bool bBlockActivate_deprecated = false;
        apLoadGameBuffer->LoadDataEndian(&bBlockActivate_deprecated, 1, 1);
    }

    TESNPC* pNPC = static_cast<TESNPC*>(Actor_GetActorBase(this));
    pNPC->ReplaceInvalidFacePresets(false);
    pNPC->RemoveInvalidHeadParts(false, true, true);
    if (Get3D())
        Actor_Reset3D(this, false, 0, true, 0);

    apLoadGameBuffer->LoadDataEndian(&fSitHeadingDelta, 4, 4);
    NiPoint3 playerMarkerLoc;
    apLoadGameBuffer->LoadDataEndian(&playerMarkerLoc, 12, 4);
    apLoadGameBuffer->LoadDataEndian(&fEyeHeight, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&uiSkillTrainingsThisLevel, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&btemp, 1, 1);
    bFlagD2 = btemp;
    apLoadGameBuffer->LoadDataEndian(&ucByte_cf2, 1, 1);
    apLoadGameBuffer->LoadDataEndian(&iTotalPlayingTime, 8, 8);
    apLoadGameBuffer->LoadDataEndian(&btemp, 1, 1);
    bFlagE3 = btemp;
    apLoadGameBuffer->LoadDataEndian(&eGrabType, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fGrabObjectWeight, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fGrabDistance, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&btemp, 1, 1);
    bFlagC5 = btemp;
    apLoadGameBuffer->LoadDataEndian(&iCharacterSeed, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fCombatTimer, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fYieldTimer, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&iNumberofStealWarnings, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fStealWarningTimer, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&iNumberofPickpocketWarnings, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fPickPocketWarningTimer, 4, 4);
    AITimeStamp_LoadGame(&WarnToLeaveTimeStamp, apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&btemp, 1, 1);
    bFlagD1 = btemp;
    apLoadGameBuffer->LoadDataEndian(&btemp, 1, 1);
    bFlagC6 = btemp;
    apLoadGameBuffer->LoadDataEndian(&iVampireFeedDetection, 4, 4);
    if (apLoadGameBuffer->GetVersion() < 1) {
        float fBlockActivateTimer_deprecated = 0.0f;
        apLoadGameBuffer->LoadDataEndian(&fBlockActivateTimer_deprecated, 4, 4);
    }
    for (int i = 0; i < 7; ++i)
        apLoadGameBuffer->LoadDataEndian(&pCrimeCounts[i], 4, 4);
    apLoadGameBuffer->LoadData(&LastKnownGoodNavmeshPosition, 16);
    apLoadGameBuffer->LoadDataEndian(&CachedVelocity, 12, 4);
    AITimeStamp_LoadGame(&fCachedVelocityTimeStamp, apLoadGameBuffer);

    unsigned int isize = apLoadGameBuffer->LoadVariableSizedValue();
    VelocityArray.SetSize(isize);
    for (unsigned int i = 0; i < isize; ++i) {
        BSTTuple<NiPoint3, AITimeStamp>& velocity = static_cast<BSTTuple<NiPoint3, AITimeStamp>*>(VelocityArray.data)[i];
        apLoadGameBuffer->LoadDataEndian(&velocity.first, 12, 4);
        AITimeStamp_LoadGame(&velocity.second, apLoadGameBuffer);
    }

    QueuedFlightLoc.LoadData(apLoadGameBuffer);
    pDefaultClass = LoadFormPointer<TESClass>(apLoadGameBuffer);
    {
        unsigned int uiFormID = 0;
        apLoadGameBuffer->LoadFormID(uiFormID);
        TESForm* pMarker = TESForm_GetFormByNumericID(uiFormID);
        if (pMarker)
            SetMapMarkerHelper(playerMarkerLoc, pMarker, hPlayerMapMarker, pPlayerMarkerPath);
    }
    BSTSingletonSDMBase_pinstanceS_PlayerRegionState->LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadFormID(reinterpret_cast<unsigned int&>(pClosestConversation));
    apLoadGameBuffer->LoadFormID(reinterpret_cast<unsigned int&>(pAIConversationRunning));
    hGrabbedObject = GetRefHandle(LoadFormPointer<TESObjectREFR>(apLoadGameBuffer));
    hAutoAimActor.SetValueIfDifferent(GetActorHandle(LoadFormPointer<Actor>(apLoadGameBuffer)));

    int eprevAction = 15;
    unsigned int uiactions = apLoadGameBuffer->LoadVariableSizedValue();
    while (uiactions) {
        --uiactions;
        int eaction;
        apLoadGameBuffer->LoadDataEndian(&eaction, 4, 4);
        if (eaction >= PLAYER_ACTION_NONE && eaction <= PLAYER_ACTION_ACTOR_COLLISION) {
            PlayerActionObject& actionObject = PlayerActionObjectsA[eaction];
            apLoadGameBuffer->LoadDataEndian(&actionObject.fTimer, 4, 4);
            actionObject.hRef = GetRefHandle(LoadFormPointer<TESObjectREFR>(apLoadGameBuffer));
            if (eprevAction == 15)
                eMostRecentAction = eaction;
            else
                PlayerActionObjectsA[eprevAction].eNext = eaction;
            eprevAction = eaction;
        }
    }

    unsigned int uiquests = apLoadGameBuffer->LoadVariableSizedValue();
    for (unsigned int i = 0; i < uiquests; ++i) {
        unsigned short sstageIndex = 0;
        unsigned char cstageitemIndex = 0;
        TESQuest* pQuest = LoadFormPointer<TESQuest>(apLoadGameBuffer);
        apLoadGameBuffer->LoadDataEndian(&sstageIndex, 2, 2);
        apLoadGameBuffer->LoadDataEndian(&cstageitemIndex, 1, 1);
        if (pQuest) {
            TESQuestStage* pStage = pQuest->GetStage(sstageIndex);
            if (pStage) {
                TESQuestStageItem* pItem = pStage->GetStageItem(cstageitemIndex);
                if (pItem) {
                    BSSimpleList<TESQuestStageItem*>* pLast = &listQuestLog;
                    while (pLast->m_pkNext)
                        pLast = pLast->m_pkNext;
                    if (pLast->m_item) {
                        pLast->m_pkNext = new QuestLogNode(pItem);

                    } else {
                        pLast->m_item = pItem;
                    }
                }
            }
        }
    }

    unsigned int uiobjectives = apLoadGameBuffer->LoadVariableSizedValue();
    listObjectives.SetSize(uiobjectives);
    for (unsigned int i = 0; i < uiobjectives; ++i)
        listObjectives[i].LoadGame(apLoadGameBuffer);
    BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>::iterator iter = listObjectives.begin();
    while (true && iter != listObjectives.end()) {   // Q14: the end iterator is a conditional temporary, as in the game
        if (!iter->IsValid())
            iter = listObjectives.erase(iter);
        else
            ++iter;
    }

    unsigned int igroupID = 0;
    apLoadGameBuffer->LoadDataEndian(&igroupID, 4, 4);
    if (igroupID)
        pCombatGroup = BSTSingletonSDMBase_pinstanceS_CombatManager->GetCombatGroup(igroupID);
    float fcameraShakeMult = 0.0f;
    float fcameraShakeCurrentTime = 0.0f;
    apLoadGameBuffer->LoadDataEndian(&fcameraShakeMult, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&fcameraShakeCurrentTime, 4, 4);
    SetCameraShakeData(fcameraShakeMult, fcameraShakeCurrentTime);
    BSTSingletonSDMBase_pinstanceS_PlayerCamera->LoadGame(apLoadGameBuffer);

    unsigned int uicrimes = apLoadGameBuffer->LoadVariableSizedValue();
    for (unsigned int i = 0; i < uicrimes; ++i) {
        CrimeGoldStruct crimegoldData;
        const TESFaction* pfaction = LoadFormPointer<TESFaction>(apLoadGameBuffer);
        const TESFaction* pkey = pfaction;   // Q14: the key copy is stored as soon as the faction is loaded
        apLoadGameBuffer->LoadDataEndian(&crimegoldData.fNonViolentCur, 4, 4);
        apLoadGameBuffer->LoadDataEndian(&crimegoldData.fViolentCur, 4, 4);
        apLoadGameBuffer->LoadDataEndian(&crimegoldData.fNonViolentInfamy, 4, 4);
        apLoadGameBuffer->LoadDataEndian(&crimegoldData.fViolentInfamy, 4, 4);
        CrimeGoldMap.Table.InsertHashed(pkey, BSTScatterTableDefaultHashPolicy<const TESFaction*>()(pfaction), crimegoldData);
    }

    hActorDoingPlayerCommand = GetActorHandle(LoadFormPointer<Actor>(apLoadGameBuffer));
    apLoadGameBuffer->LoadDataEndian(&fTelekinesisDistance, 4, 4);

    unsigned int uistolen = apLoadGameBuffer->LoadVariableSizedValue();
    for (unsigned int i = 0; i < uistolen; ++i) {
        StolenItemValueStruct stolenitemData;
        const TESFaction* pfaction = LoadFormPointer<TESFaction>(apLoadGameBuffer);
        const TESFaction* pkey = pfaction;   // Q14: the key copy is stored as soon as the faction is loaded
        apLoadGameBuffer->LoadDataEndian(&stolenitemData.iStolenValueNoCrime, 4, 4);
        apLoadGameBuffer->LoadDataEndian(&stolenitemData.iStolenValueCrime, 4, 4);
        StolenItemValueMap.Table.InsertHashed(pkey, BSTScatterTableDefaultHashPolicy<const TESFaction*>()(pfaction), stolenitemData);
    }

    apLoadGameBuffer->LoadDataEndian(&btemp, 1, 1);
    bFlagF2 = btemp;
    char ccrimeType = 0;
    unsigned short icrimeIndex = 0;
    apLoadGameBuffer->LoadDataEndian(&ccrimeType, 1, 1);
    if (ccrimeType != -1) {
        apLoadGameBuffer->LoadDataEndian(&icrimeIndex, 2, 2);
        pCurrentCrime = BSTSingletonSDMBase_pinstanceS_ProcessLists->GetCrimeByIndex(static_cast<PackageNS::CRIME_TYPE>(ccrimeType), icrimeIndex);
    }
    pCachedWorldspace = LoadFormPointer<TESWorldSpace>(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&ExteriorPosition, 12, 4);
    if (apLoadGameBuffer->GetVersion() >= 35) {
        apLoadGameBuffer->LoadData(&FlightGridCenter, 16);
        pFlightMountPathingSolution = nullptr;   // Q14: cleared in both branches (merged after them); this keeps the object pointer in rsi
    } else {
        FlightGridCenter = data.Location;
        pFlightMountPathingSolution = nullptr;
    }
    pFlightMountPreloadCell = nullptr;
    apLoadGameBuffer->LoadDataEndian(&fCommandTimer, 4, 4);
    hLastRiddenMount = GetActorHandle(LoadFormPointer<Actor>(apLoadGameBuffer));
    hCommandWaitMarker = GetRefHandle(LoadFormPointer<TESObjectREFR>(apLoadGameBuffer));
    hLightTarget = GetActorHandle(LoadFormPointer<Actor>(apLoadGameBuffer));

    Actor_GetSex(this);
    unsigned int uimySex;
    TESRace* pRace = LoadFormPointer<TESRace>(apLoadGameBuffer);
    pCharGenRace = LoadFormPointer<TESRace>(apLoadGameBuffer);
    TESRace* pDefaultRace = LoadFormPointer<TESRace>(apLoadGameBuffer);
    if (!pCharGenRace)
        pCharGenRace = pRace ? pRace : pDefaultRace;
    apLoadGameBuffer->LoadDataEndian(&uimySex, 4, 4);
    int iSex = static_cast<int>(uimySex);   // Q14: the index is read before uisize is cleared
    unsigned int uisize = 0;
    apLoadGameBuffer->LoadDataEndian(&uisize, 4, 4);
    TESRace* pTintRace = pCharGenRace;   // Q14: a local race pointer indexed twice; it loads the race into rcx as the game does
    pTintingEntries->LoadGame(pTintRace->pFaceRelatedData[iSex] ? pTintRace->pFaceRelatedData[iSex]->pTintGroups : nullptr, apLoadGameBuffer, uisize);
    pTextureSet = LoadFormPointer<BGSTextureSet>(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&iJailSentence, 4, 4);
    pCurrentPrisonFaction = LoadFormPointer<TESFaction>(apLoadGameBuffer);

    unsigned int uifriends = apLoadGameBuffer->LoadVariableSizedValue();
    for (unsigned int i = 0; i < uifriends; ++i) {
        FriendshipFactionsStruct ownerfactionData = FriendshipFactionsStruct();
        const TESFaction* pfaction = LoadFormPointer<TESFaction>(apLoadGameBuffer);
        const TESFaction* pkey = pfaction;   // Q14: the key copy is stored as soon as the faction is loaded
        for (int j = 0; j < 4; ++j)
            apLoadGameBuffer->LoadDataEndian(&ownerfactionData.usFriendCounts[j], 2, 2);
        FactionOwnerFriendsMap.Table.InsertHashed(pkey, BSTScatterTableDefaultHashPolicy<const TESFaction*>()(pfaction), ownerfactionData);
    }

    bFlagC7 = LoadBool(apLoadGameBuffer);
    bFlagF5 = LoadBool(apLoadGameBuffer);
    bFlagE5 = LoadBool(apLoadGameBuffer);
    bFlagD7 = LoadBool(apLoadGameBuffer);
    bFlagE0 = LoadBool(apLoadGameBuffer);
    bFlagE1 = LoadBool(apLoadGameBuffer);
    ActorMagicCaster_LoadReticuleController(apLoadGameBuffer);

    unsigned int uiitems = apLoadGameBuffer->LoadVariableSizedValue();
    LastOneHandItemArray.SetSize(uiitems);
    for (unsigned int i = 0; i < uiitems; ++i)
        static_cast<EquippedItem*>(LastOneHandItemArray.data)[i].LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&ucByte_cf1, 1, 1);

    unsigned int uisayonce = apLoadGameBuffer->LoadVariableSizedValue();
    for (unsigned int i = 0; i < uisayonce; ++i) {
        SayOnceTimeStampStruct sayoncetimestampData;
        unsigned int uiinfoID;
        apLoadGameBuffer->LoadFormID(uiinfoID);
        apLoadGameBuffer->LoadDataEndian(&sayoncetimestampData.uiTimeStamp, 4, 4);
        apLoadGameBuffer->LoadDataEndian(&sayoncetimestampData.fExpiration, 4, 4);
        CurrentSayOnceInfosMap.Table.InsertKeyRef(uiinfoID, sayoncetimestampData);
    }

    apLoadGameBuffer->LoadDataEndian(&fPowerAttackTimer, 4, 4);
    {
        bool b;
        apLoadGameBuffer->LoadDataEndian(&b, 1, 1);
        bFlagF6 = b;
    }
    {
        bool b;
        apLoadGameBuffer->LoadDataEndian(&b, 1, 1);
        bFlagF7 = b;
    }
    {
        bool b;
        apLoadGameBuffer->LoadDataEndian(&b, 1, 1);
        bFlagG0 = b;
    }
    {
        bool b;
        apLoadGameBuffer->LoadDataEndian(&b, 1, 1);
        bFlagH0 = b;
    }
    {
        bool b;
        apLoadGameBuffer->LoadDataEndian(&b, 1, 1);
        bFlagH1 = b;
    }
    {
        bool b;
        apLoadGameBuffer->LoadDataEndian(&b, 1, 1);
        bFlagH2 = b;
    }
    apLoadGameBuffer->LoadDataEndian(&uiValue_d48, 4, 4);
    apLoadGameBuffer->LoadDataEndian(&uiValue_d4c, 4, 4);
    if (apLoadGameBuffer->GetVersion() >= 10)
        apLoadGameBuffer->LoadDataEndian(&uiValue_d50, 4, 4);

    apLoadGameBuffer->LoadDataEndian(&uisize, 4, 4);
    BSTArrayReserve(RumorTopicInfoList, uisize);
    for (unsigned int i = 0; i < uisize; ++i) {
        unsigned int uiid = 0;
        apLoadGameBuffer->LoadFormID(uiid);
        BSTArrayAdd(RumorTopicInfoList, uiid);
    }

    apLoadGameBuffer->LoadFormID(TestChallangeInfoID);
    {
        bool b;
        apLoadGameBuffer->LoadDataEndian(&b, 1, 1);
        bFlagH4 = b;
    }
    apLoadGameBuffer->LoadDataEndian(&uiValue_d54, 4, 4);
    {
        bool b;
        apLoadGameBuffer->LoadDataEndian(&b, 1, 1);
        bFlagH5 = b;
    }
    pRef_d28 = LoadFormPointer<TESObjectREFR>(apLoadGameBuffer);
    if (apLoadGameBuffer->GetVersion() < 57) {
        bool bignore;
        apLoadGameBuffer->LoadDataEndian(&bignore, 1, 1);
    }
    float ffreq = 0.0f;
    bool queuedSwitch;
    apLoadGameBuffer->LoadDataEndian(&queuedSwitch, 1, 1);
    RadioEnableQueued = queuedSwitch;
    apLoadGameBuffer->LoadDataEndian(&ffreq, 4, 4);
    RadioManager::TunePlayerRadio(ffreq, false);
    {
        bool b;
        apLoadGameBuffer->LoadDataEndian(&b, 1, 1);
        bStartPipboyLight = b;
    }
    pScene = LoadFormPointer<BGSScene>(apLoadGameBuffer);
    hActor_d6c = GetActorHandle(LoadFormPointer<Actor>(apLoadGameBuffer));
    hRef_d68 = GetRefHandle(LoadFormPointer<TESObjectREFR>(apLoadGameBuffer));
    hLoopingActivateRef = GetRefHandle(LoadFormPointer<TESObjectREFR>(apLoadGameBuffer));
    hActor_d78 = GetActorHandle(LoadFormPointer<Actor>(apLoadGameBuffer));
    if (apLoadGameBuffer->GetVersion() < 46 || apLoadGameBuffer->GetVersion() >= 49)
        TESObjectREFR_LoadInventory(pInventoryRef, apLoadGameBuffer);
    {
        bool b;
        apLoadGameBuffer->LoadDataEndian(&b, 1, 1);
        bFlagH7 = b;
    }
    apLoadGameBuffer->LoadDataEndian(&fFireWeaponEventTimer, 4, 4);
    {
        bool b;
        apLoadGameBuffer->LoadDataEndian(&b, 1, 1);
        bFlagI0 = b;
    }

    if (apLoadGameBuffer->GetVersion() < 7) {
        BSTArray<unsigned int, BSScrapArrayAllocator> unusedFeaturedItemsA;
        unsigned int uicount = apLoadGameBuffer->LoadVariableSizedValue();
        unusedFeaturedItemsA.SetSize(uicount);
        for (unsigned int i = 0; i < uicount; ++i)
            apLoadGameBuffer->LoadFormID(unusedFeaturedItemsA[i]);
    }

    unsigned int uirepeats = apLoadGameBuffer->LoadVariableSizedValue();
    for (unsigned int i = 0; i < uirepeats; ++i) {
        SayOnceTimeStampStruct data;
        unsigned int uiinfoID;
        apLoadGameBuffer->LoadFormID(uiinfoID);
        apLoadGameBuffer->LoadDataEndian(&data.uiTimeStamp, 4, 4);
        apLoadGameBuffer->LoadDataEndian(&data.fExpiration, 4, 4);
        CurrentSpeechRepeatMap.Table.InsertKeyRef(uiinfoID, data);
    }

    unsigned int uitimeElapsed = 0;
    apLoadGameBuffer->LoadDataEndian(&uitimeElapsed, 4, 4);
    for (unsigned int i = 0; i < uitimeElapsed; ++i) {
        ObjectRefHandle hRef;   // Q14: assigned, not initialised, so the handle is copied out of the helper's result
        hRef = GetRefHandle(LoadFormPointer<TESObjectREFR>(apLoadGameBuffer));
        if (apLoadGameBuffer->GetVersion() < 7) {
            unsigned __int64 uiold;
            apLoadGameBuffer->LoadDataEndian(&uiold, 8, 8);
        } else {
            float fexpirationMark;
            apLoadGameBuffer->LoadDataEndian(&fexpirationMark, 4, 4);
            BSTArrayAdd(ExpiringRefs, ExpiringRef(hRef, fexpirationMark));
        }
    }

    ObjectRefHandle hlastUsedPA;   // Q14: assigned, not initialised, so the handle is copied out of the helper's result
    hlastUsedPA = GetRefHandle(LoadFormPointer<TESObjectREFR>(apLoadGameBuffer));
    SetLastUsedPowerArmor(hlastUsedPA);
    if (apLoadGameBuffer->GetVersion() >= 31)
        pWeapon_da0 = LoadFormPointer<TESObjectWEAP>(apLoadGameBuffer);
    {
        bool b;
        apLoadGameBuffer->LoadDataEndian(&b, 1, 1);
        bFlagI2 = b;
    }
    {
        bool b;
        apLoadGameBuffer->LoadDataEndian(&b, 1, 1);
        bFlagI3 = b;
    }
    if (apLoadGameBuffer->GetVersion() >= 33) {
        unsigned char c;
        apLoadGameBuffer->LoadDataEndian(&c, 1, 1);
        ucByte_df4 = c;
    }
    if (apLoadGameBuffer->GetVersion() >= 47 && apLoadGameBuffer->GetVersion() < 57) {
        float fignore;
        apLoadGameBuffer->LoadDataEndian(&fignore, 4, 4);
    }
    if (apLoadGameBuffer->GetVersion() >= 50) {
        apLoadGameBuffer->LoadDataEndian(&uiValue_df8, 4, 4);
        bool b;
        apLoadGameBuffer->LoadDataEndian(&b, 1, 1);
        bFlagC0 = b;
    }
    if (apLoadGameBuffer->GetVersion() >= 67) {
        bool b;
        apLoadGameBuffer->LoadDataEndian(&b, 1, 1);
        bFlagI6 = b;
    }
    bFlagI6 = bFlagI6 || BSTSingletonSDMBase_pinstanceS_TESDataHandler->CheckModsLoaded(false);
}
