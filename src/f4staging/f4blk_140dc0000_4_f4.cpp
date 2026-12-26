// src/f4staging/f4blk_140dc0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stddef.h>
#include "BSFixedString.h"
#include "TESForm.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x140dc40a0
namespace f4m_140dc40a0 {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

class BSIntrusiveRefCounted
{
public:
    long DecRef() { return _InterlockedDecrement(&uiRefCount); }
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apPtr)
    {
        if (apPtr->DecRef() == 0)
            delete apPtr;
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
    T& operator*() const { return *pPtr; }
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class bhkWorld;

namespace RagdollSystemUtils
{
struct SetPhysicsWorldFunctor
{
    SetPhysicsWorldFunctor(bhkWorld* apWorld) : pWorld(apWorld), bUnknown08(false) {}
    bhkWorld* pWorld;   // name is a guess
    bool bUnknown08;    // meaning unknown
};
}

class BSAnimationGraphEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>, public BSIntrusiveRefCounted
{
public:

    template <class F>
    void ForEachAnimationGraph(F& arFunctor);
};

class BSFixedString;

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
protected:
    virtual bool NotifyAnimationGraphImpl(const BSFixedString& arEventName);
public:
    virtual void UnknownVirtual10();   // placeholder, not used here
protected:
    virtual void ModifyInitialAnimationStateImpl(bool abUnknown);
public:
    virtual bool UnknownVirtual20(BSTSmartPointer<BSAnimationGraphManager>& arspAnimGraphMgr) const = 0;   // the slot GetAnimationGraphManager calls
protected:
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager>& arspAnimGraphMgr) = 0;
public:
    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager>& arspAnimGraphMgr) const
    {
        return UnknownVirtual20(arspAnimGraphMgr);
    }

    template <class F>
    void ForEachAnimationGraph(F& arFunctor)
    {
        BSTSmartPointer<BSAnimationGraphManager> spAnimGraphMgr;
        if (GetAnimationGraphManager(spAnimGraphMgr))
            spAnimGraphMgr->ForEachAnimationGraph(arFunctor);
    }
};

class BSExtraData
{
public:
    virtual ~BSExtraData();
    BSExtraData* pNext;
    unsigned short usFlags;
    unsigned char cEtype;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t uiCapacity;
    union Data
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];   // the local buffer of the small array
    } kData;
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

struct SubgraphHandle
{
    uint64_t uiValue;   // meaning unknown
};

class SimpleAnimationGraphManagerLoadingTask;

class SimpleAnimationGraphManagerHolder : public IAnimationGraphManagerHolder
{
public:
    BSTSmartPointer<BSAnimationGraphManager> spAnimationGraphManager;
    SimpleAnimationGraphManagerLoadingTask* spLoadingTask;   // NiPointer in the original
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

// Extra data type 0xCE.
class ExtraAnimGraphPreload : public BSExtraData, public SimpleAnimationGraphManagerHolder
{
public:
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


class BaseExtraList
{
public:
    BSExtraData* GetExtraData(unsigned char type) const;
    BSExtraData* pHead;          // name is a guess
    BSExtraData** ppTail;        // name is a guess
    unsigned char* pPresenceBits;   // name is a guess
};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    uint32_t uiUnknown00;   // meaning unknown
    uint32_t uiUnknown04;   // meaning unknown
};

template <class T>
struct BSAutoLockReadLockPolicy
{
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class ExtraDataList : public BSIntrusiveRefCounted
{
public:
    BSExtraData* GetByType(unsigned char type)
    {
        BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(ExtraRWLock);
        return ExtraData.GetExtraData(type);
    }

    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

class BGSLoadFormData;
class BGSSaveLoadChangesMap;

class BGSSaveLoadGame
{
public:
    // +0x0: TESFileCollection SavedFiles (not used here)
    uint64_t uiUnknown0;   // meaning unknown
    uint64_t uiUnknown8;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
    // +0x30: BGSSaveLoadFormIDMap WorldspaceFormIDMap (not used here)
    uint64_t uiUnknown30;   // meaning unknown
    uint64_t uiUnknown38;   // meaning unknown
    uint64_t uiUnknown40;   // meaning unknown
    uint64_t uiUnknown48;   // meaning unknown
    uint64_t uiUnknown50;   // meaning unknown
    uint64_t uiUnknown58;   // meaning unknown
    uint64_t uiUnknown60;   // meaning unknown
    uint64_t uiUnknown68;   // meaning unknown
    uint64_t uiUnknown70;   // meaning unknown
    uint64_t uiUnknown78;   // meaning unknown
    uint64_t uiUnknown80;   // meaning unknown
    uint64_t uiUnknown88;   // meaning unknown
    // +0x90
    uint64_t uiUnknown90;   // meaning unknown
    // +0x98: BSTHashMap QueuedInitPackageLocationsActorMap (not used here)
    uint64_t uiUnknown98;   // meaning unknown
    uint64_t uiUnknownA0;   // meaning unknown
    uint64_t uiUnknownA8;   // meaning unknown
    uint64_t uiUnknownB0;   // meaning unknown
    uint64_t uiUnknownB8;   // meaning unknown
    uint64_t uiUnknownC0;   // meaning unknown
    // +0xC8: BSTArray QueuedMoveToEditorLocationArray (not used here)
    uint64_t uiUnknownC8;   // meaning unknown
    uint64_t uiUnknownD0;   // meaning unknown
    uint64_t uiUnknownD8;   // meaning unknown
    // +0xE0: BGSSaveLoadReferencesMap ReferencesMap (not used here)
    uint64_t uiUnknownE0;   // meaning unknown
    uint64_t uiUnknownE8;   // meaning unknown
    uint64_t uiUnknownF0;   // meaning unknown
    uint64_t uiUnknownF8;   // meaning unknown
    uint64_t uiUnknown100;   // meaning unknown
    uint64_t uiUnknown108;   // meaning unknown
    uint64_t uiUnknown110;   // meaning unknown
    uint64_t uiUnknown118;   // meaning unknown
    uint64_t uiUnknown120;   // meaning unknown
    uint64_t uiUnknown128;   // meaning unknown
    uint64_t uiUnknown130;   // meaning unknown
    uint64_t uiUnknown138;   // meaning unknown
    // +0x140
    uint64_t uiUnknown140;   // meaning unknown
    uint64_t uiUnknown148;   // meaning unknown
    uint64_t uiUnknown150;   // meaning unknown
    uint64_t uiUnknown158;   // meaning unknown
    uint64_t uiUnknown160;   // meaning unknown
    uint64_t uiUnknown168;   // meaning unknown
    uint64_t uiUnknown170;   // meaning unknown
    // +0x178: BSTHashMap ChangedFormIDMap (not used here)
    uint64_t uiUnknown178;   // meaning unknown
    uint64_t uiUnknown180;   // meaning unknown
    uint64_t uiUnknown188;   // meaning unknown
    uint64_t uiUnknown190;   // meaning unknown
    uint64_t uiUnknown198;   // meaning unknown
    uint64_t uiUnknown1A0;   // meaning unknown
    // +0x1A8: BGSReconstructFormsInAllFilesMap ReconstructForms (not used here)
    uint64_t uiUnknown1A8;   // meaning unknown
    uint64_t uiUnknown1B0;   // meaning unknown
    uint64_t uiUnknown1B8;   // meaning unknown
    uint64_t uiUnknown1C0;   // meaning unknown
    uint64_t uiUnknown1C8;   // meaning unknown
    uint64_t uiUnknown1D0;   // meaning unknown
    uint64_t uiUnknown1D8;   // meaning unknown
    uint64_t uiUnknown1E0;   // meaning unknown
    uint64_t uiUnknown1E8;   // meaning unknown
    uint64_t uiUnknown1F0;   // meaning unknown
    uint64_t uiUnknown1F8;   // meaning unknown
    uint64_t uiUnknown200;   // meaning unknown
    // +0x208
    uint64_t uiUnknown208;   // meaning unknown
    uint64_t uiUnknown210;   // meaning unknown
    uint64_t uiUnknown218;   // meaning unknown
    uint64_t uiUnknown220;   // meaning unknown
    // +0x228: BGSSaveLoadQueuedSubBufferMap QueuedSubBuffersMap (not used here)
    uint64_t uiUnknown228;   // meaning unknown
    uint64_t uiUnknown230;   // meaning unknown
    uint64_t uiUnknown238;   // meaning unknown
    uint64_t uiUnknown240;   // meaning unknown
    uint64_t uiUnknown248;   // meaning unknown
    uint64_t uiUnknown250;   // meaning unknown
    uint64_t uiUnknown258;   // meaning unknown
    uint64_t uiUnknown260;   // meaning unknown
    uint64_t uiUnknown268;   // meaning unknown
    uint64_t uiUnknown270;   // meaning unknown
    uint64_t uiUnknown278;   // meaning unknown
    uint64_t uiUnknown280;   // meaning unknown
    // +0x288
    uint64_t uiUnknown288;   // meaning unknown
    uint64_t uiUnknown290;   // meaning unknown
    uint64_t uiUnknown298;   // meaning unknown
    uint64_t uiUnknown2A0;   // meaning unknown
    uint64_t uiUnknown2A8;   // meaning unknown
    uint64_t uiUnknown2B0;   // meaning unknown
    // +0x2B8: BGSSaveLoadFormIDMap FormIDMap (not used here)
    uint64_t uiUnknown2B8;   // meaning unknown
    uint64_t uiUnknown2C0;   // meaning unknown
    uint64_t uiUnknown2C8;   // meaning unknown
    uint64_t uiUnknown2D0;   // meaning unknown
    uint64_t uiUnknown2D8;   // meaning unknown
    uint64_t uiUnknown2E0;   // meaning unknown
    uint64_t uiUnknown2E8;   // meaning unknown
    uint64_t uiUnknown2F0;   // meaning unknown
    uint64_t uiUnknown2F8;   // meaning unknown
    uint64_t uiUnknown300;   // meaning unknown
    uint64_t uiUnknown308;   // meaning unknown
    uint64_t uiUnknown310;   // meaning unknown
    // +0x318
    uint64_t uiUnknown318;   // meaning unknown
    // +0x320: BGSSaveLoadHistory History (not used here)
    uint64_t uiUnknown320;   // meaning unknown
    uint64_t uiUnknown328;   // meaning unknown
    uint64_t uiUnknown330;   // meaning unknown
    BSTArray<BGSLoadFormData*> FormDataArray;
    BGSSaveLoadChangesMap* pChangesMap;
    BGSSaveLoadChangesMap* pOldChangesMap;
    unsigned int iGlobalFlags;
};

extern BGSSaveLoadGame* DAT_145a73360;   // BGSSaveLoadGame singleton

class Actor;

class AIProcess
{
public:
    void ClearSubGraphs(const Actor& arActor, bool abUnknown);
    void SetPreloadedInitialSubgraphs(const Actor& arActor, ExtraAnimGraphPreload& arPreload);
    bool LoadSubGraphsForLoadGame(Actor& arActor, const BSAnimationGraphManager& arAnimGraphMgr);
    bool LoadInitialSubGraphs(const Actor& arActor, const BSAnimationGraphManager& arAnimGraphMgr);
    bool SetAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager>& arspAnimGraphMgr);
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

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    long uiRefCount;
};

class TESFileArray;
struct TESFileContainer { const TESFileArray* pSourceFiles; };  // member name inferred

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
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

class TESObjectCELL;
class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class LOADED_REF_DATA;
class BGSInventoryList;

struct OBJ_REFR
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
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
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};

class ActorState
{
public:
    virtual ~ActorState();
    uint32_t uiUnknown08;   // meaning unknown
    uint32_t uiUnknown0C;   // meaning unknown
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
protected:
    virtual bool SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager>& arspAnimGraphMgr);
public:
    uint32_t m_uFlags;               // NiTFlags<unsigned int,Actor>
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
};

static_assert(sizeof(TESObjectREFR) == 0x110, "TESObjectREFR size");
static_assert(offsetof(Actor, pCurrentProcess) == 0x300, "Actor layout");
static_assert(offsetof(BGSSaveLoadGame, iGlobalFlags) == 0x360, "BGSSaveLoadGame layout");
static_assert(offsetof(ExtraAnimGraphPreload, SubgraphsA) == 0x30 && offsetof(ExtraAnimGraphPreload, SmallArrayA) == 0xf0 && offsetof(ExtraAnimGraphPreload, bUnknown156) == 0x156, "ExtraAnimGraphPreload layout");

// src: PC_PDB_2019 0x140dc40a0
bool Actor::SetAnimationGraphManagerImpl(const BSTSmartPointer<BSAnimationGraphManager>& arspAnimGraphMgr)
{
    if (!arspAnimGraphMgr.pPtr)
    {
        RagdollSystemUtils::SetPhysicsWorldFunctor setWorldFunc(0);
        ForEachAnimationGraph(setWorldFunc);
    }

    if (pCurrentProcess)
    {
        pCurrentProcess->ClearSubGraphs(*this, false);
        if (arspAnimGraphMgr.pPtr)
        {
            ExtraAnimGraphPreload* pPreload = static_cast<ExtraAnimGraphPreload*>(spExtraList->GetByType(0xce));
            if (pPreload && pPreload->bUnknown156)
                pCurrentProcess->SetPreloadedInitialSubgraphs(*this, *pPreload);
            else
            {
                bool bLoadingGame = DAT_145a73360 && (bool)((DAT_145a73360->iGlobalFlags >> 1) & 1);
                if (bLoadingGame)
                    pCurrentProcess->LoadSubGraphsForLoadGame(*this, *arspAnimGraphMgr);
                else
                    pCurrentProcess->LoadInitialSubGraphs(*this, *arspAnimGraphMgr);
            }
        }
        return pCurrentProcess->SetAnimationGraphManager(arspAnimGraphMgr);
    }
    return false;
}
}   // namespace f4m_140dc40a0

// @f4 0x140dc49c0
namespace f4m_140dc49c0 {
class Actor;
class AIProcess;
class BGSAction;
class TESIdleForm;
class TESObjectREFR;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle; // 0x00
};

template <class T, class Handle>
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther.Handle) {}

    Handle Handle; // 0x00
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();

    void* pData; // 0x00
};

enum ArchetypePendingChangeType : uint8_t
{
    ARCHETYPE_CHANGE_NONE = 0,
    ARCHETYPE_CHANGE_FLAVOR = 1,
    ARCHETYPE_CHANGE_FLAVOR_IMMEDIATE = 2, // name reasoned from the two action getters
};

class ActionInput
{
public:
    enum ACTIONPRIORITY
    {
        ACTIONPRIORITY_IMPERATIVE = 0,
        ACTIONPRIORITY_QUEUE = 1,
        ACTIONPRIORITY_TRY = 2,
    };

    struct Data
    {
        Data() { fData = 0.0f; }

        union
        {
            float fData; // 0x00
            uint32_t uiData;
        };
    };

    virtual ~ActionInput();

protected:
    ActionInput(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef,
                Data aData);

public:
    TESObjectREFR* pRef;       // 0x08
    TESObjectREFR* pTargetRef; // 0x10
    BGSAction* pAction;        // 0x18
    Data data;                 // 0x20
};

// Holds the members that are constructed before BGSActionData stores its vtable pointer; the game's code stores no
// vtable pointer for this level (class name reasoned).
class __declspec(novtable) BGSActionDataEvents : public ActionInput
{
public:
    BGSActionDataEvents(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction,
                        TESObjectREFR* apTargetRef, Data aData)
        : ActionInput(aePriority, apRef, apAction, apTargetRef, aData), iResult(0), pAnimObjIdle(0), pSequence(0),
          uiFlags(0)
    {
    }

    BSFixedString AnimEvent;       // 0x28
    BSFixedString TargetAnimEvent; // 0x30
    int32_t iResult;               // 0x38
    TESIdleForm* pAnimObjIdle;     // 0x40
    TESIdleForm* pSequence;        // 0x48
    uint32_t uiFlags;              // 0x50
};

class BGSActionData : public BGSActionDataEvents
{
public:
    BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef,
                  Data aData)
        : BGSActionDataEvents(aePriority, apRef, apAction, apTargetRef, aData), uiExtra(0)
    {
    }
    virtual ~BGSActionData() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();

    uint32_t uiExtra; // 0x58, not identified yet
};

class TESActionData : public BGSActionData
{
public:
    TESActionData(ACTIONPRIORITY aePriority, TESObjectREFR* apRef, BGSAction* apAction, TESObjectREFR* apTargetRef,
                  Data aData)
        : BGSActionData(aePriority, apRef, apAction, apTargetRef, aData)
    {
    }
    virtual ~TESActionData() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();
};

namespace BGSAnimationSystemUtils
{
bool RunActionOnActor(Actor& arActor, TESActionData& arActionData, bool abDeferred);
}

BGSAction* FUN_140802cd0(); // AnimationSystemUtils::GetDefaultObjectForActionChangeAnimFlavor
BGSAction* FUN_140802cb0(); // AnimationSystemUtils::GetDefaultObjectForActionChangeAnimFlavor (other variant)
BGSAction* FUN_140802c30(); // AnimationSystemUtils::GetDefaultObjectForActionInstantInitializeToBaseState

class BGSSynchronizedAnimationManager;
extern BGSSynchronizedAnimationManager* DAT_1459d7608; // BGSSynchronizedAnimationManager::pinstanceS

class BGSSynchronizedAnimationManager
{
public:
    static BGSSynchronizedAnimationManager* QInstance() { return DAT_1459d7608; }
    bool IsReferenceInSynchronizedScene(ObjectRefHandle ahRef) const;
};

extern BSFixedString DAT_145ac6798;                    // ManualGraphChange

class AIProcess
{
public:
    bool IsDefaultSubgraphFinishedLoading(const Actor& arActor) const;
    void ClearUnusedDefaultAnimationSet(const Actor& arActor);
    ArchetypePendingChangeType GetArchetypeChangeType() const;
    void SetArchetypeChangeType(const ArchetypePendingChangeType& aeType);
};

class IAnimationGraphManagerHolder
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual bool GetGraphVariableBool(const BSFixedString& arVariable, bool& arOut) const; // slot 21
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t unk08[8]; // not identified yet (TESForm members and the bases up to 0x48)
};

class TESObjectREFR : public TESForm, public IAnimationGraphManagerHolder
{
public:
    ObjectRefHandle GetHandle();

    uint64_t unk50[27]; // not identified yet (up to MagicTarget)
};

enum ACTOR_LIFE_STATE
{
    ACTOR_LIFE_STATE_ALIVE = 0,
    ACTOR_LIFE_STATE_DYING = 1,
    ACTOR_LIFE_STATE_DEAD = 2,
    ACTOR_LIFE_STATE_UNCONSCIOUS = 3,
};

class Actor : public TESObjectREFR
{
public:
    bool ShouldBeRagdolled() const;
    ACTOR_LIFE_STATE GetLifeState() const { return (ACTOR_LIFE_STATE)((uiStateFlags2 >> 1) & 7); }

    uint64_t unk128[1];         // not identified yet (ActorState vtable pointer)
    uint32_t uiStateFlags1;     // 0x130 (ActorState)
    uint32_t uiStateFlags2;     // 0x134 (ActorState: life state in bits 1-3, knock state in bits 18-19)
    uint64_t unk138[57];        // not identified yet
    AIProcess* pCurrentProcess; // 0x300

protected:
    void PollDefaultArchetypeChange(bool abForceChangeC);
};

// Once the default animation subgraph has loaded (or when forced), drops the unused default animation set and, for a
// living actor that is not ragdolled, in a synchronized scene or changing graphs manually, runs the pending
// archetype-change action; if that fails it reinitializes the graph to its base state. Clears the pending change.
// src: PC_PDB_2019 0x140dc49c0
void Actor::PollDefaultArchetypeChange(bool abForceChangeC)
{
    if (!pCurrentProcess)
        return;
    if (!pCurrentProcess->IsDefaultSubgraphFinishedLoading(*this) && !abForceChangeC)
        return;

    pCurrentProcess->ClearUnusedDefaultAnimationSet(*this);

    bool bmanualGraphChange = false;
    if (GetLifeState() < ACTOR_LIFE_STATE_UNCONSCIOUS && !(uiStateFlags2 & 0xC0000) && !ShouldBeRagdolled() &&
        !BGSSynchronizedAnimationManager::QInstance()->IsReferenceInSynchronizedScene(GetHandle()) &&
        !(GetGraphVariableBool(DAT_145ac6798, bmanualGraphChange) && bmanualGraphChange))
    {
        ArchetypePendingChangeType eType = pCurrentProcess->GetArchetypeChangeType();
        if (eType != ARCHETYPE_CHANGE_NONE)
        {
            BGSAction* pAction = eType == ARCHETYPE_CHANGE_FLAVOR ? FUN_140802cd0() : FUN_140802cb0();
            bool bFailed;
            {
                TESActionData actionData(ActionInput::ACTIONPRIORITY_TRY, this, pAction, 0, ActionInput::Data());
                bFailed = !BGSAnimationSystemUtils::RunActionOnActor(*this, actionData, true);
            }
            if (bFailed)
            {
                TESActionData actionData(ActionInput::ACTIONPRIORITY_TRY, this, FUN_140802c30(), 0,
                                         ActionInput::Data());
                actionData.DoIt();
            }
        }
    }

    pCurrentProcess->SetArchetypeChangeType(ARCHETYPE_CHANGE_NONE);
}
}   // namespace f4m_140dc49c0

// @f4 0x140dc4c10
namespace f4m_140dc4c10 {
class Actor;
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(const BSPointerHandle &other) { value = other.value; }
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
struct ActorVirtuals {
  void *referenceMethods[192];
  bool (*IsDead)(const Actor *, bool);
  void *actorMethods[20];
  bool (*ShouldHandleEquipNow)(const Actor *);
};
struct IAnimationGraphManagerHolder {
  struct Methods {
    void *graphMethods[21];
    bool (*GetGraphVariableImpl)(const IAnimationGraphManagerHolder *,
                                 const BSFixedString &, bool &);
  };
  Methods *methods;
};
class TESObjectREFR {
public:
  ActorVirtuals *methods;
  char referenceBases[0x40];
  IAnimationGraphManagerHolder graph;
  ObjectRefHandle GetHandle();
};
class BGSSynchronizedAnimationManager {
public:
  bool IsReferenceInSynchronizedScene(ObjectRefHandle) const;
};
extern BGSSynchronizedAnimationManager *DAT_1459d7608;
static inline BGSSynchronizedAnimationManager *QSyncManager() {
  return DAT_1459d7608;
}
extern BSFixedString DAT_145ac6798;
extern void FUN_141b41ca0(BSFixedString *) throw();
extern void FUN_141b41e60(BSFixedString *) throw();
struct ActionEventName : BSFixedString {
  ActionEventName() throw() { FUN_141b41ca0(this); }
  ~ActionEventName() throw() { FUN_141b41e60(this); }
};
class BGSAction;
class ActorState;
class ActionQueue;
class BGSAnimationSequencer;
class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float fData;
      unsigned uiData;
    };
    Data(float value) throw() : fData(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data) throw();

public:
  virtual ~ActionInput() throw();
  virtual ActorState *GetActorState() const;
  virtual ActionQueue *GetActionQueue() const;
  virtual BGSAnimationSequencer *GetAnimationSequencer() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;
};
class TESIdleForm;
class ActionOutput {
public:
  ActionEventName AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ~ActionOutput() throw() {}
  ActionOutput() throw()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() throw() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target, Data data) throw()
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual ActorState *GetActorState() const;
  virtual ActionQueue *GetActionQueue() const;
  virtual BGSAnimationSequencer *GetAnimationSequencer() const;
  virtual BGSActionData *CreateCopy() const;
  ~TESActionData() throw() {}
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, TESObjectREFR *source,
                BGSAction *action, TESObjectREFR *target,
                Data data = 0.0f) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

class BGSDefaultObjectManager : public TESForm {
public:
  BGSAction *objects[394];
};
extern BGSDefaultObjectManager &FUN_14006b2a0() throw();

class AIProcess;
class Actor : public TESObjectREFR {
public:
  char components[0x134 - sizeof(TESObjectREFR)];
  unsigned bReanimating : 1;
  unsigned nWeaponState : 3;
  char actorData[0x300 - 0x138];
  AIProcess *pCurrentProcess;
  bool ShouldBeRagdolled() const;

protected:
  void PollDefaultArchetypeChange(bool);
  void PollItemEquip(bool abForceEquipC);
};
enum ArchetypePendingChangeType : char { NoPendingChange };
enum WEAPON_CULL_TYPE { AllWeaponBones };
class AIProcess {
public:
  bool IsWeaponSubgraphFinishedLoading(const Actor &) const;
  void ClearUnusedWeaponAnimationSet(const Actor &);
  void ClearItemEquipQueued();
  void SetProcessingForceEquip(bool);
  bool HasDefaultAnimationSet() const;
  bool SetWeaponBonesCulled(const Actor &, bool, WEAPON_CULL_TYPE);
  void SetArchetypeChangeType(const ArchetypePendingChangeType &);
  bool QueueItemEquip();
};
extern bool FUN_140e38f20(AIProcess const *);
extern bool FUN_140e47430(AIProcess const *);
extern BGSAction *FUN_140802c30();
namespace ActorUtils {
bool InCanUseForCombatFurniture(const Actor &);
}
// src: PC_PDB_2019 0x140dc4c10
void Actor::PollItemEquip(bool abForceEquipC) {
  if (pCurrentProcess &&
      (pCurrentProcess->IsWeaponSubgraphFinishedLoading(*this) ||
       (!FUN_140e38f20(pCurrentProcess) && abForceEquipC))) {
    pCurrentProcess->ClearUnusedWeaponAnimationSet(*this);
    if (methods->ShouldHandleEquipNow(this)) {
      pCurrentProcess->ClearItemEquipQueued();
      bool inFurniture = ActorUtils::InCanUseForCombatFurniture(*this);
      bool bmanualGraphChange = !inFurniture;
      unsigned state = nWeaponState;
      if ((state == 2 || state == 3) && FUN_140e47430(pCurrentProcess)) {
        bool graphBusy = false;
        if (!inFurniture && !ShouldBeRagdolled() &&
            !QSyncManager()->IsReferenceInSynchronizedScene(GetHandle()) &&
            !(graph.methods->GetGraphVariableImpl(&graph, DAT_145ac6798,
                                                  graphBusy) &&
              graphBusy)) {
          BGSDefaultObjectManager &defaultObjects = FUN_14006b2a0();
          TESActionData actionData(ActionInput::Normal, this,
                                   defaultObjects.objects[72], 0);
          pCurrentProcess->SetProcessingForceEquip(true);
          if (actionData.DoIt())
            bmanualGraphChange = false;
          else {
            TESActionData actionData2(ActionInput::Normal, this,
                                      FUN_140802c30(), 0);
            actionData2.DoIt();
          }
        }
      } else if ((state == 5 || state == 0) &&
                 !pCurrentProcess->HasDefaultAnimationSet())
        PollDefaultArchetypeChange(true);
      if (bmanualGraphChange)
        pCurrentProcess->SetWeaponBonesCulled(*this, false, AllWeaponBones);
      if (state == 2 || state == 3)
        pCurrentProcess->SetArchetypeChangeType(NoPendingChange);
    } else if (!methods->IsDead(this, true))
      pCurrentProcess->QueueItemEquip();
  }
}
}   // namespace f4m_140dc4c10

// @f4 0x140dc4f30
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_140dc4f30 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

class NiPoint3 {
public:
  float x, y, z;
};

class NiMatrix3 {
public:
  __m128 entry[3];
};

class NiQuaternion {
public:
  float w, x, y, z;
  void FromRotation(const NiMatrix3 &rot);
};

class NiTransform {
public:
  NiMatrix3 rotate;
  NiPoint3 translate;
  float scale;
  NiTransform() : scale(1.0f) {}
};

namespace MovementUtils {
void ComputeRotationFromEulerAngles(float afZAngle, float afXAngle,
                                    float afYAngle, NiMatrix3 &arOutRotation);
}

class hkbGeneratorOutput {
public:
  struct TrackHeader {
    short m_capacity;
    short m_numData;
    short m_dataOffset;
    short m_elementSizeBytes;
    float m_onFraction;
    char m_flags;
    char m_type;
  };
  struct TrackMasterHeader {
    int m_numBytes;
    int m_numTracks;
    char m_unused[8];
  };
  struct Tracks {
    TrackMasterHeader m_masterHeader;
    TrackHeader m_trackHeaders[1];
  };
  Tracks *m_tracks;
  hkQsTransformf &accessWorldFromModel() {
    return *reinterpret_cast<hkQsTransformf *>(
        reinterpret_cast<char *>(m_tracks) +
        m_tracks->m_trackHeaders[0].m_dataOffset);
  }
};

class hkbCharacter {
public:
  char pad00[0x30];
  hkbGeneratorOutput *m_generatorOutput;
  void setWorldFromModel(const hkQsTransformf &worldFromModel) {
    m_generatorOutput->accessWorldFromModel() = worldFromModel;
  }
};

namespace AnimationSystemUtils {
struct GetAnimCharacterFunctor {
  hkbCharacter *pCharacter;
};
template <class F> struct VisithkbGraphFunctor {
  F &functor;
};
} // namespace AnimationSystemUtils

class BSAnimationGraphManager {
public:
  virtual ~BSAnimationGraphManager();
  template <class F> void ForEachAnimationGraph(F &arFunctor);
  long refCount;
};

struct ManagerPtr {
  BSAnimationGraphManager *ptr;
  BSAnimationGraphManager *operator->() const { return ptr; }
  ~ManagerPtr() {
    BSAnimationGraphManager *object = ptr;
    if (object) {
      if (_InterlockedDecrement(&object->refCount) == 0)
        delete object;
    }
  }
};

class IAnimationGraphManagerHolder {
public:
  virtual void vf00();
  virtual void vf01();
  virtual void vf02();
  virtual void vf03();
  virtual bool GetAnimationGraphManager(ManagerPtr &arManager) const;
  bool SetGraphVariable(const BSFixedString &arVariable,
                        const NiQuaternion &arValue);
};
extern bool FUN_14081d430(IAnimationGraphManagerHolder *self,
                          const BSFixedString &arVariable,
                          const NiPoint3 &arValue);

extern const BSFixedString DAT_1458d5160;
extern const BSFixedString DAT_1458d5168;
extern __m128 DAT_142c49380;

class Actor {
public:
  char pad00[0x48];
  IAnimationGraphManagerHolder animHolder;
  char pad50[0xc0 - 0x50];
  NiPoint3 angle;
  float pad_cc;
  NiPoint3 location;
  void SetupGraphTweener(const NiPoint3 &arTargetLocation,
                         const NiPoint3 &arTargetOrient);
};

// src: PC_PDB_2019 0x140dc4f30
void Actor::SetupGraphTweener(const NiPoint3 &arTargetLocation,
                              const NiPoint3 &arTargetOrient) {
  ManagerPtr spanimGraph;
  spanimGraph.ptr = 0;
  animHolder.GetAnimationGraphManager(spanimGraph);
  if (spanimGraph.ptr) {
    NiMatrix3 rotation;
    MovementUtils::ComputeRotationFromEulerAngles(arTargetOrient.z, 0.0f, 0.0f,
                                                  rotation);
    NiQuaternion currentRot;
    currentRot.FromRotation(rotation);
    FUN_14081d430(&animHolder, DAT_1458d5160, arTargetLocation);
    animHolder.SetGraphVariable(DAT_1458d5168, currentRot);
    AnimationSystemUtils::GetAnimCharacterFunctor characterFunctor;
    characterFunctor.pCharacter = 0;
    AnimationSystemUtils::VisithkbGraphFunctor<
        AnimationSystemUtils::GetAnimCharacterFunctor>
        visitFunctor = {characterFunctor};
    spanimGraph->ForEachAnimationGraph(visitFunctor);
    hkbCharacter *pCharacter = characterFunctor.pCharacter;
    NiTransform refTransform;
    MovementUtils::ComputeRotationFromEulerAngles(angle.z, angle.x, angle.y,
                                                  refTransform.rotate);
    refTransform.translate = location;
    refTransform.scale = 1.0f;
    hkQsTransformf refTransformHK;
    NiQuaternion quat;
    quat.FromRotation(refTransform.rotate);
    refTransformHK.m_rotation.m_vec(0) = quat.x;
    refTransformHK.m_rotation.m_vec(1) = quat.y;
    refTransformHK.m_rotation.m_vec(2) = quat.z;
    refTransformHK.m_rotation.m_vec(3) = quat.w;
    refTransformHK.m_rotation.normalize();
    __m128 translateAndScale = _mm_load_ps(&refTransform.translate.x);
    refTransformHK.m_translation.m_quad =
        _mm_and_ps(translateAndScale, DAT_142c49380);
    refTransformHK.m_scale.m_quad =
        _mm_shuffle_ps(translateAndScale, translateAndScale, 255);
    pCharacter->setWorldFromModel(refTransformHK);
  }
}
}   // namespace f4m_140dc4f30
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
