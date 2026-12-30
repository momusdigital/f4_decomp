// Functions of game/magic/ReanimateEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "BSSoundHandle.h"
#include "AITimeStamp.h"
#include "BSReadWriteLock.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include <new>
#include "shared/ReferenceEffectController.h"
#include "ActorState.h"
#include "ActorValueStorage.h"
#include "ACTOR_CRITICAL_STAGE.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSPointerHandle.h"
#include "BSIntrusiveRefCounted.h"
#include "types/BGSLocation.h"
#include "types/ActorMover.h"
#include "types/BGSKeyword.h"
#include "types/BGSDialogueBranch.h"
#include "types/ActorMagicCaster.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BSAnimationGraphEvent.h"

// @f4 0x140c7b5e0  game/magic/ReanimateEffect.cpp:143
namespace ns_ReanimateEffect_Start {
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

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager::Release(pObject);
    }
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }

    T* pPtr;
};

namespace RagdollSystemUtils
{
    struct HasRagdollFunctor
    {
        HasRagdollFunctor() : bHasRagdoll(false) {}

        bool bHasRagdoll;   // name is a guess: set when a graph has a ragdoll
    };
}

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class BSAnimationGraphEvent;
class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
public:
    template <class Functor>
    void ForEachAnimationGraph(Functor& arFunctor);
};

class BSFixedString;

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void UnknownVirtual08();   // placeholder, not used here
    virtual void UnknownVirtual10();   // placeholder, not used here
    virtual void UnknownVirtual18();   // placeholder, not used here
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager>& arspGraphManager) const;   // name is a guess

    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& arspGraphManager) const
    {
        return GetAnimationGraphManagerImpl(arspGraphManager);
    }

    // Inline template; the game keeps out-of-line copies for some functors (0x140d64360).
    template <class Functor>
    void ForEachAnimationGraph(Functor& arFunctor)
    {
        BSTSmartPointer<BSAnimationGraphManager> spmanager;
        if (GetAnimationGraphManager(spmanager))
            spmanager->ForEachAnimationGraph(arFunctor);
    }
};

// IAnimationGraphManagerHolder::SetGraphVariable, int value form (not bound in the symbol map)
bool IAnimationGraphManagerHolder_SetGraphVariable_int(IAnimationGraphManagerHolder* apHolder, const BSFixedString& arName, int aiValue);

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };

class TESForm : public BaseFormComponent
{
public:
    // Placeholders for the virtual slots of BaseFormComponent and TESForm, not used here (keep the slot offsets).
    virtual void UnknownVirtual008(), UnknownVirtual010(), UnknownVirtual018(), UnknownVirtual020(), UnknownVirtual028(), UnknownVirtual030();
    virtual void UnknownVirtual038(), UnknownVirtual040(), UnknownVirtual048(), UnknownVirtual050(), UnknownVirtual058(), UnknownVirtual060();
    virtual void UnknownVirtual068(), UnknownVirtual070(), UnknownVirtual078(), UnknownVirtual080(), UnknownVirtual088(), UnknownVirtual090();
    virtual void UnknownVirtual098(), UnknownVirtual0A0(), UnknownVirtual0A8(), UnknownVirtual0B0(), UnknownVirtual0B8(), UnknownVirtual0C0();
    virtual void UnknownVirtual0C8(), UnknownVirtual0D0(), UnknownVirtual0D8(), UnknownVirtual0E0(), UnknownVirtual0E8(), UnknownVirtual0F0();
    virtual void UnknownVirtual0F8(), UnknownVirtual100(), UnknownVirtual108(), UnknownVirtual110(), UnknownVirtual118(), UnknownVirtual120();
    virtual void UnknownVirtual128(), UnknownVirtual130(), UnknownVirtual138(), UnknownVirtual140(), UnknownVirtual148(), UnknownVirtual150();
    virtual void UnknownVirtual158(), UnknownVirtual160(), UnknownVirtual168(), UnknownVirtual170(), UnknownVirtual178(), UnknownVirtual180();
    virtual void UnknownVirtual188(), UnknownVirtual190(), UnknownVirtual198(), UnknownVirtual1A0(), UnknownVirtual1A8(), UnknownVirtual1B0();
    virtual void UnknownVirtual1B8(), UnknownVirtual1C0(), UnknownVirtual1C8(), UnknownVirtual1D0(), UnknownVirtual1D8(), UnknownVirtual1E0();
    virtual void UnknownVirtual1E8(), UnknownVirtual1F0(), UnknownVirtual1F8(), UnknownVirtual200(), UnknownVirtual208(), UnknownVirtual210();
    virtual void UnknownVirtual218(), UnknownVirtual220(), UnknownVirtual228(), UnknownVirtual230(), UnknownVirtual238(), UnknownVirtual240();
    virtual void UnknownVirtual248();

    TESFileContainer SourceFiles;      // +08
    unsigned int iFormFlags;           // +10
    unsigned int iFormID;              // +14
    unsigned short sInGameFormFlags;   // +18
    unsigned char cFormType;           // +1A
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t uiCapacity;
    union Data
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];   // real inline storage for N bytes of elements
    } kData;
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;                                      // +00
    BSTArray<BSTEventSink<Event>*> pSinksA;                // +08
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;     // +20
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;   // +38
    char cNotifying;                                       // +50
};



namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

struct OBJ_REFR
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
};

// PC_PDB_2019 bases and fields; the members of the small bases are not used here.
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
    // Placeholders for the TESObjectREFR virtual slots before IsDead (keep the slot offsets).
    virtual void UnknownVirtual250(), UnknownVirtual258(), UnknownVirtual260(), UnknownVirtual268(), UnknownVirtual270(), UnknownVirtual278();
    virtual void UnknownVirtual280(), UnknownVirtual288(), UnknownVirtual290(), UnknownVirtual298(), UnknownVirtual2A0(), UnknownVirtual2A8();
    virtual void UnknownVirtual2B0(), UnknownVirtual2B8(), UnknownVirtual2C0(), UnknownVirtual2C8(), UnknownVirtual2D0(), UnknownVirtual2D8();
    virtual void UnknownVirtual2E0(), UnknownVirtual2E8(), UnknownVirtual2F0(), UnknownVirtual2F8(), UnknownVirtual300(), UnknownVirtual308();
    virtual void UnknownVirtual310(), UnknownVirtual318(), UnknownVirtual320(), UnknownVirtual328(), UnknownVirtual330(), UnknownVirtual338();
    virtual void UnknownVirtual340(), UnknownVirtual348(), UnknownVirtual350(), UnknownVirtual358(), UnknownVirtual360(), UnknownVirtual368();
    virtual void UnknownVirtual370(), UnknownVirtual378(), UnknownVirtual380(), UnknownVirtual388(), UnknownVirtual390(), UnknownVirtual398();
    virtual void UnknownVirtual3A0(), UnknownVirtual3A8(), UnknownVirtual3B0(), UnknownVirtual3B8(), UnknownVirtual3C0(), UnknownVirtual3C8();
    virtual void UnknownVirtual3D0(), UnknownVirtual3D8(), UnknownVirtual3E0(), UnknownVirtual3E8(), UnknownVirtual3F0(), UnknownVirtual3F8();
    virtual void UnknownVirtual400(), UnknownVirtual408(), UnknownVirtual410(), UnknownVirtual418(), UnknownVirtual420(), UnknownVirtual428();
    virtual void UnknownVirtual430(), UnknownVirtual438(), UnknownVirtual440(), UnknownVirtual448(), UnknownVirtual450(), UnknownVirtual458();
    virtual void UnknownVirtual460(), UnknownVirtual468(), UnknownVirtual470(), UnknownVirtual478(), UnknownVirtual480(), UnknownVirtual488();
    virtual void UnknownVirtual490(), UnknownVirtual498(), UnknownVirtual4A0(), UnknownVirtual4A8(), UnknownVirtual4B0(), UnknownVirtual4B8();
    virtual void UnknownVirtual4C0(), UnknownVirtual4C8(), UnknownVirtual4D0(), UnknownVirtual4D8(), UnknownVirtual4E0(), UnknownVirtual4E8();
    virtual void UnknownVirtual4F0(), UnknownVirtual4F8(), UnknownVirtual500(), UnknownVirtual508(), UnknownVirtual510(), UnknownVirtual518();
    virtual void UnknownVirtual520(), UnknownVirtual528(), UnknownVirtual530(), UnknownVirtual538(), UnknownVirtual540(), UnknownVirtual548();
    virtual void UnknownVirtual550(), UnknownVirtual558(), UnknownVirtual560(), UnknownVirtual568(), UnknownVirtual570(), UnknownVirtual578();
    virtual void UnknownVirtual580(), UnknownVirtual588(), UnknownVirtual590(), UnknownVirtual598(), UnknownVirtual5A0(), UnknownVirtual5A8();
    virtual void UnknownVirtual5B0(), UnknownVirtual5B8(), UnknownVirtual5C0(), UnknownVirtual5C8(), UnknownVirtual5D0(), UnknownVirtual5D8();
    virtual void UnknownVirtual5E0(), UnknownVirtual5E8(), UnknownVirtual5F0(), UnknownVirtual5F8();
    virtual bool IsDead(bool abNotEssential) const;   // +0x600

    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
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

template <class T, class Owner>
class NiTFlags
{
public:
    T uiFlags;   // name is a guess
};



struct BSNonReentrantSpinLock
{
    uint32_t uiLock;   // name is a guess
};



class AIProcess;
class MagicItem;
class NiAVObject;
class MovementControllerNPC;
class TESPackage;
class CombatController;
class TESFaction;
class SpellItem;
class CastPowerItem;
class TESRace;
class Perks;
class BipedAnim;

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
    void RestoreFullHealthAndConditions();
    void PostReanimate();
    NiAVObject* GetRoot3D() const;

    // PC_PDB_2019 fields.
    NiTFlags<unsigned int, Actor> m_uFlags;                        // +2D0
    float fUpdateTargetTimer;                                      // +2D4
    NiPoint3 EditorLocCoord;                                       // +2D8
    NiPoint3 EditorLocRot;                                         // +2E4
    TESForm* pEditorLocForm;                                       // +2F0
    BGSLocation* pEditorLocation;                                  // +2F8
    AIProcess* pCurrentProcess;                                    // +300
    ActorMover* pActorMover;                                       // +308
    BGSKeyword* pSpeakingAnimArchType;                             // +310
    BSTSmartPointer<MovementControllerNPC> spMovementController;   // +318
    TESPackage* pInitialPackage;                                   // +320
    CombatController* pCombatController;                           // +328
    TESFaction* pVendorFaction;                                    // +330
    ActorValueStorage AVStorage;                                   // +338
    BGSDialogueBranch* pExclusiveBranch;                           // +370
    ACTOR_CRITICAL_STAGE eCriticalStage;                           // +378
    BSPointerHandle<TESObjectREFR> hDialogueItemTarget;            // +37C
    BSPointerHandle<Actor> hCurrentCombatTarget;                   // +380
    BSPointerHandle<Actor> hMyKiller;                              // +384
    float fCheckMyDeadBodyTimer;                                   // +388
    float fVoiceTimer;                                             // +38C
    float fVoiceLengthTotal;                                       // +390
    float fUnderWaterTimer;                                        // +394
    int iThiefCrimeStamp;                                          // +398
    int iActionValue;                                              // +39C
    float fTimeronAction;                                          // +3A0
    AITimeStamp fCalculateVendorFactionTimer;                      // +3A4
    unsigned int iIntimidateBribeDayStamp;                         // +3A8
    float fEquippedWeight;                                         // +3AC
    BSTSmallArray<SpellItem*, 1> AddedSpellsA;                     // +3B0
    ActorMagicCaster* pMagicCastersA[4];                           // +3C8 one per casting source
    MagicItem* pSelectedSpell[4];                                  // +3E8 one per casting source
    CastPowerItem* pCastPowerItems;                                // +408
    TESForm* pSelectedPower;                                       // +410
    TESRace* pRace;                                                // +418
    Perks* pPerks;                                                 // +420
    BSTSmartPointer<BipedAnim> spBiped;                            // +428
    BSNonReentrantSpinLock AddingToOrRemovingFromScene;            // +430
    BSReadWriteLock PerkArrayLock;                                 // +434
    unsigned int uiFlags;                                          // +43C
};

class AIProcess
{
public:
    void SetReanimateData(Actor* apCaster, MagicItem* apSpell);   // parameter names are guesses
};

struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

class HandleManager;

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

class BSStringPool { public: struct Entry; };

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

extern BSFixedString FixedStrings_strGetUpType;   // the graph variable name (real symbol name unknown)

class BGSAction;

class ActionInput
{
public:
    enum ACTIONPRIORITY : int;
    struct Data
    {
        Data(float afValue) : fValue(afValue) {}
        float fValue;   // name is a guess
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData);

public:
    NiPointer<TESObjectREFR> spRef;         // +08 name is a guess
    NiPointer<TESObjectREFR> spTargetRef;   // +10 name is a guess
    BGSAction* pAction;                     // +18 name is a guess
    ACTIONPRIORITY ePriority;               // +20 name is a guess
    Data data;                              // +24 name is a guess
};

class TESIdleForm;
class ActionOutput
{
public:
    ActionOutput() : uiUnknown10(0), pUnknown18(0), pUnknown20(0), uiUnknown28(0) {}

    BSFixedString strEvent;         // +00 name is a guess
    BSFixedString strSecondEvent;   // +08 name is a guess
    uint32_t uiUnknown10;           // meaning unknown
    TESIdleForm* pUnknown18;               // meaning unknown (zeroed as a pointer)
    TESIdleForm* pUnknown20;               // meaning unknown (zeroed as a pointer)
    uint32_t uiUnknown28;           // meaning unknown
};

class BGSActionData : public ActionInput, public ActionOutput
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData)
        : ActionInput(aePriority, apRef, apAction, apTargetRef, aData), uiFlags(0)
    {
    }
    virtual ~BGSActionData() {}

    uint32_t uiFlags;
};

class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef, Data aData)
        : BGSActionData(aePriority, apRef, apAction, apTargetRef, aData)
    {
    }

    virtual bool DoIt();
};

class BGSAction : public TESForm
{
};

class BGSDefaultObjectManager : public TESForm
{
public:
    TESForm* objects[394];   // the default form pointers, cleared as one array
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

struct hknpMotionPropertiesId
{
    enum Preset
    {
        kPresetHeldStill = 2   // reasoned name: the body is held still, not simulated
    };
};

class TaskQueueInterface
{
public:
    void QueueHavokMotionChange(NiAVObject* __restrict apObject, hknpMotionPropertiesId::Preset aePreset, bool abFlag);   // parameter names are guesses
    void QueueHavokInit(TESObjectREFR* apRef);
};

extern TaskQueueInterface* TaskQueueInterface_pInstance;   // TaskQueueInterface singleton

class NiNode;
class EffectItem;
class TESBoundObject;
class ReferenceEffect;

class ActiveEffect : public BSIntrusiveRefCounted
{
public:
    virtual ~ActiveEffect();
    // Placeholders for virtual slots this function does not use (keep the slot offsets).
    virtual void UnknownVirtual008(), UnknownVirtual010(), UnknownVirtual018(), UnknownVirtual020(), UnknownVirtual028(), UnknownVirtual030();
    virtual void UnknownVirtual038(), UnknownVirtual040(), UnknownVirtual048(), UnknownVirtual050(), UnknownVirtual058(), UnknownVirtual060();
    virtual void UnknownVirtual068(), UnknownVirtual070(), UnknownVirtual078(), UnknownVirtual080(), UnknownVirtual088(), UnknownVirtual090();
    virtual void UnknownVirtual098(), UnknownVirtual0A0();
    virtual void ClearTargetImpl();

protected:
    virtual void Start();

public:
    void Dispel(bool abForce);   // parameter name is a guess

    // PC_PDB_2019 field names; the types of the first two members are reduced to their sizes.
    uint64_t uiUnknown10;                    // meaning unknown (HitEffectController)
    uint64_t uiUnknown18;                    // meaning unknown (HitEffectController)
    uint64_t uiUnknown20;                    // meaning unknown (HitEffectController)
    uint64_t uiUnknown28;                    // meaning unknown (HitEffectController)
    uint64_t uiUnknown30;                    // meaning unknown (PersistentSound)
    BSPointerHandle<Actor> hCaster;          // +38
    NiPointer<NiNode> spSourceNode;          // +40
    MagicItem* pSpell;                       // +48
    EffectItem* pEffect;                     // +50
    MagicTarget* pTarget;                    // +58
    TESBoundObject* pSource;                 // +60
    BSSimpleList<ReferenceEffect*>* pHitEffects;   // +68
    MagicItem* pDisplacementSpell;           // +70
    float fElapsedSeconds;                   // +78
    float fDuration;                         // +7C
    float fMagnitude;                        // +80
    unsigned int uiFlags;                    // +84
    int eConditionStatus;                    // +88
    unsigned short usUniqueID;               // +8C
    int eCastingSource;                      // +90
};

class CommandEffect : public ActiveEffect
{
protected:
    virtual void Start();

public:
    BSPointerHandle<Actor> hCommandedActor;   // +98
};

class ReanimateEffect : public CommandEffect
{
protected:
    virtual void Start();

public:
    bool bGettingUp;   // +A0
    bool bPermanent;   // +A1
};

static_assert(offsetof(Actor, pCurrentProcess) == 0x300, "pCurrentProcess offset");
static_assert(offsetof(Actor, uiFlags) == 0x43c, "uiFlags offset");
static_assert(offsetof(ReanimateEffect, bGettingUp) == 0xa0, "bGettingUp offset");

// src: PC_PDB_2019 0x140c7b5e0
void ReanimateEffect::Start()
{
    NiPointer<Actor> spcaster;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(BSPointerHandle<Actor>(hCaster), spcaster);
    if (spcaster)
    {
        NiPointer<Actor> spcommandedActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(BSPointerHandle<Actor>(hCommandedActor), spcommandedActor);
        if (spcommandedActor && spcommandedActor->IsDead(false))
        {
            spcommandedActor->RestoreFullHealthAndConditions();
            spcommandedActor->uiFlags |= 0x100;   // flag bit 8, name unknown
            if (spcommandedActor->pCurrentProcess)
                spcommandedActor->pCurrentProcess->SetReanimateData(spcaster, pSpell);

            RagdollSystemUtils::HasRagdollFunctor hasRagdollFunct;
            spcommandedActor->ForEachAnimationGraph(hasRagdollFunct);

            if (hasRagdollFunct.bHasRagdoll)
            {
                IAnimationGraphManagerHolder_SetGraphVariable_int(spcommandedActor, FixedStrings_strGetUpType, 0);
                // default object 104: the get-up action (name is a guess)
                BGSDefaultObjectManager& rDefaults = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
                TESActionData getUpAction(ActionInput::ACTIONPRIORITY(2), spcommandedActor, static_cast<BGSAction*>(rDefaults.objects[104]), 0, ActionInput::Data(0.0f));
                getUpAction.DoIt();
            }
            else
            {
                TaskQueueInterface* pTaskQueue = TaskQueueInterface_pInstance;
                pTaskQueue->QueueHavokMotionChange(spcommandedActor->GetRoot3D(), hknpMotionPropertiesId::kPresetHeldStill, false);
                TaskQueueInterface_pInstance->QueueHavokInit(spcommandedActor);
                spcommandedActor->PostReanimate();
            }
            CommandEffect::Start();
        }
    }
    else
    {
        Dispel(true);
    }
}
}   // namespace ns_ReanimateEffect_Start

// @f4 0x140c7b840  game/magic/ReanimateEffect.cpp:67
namespace ns_ReanimateEffect_Update {
// The base of every form.  src: RTTI (TESForm), PC_PDB_2019 (layout)
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();

    // Form flag 0x20 marks a deleted form.
    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An object that handles can point at; the low 10 bits of its count are references.  src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};


// A BSTArray of event sinks on the heap allocator.
struct Unknown_SinkArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};


// A NiPoint3 aligned to 16 bytes.  src: PC_PDB_2019 NiPoint3A
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
};

class TESBoundObject;

// The placement of a reference.  src: PC_PDB_2019 OBJ_REFR
struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

struct BSActiveGraphIfInactiveEvent;
// src: PC_PDB_2019 BGSInventoryListEvent
struct BGSInventoryListEvent {
    struct Event;
};
class TESObjectCELL;
struct LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

// An intrusive smart pointer.  src: PC_PDB_2019 BSTSmartPointer<ExtraDataList,BSTSmartPointerIntrusiveRefCount>
template <class T>
class BSTSmartPointer {
public:
    T* operator->() const { return pObj; }

    T* pObj;
};

// src: PC_PDB_2019 IAnimationGraphManagerHolder
class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};



// src: PC_PDB_2019 ActorValueEvents
namespace ActorValueEvents {
struct ActorValueChangedEvent;
}

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases and layout)
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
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


// src: PC_PDB_2019 IMovementState
class IMovementState {
public:
    virtual ~IMovementState();
};


// src: RTTI (Actor), PC_PDB_2019 (bases)
class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
};

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    NiPointer& operator=(const NiPointer& aRhs)
    {
        T* pOld = m_pObject;
        if (pOld != aRhs.m_pObject) {
            if (aRhs.m_pObject) {
                aRhs.m_pObject->IncRefCount();
            }
            m_pObject = aRhs.m_pObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};


// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = rEntry.spPointer.m_pObject;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// A NiPointer that takes its object from a handle.  src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};


class ActiveEffect;

// The hit effects of an active effect.  src: PC_PDB_2019 ActiveEffectReferenceEffectController
class ActiveEffectReferenceEffectController : public ReferenceEffectController {
public:
    ActiveEffect* pEffect;
    NiPoint3 WindPoint;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
};


class NiNode;
class MagicItem;
class EffectItem;
class ReferenceEffect;

// src: PC_PDB_2019 MagicSystem
namespace MagicSystem {
    // src: PC_PDB_2019 MagicSystem::CastingSource
    enum CastingSource {
    };
}

// A magic effect active on a target.  src: PC_PDB_2019 ActiveEffect
class ActiveEffect : public BSIntrusiveRefCounted {
public:
    // src: PC_PDB_2019 ActiveEffect::ConditionStatus
    enum ConditionStatus {
    };

    virtual ~ActiveEffect();
    virtual void Update(float afSecondsElapsed);

    ActiveEffectReferenceEffectController HitEffectController;
    BSSoundHandle PersistentSound;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCaster;
    NiPointer<NiNode> spSourceNode;
    MagicItem* pSpell;
    EffectItem* pEffect;
    MagicTarget* pTarget;
    TESBoundObject* pSource;
    BSSimpleList<ReferenceEffect*>* pHitEffects;
    MagicItem* pDisplacementSpell;
    float fElapsedSeconds;
    float fDuration;
    float fMagnitude;
    uint32_t uiFlags;
    ConditionStatus eConditionStatus;
    uint16_t usUniqueID;
    MagicSystem::CastingSource eCastingSource;
};

// An effect that puts an actor under the caster's command.  src: PC_PDB_2019 CommandEffect
class CommandEffect : public ActiveEffect {
public:
    virtual void Update(float afSecondsElapsed);

    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hCommandedActor;
};

// An effect that raises a dead actor.  src: PC_PDB_2019 ReanimateEffect
class ReanimateEffect : public CommandEffect {
public:
    virtual void Update(float afSecondsElapsed);

    bool bGettingUp;
    bool bPermanent;
};

// Waits until the actor has got up, then updates the command.
// src: PC_PDB_2019 0x140c7b840
void ReanimateEffect::Update(float afSecondsElapsed)
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spcommandedActor(hCommandedActor);
    if (spcommandedActor) {
        bGettingUp = bGettingUp && spcommandedActor->nLifeState != 4;
        if (!bGettingUp) {
            CommandEffect::Update(afSecondsElapsed);
        }
    }
}
}   // namespace ns_ReanimateEffect_Update
