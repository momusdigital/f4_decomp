// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "BSExtraData.h"
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <new>
#include "shared/NiTFlags.h"
#include "AIProcess.h"
#include "ACTOR_CRITICAL_STAGE.h"
#include "shared/BSAutoLockReadLockPolicy.h"
#include "ActorState.h"
#include "types/BGSLocation.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/ExtraDataList.h"
#include "types/BGSOutfit.h"
#include "types/TESContainer.h"

// @f4 0x140d6e9a0  game/ai/Actor.cpp:1513
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_Actor_ctor {
#define BSTARRAY_SPECIAL_MEMBERS

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
    struct Event;
}
namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}
struct BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
struct BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents {
    struct PerkValueChangedEvent;
    struct PerkEntryUpdatedEvent;
}
struct ActorCPMEvent;

class BGSLocation;
class ActorMover;
class BGSKeyword;
class MovementControllerNPC;
class TESPackage;
class CombatController;
class TESFaction;
class BGSDialogueBranch;
class SpellItem;
class ActorMagicCaster;
class MagicItem;
class CastPowerItem;
class TESRace;
class BipedAnim;


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
};

template <uint32_t LOCAL_SIZE>
class BSTSmallArrayHeapAllocator {
public:
    BSTSmallArrayHeapAllocator() : uiAllocSize(0x80000000u) {}

    uint32_t uiAllocSize;
    union {
        void* pHeap;
        uint8_t aLocal[LOCAL_SIZE];
    } Data;
};

template <class T, uint32_t N = 1>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<sizeof(T) * N>, public BSTArrayBase {
public:
    BSTSmallArray() {}
};

template <class T>
class BSTEventSink {
public:
    BSTEventSink() {}
    virtual ~BSTEventSink();
};

// Supplies BSSpinLock's default zero-initialization (BSSpinLock.h omits a constructor).
struct BSSpinLockInit : BSSpinLock {
    BSSpinLockInit() {
        owningThread = 0;
        lockCount = 0;
    }
};

template <class T>
class BSTEventSource {
public:
    BSTEventSource() : Lock(), Sinks(), PendingRegisters(), PendingUnregisters(), bNotifying(false) {}
    ~BSTEventSource();

    BSSpinLockInit Lock;
    BSTArray<BSTEventSink<T>*> Sinks;
    BSTArray<BSTEventSink<T>*> PendingRegisters;
    BSTArray<BSTEventSink<T>*> PendingUnregisters;
    bool bNotifying;
};

class BSHandleRefObject : public NiRefObject {
public:
    virtual ~BSHandleRefObject();
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};



class TESObjectREFR
    : public TESForm
    , public BSHandleRefObject
    , public BSTEventSink<BSActiveGraphIfInactiveEvent>
    , public BSTEventSink<BSAnimationGraphEvent>
    , public BSTEventSink<BGSInventoryListEvent::Event>
    , public IAnimationGraphManagerHolder
    , public IKeywordFormBase
    , public ActorValueOwner
    , public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectREFR();
    virtual ~TESObjectREFR();

    uint64_t aRefrData[11];
};

class MagicTarget {
public:
    MagicTarget() : pPostUpdateDispelList(0), bFlags(0) {}
    virtual ~MagicTarget();

    void* pPostUpdateDispelList;
    uint8_t bFlags;
};

class ActorState {
public:
    virtual ~ActorState();

protected:
    ActorState();

    uint32_t uiFlags1;
    uint32_t uiFlags2;
};

class IPostAnimationChannelUpdateFunctor {
public:
    IPostAnimationChannelUpdateFunctor() {}
    virtual ~IPostAnimationChannelUpdateFunctor();
};

template <class Storage, class Owner>
class NiTFlags {
public:
    NiTFlags() : m_uFlags(0) {}
    Storage m_uFlags;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, template <class> class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    T* pObject;
};

class ActorValueStorage {
public:
    ActorValueStorage();

    uint64_t aStorageData[7];
};

template <uint32_t INDEX_BITS = 21, uint32_t AGE_BITS = 5>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
};

class AITimeStamp {
public:
    AITimeStamp() : fTimeStamp(-3.402823466e+38f) {}
    float fTimeStamp;
};

class BSNonReentrantSpinLock {
public:
    BSNonReentrantSpinLock() : uiLock(0) {}
    uint32_t uiLock;
};

class BSReadWriteLock {
public:
    BSReadWriteLock();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

class Modifiers {
public:
    Modifiers();

    float aValues[3];
};

class Actor
    : public TESObjectREFR
    , public MagicTarget
    , public ActorState
    , public BSTEventSink<BSMovementDataChangedEvent>
    , public BSTEventSink<BSTransformDeltaEvent>
    , public BSTEventSink<BSSubGraphActivationUpdate>
    , public BSTEventSink<bhkCharacterMoveFinishEvent>
    , public BSTEventSink<bhkNonSupportContactEvent>
    , public BSTEventSink<bhkCharacterStateChangeEvent>
    , public IPostAnimationChannelUpdateFunctor
    , public BSTEventSource<MovementMessageUpdateRequestImmediate>
    , public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>
    , public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>
    , public BSTEventSource<ActorCPMEvent> {
public:
    struct Perks;

    Actor(bool abAddToProcessList);
    virtual ~Actor();

protected:
    void ConstructorInitialize(bool abAddToProcessList);

public:
    NiTFlags<unsigned int, Actor> m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    BSTSmartPointer<MovementControllerNPC> spMovementController;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
    TESFaction* pVendorFaction;
    ActorValueStorage AVStorage;
    BGSDialogueBranch* pExclusiveBranch;
    ACTOR_CRITICAL_STAGE eCriticalStage;
    BSPointerHandle<TESObjectREFR> hDialogueItemTarget;
    BSPointerHandle<Actor> hCurrentCombatTarget;
    BSPointerHandle<Actor> hMyKiller;
    float fCheckMyDeadBodyTimer;
    float fVoiceTimer;
    float fVoiceLengthTotal;
    float fUnderWaterTimer;
    int iThiefCrimeStamp;
    int iActionValue;
    float fTimeronAction;
    AITimeStamp fCalculateVendorFactionTimer;
    unsigned int iIntimidateBribeDayStamp;
    float fEquippedWeight;
    BSTSmallArray<SpellItem*, 1> AddedSpellsA;
    ActorMagicCaster* pMagicCastersA[4];
    MagicItem* pSelectedSpell[4];
    CastPowerItem* pCastPowerItems;
    TESForm* pSelectedPower;
    TESRace* pRace;
    Perks* pPerks;
    BSTSmartPointer<BipedAnim> spBiped;
    BSNonReentrantSpinLock AddingToOrRemovingFromScene;
    BSReadWriteLock PerkArrayLock;
    unsigned int uiFlags;
    unsigned int uiMoreFlags;
    Modifiers HealthModifiers;
    Modifiers ActionPointsModifiers;
    Modifiers StaminaModifiers;
    Modifiers RadsModifiers;
    float fLastUpdate;
    unsigned int iLastSeenTime;
    float fArmorRating;
    float fArmorBaseFactorSum;
    unsigned int nVisFlags : 4;
    bool bRaceSwitchPending : 1;
    char cSoundCallBackSet;
    bool bTrespassing;
};

// src: PC_PDB_2019 0x140d6e9a0
Actor::Actor(bool abAddToProcessList) {
    ConstructorInitialize(abAddToProcessList);
}
}   // namespace ns_Actor_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140d85b20  game/ai/Actor.cpp:19698
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_Actor_CollectFollowers {
#define BSTARRAY_SPECIAL_MEMBERS

class HandleManager;
class ScrapHeap;
class TESObjectCELL;
class TESBoundObject;
class LOADED_REF_DATA;
class BGSInventoryList;
class ActorValueInfo;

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

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

// The low 10 bits of the count are the references; the rest hold the handle index.
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& aOther)
    {
        if (aOther.m_pObject)
            aOther.m_pObject->IncRefCount();
        m_pObject = aOther.m_pObject;
    }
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


struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }

    void Clear()
    {
        if (data)
            size = 0;
    }
    // The engine's Add for an item of the array's own type.
    uint32_t AddItem(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (&(*this)[index]) T(item);
        return index;
    }
    template <class U>
    uint32_t Add(U aItem);
    uint32_t Find(const T& item) const
    {
        uint32_t index = 0xffffffff;
        uint32_t count = size;
        for (uint32_t i = 0; i < count && index == 0xffffffff; ++i)
        {
            if (static_cast<T*>(this->data)[i] == item)
                index = i;
        }
        return index;
    }
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (auiCount == size)
        {
            Clear();
        }
        else
        {
            MoveItems(data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};




class Actor;

// One follower of a reference (names are guesses; only the handle is read here).
struct FollowerInfo
{
    BSPointerHandle<Actor> hActor;
    uint32_t uiUnknown04;   // meaning unknown
};

class ExtraFollower : public BSExtraData
{
public:
    BSTArray<FollowerInfo> FollowersA;   // name is a guess
};

class BaseExtraList
{
public:
    BSExtraData* pHead;
    BSExtraData** ppTail;
    unsigned char* pPresenceBits;
};

class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    ExtraFollower* GetFollowerExtra();

    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// The table of built-in actor values; the members after pWAITING_FOR_PLAYER are not used here.
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    ActorValueInfo* pABSORB_CHANCE;
    ActorValueInfo* pACTION_POINTS;
    ActorValueInfo* pAGGRESSION;
    ActorValueInfo* pAGILITY;
    ActorValueInfo* pAIM_STABILITY;
    ActorValueInfo* pALCHEMY;
    ActorValueInfo* pANIMATION_MULT;
    ActorValueInfo* pARMOR_PERKS;
    ActorValueInfo* pASSISTANCE;
    ActorValueInfo* pATTACK_DAMAGE_MULT;
    ActorValueInfo* pBLINDNESS;
    ActorValueInfo* pBLOCK;
    ActorValueInfo* pBLOODY_MESS;
    ActorValueInfo* pBOW_SPEED_BONUS;
    ActorValueInfo* pBOW_STAGGER_BONUS;
    ActorValueInfo* pBRAIN_CONDITION;
    ActorValueInfo* pCARRY_WEIGHT;
    ActorValueInfo* pCHARISMA;
    ActorValueInfo* pCOMBAT_HEALTH_REGEN_MULT;
    ActorValueInfo* pCONFIDENCE;
    ActorValueInfo* pCRITICAL_CHANCE;
    ActorValueInfo* pDAMAGE_RESISTANCE;
    ActorValueInfo* pDEAFNESS;
    ActorValueInfo* pENCHANTING;
    ActorValueInfo* pENDURANCE;
    ActorValueInfo* pENDURANCE_CONDITION;
    ActorValueInfo* pEXPERIENCE;
    ActorValueInfo* pHEALTH;
    ActorValueInfo* pHEAL_RATE_MULT;
    ActorValueInfo* pIDLE_CHATTER_TIME_MIN;
    ActorValueInfo* pIDLE_CHATTER_TIME_MAX;
    ActorValueInfo* pIGNORE_CRIPPLED_LIMBS;
    ActorValueInfo* pINTELLIGENCE;
    ActorValueInfo* pINVISIBILITY;
    ActorValueInfo* pKARMA;
    ActorValueInfo* pLEFT_ATTACK_CONDITION;
    ActorValueInfo* pLEFT_ITEM_CHARGE;
    ActorValueInfo* pLEFT_MOBILITY_CONDITION;
    ActorValueInfo* pLEFT_WEAPON_SPEED_MULT;
    ActorValueInfo* pLOCKPICKING;
    ActorValueInfo* pLUCK;
    ActorValueInfo* pMASS;
    ActorValueInfo* pMELEE_DAMAGE;
    ActorValueInfo* pMORALITY;
    ActorValueInfo* pMOVEMENT_NOISE_MULT;
    ActorValueInfo* pNIGHT_EYE_BONUS;
    ActorValueInfo* pPERCEPTION;
    ActorValueInfo* pPERCEPTION_CONDITION;
    ActorValueInfo* pPICKPOCKET;
    ActorValueInfo* pPOISON_RESISTANCE;
    ActorValueInfo* pPOWER_ARMOR_BATTERY;
    ActorValueInfo* pPOWER_ARMOR_HEAD_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_TORSO_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_LEFT_ARM_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_RIGHT_ARM_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_LEFT_LEG_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_RIGHT_LEG_CONDITION;
    ActorValueInfo* pRAD_HEALTH_MAX;
    ActorValueInfo* pRADS;
    ActorValueInfo* pFATIGUE_AP_MAX;
    ActorValueInfo* pFATIGUE;
    ActorValueInfo* pREFLECT_DAMAGE;
    ActorValueInfo* pRESTORE_CONDITION_RATE;
    ActorValueInfo* pRIGHT_ATTACK_CONDITION;
    ActorValueInfo* pRIGHT_ITEM_CHARGE;
    ActorValueInfo* pRIGHT_MOBILITY_CONDITION;
    ActorValueInfo* pROTATION_SPEED_CONDITION;
    ActorValueInfo* pSHIELD_PERKS;
    ActorValueInfo* pSHOUT_RECOVERY_MULT;
    ActorValueInfo* pSNEAK;
    ActorValueInfo* pSPEECHCRAFT;
    ActorValueInfo* pSPEED_MULT;
    ActorValueInfo* pSTAMINA;
    ActorValueInfo* pSTRENGTH;
    ActorValueInfo* pSUSPICIOUS;
    ActorValueInfo* pTELEKINESIS;
    ActorValueInfo* pUNARMED_DAMAGE;
    ActorValueInfo* pVANS_PERK;
    ActorValueInfo* pWARD_POWER;
    ActorValueInfo* pWAITING_FOR_PLAYER;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    signed char cNotifying;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};


class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;   // parameter name is a guess
};

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

struct OBJ_REFR
{
    NiPoint3A uiUnknown00;              // meaning unknown
    NiPoint3A uiUnknown10;              // meaning unknown
    TESBoundObject* pUnknown20;         // meaning unknown
};

class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};



class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    bool CollectFollowers(BSScrapArray<Actor*>& arOutFollowers);

    NiTFlags<unsigned int, Actor> m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
};

struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

template <class Manager>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T>
{
};

typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > ActorSmartPointer;

// src: PC_PDB_2019 0x140d85b20
bool Actor::CollectFollowers(BSScrapArray<Actor*>& arOutFollowers)
{
    arOutFollowers.Clear();
    arOutFollowers.AddItem(this);

    uint32_t uiCount = arOutFollowers.size;
    uint32_t i = 0;
    while (i < uiCount)
    {
        Actor* pActor = arOutFollowers[i];
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(pActor->spExtraList->ExtraRWLock);
        ExtraFollower* pFollowers = pActor->spExtraList->GetFollowerExtra();
        if (pFollowers)
        {
            const ActorValueInfo* pWaiting = ActorValue::QInstance().pWAITING_FOR_PLAYER;
            if (!(pActor->GetActorValue(*pWaiting) >= 1.0f))
            {
                for (uint32_t j = 0; j < pFollowers->FollowersA.size; ++j)
                {
                    ActorSmartPointer spact;
                    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(pFollowers->FollowersA[j].hActor,
                                                                                           spact);
                    if (spact && spact->pCurrentProcess)
                    {
                        if (arOutFollowers.Find(spact) == 0xffffffff)
                        {
                            arOutFollowers.Add(spact);
                            ++uiCount;
                        }
                    }
                }
            }
        }
        ++i;
    }

    arOutFollowers.Remove(0, 1);
    return arOutFollowers.size != 0;
}
}   // namespace ns_Actor_CollectFollowers
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140dc0310  game/ai/Actor.cpp:10069
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_Actor_AddWornOutfitImpl {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}


// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    ~BSTArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = functor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

class TESBoundObject;
class TESObjectCELL;

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    struct Stack;

    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};



// src: PC_PDB_2019 (TESObjectREFR: pParentCell at 0xb8, pInventoryList at 0xf8)
class TESObjectREFR : public TESForm
{
public:
    // Collects the items of an outfit found in the inventory, then handles them.  src: PC_PDB_2019
    class HandleOutfitItemsFunctor
    {
    public:
        union SecondData
        {
            unsigned int uiStackIndex;
            void* pData;
        };

        typedef void (*SetSecondDataFunc)(ExtraDataList& arExtraList, unsigned int auiStackIndex, SecondData& arSecondData);

        HandleOutfitItemsFunctor(unsigned int auiOutfitID, TESObjectREFR* apRef, SetSecondDataFunc apSetSecondData)
            : uiCount(0), uiOutfitID(auiOutfitID), pCurrentItem(0), pRef(apRef), pSetSecondData(apSetSecondData)
        {
        }

        virtual void unresolved_vfunc_0();   // slot 0 (+0x0): not named by the facts
        virtual BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);   // slot 1 (+0x8)

        static void SetSecondDataAsStackIndex(ExtraDataList& arExtraList, unsigned int auiStackIndex, SecondData& arSecondData);
        void HandleCollectedItems();

        BSTArray<void*> kCollectedItems;
        unsigned int uiCount;
        unsigned int uiOutfitID;
        void* pCurrentItem;
        TESObjectREFR* pRef;
        SetSecondDataFunc pSetSecondData;
    };

    char cOBJ_REFR[0xb8 - sizeof(TESForm)];
    TESObjectCELL* pParentCell;
    char cOBJ_REFR2[0xf8 - 0xc0];
    BGSInventoryList* pInventoryList;
};

TESContainer* TESObjectREFR_HasContainer(const TESObjectREFR* apRef);   // TESObjectREFR::HasContainer

// src: PC_PDB_2019 (Actor)
class Actor : public TESObjectREFR
{
public:
    virtual void AddWornOutfitImpl(BGSOutfit* apOutfit, bool abQueueItem);
};

// Equips the outfit items it finds in the actor's inventory.  src: PC_PDB_2019 (EquipActorOutfitItemsFunctor)
class EquipActorOutfitItemsFunctor : public TESObjectREFR::HandleOutfitItemsFunctor
{
public:
    EquipActorOutfitItemsFunctor(unsigned int auiOutfitID, Actor* apActor, bool abQueueItem)
        : HandleOutfitItemsFunctor(auiOutfitID, apActor, &HandleOutfitItemsFunctor::SetSecondDataAsStackIndex), bQueueItem(abQueueItem)
    {
    }

    virtual BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

    bool bQueueItem;
};

// The container lambda: visits the base container's objects through the scratch item.
struct ContainerObjectVisitor
{
    BGSInventoryItem& rScratchItem;
    EquipActorOutfitItemsFunctor& rFunctor;
};

void TESContainer_ForEachContainerObject_lambda_f674fdb0(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

enum IO_TASK_PRIORITY
{
};

// src: PC_PDB_2019 (TES)
class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abIgnoreBuffered);
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL* apCell, NiPoint3* apPosition);
};

extern TES* tes_2;   // the TES singleton

// src: PC_PDB_2019 (TESObjectCELL::CheckRefWants3D)
class TESObjectCELL
{
public:
    static bool CheckRefWants3D(const TESObjectCELL* apCell, const TESObjectREFR* apRef);
};

// src: PC_PDB_2019 (ModelLoader)
class ModelLoader
{
public:
    void QueueReference(TESObjectREFR* apRef, IO_TASK_PRIORITY aePriority, bool abFromLoadGame);
};

extern ModelLoader* BSTSingletonSDMBase_pinstanceS_ModelLoader;   // ModelLoader::pinstanceS

bool ModelLoader_IsReferenceQueued(ModelLoader* apLoader, TESObjectREFR* apRef);   // ModelLoader::IsReferenceQueued
void ModelLoader_CancelReference(ModelLoader* apLoader, TESObjectREFR* apRef);   // ModelLoader::CancelReference

// Equips the items of a worn outfit the actor carries, and requeues its 3D when asked.
// src: PC_PDB_2019 0x140dc0310
void Actor::AddWornOutfitImpl(BGSOutfit* apOutfit, bool abQueueItem)
{
    if (apOutfit)
    {
        EquipActorOutfitItemsFunctor visit(apOutfit->iFormID, this, abQueueItem);
        BGSInventoryList* pList = pInventoryList;
        if (pList)
        {
            BSAutoReadLock kLock(pList->rwLock);
            pList->data.ForEach(visit);
        }
        else
        {
            TESContainer* pContainer = TESObjectREFR_HasContainer(this);
            if (pContainer)
            {
                ContainerObjectVisitor kVisitor = { BGSInventoryItem::GetScratchItem(), visit };
                TESContainer_ForEachContainerObject_lambda_f674fdb0(pContainer, kVisitor);
            }
        }
        visit.HandleCollectedItems();

        TESObjectCELL* pCell;
        if (abQueueItem && (pCell = pParentCell) != 0 && tes_2->IsCellLoaded(pCell, false) && TESObjectCELL::CheckRefWants3D(pCell, this))
        {
            if (ModelLoader_IsReferenceQueued(BSTSingletonSDMBase_pinstanceS_ModelLoader, this))
                ModelLoader_CancelReference(BSTSingletonSDMBase_pinstanceS_ModelLoader, this);
            ModelLoader* pLoader = BSTSingletonSDMBase_pinstanceS_ModelLoader;
            pLoader->QueueReference(this, tes_2->GetCellPriority(pCell, 0), false);
        }
    }
}
}   // namespace ns_Actor_AddWornOutfitImpl
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140de67e0  game/ai/Actor.cpp:11732
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_PutItemInReferenceFunctor_operator_call {
// src: PC_PDB_2019 0x140de67e0
#define BSTARRAY_SPECIAL_MEMBERS

class TESObjectREFR;
class TESBoundObject;

template <int A, int B>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iHandle(arOther.iHandle) {}
    uint32_t iHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

extern "C" BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
    long uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : pObject(0) {}
    NiPointer(const NiPointer& arOther) : pObject(arOther.pObject)
    {
        if (pObject) {
            _InterlockedIncrement(&pObject->uiRefCount);
        }
    }
    ~NiPointer()
    {
        if (pObject) {
            pObject->DecRefCount();
        }
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
};

class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR> GetOriginalReferenceHandle() const;
    void SetContainerReferenceHandle(BSPointerHandle<TESObjectREFR> aHandle);
};

template <uint32_t SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() : uiCapacity(0), bLocal(1) {}
    void* QBuffer() { return bLocal ? static_cast<void*>(cLocalBuffer) : pHeapBuffer; }
    void Deallocate();

    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    union {
        void* pHeapBuffer;
        char cLocalBuffer[SIZE];
    };
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();
};

template <uint32_t SIZE>
void BSTSmallArrayHeapAllocator<SIZE>::Deallocate()
{
    reinterpret_cast<BSTSmallArrayHeapAllocatorCore*>(this)->Deallocate();
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (Allocator::QBuffer()) {
            Allocator::Deallocate();
            size = 0;
        }
    }
    T* data() { return static_cast<T*>(Allocator::QBuffer()); }
    void PushBack(const T& arValue)
    {
        uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), Allocator::uiCapacity, sizeof(T));
        if (uiIndex != (uint32_t)-1) {
            T* p = data() + uiIndex;
            if (p) {
                *p = arValue;
            }
        }
    }
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

enum ITEM_REMOVE_REASON { ITEM_REMOVE_REASON_STORE_CONTAINER = 4 };

class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot005();
    virtual void Slot006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange(uint32_t auiChangeFlags);
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Slot050();
    virtual void Slot051();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Slot074();
    virtual void Slot075();
    virtual void Slot076();
    virtual void Slot077();
    virtual void Slot078();
    virtual void Slot079();
    virtual void Slot080();
    virtual void Slot081();
    virtual void Slot082();
    virtual void Slot083();
    virtual void Slot084();
    virtual void Slot085();
    virtual void Slot086();
    virtual void Slot087();
    virtual void Slot088();
    virtual void Slot089();
    virtual void Slot090();
    virtual void Slot091();
    virtual void Slot092();
    virtual void Slot093();
    virtual void Slot094();
    virtual void Slot095();
    virtual void Slot096();
    virtual void Slot097();
    virtual void Slot098();
    virtual void Slot099();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    char pad08[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    struct RemoveItemData {
        RemoveItemData(TESBoundObject* apObject, int aiCount, ITEM_REMOVE_REASON aeReason, TESObjectREFR* apOtherContainer)
            : pObject(apObject), iCount(aiCount), eReason(aeReason), pOtherContainer(apOtherContainer), pDropLoc(0), pRotate(0)
        {
        }
        BSTSmallArray<uint32_t, 4> StackIndices;
        TESBoundObject* pObject;
        int iCount;
        ITEM_REMOVE_REASON eReason;
        TESObjectREFR* pOtherContainer;
        const void* pDropLoc;
        const void* pRotate;
    };
    virtual BSPointerHandle<TESObjectREFR> RemoveItem(RemoveItemData& arData);
    char pad30[0x100 - 0x30];
    ExtraDataList* pExtraList;
    uint32_t GetInventoryObjectCount(const TESBoundObject* apObject) const;
};

namespace BSContainer {
    enum ForEachResult { FER_STOP = 0, FER_CONTINUE = 1 };
}

template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }
    T* pObject;
};

class BGSInventoryItem
{
public:
    struct Stack {
        void* vtable;
        uint32_t uiRefCount;
        Stack* pNextStack;
        ExtraDataList* pExtra;
    };
    TESBoundObject* pObject;
    BSTSmartPointer<Stack> spStackData;
};

// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::CreateHandle
BSPointerHandle<TESObjectREFR> BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFR* apRef);
// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer
__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle<TESObjectREFR>& arHandle, NiPointer<TESObjectREFR>& arspRef);

inline NiPointer<TESObjectREFR> GetSmartPointer(const BSPointerHandle<TESObjectREFR>& arHandle)
{
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(arHandle, spRef);
    return spRef;
}

inline BSPointerHandle<TESObjectREFR> MakeRefHandle(TESObjectREFR* apRef)
{
    if (apRef && (apRef->uiRefCount & 0x3FF) == 0) {
        return BSUntypedPointerHandle_21_5_hNull;
    }
    return BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(apRef);
}

class PutItemInReferenceFunctor
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem);

    TESObjectREFR& rSourceRef;
    TESObjectREFR* pTargetRef;
    TESBoundObject* pObj;
    int iNumber;
};

BSContainer::ForEachResult PutItemInReferenceFunctor::operator()(const BGSInventoryItem& arItem)
{
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    if (arItem.pObject == pObj) {
        ExtraDataList* pExtra = arItem.spStackData->pExtra;
        NiPointer<TESObjectREFR> spref = GetSmartPointer(pExtra->GetOriginalReferenceHandle());
        if (spref) {
            spref->pExtraList->SetContainerReferenceHandle(MakeRefHandle(pTargetRef));
            spref->AddChange(0x400);
        }
        while (iNumber > 0) {
            uint32_t uiBefore = rSourceRef.GetInventoryObjectCount(pObj);
            TESObjectREFR::RemoveItemData data(pObj, iNumber, ITEM_REMOVE_REASON_STORE_CONTAINER, pTargetRef);
            data.StackIndices.PushBack(0);
            rSourceRef.RemoveItem(data);
            iNumber += rSourceRef.GetInventoryObjectCount(pObj) - uiBefore;
        }
        eResult = BSContainer::FER_STOP;
    }
    return eResult;
}
}   // namespace ns_PutItemInReferenceFunctor_operator_call
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
