// src/f4staging/f4blk_1409d0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSExtraData.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x1409d0050
namespace f4m_1409d0050 {
class HandleManager;
class NiAVObject;
class TESObjectREFR;

enum SEX
{
    kMale = 0,    // names guessed
    kFemale = 1
};

// Only the values this function uses; names guessed.
enum PROCESS_TYPE
{
    kProcessMiddleHigh = 1,  // the process levels below the highest start here
    kProcessValue4 = 4       // meaning unknown
};

enum IO_TASK_PRIORITY
{
    kIOPriority7 = 7  // meaning unknown
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name is a guess (slot 1, called when the count reaches zero)

    long uiRefCount;  // +08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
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
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

extern const unsigned int DAT_1438cce04;  // the value of an empty handle

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : iHandle(DAT_1438cce04) {}

    unsigned int iHandle;  // guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type (0x14000ab60 here).
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || ((unsigned int)arspObject->uiRefCount >> 11) != uiIndex)
            {
                ahHandle.iHandle = 0;
                arspObject = 0;
            }
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;  // +00 guess
    unsigned int uiLockCount;     // +04 guess
};

class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;  // guess
};

class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char aucType) const;

    BSExtraData* pHead;      // +00 guess
    uint64_t uiUnknown08;    // meaning unknown
    uint64_t uiUnknown10;    // meaning unknown
};

class BSIntrusiveRefCounted
{
public:
    unsigned int uiRefCount;  // +00
};

class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    bool HasExtra(unsigned char aucType) const;
    BSExtraData* GetExtraData(unsigned char aucType) const;
    bool GetPowerArmorHandle(BSPointerHandle<TESObjectREFR>& arhHandle) const;
    char GetPowerArmorState() const;

    BaseExtraList ExtraData;      // +08
    BSReadWriteLock ExtraRWLock;  // +20
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();

    bool HasAnimationGraphManager() const;
};

class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
public:
    virtual ~SimpleAnimationGraphManagerHolder();

    uint64_t uiUnknown08;  // meaning unknown (the constructor clears it)
    uint64_t uiUnknown10;  // meaning unknown (the constructor clears it)
};

// Layout: capacity at +0, its top bit set while the elements use the local buffer at +8.
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t uiCapacity;
    union Data
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];  // the real inline element storage of a small array
    } kData;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// 8 bytes: a small array of two of them has a 16-byte local buffer.
struct SubgraphHandle
{
    uint64_t uiValue;  // meaning unknown
};

// Destroyed by DestroyPagedQueue_1400d3290; the constructor points +08 at +00.
struct PagedQueue_1400d3290
{
    void* pHead;           // +00 guess
    void* pTailLink;       // +08 guess: the address of the last link, pHead while empty
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint32_t uiUnknown30;  // meaning unknown
};

// Extra data type 0xCE. Layout from its constructor and destructor.
class ExtraAnimGraphPreload : public BSExtraData, public SimpleAnimationGraphManagerHolder
{
public:
    bool IsFinishedLoading();

    BSTArray<BSTSmallArray<SubgraphHandle, 2> > SubgraphsA;  // +30 guess: name
    PagedQueue_1400d3290 QueueA;                              // +48 guess: name
    PagedQueue_1400d3290 QueueB;                              // +80 guess: name
    PagedQueue_1400d3290 QueueC;                              // +B8 guess: name
    BSTSmallArray<SubgraphHandle, 2> SmallArrayA;             // +F0 guess: element type and name
    BSTSmallArray<SubgraphHandle, 2> SmallArrayB;             // +110 guess: element type and name
    BSTSmallArray<SubgraphHandle, 2> SmallArrayC;             // +130 guess: element type and name
    unsigned int uiUnknown150;                                // meaning unknown
    bool bUnknown154;                                         // meaning unknown (the destructor tests it)
    bool bUnknown155;                                         // meaning unknown (the destructor tests it)
    bool bUnknown156;                                         // set once the preload has finished; meaning guessed
};

class QueuedFile
{
public:
    bool GetAllChildrenFinished() const;
};

// Extra data type 0xCD; class name guessed (its vtable sits next to ExtraAnimGraphPreload's).
class ExtraPowerArmorPreload : public BSExtraData
{
public:
    QueuedFile* pQueuedFile;  // +18 guess
    bool bQueuedAddons;       // +20 guess: set once the armor addons were queued
};

class TESPackage
{
public:
    bool IsInterruptPackage();
};

class ActorPackageData;

class ActorPackage
{
public:
    BSSpinLock PackageLock;                         // +00
    TESPackage* pPackage;                           // +08
    ActorPackageData* pData;                        // +10
    BSPointerHandle<TESObjectREFR> hTarget;         // +18
    int iCurrentProcedureIndex;                     // +1C
    float fPackageStartTime;                        // +20
    unsigned int iModifiedPackageFlag;              // +24
    unsigned short iModifiedInterruptFlag;          // +28
    unsigned char ucActorPackageFlags;              // +2A
    unsigned char ucPreferredSpeed;                 // +2B
};

class AITimer
{
public:
    float fStartTime;  // +00
    float fDuration;   // +04
};

class Actor;
class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
class CachedValues;
class ObjectstoAcquire;
class TESBoundObject;
class BGSListForm;

class AIProcess
{
public:
    bool AreInitialSubGraphsLoaded(const Actor& arActor, IO_TASK_PRIORITY aePriority) const;
    unsigned short GetAll3DUpdateFlags() const;

    MiddleLowProcessData* pMiddleLow;                       // +00
    MiddleHighProcessData* pMiddleHigh;                     // +08
    HighProcessData* pHigh;                                 // +10
    ActorPackage CurrentPackage;                            // +18
    float fHourLastProcessed;                               // +48
    float fTimeAdjustmentsMade;                             // +4C
    unsigned int iDateLastProcessed;                        // +50
    CachedValues* pCachedValues;                            // +58
    int iNumberItemsActivate;                               // +60
    BSSimpleList<ObjectstoAcquire*> ObjectList;             // +68
    BSSimpleList<TESObjectREFR*> GenericLocationsList;      // +78
    ObjectstoAcquire* pAcquireObject;                       // +88
    ObjectstoAcquire* pSavedAcquireObject;                  // +90
    float fEssentialDownTimer;                              // +98
    float fDeathTime;                                       // +9C
    float fTrackedDamage;                                   // +A0
    TESBoundObject* pItemBeingUsed;                         // +A8
    AITimer fCombatDelayTimer;                              // +B0
    BSPointerHandle<TESObjectREFR> hFollowTarget;           // +B8
    BSPointerHandle<TESObjectREFR> hTarget;                 // +BC
    BSPointerHandle<TESObjectREFR> hGenericLocation;        // +C0
    BSPointerHandle<TESObjectREFR> hGenericSecondLocation;  // +C4
    BGSListForm* pTargetFormList;                           // +C8
    unsigned int CurrentSpeakingTopicID;                    // +D0
    BSPointerHandle<TESObjectREFR> hPatrolLocation;         // +D4
    BSPointerHandle<TESObjectREFR> hIdleTarget;             // +D8
    short sFormListNumb;                                    // +DC
    unsigned char ucLowProcessFlags;                        // +DE
    unsigned char ucProcessLevel;                           // +DF
};

class TESForm
{
public:
    virtual ~TESForm();
    // Unused virtual slots: placeholders that only keep the vtable layout.
    virtual void UnknownVirtual8();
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
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
    virtual void UnknownVirtualA0();
    virtual void UnknownVirtualA8();
    virtual void UnknownVirtualB0();
    virtual void UnknownVirtualB8();
    virtual void UnknownVirtualC0();
    virtual void UnknownVirtualC8();
    virtual void UnknownVirtualD0();
    virtual void UnknownVirtualD8();
    virtual void UnknownVirtualE0();
    virtual void UnknownVirtualE8();
    virtual void UnknownVirtualF0();
    virtual void UnknownVirtualF8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void UnknownVirtual148();
    virtual void UnknownVirtual150();
    virtual void UnknownVirtual158();
    virtual void UnknownVirtual160();
    virtual void UnknownVirtual168();
    virtual void UnknownVirtual170();
    virtual void UnknownVirtual178();
    virtual void UnknownVirtual180();
    virtual void UnknownVirtual188();
    virtual void UnknownVirtual190();
    virtual void UnknownVirtual198();
    virtual void UnknownVirtual1A0();
    virtual void UnknownVirtual1A8();
    virtual void UnknownVirtual1B0();
    virtual void UnknownVirtual1B8();
    virtual void UnknownVirtual1C0();
    virtual void UnknownVirtual1C8();
    virtual void UnknownVirtual1D0();
    virtual void UnknownVirtual1D8();
    virtual void UnknownVirtual1E0();
    virtual void UnknownVirtual1E8();
    virtual void UnknownVirtual1F0();
    virtual void UnknownVirtual1F8();
    virtual void UnknownVirtual200();
    virtual void UnknownVirtual208();
    virtual void UnknownVirtual210();
    virtual void UnknownVirtual218();
    virtual void UnknownVirtual220();
    virtual void UnknownVirtual228();
    virtual void UnknownVirtual230();
    virtual void UnknownVirtual238();
    virtual void UnknownVirtual240();
    virtual void UnknownVirtual248();

    void* SourceFiles;                // +08 (a TESFileContainer)
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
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
    unsigned char cNotifying;
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;

struct OBJ_REFR
{
    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
};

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
    // Unused virtual slots: placeholders that only keep the vtable layout.
    virtual void UnknownVirtual250();
    virtual void UnknownVirtual258();
    virtual void UnknownVirtual260();
    virtual void UnknownVirtual268();
    virtual void UnknownVirtual270();
    virtual void UnknownVirtual278();
    virtual void UnknownVirtual280();
    virtual void UnknownVirtual288();
    virtual void UnknownVirtual290();
    virtual void UnknownVirtual298();
    virtual void UnknownVirtual2A0();
    virtual void UnknownVirtual2A8();
    virtual void UnknownVirtual2B0();
    virtual void UnknownVirtual2B8();
    virtual void UnknownVirtual2C0();
    virtual void UnknownVirtual2C8();
    virtual void UnknownVirtual2D0();
    virtual void UnknownVirtual2D8();
    virtual void UnknownVirtual2E0();
    virtual void UnknownVirtual2E8();
    virtual void UnknownVirtual2F0();
    virtual void UnknownVirtual2F8();
    virtual void UnknownVirtual300();
    virtual void UnknownVirtual308();
    virtual void UnknownVirtual310();
    virtual void UnknownVirtual318();
    virtual void UnknownVirtual320();
    virtual void UnknownVirtual328();
    virtual void UnknownVirtual330();
    virtual void UnknownVirtual338();
    virtual void UnknownVirtual340();
    virtual void UnknownVirtual348();
    virtual void UnknownVirtual350();
    virtual void UnknownVirtual358();
    virtual void UnknownVirtual360();
    virtual void UnknownVirtual368();
    virtual void UnknownVirtual370();
    virtual void UnknownVirtual378();
    virtual void UnknownVirtual380();
    virtual void UnknownVirtual388();
    virtual void UnknownVirtual390();
    virtual void UnknownVirtual398();
    virtual void UnknownVirtual3A0();
    virtual void UnknownVirtual3A8();
    virtual void UnknownVirtual3B0();
    virtual void UnknownVirtual3B8();
    virtual void UnknownVirtual3C0();
    virtual void UnknownVirtual3C8();
    virtual void UnknownVirtual3D0();
    virtual void UnknownVirtual3D8();
    virtual void UnknownVirtual3E0();
    virtual void UnknownVirtual3E8();
    virtual void UnknownVirtual3F0();
    virtual void UnknownVirtual3F8();
    virtual void UnknownVirtual400();
    virtual void UnknownVirtual408();
    virtual void UnknownVirtual410();
    virtual void UnknownVirtual418();
    virtual void UnknownVirtual420();
    virtual void UnknownVirtual428();
    virtual void UnknownVirtual430();
    virtual void UnknownVirtual438();
    virtual void UnknownVirtual440();
    virtual void UnknownVirtual448();
    virtual void UnknownVirtual450();
    virtual void UnknownVirtual458();
    virtual NiAVObject* Get3D() const;      // slot 0x460
    virtual NiAVObject* UnknownVirtual468();  // returns the loaded 3D, like Get3D
    virtual bool UnknownVirtual470();
    virtual void UnknownVirtual478();
    virtual void UnknownVirtual480();
    virtual void UnknownVirtual488();
    virtual void UnknownVirtual490();
    virtual void UnknownVirtual498();
    virtual void UnknownVirtual4A0();
    virtual void UnknownVirtual4A8();
    virtual void UnknownVirtual4B0();
    virtual void UnknownVirtual4B8();
    virtual void UnknownVirtual4C0();
    virtual void UnknownVirtual4C8();
    virtual void UnknownVirtual4D0();
    virtual void UnknownVirtual4D8();
    virtual void UnknownVirtual4E0();
    virtual void UnknownVirtual4E8();
    virtual void UnknownVirtual4F0();
    virtual void UnknownVirtual4F8();
    virtual void UnknownVirtual500();
    virtual void UnknownVirtual508();
    virtual void UnknownVirtual510();
    virtual void UnknownVirtual518();
    virtual void UnknownVirtual520();
    virtual void UnknownVirtual528();
    virtual void UnknownVirtual530();
    virtual void UnknownVirtual538();
    virtual void UnknownVirtual540();
    virtual void UnknownVirtual548();
    virtual void UnknownVirtual550();
    virtual void UnknownVirtual558();
    virtual void UnknownVirtual560();
    virtual void UnknownVirtual568();
    virtual void UnknownVirtual570();
    virtual void UnknownVirtual578();
    virtual void UnknownVirtual580();
    virtual void UnknownVirtual588();
    virtual void UnknownVirtual590();
    virtual void UnknownVirtual598();
    virtual void UnknownVirtual5A0();
    virtual void UnknownVirtual5A8();
    virtual void UnknownVirtual5B0();
    virtual void UnknownVirtual5B8();
    virtual void UnknownVirtual5C0();
    virtual void UnknownVirtual5C8();
    virtual void UnknownVirtual5D0();
    virtual void UnknownVirtual5D8();
    virtual void UnknownVirtual5E0();
    virtual void UnknownVirtual5E8();
    virtual void UnknownVirtual5F0();
    virtual void UnknownVirtual5F8();
    virtual void UnknownVirtual600();
    virtual void UnknownVirtual608();
    virtual void UnknownVirtual610();
    virtual void UnknownVirtual618();
    virtual void UnknownVirtual620();
    virtual void UnknownVirtual628();

    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};

class ActorState
{
public:
    virtual ~ActorState();
    // Unused virtual slots: placeholders that only keep the vtable layout.
    virtual void UnknownVirtual8();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual float UnknownVirtual30();  // Actor reads it from its process

    unsigned int uiUnknown08;  // meaning unknown
    unsigned int uiUnknown0C;  // state bits; meaning unknown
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
class BGSLocation;

template <class T, class Owner>
class NiTFlags
{
public:
    T Flags;  // guess
};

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
    // Unused virtual slots: placeholders that only keep the vtable layout.
    virtual void UnknownVirtual630();
    virtual void UnknownVirtual638();
    virtual void UnknownVirtual640();
    virtual void DrawWeaponMagicHands(bool abDraw);  // slot 0x648

    bool IsRunning() const;
    SEX GetSex() const;
    void StopMoving(float afDelay);
    void InitiateClearPowerArmorExit();

    NiTFlags<unsigned int, Actor> m_uFlags;  // +2D0
    float fUpdateTargetTimer;                // +2D4
    NiPoint3 EditorLocCoord;                 // +2D8
    NiPoint3 EditorLocRot;                   // +2E4
    TESForm* pEditorLocForm;                 // +2F0
    BGSLocation* pEditorLocation;            // +2F8
    AIProcess* pCurrentProcess;              // +300
};

class PlayerCharacter : public Actor
{
};

extern Actor* DAT_1459d6fd0;            // the player (guess)
extern PlayerCharacter* DAT_145aa4388;  // the player character singleton

extern SettingT<GameSettingCollection> fPowerArmorPowerDrainPerSecondRunning;
extern SettingT<INISettingCollection> DAT_143758928;  // the INI setting bPreloadPAExit:GamePlay

namespace
{
// Member names guessed: the sex picks the addon models; the flag stays set when every addon was queued.
class QueueAddonsFunctor
{
public:
    explicit QueueAddonsFunctor(SEX aeSex) : eSex(aeSex), bAllQueued(true) {}

    SEX eSex;
    bool bAllQueued;
};
}

// `anonymous namespace'::ForEachArmorAddonToBeReequipped<`anonymous namespace'::QueueAddonsFunctor>
void FUN_1409d90a0(Actor& arActor, QueueAddonsFunctor& arFunctor);

namespace PowerArmor
{
void DrainPlayerBattery(float afAmount);
bool IsExitLocationClear(const Actor& arActor, TESObjectREFR** appBlocker);
void PreloadSwitchFromPowerArmor(Actor& arWearer, TESObjectREFR& arFurniture);
void SwitchFromPowerArmorFurnitureLoaded(Actor& arWearer, PROCESS_TYPE aeProcess);
void SwitchFromPowerArmorActorLoaded(Actor& arWearer, PROCESS_TYPE aeProcess);
void DoActorToFurnitureSwap(Actor& arWearer, TESObjectREFR& arFurniture, PROCESS_TYPE aeProcess);
void Update(Actor& arWearer, float afDelta);
}

// src: PC_PDB_2019 0x1409d0050
void PowerArmor::Update(Actor& arWearer, float afDelta)
{
    if (&arWearer == DAT_1459d6fd0 && arWearer.IsRunning())
        DrainPlayerBattery(fPowerArmorPowerDrainPerSecondRunning.uValue.f * afDelta);

    BSPointerHandle<TESObjectREFR> hArmorFurniture;
    if (!arWearer.spExtraList.pPtr->GetPowerArmorHandle(hArmorFurniture))
        return;

    NiPointer<TESObjectREFR> sparmorFurniture;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hArmorFurniture, sparmorFurniture);
    if (!sparmorFurniture)
        return;

    ExtraAnimGraphPreload* pPreload;
    {
        ExtraDataList* pExtraList = arWearer.spExtraList.pPtr;
        BSAutoReadLock lock(&pExtraList->ExtraRWLock);
        pPreload = static_cast<ExtraAnimGraphPreload*>(pExtraList->ExtraData.GetExtraData(0xCE));
    }

    char cState = arWearer.spExtraList.pPtr->GetPowerArmorState();
    if (cState >= 3 && (int)((arWearer.uiUnknown0C >> 1) & 7) >= 3)
    {
        arWearer.DrawWeaponMagicHands(false);
    }
    else if (cState >= 3 && static_cast<ActorState&>(arWearer).UnknownVirtual30() > 5.0f)
    {
        arWearer.StopMoving(1.0f);
    }
    else if (cState == 3)
    {
        if (sparmorFurniture->UnknownVirtual468())
            SwitchFromPowerArmorFurnitureLoaded(arWearer, kProcessValue4);
    }
    else if (cState == 5)
    {
        if (!pPreload && arWearer.UnknownVirtual468() && arWearer.HasAnimationGraphManager()
            && !(arWearer.uiUnknown0C & 0xC0000)
            && (&arWearer != DAT_1459d6fd0 || DAT_145aa4388->UnknownVirtual470()))
        {
            AIProcess* pProcess = arWearer.pCurrentProcess;
            if (pProcess && pProcess->AreInitialSubGraphsLoaded(arWearer, kIOPriority7)
                && (pProcess->ucProcessLevel >= kProcessMiddleHigh || !pProcess->GetAll3DUpdateFlags()))
            {
                if (&arWearer == DAT_1459d6fd0 || IsExitLocationClear(arWearer, 0))
                {
                    SwitchFromPowerArmorActorLoaded(arWearer, kProcessValue4);
                }
                else if (arWearer.pCurrentProcess)
                {
                    TESPackage* pPackage = arWearer.pCurrentProcess->CurrentPackage.pPackage;
                    if (!pPackage || !pPackage->IsInterruptPackage())
                        arWearer.InitiateClearPowerArmorExit();
                }
            }
        }
    }
    else if (cState == 4)
    {
        if (!pPreload || pPreload->IsFinishedLoading())
        {
            if (pPreload)
                pPreload->bUnknown156 = true;
            DoActorToFurnitureSwap(arWearer, *sparmorFurniture, kProcessValue4);
        }
    }

    if (DAT_143758928.uValue.b && &arWearer == DAT_1459d6fd0 && arWearer.spExtraList.pPtr->GetPowerArmorState() == 2)
    {
        if (arWearer.spExtraList.pPtr->HasExtra(0xCE))
        {
            ExtraPowerArmorPreload* pArmorPreload =
                static_cast<ExtraPowerArmorPreload*>(arWearer.spExtraList.pPtr->GetExtraData(0xCD));
            if (pArmorPreload && pArmorPreload->pQueuedFile && !pArmorPreload->bQueuedAddons
                && pArmorPreload->pQueuedFile->GetAllChildrenFinished())
            {
                QueueAddonsFunctor degradeFunctor(arWearer.GetSex());
                FUN_1409d90a0(arWearer, degradeFunctor);
                if (degradeFunctor.bAllQueued)
                    pArmorPreload->bQueuedAddons = true;
            }
        }
        else
        {
            PreloadSwitchFromPowerArmor(arWearer, *sparmorFurniture);
        }
    }
}
}   // namespace f4m_1409d0050
