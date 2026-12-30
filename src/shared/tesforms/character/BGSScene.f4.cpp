// Functions of shared/tesforms/character/BGSScene in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "MagicTarget.h"
#include "ActorValueOwner.h"
#include "BSSoundHandle.h"
#include "AITimeStamp.h"
#include "BSTArray.h"
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "BSTArray_inst.h"
#include "BSHandleRefObject.h"
#include "Setting.h"
#include "shared/BGSLoadFormData.h"
#include "shared/BGSLocalizedString.h"
#include "shared/BGSNavmeshableObject.h"
#include "shared/BGSOpenCloseForm.h"
#include "shared/FormFactoryBase.h"
#include "shared/IMovementPlayerControlsFilter.h"
#include "shared/TESCondition.h"
#include "shared/TESMagicTargetForm.h"
#include "shared/HandleManager.h"
#include "shared/BGSSceneAction.h"
#include "shared/BSStorage.h"
#include "AIProcess.h"
#include "BSTEventSink.h"
#include "NiPointer.h"
#include "BSTSingletonSDM.h"
#include "shared/BSTArrayIterator.h"
#include "ActorState.h"
#include "BSExtraData.h"
#include "shared/NiTFlags.h"
#include "types/BGSScenePhase.h"
#include "types/TESObjectCELL.h"
#include "types/BGSLocation.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSPropertySheet.h"
#include "types/BGSLocationRefType.h"
#include "types/BGSForcedLocRefType.h"
#include "types/BGSNativeTerminalForm.h"
#include "types/BGSStoryManagerBranchNode.h"
#include "types/BGSStoryManagerQuestNode.h"
#include "types/BGSQuestObjective.h"
#include "types/BGSBaseAlias.h"
#include "types/BGSStoryManagerTreeForm.h"
#include "types/QueuedPromoteQuestTask.h"
#include "types/TESConditionItem.h"
#include "types/ActorMover.h"
#include "types/BGSDialogueBranch.h"
#include "types/ActorMagicCaster.h"
#include "types/BGSActorCellEvent.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/TESTopic.h"
#include "types/ExtraSayToTopicInfo.h"
#include "types/PlayerCamera.h"
#include "types/ExtraDataList.h"
#include "types/BGSSoundOutput.h"
#include "types/DestructibleObjectData.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/MenuOpenCloseEvent.h"
#include "types/BSInputEnableLayer.h"
#include "enums/ACTOR_ACTION_TYPE.h"
#include "enums/SCENE_ACTOR_FLAG.h"

// @f4 0x14058a560  shared/tesforms/character/BGSScene.cpp:188
namespace ns_BGSScene_ctor {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad20[0x48];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSTerminal;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);
// A BSTArray on the heap.  src: PC_PDB_2019 (class name BSTArray)
struct SceneArray {
    SceneArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
// A list of conditions.  src: PC_PDB_2019 (class name)
class TESCondition {
public:
    // src: PC_PDB_2019 (bound name)
    TESCondition();
    ~TESCondition();
    TESConditionItem* head;
};
// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) char tls_start[0x9c0];
extern __declspec(thread) uint32_t etMemContextS;
// Sets the thread's memory context for its lifetime.  src: reasoned
class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};
// A handle to an object.  src: PC_PDB_2019 (class name BSPointerHandle); layout src: reasoned
struct SceneHandle {
    SceneHandle() : handle(0) {}
    SceneHandle(const SceneHandle& other) : handle(other.handle) {}
    SceneHandle& operator=(const SceneHandle& other) { handle = other.handle; return *this; }
    uint32_t handle;
};
// A set of flag bits.  src: PC_PDB_2019 (class name); layout src: reasoned (one value of type T)
template <class T, class Owner>
class NiTFlags {
public:
    NiTFlags() : m_uFlags(0) {}
    T m_uFlags;
};
// The empty handle.  src: reasoned
extern const SceneHandle BSUntypedPointerHandle_21_5_hNull;

// A scene.  src: PC_PDB_2019 (class name); bases src: the game's vtables
class TESQuest;
class BGSScene;
class BGSScene : public TESForm, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSScene();
    virtual ~BGSScene();

    NiTFlags<uint32_t, BGSScene> m_uFlags;  // +28
    SceneArray PhasesA;  // +30
    SceneArray ActorsA;  // +48
    SceneArray ActorFlagsA;  // +60
    SceneArray ActorProgressionFlagsA;  // +78
    SceneArray ActionsA;  // +90
    TESQuest* pParentQuest;         // +A8
    BGSScene* pTemplateScene;        // +B0
    uint32_t uiFlags;     // +B8
    TESCondition RepeatConditions; // +C0
    uint32_t iSpeakerID;      // +C8
    uint32_t iCurrentActivePhase;      // +CC
    uint32_t iStartPhase;      // +D0
    float fRandomSceneTimer;        // +D4
    float fMaxREFDistanceCenter;     // +D8
    SceneHandle hTargetRef;  // +DC
    bool bShouldNotRotateToTrack;         // +E0
};

// Builds an empty scene.
// src: PC_PDB_2019 0x14058a560
BGSScene::BGSScene() : pParentQuest(0), pTemplateScene(0)
{
    MemoryContextScope scope(0x32);
    uiFlags = 0;
    formType = 0x7e;
    (&m_uFlags.m_uFlags)[0] = 0;
    iSpeakerID = 0xFFFFFFFF;
    iCurrentActivePhase = 0xFFFFFFFF;
    fRandomSceneTimer = 3.402823466e+38f;
    fMaxREFDistanceCenter = 0.0f;
    iStartPhase = 0xFFFFFFFF;
    hTargetRef = BSUntypedPointerHandle_21_5_hNull;
    bShouldNotRotateToTrack = false;
}
}   // namespace ns_BGSScene_ctor

// @f4 0x14058ce60  shared/tesforms/character/BGSScene.cpp:1197
namespace ns_BGSScene_StartOrEndScene {
// src: PC_PDB_2019 0x14058ce60

class BGSScene;
class ExtraDataList;
class TESConditionItem;
class TESGlobal;
class TESObjectCELL;
class TESQuestStage;
class TESQuestTarget;
class BGSInventoryList;
struct LOADED_REF_DATA;

struct BSActiveGraphIfInactiveEvent;
struct BSMovementDataChangedEvent;
struct BSTransformDeltaEvent;
struct BSSubGraphActivationUpdate;
struct bhkCharacterMoveFinishEvent;
struct bhkNonSupportContactEvent;
struct bhkCharacterStateChangeEvent;
struct MovementMessageUpdateRequestImmediate;
struct ActorCPMEvent;
struct MenuOpenCloseEvent;
struct MenuModeChangeEvent;
struct UserEventEnabledEvent;
struct OtherEventEnabledEvent;
struct TESHitEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
namespace PerkValueEvents {
    struct PerkValueChangedEvent;
    struct PerkEntryUpdatedEvent;
}


template <class TStorage, class TParent>
struct NiTFlags {
    TStorage Flags;
};

template <unsigned int UI_BITS, unsigned int UI_TAG_BITS>
class BSUntypedPointerHandle {
public:
    unsigned int uiHandle;
};


struct TESCondition {
    TESConditionItem* pHead;
};


class TESFullName : public BaseFormComponent {
public:
    BSFixedString cFullName;
};


struct QUEST_DATA {
    float fQuestDelayTime;
    unsigned short usFlags;
    signed char cPriority;
    unsigned char ucQuestType;
};

struct TESQuestScriptData {
    void* pAliases;
    unsigned int uiAliasCount;
    unsigned int uiAliasCapacity;
    void* pFilterData;
    void* pRefAliasMap;
    void* pLocAliasMap;
    void* pRuntimeAliases;
    void* pQuestStages;
    void* pQuestObjectives;
    void* pQuestTargets;
    void* pQuestDialogue[4];
    void* pQuestScenes;
    void* pQuestGlobals;
    void* pQuestEvents;
    void* pQuestBranches[7];
};

struct TESQuestRuntimeData {
    unsigned int uiCurrentInstanceID;
    unsigned int uiCurrentStage;
    void* pScriptData;
    void* pFormIDs;
    void* pInstanceData[8];
    void* pAliasesA;
    unsigned int uiAliasCap;
    unsigned int uiAliasSize;
    void* pLocAliasesA;
    unsigned int uiLocAliasCap;
    unsigned int uiLocAliasSize;
    void* pRefAliasesA;
    unsigned int uiRefAliasCap;
    unsigned int uiRefAliasSize;
    void* pTextDisplayData[8];
    void* pObjectiveList[4];
    void* pStageList[4];
    void* pSceneList[4];
    void* pConditionData[4];
    void* pWaitingStages[4];
    void* pTopicData[13];
};

class QueuedPromoteQuestTask;
class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
public:
    bool IsEnabled() const { return (data.usFlags & 1) != 0; }
    bool IsStopping() const { return ((data.usFlags >> 7) & 1) != 0; }

    TESQuestScriptData kScriptData;
    QUEST_DATA data;
    unsigned int uiEventID;
    TESQuestRuntimeData kRuntimeData;
    QueuedPromoteQuestTask* pStopWait;
};



template <class T>
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pSinksA;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pPendingRegistersA;
    BSTArray<BSTEventSink<T>*, BSTArrayHeapAllocator> pPendingUnregistersA;
    unsigned char cNotifying;
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};


class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    float fPadW;
};

struct OBJ_REFR {
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
};

struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : uiRefCount(0) {}
    unsigned int uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class TRefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    explicit BSTSmartPointer(T* apObject) : pObject(apObject) {
        if (pObject) {
            _InterlockedIncrement(reinterpret_cast<long*>(&pObject->uiRefCount));
        }
    }

    ~BSTSmartPointer() {
        T* p = pObject;
        if (p) {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount)) == 0) {
                delete p;
            }
        }
    }

    T* pObject;
};

void* AllocateDefaultAlignedBytes(size_t aSize);

namespace REFREventCallbacks {
class IEventCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IEventCallback();
    virtual void Call() = 0;
    virtual bool Save(BSStorage& arStorage) const;
    virtual const BSFixedString* GetName() const = 0;
    virtual bool Load(const BSStorage& arStorage);

    static void* operator new(size_t aSize) {
        return AllocateDefaultAlignedBytes(aSize);
    }

    static void operator delete(void* apMemory);
};
}

namespace {
class SceneResultsCallBack : public REFREventCallbacks::IEventCallback {
public:
    explicit SceneResultsCallBack(unsigned int auiSceneFormID)
        : iSceneFormID(auiSceneFormID) {}

    virtual ~SceneResultsCallBack();
    virtual void Call();
    virtual bool Save(BSStorage& arStorage) const;
    virtual const BSFixedString* GetName() const;
    virtual bool Load(const BSStorage& arStorage);

    unsigned int iSceneFormID;
};
}

namespace TESSceneEvent {
enum SceneEventType {
    kBegin = 0,
    kEnd = 1
};
}

namespace TESObjectREFR_Events {
void SendScene(
    unsigned int auiSceneFormID,
    TESSceneEvent::SceneEventType aeType,
    unsigned short ausStage,
    const BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount>& arCallback);
}

class TESObjectREFR
    : public TESForm
    , public BSHandleRefObject
    , public BSTEventSink<BSActiveGraphIfInactiveEvent>
    , public BSTEventSink<BSAnimationGraphEvent>
    , public BSTEventSink<BGSInventoryListEvent::Event>
    , public IAnimationGraphManagerHolder
    , public IKeywordFormBase
    , public ActorValueOwner
    , public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual void RefrSlot074();
    virtual void RefrSlot075();
    virtual void RefrSlot076();
    virtual void RefrSlot077();
    virtual void RefrSlot078();
    virtual void RefrSlot079();
    virtual void RefrSlot080();
    virtual void RefrSlot081();
    virtual void RefrSlot082();
    virtual void RefrSlot083();
    virtual void RefrSlot084();
    virtual void RefrSlot085();
    virtual void RefrSlot086();
    virtual void RefrSlot087();
    virtual void RefrSlot088();
    virtual void RefrSlot089();
    virtual void RefrSlot090();
    virtual void RefrSlot091();
    virtual BGSScene* GetCurrentScene() const;
    virtual void SetCurrentScene(BGSScene* apScene);

    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    LOADED_REF_DATA* pLoadedData;
    BGSInventoryList* pInventoryList;
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;
    unsigned short usRefScale;
    unsigned char eModelState;
    bool bPredestroyed;
};

struct PlayerCharacterStateBlock {
    void* pEntries[414];
    unsigned char ucDialogueByte0;
    unsigned char ucDialogueFlags;
};

class PlayerCharacter : public TESObjectREFR {
public:
    const BGSScene* QHoloTapeScene() const;

    PlayerCharacterStateBlock kPlayerState;
};

struct GameMainState {
    void* pWndProcData[9];
    unsigned int uiThreadID;
    bool bFreezeTime;
    bool bFreezeNextFrame;
    bool bGameActive;
    bool bInMenuMode;
    bool bResetInterior;
    bool bResetExterior;
    bool bInDialogue;
};

extern "C" {
    extern GameMainState* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
    extern PlayerCharacter* pPlayer_2;
    bool BGSScene_QPlayerDialogueScene(const BGSScene* apScene);
}

bool GetSceneActorsInCombat(BGSScene* apScene);
bool GetSceneActorsInObserveCombat(BGSScene* apScene);

class BGSScene : public TESForm, public IKeywordFormBase {
public:
    void GetQuestStages(unsigned short& ausBeginStage, unsigned short& ausEndStage) const;
    void StartOrEndScene();
    bool CanActorsRunScene();
    void SetSceneActive(bool abActive);
    void RestartAllCurrentPhaseActions();

protected:
    void AddorRemoveSceneOnActors(bool abAdd);

public:
    bool IsActive() const { return (m_uFlags.Flags & 1) != 0; }
    bool IsPaused() const { return ((m_uFlags.Flags >> 2) & 1) != 0; }
    bool IsPauseRequested() const { return ((m_uFlags.Flags >> 3) & 1) != 0; }
    bool IsWaitForPause() const { return ((m_uFlags.Flags >> 4) & 1) != 0; }
    bool IsPausedByDialogue() const { return ((m_uFlags.Flags >> 5) & 1) != 0; }
    bool IsPausedByCombat() const { return ((m_uFlags.Flags >> 6) & 1) != 0; }
    bool IsPausedByFreeze() const { return ((m_uFlags.Flags >> 7) & 1) != 0; }
    bool IsPausedByObserveCombat() const { return ((m_uFlags.Flags >> 8) & 1) != 0; }
    bool IsEndRequested() const { return ((m_uFlags.Flags >> 20) & 1) != 0; }
    bool IsReevalActors() const { return ((m_uFlags.Flags >> 22) & 1) != 0; }
    bool HasNoPauseOnStart() const { return ((uiFlags >> 5) & 1) != 0; }
    bool HasPlayerDialogueFlag() const { return ((uiFlags >> 12) & 1) != 0; }

    NiTFlags<unsigned int, BGSScene> m_uFlags;
    BSTArray<BGSScenePhase*, BSTArrayHeapAllocator> PhasesA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorsA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorFlagsA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorProgressionFlagsA;
    BSTArray<BGSSceneAction*, BSTArrayHeapAllocator> ActionsA;
    TESQuest* pParentQuest;
    BGSScene* pTemplateScene;
    unsigned int uiFlags;
    TESCondition RepeatConditions;
    unsigned int iSpeakerID;
    unsigned int iCurrentActivePhase;
    unsigned int iStartPhase;
    float fRandomSceneTimer;
    float fMaxREFDistanceCenter;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTargetRef;
    bool bShouldNotRotateToTrack;
};

// src: PC_PDB_2019 0x14058ce60
void BGSScene::StartOrEndScene() {
    if (!IsActive()) {
        return;
    }

    if (IsEndRequested() || (IsWaitForPause() && IsPauseRequested())) {
        SetSceneActive(false);
        return;
    }

    if (pParentQuest) {
        if (!pParentQuest->IsEnabled() || pParentQuest->IsStopping() || pParentQuest->pStopWait) {
            SetSceneActive(false);
            return;
        }
    }

    if (iCurrentActivePhase == 0xFFFFFFFF && !IsPaused()) {
        if (!CanActorsRunScene()) {
            return;
        }
        AddorRemoveSceneOnActors(true);
        if (IsPaused() || !IsActive()) {
            iCurrentActivePhase = 0xFFFFFFFF;
            return;
        }

        BSTSmartPointer<REFREventCallbacks::IEventCallback, BSTSmartPointerIntrusiveRefCount> spcallback(
            new SceneResultsCallBack(iFormID));
        unsigned short usbeginStage;
        unsigned short usendStage;
        GetQuestStages(usbeginStage, usendStage);
        TESObjectREFR_Events::SendScene(iFormID, TESSceneEvent::kBegin, usbeginStage, spcallback);

        if (iStartPhase != 0xFFFFFFFF) {
            iCurrentActivePhase = iStartPhase;
            iStartPhase = 0xFFFFFFFF;
        } else {
            iCurrentActivePhase = 0;
        }

        bool bNoPause = pTemplateScene ? BGSScene_QPlayerDialogueScene(pTemplateScene) : HasNoPauseOnStart();
        if (!bNoPause) {
            m_uFlags.Flags |= 4;
        } else {
            BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bInDialogue = false;
        }

        if (HasPlayerDialogueFlag()) {
            pPlayer_2->kPlayerState.ucDialogueFlags |= 0x80;
        }
        return;
    }

    if (IsPauseRequested()) {
        if (!IsPausedByDialogue() && !IsPausedByCombat() && !IsPausedByFreeze() && !IsPausedByObserveCombat()) {
            m_uFlags.Flags &= ~4u;
        }
        m_uFlags.Flags &= ~8u;
        return;
    }

    if (!IsPaused()) {
        return;
    }

    if (IsPausedByFreeze() && !BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bFreezeTime) {
        if (IsPausedByCombat() || IsPausedByObserveCombat() || IsPausedByDialogue()) {
            return;
        }
        if (CanActorsRunScene()) {
            m_uFlags.Flags &= ~0x84u;
            AddorRemoveSceneOnActors(true);
            RestartAllCurrentPhaseActions();
        }
        return;
    }

    if (IsPausedByCombat() && !GetSceneActorsInCombat(this)) {
        m_uFlags.Flags &= ~0x44u;
        RestartAllCurrentPhaseActions();
        return;
    }

    if (IsPausedByObserveCombat() && !GetSceneActorsInObserveCombat(this)) {
        m_uFlags.Flags &= ~0x104u;
        RestartAllCurrentPhaseActions();
        return;
    }

    if (this == pPlayer_2->QHoloTapeScene()) {
        return;
    }

    if (pPlayer_2->GetCurrentScene() && pPlayer_2->GetCurrentScene() != this) {
        return;
    }

    if (IsReevalActors() && CanActorsRunScene()) {
        m_uFlags.Flags &= ~4u;
        AddorRemoveSceneOnActors(true);
    }
}
}   // namespace ns_BGSScene_StartOrEndScene

// @f4 0x14058d630  shared/tesforms/character/BGSScene.cpp:2803
namespace ns_BGSScene_AllowFaceTarget {
class BGSScene;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // An empty handle; with a constructor of its own the handle is returned through memory, as the game does.
    BSPointerHandle() {}

    Handle m_handle;
};



// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (TESQuest)
class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;   // src: PC_PDB_2019 0x1405dcf60
};

namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    // src: reasoned name (walks the elements of the array by pointer)
    class iterator
    {
    public:
        iterator(T* apElement) : pElement(apElement) {}
        T& operator*() const { return *pElement; }
        iterator& operator++()
        {
            ++pElement;
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pElement != arOther.pElement; }

    private:
        T* pElement;
    };

    // src: reasoned name (the first element, or no element when the array is empty)
    // Q14: written as 'p = 0; if (size) p = data;'; the ?: form tests the count with the jump the other way and
    // places the empty-array block out of line.
    iterator begin()
    {
        T* pFirst = 0;
        if (size)
            pFirst = static_cast<T*>(data);
        return iterator(pFirst);
    }

    // src: reasoned name (one past the last element, or no element when the array is empty)
    // Q14: the empty test comes first ('!size ? 0 : ...'); with the arms the other way round the empty-array block
    // moves behind the computed end.
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(data) + size); }

    // src: reasoned name (hands every element to the functor in order and stops early when the functor asks to)
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor)
    {
        iterator it = begin();
        iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (; it != itEnd; ++it) {
            // Q14: the element is reached through a const reference to the iterator; dereferencing the iterator
            // directly keeps it in a register, where the game keeps it on the stack and reloads it after the release.
            const iterator& itCurrent = it;
            eResult = arFunctor(*itCurrent);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (BGSSceneAction; 0x20 bytes)
// src: reasoned names (the virtual function this function calls, by slot)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual void Load(); virtual void InitItem(); virtual void OnDelete(); virtual void ClearData();
    virtual void Copy(); virtual void QIsLooping();
    virtual bool AllowFaceTarget(BGSScene* apScene);    // 07

    unsigned int iActorID;          // 08
    unsigned short iStartPhase;     // 0c
    unsigned short iEndPhase;       // 0e
    unsigned int iFlags;            // 10
    bool bActive : 1;               // 14
    bool bActionComplete : 1;       // 14
    unsigned int iUniqueID : 30;    // 18
};

// src: PC_PDB_2019 (BGSScene: its TESForm base is at 0, ActionsA at 90, pParentQuest at a8)
class BGSScene : public TESForm
{
public:
    bool AllowFaceTarget(TESObjectREFR* apRef);

    uint64_t unk20;             // 20
    uint64_t unk28;             // 28
    uint64_t PhasesA_pBuffer;             // 30
    uint64_t unk38;             // 38
    uint64_t unk40;             // 40
    uint64_t ActorsA_pBuffer;             // 48
    uint64_t unk50;             // 50
    uint64_t unk58;             // 58
    uint64_t ActorFlagsA_pBuffer;             // 60
    uint64_t unk68;             // 68
    uint64_t unk70;             // 70
    uint64_t ActorProgressionFlagsA_pBuffer;             // 78
    uint64_t unk80;             // 80
    uint64_t unk88;             // 88
    BSTArray<BGSSceneAction*> ActionsA;     // 90
    TESQuest* pParentQuest;                 // a8
};

// src: reasoned name (the scene's own AllowFaceTargetFunctor: scene at 00, reference at 08, answer at 10)
// Asks every active action played by the reference whether it lets the reference face its target.
struct FaceTargetCheck
{
    FaceTargetCheck(BGSScene* apScene, TESObjectREFR* apRef) : pScene(apScene), pRef(apRef), bAllow(false) {}

    BSContainer::ForEachResult operator()(BGSSceneAction* apAction)
    {
        if (apAction && apAction->bActive) {
            // Look up the reference that fills the action's alias.
            BSScopedHandleRef<TESObjectREFR> spref(
                LookupRefByHandle(pScene->pParentQuest->GetAliasedRef(apAction->iActorID)));
            // The action is played by this reference: it decides.
            if (spref == pRef)
                bAllow = apAction->AllowFaceTarget(pScene);
        }
        return BSContainer::Continue;
    }

    BGSScene* pScene;           // 00
    TESObjectREFR* pRef;        // 08
    bool bAllow;                // 10
};

// src: PC_PDB_2019 0x14058d630
bool BGSScene::AllowFaceTarget(TESObjectREFR* apRef)
{
    // Ask every action of the scene; the last action played by the reference has the final word.
    FaceTargetCheck functor(this, apRef);
    ActionsA.ForEach(functor);
    return functor.bAllow;
}
}   // namespace ns_BGSScene_AllowFaceTarget

// @f4 0x14058d8f0  shared/tesforms/character/BGSScene.cpp:2631
namespace ns_BGSScene_EvaluateProgressionFlag {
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


class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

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
            {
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

template<class T, class Owner> struct NiTFlags
{
    T flags; // name is a guess
    bool GetBit(unsigned shift) const { return ((flags >> shift) & 1) != 0; }
};
template<class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase {};
class TESQuest;
enum SCENE_PROGRESSION_TYPE { Progression1 = 1, Progression2 = 2 };
enum ACTOR_ACTION_TYPE { Action1 = 1, Action2, Action3 };

class BGSScene;
extern bool BGSScene_QPlayerDialogueScene(BGSScene*); // Out-of-line copy of the template-scene flag lookup.

class BGSScene : public TESForm, public IKeywordFormBase
{
public:
    void EvaluateProgressionFlag(SCENE_PROGRESSION_TYPE aeType, bool abActionDone, ACTOR_ACTION_TYPE aeAction);
    void RestartAllCurrentPhaseActions();
    bool CanActorsRunScene();
protected:
    void AddorRemoveSceneOnActors(bool);
private:
    NiTFlags<unsigned, BGSScene> m_uFlags;
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<unsigned> ActorsA;
    BSTArray<unsigned> ActorFlagsA;
    BSTArray<unsigned> ActorProgressionFlagsA;
    BSTArray<BGSSceneAction*> ActionsA;
    TESQuest* pParentQuest;
    BGSScene* pTemplateScene;
    unsigned uiFlags;

};

struct PositionPlayerEvent;
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
class MenuTopicManager : public BSTEventSink<MenuOpenCloseEvent>,
    public BSTEventSink<PositionPlayerEvent>, public BSTSingletonSDM<MenuTopicManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void SpeakerShutMenu(TESObjectREFR*, BGSScene*, bool);
    // Field names reasoned from the MenuTopicManager methods in the symbol map.
    BSPointerHandle<TESObjectREFR> hSpeaker;
    BSPointerHandle<TESObjectREFR> hLastSpeaker;
    BSInputEnableLayer* pInputLayer;
    float fLookTimer;
    float fOutofDialogueMenuTimer;
    float uiUnknown30; // meaning unknown
    float uiUnknown34; // meaning unknown
    float uiUnknown38; // meaning unknown
    NiPoint3 CenterPoint;
    unsigned uiUnknown48; // meaning unknown
    bool uiUnknown4C; // meaning unknown
};
extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager; // MenuTopicManager::pinstanceS


// src: PC_PDB_2019 0x14058d8f0
void BGSScene::EvaluateProgressionFlag(SCENE_PROGRESSION_TYPE aeType, bool abActionDone, ACTOR_ACTION_TYPE aeAction)
{
    switch (aeType) {
    case Progression1:
        if (abActionDone && m_uFlags.GetBit(0)) {
            switch (aeAction) {
            case Action1: m_uFlags.flags &= ~0x40u; break;
            case Action2: m_uFlags.flags &= ~0x80u; break;
            case Action3: m_uFlags.flags &= ~0x100u; break;
            }
            if (!m_uFlags.GetBit(6) && !m_uFlags.GetBit(7) && !m_uFlags.GetBit(8) && !m_uFlags.GetBit(5)) {
                m_uFlags.flags &= ~4u;
                RestartAllCurrentPhaseActions();
            }
            if (CanActorsRunScene())
                AddorRemoveSceneOnActors(true);
        } else {
            m_uFlags.flags |= 4;
            switch (aeAction) {
            case Action1: m_uFlags.flags |= 0x40; break;
            case Action2: m_uFlags.flags |= 0x80; break;
            case Action3: m_uFlags.flags |= 0x100; break;
            }
            NiPointer<TESObjectREFR> spspeaker;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
                BSPointerHandle<TESObjectREFR>(BSTSingletonSDMBase_pinstanceS_MenuTopicManager->hSpeaker), spspeaker);
            bool hasDialogueFlag;
            if (pTemplateScene)
                hasDialogueFlag = BGSScene_QPlayerDialogueScene(pTemplateScene);
            else
                hasDialogueFlag = (uiFlags & 0x20) != 0;
            if (hasDialogueFlag && BSTSingletonSDMBase_pinstanceS_MenuTopicManager->uiUnknown4C)
                BSTSingletonSDMBase_pinstanceS_MenuTopicManager->SpeakerShutMenu(spspeaker, this, true);
        }
        break;
    case Progression2:
        if (!abActionDone)
            m_uFlags.flags |= 0x100000;
        break;
    }
}
}   // namespace ns_BGSScene_EvaluateProgressionFlag

// @f4 0x14058da70  shared/tesforms/character/BGSScene.cpp:1047
namespace ns_BGSScene_SetSceneActive {
class BGSScene;
extern bool BGSScene_QPlayerDialogueScene(const BGSScene *);
class TESObjectREFR : public TESForm {
public:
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
  virtual BGSScene *GetCurrentScene() const throw();
};

template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray : public Alloc, public BSTArrayBase {
public:
  const T &operator[](unsigned int i) const {
    return static_cast<const T *>(this->data)[i];
  }
};

class TESQuest {
public:
  char questData[0xf4];
  unsigned short usFlags;
  bool IsEnabled() const { return (usFlags & 1) != 0; }
  bool IsStopping() const { return (usFlags & 0x80) != 0; }
  bool IsRunning() const {
    return IsEnabled() && !IsStopping() && !spPromoteTask;
  }
  bool WaitForScene() const { return (usFlags & 0x8000) != 0; }
  char questState[0x2d0 - 0xf6];
  QueuedPromoteQuestTask* spPromoteTask;
  void SetEnabled(bool);
};
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}
namespace TESSceneEvent {
enum SceneEventType { BeginScene, EndScene };
}
struct BSIntrusiveRefCounted {
  unsigned int uiRefCount;
  BSIntrusiveRefCounted() : uiRefCount(0) {}
};
namespace REFREventCallbacks {
class IEventCallback : public BSIntrusiveRefCounted {
public:
  virtual ~IEventCallback();
  virtual void operator()() = 0;
  virtual bool Save(BSStorage &) const;

protected:
  virtual const BSFixedString &GetType() const = 0;
  virtual bool Load(const BSStorage &);
};
} // namespace REFREventCallbacks
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pObject;
  explicit BSTSmartPointer(T *p) : pObject(p) {
    if (p)
      _InterlockedIncrement(reinterpret_cast<long *>(&p->uiRefCount));
  }
  ~BSTSmartPointer() {
    T *p = pObject;
    if (p && !_InterlockedDecrement(reinterpret_cast<long *>(&p->uiRefCount)))
      delete p;
  }
};
namespace TESObjectREFR_Events {
void SendScene(unsigned int, TESSceneEvent::SceneEventType, unsigned short,
               const BSTSmartPointer<REFREventCallbacks::IEventCallback> &);
}
namespace {
class SceneResultsCallBack : public REFREventCallbacks::IEventCallback {
public:
  unsigned int iSceneFormID;
  explicit SceneResultsCallBack(unsigned int formID) : iSceneFormID(formID) {}
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
  static void operator delete(void *p) {
    MemoryManager::Instance().Deallocate(p, false);
  }
  virtual ~SceneResultsCallBack();
  virtual void operator()();
  virtual bool Save(BSStorage &) const;

protected:
  virtual const BSFixedString &GetType() const;
  virtual bool Load(const BSStorage &);
};
} // namespace
extern const unsigned short TESQuestStage_usInvalidStageIndexC;
struct SceneStages {
  unsigned short begin, end;
  SceneStages() : begin(TESQuestStage_usInvalidStageIndexC), end(TESQuestStage_usInvalidStageIndexC) {}
};
struct SceneStageEntry {
  BGSScene *scene;
  SceneStages stages;
  SceneStageEntry *next;
};
extern unsigned BGSScene_AllQuestStageDataMap_uiSize;
extern SceneStageEntry *BGSScene_AllQuestStageDataMap_pTerminator;
extern SceneStageEntry *BGSScene_AllQuestStageDataMap_pTable;

template <class T, class Owner> class NiTFlags {
public:
  T Flags;
  bool GetBit(unsigned bit) const { return ((Flags >> bit) & 1u) != 0; }
  void SetBit(unsigned bit, bool value) {
    T mask = T(1) << bit;
    if (value)
      Flags |= mask;
    else
      Flags &= ~mask;
  }
};
template <class K> struct BSTScatterTableDefaultHashPolicy {
  static unsigned GetHash(K key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
    return hash;
  }
};
class BGSScene : public TESForm {
public:
  void *keywordInterface;
  NiTFlags<unsigned, BGSScene> m_uFlags;
  BSTArray<BGSScenePhase *> PhasesA;
  BSTArray<unsigned> ActorsA;
  BSTArray<unsigned> ActorFlagsA, ActorProgressionFlagsA;
  BSTArray<BGSSceneAction *> ActionsA;
  TESQuest *pParentQuest;
  BGSScene *pTemplateScene;
  unsigned uiFlags;
  bool testSceneBit(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
  char sceneData[0x10];
  unsigned iCurrentActivePhase, iStartPhase;
  float fRandomSceneTimer, fMaxREFDistanceCenter;
  enum SceneFlagBit { Active = 0, Starting = 2, Stopping = 20 };
  bool IsPlaying() const { return m_uFlags.GetBit(Active); }
  __forceinline const SceneStageEntry *FindStages() const {
    const unsigned hash =
        BSTScatterTableDefaultHashPolicy<const BGSScene *>::GetHash(this);
    const SceneStageEntry *found = 0;
    if (BGSScene_AllQuestStageDataMap_pTable) {
      const SceneStageEntry *entry =
          BGSScene_AllQuestStageDataMap_pTable + (hash & (BGSScene_AllQuestStageDataMap_uiSize - 1));
      if (entry && entry->next) {
        do {
          if (entry->scene == this) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != BGSScene_AllQuestStageDataMap_pTerminator);
      }
    }
    return found;
  }
  __forceinline void GetQuestStages(unsigned short &begin,
                                    unsigned short &end) const {
    SceneStages stages;
    const SceneStageEntry *entry = FindStages();
    if (entry)
      stages = entry->stages;
    begin = stages.begin;
    end = stages.end;
  }
  void SetSceneActive(bool);

protected:
  void StopAllActions();

public:
  struct StartSceneActionsOnEarlyExit {
    BGSScene *scene;
  };
  bool IsDialogueScene() const {
    if (pTemplateScene)
      return BGSScene_QPlayerDialogueScene(pTemplateScene);
    return ((uiFlags >> 5) & 1) != 0;
  }

protected:
  void AddorRemoveSceneOnActors(bool);
};

class UI {
public:
  char state[0x1e0];
  unsigned uiMenuMode;
  bool InMenuMode() const { return uiMenuMode > 0; }
};
class PlayerCharacter : public TESObjectREFR {
public:
  char playerState[0xd70 - sizeof(TESObjectREFR)];
  BGSScene *pCurrentScene;
  char holotapeState[0xe01 - 0xd78];
  unsigned char playerFlags;
  const BGSScene *QHoloTapeScene() const;
  void EnableRadio(bool);
  void PlayHoloTapeSound(bool);
};
class MenuTopicManager {
public:
  char topicState[0x4c];
  bool bMenuOpen;
  char dialogueState[5];
  bool bClosing;
  void SpeakerShutMenu(TESObjectREFR *, BGSScene *, bool);
};
extern PlayerCharacter *pPlayer_2;
extern UI *BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern MenuTopicManager *BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern bool bRandomscenerunning;
extern float fAnotherRandomSceneTimer;
extern int BSTArray_ForEach_StartSceneActionsOnEarlyExit(BSTArray<BGSSceneAction *> *,
                         BGSScene::StartSceneActionsOnEarlyExit &);

// src: PC_PDB_2019 0x14058da70
void BGSScene::SetSceneActive(bool abFlag) {
  m_uFlags.SetBit(Stopping, false);
  bool bactive = IsPlaying();
  if (bactive && !abFlag) {
    iCurrentActivePhase = PhasesA.size;
    bool wait = !BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->InMenuMode() && pParentQuest->IsRunning() &&
                pParentQuest->WaitForScene();
    if (!m_uFlags.GetBit(4)) {
      StartSceneActionsOnEarlyExit func = {this};
      BSTArray_ForEach_StartSceneActionsOnEarlyExit(&ActionsA, func);
      m_uFlags.SetBit(3, false);
      BSTSmartPointer<REFREventCallbacks::IEventCallback> spcallback(
          new SceneResultsCallBack(iFormID));
      unsigned short begin, end;
      GetQuestStages(begin, end);
      TESObjectREFR_Events::SendScene(iFormID, TESSceneEvent::EndScene, end,
                                      spcallback);
      m_uFlags.SetBit(4, true);
      if (wait)
        return;
    } else if (wait && !m_uFlags.GetBit(3))
      return;
    if (this == pPlayer_2->QHoloTapeScene()) {
      pPlayer_2->EnableRadio(true);
      pPlayer_2->PlayHoloTapeSound(false);
    }
    if (bRandomscenerunning && m_uFlags.GetBit(5))
      bRandomscenerunning = false;
    if (testSceneBit(12))
      pPlayer_2->playerFlags &= ~0x80;
    StopAllActions();
    for (unsigned i = 0; i < PhasesA.size; ++i)
      PhasesA[i]->Revert(0);
    if (IsDialogueScene() && BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bMenuOpen &&
        !BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bClosing)
      BSTSingletonSDMBase_pinstanceS_MenuTopicManager->SpeakerShutMenu(0, this, true);
    AddorRemoveSceneOnActors(false);
    iCurrentActivePhase = ~0u;
    iStartPhase = ~0u;
    m_uFlags.SetBit(1, false);
    fRandomSceneTimer = 3.402823466e38f;
    fMaxREFDistanceCenter = 0;
    RemoveChange(0x80000000);
    m_uFlags.Flags &= ~0x18u;
    if (m_uFlags.GetBit(5))
      fAnotherRandomSceneTimer = 0;
    m_uFlags.SetBit(0, false);
    m_uFlags.SetBit(2, false);
    m_uFlags.SetBit(6, false);
    m_uFlags.SetBit(7, false);
    m_uFlags.SetBit(8, false);
    if (testSceneBit(1))
      pParentQuest->SetEnabled(false);
    m_uFlags.SetBit(9, false);
    PlayerCharacter *player = pPlayer_2;
    if ((player->GetCurrentScene() ? player->GetCurrentScene()
                                   : player->pCurrentScene) == this)
      pPlayer_2->pCurrentScene = 0;
    m_uFlags.SetBit(Stopping, false);
  } else if (!bactive && abFlag) {
    AddChange(0x80000000);
    m_uFlags.SetBit(Active, true);
  }
}
}   // namespace ns_BGSScene_SetSceneActive

// @f4 0x14058de30  shared/tesforms/character/BGSScene.cpp:1013
namespace ns_BGSScene_ForceSceneStart {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  template<class H> explicit NiPointer(const H& handle) throw();

  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *const &value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};


struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class BGSScene;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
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
    virtual BGSScene* GetCurrentScene() const throw();
    virtual void SetCurrentScene(BGSScene* scene) throw();
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
template<class T> template<class H> NiPointer<T>::NiPointer(const H& handle) throw() : ptr(0) {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, *this);
}
template <class T, class Alloc = BSTArrayHeapAllocator> class BSTArray : public Alloc, public BSTArrayBase {
public:
    const T& operator[](unsigned int i) const { return static_cast<const T*>(this->data)[i]; }
};

class TESQuest {
public:
    ObjectHandle GetAliasedRef(unsigned int aiAliasID) const;
};
namespace BSCRC32 { void GenerateCRC(unsigned&, unsigned __int64, unsigned); }
namespace TESSceneEvent { enum SceneEventType { BeginScene }; }
struct BSIntrusiveRefCounted {
    unsigned int uiRefCount;
    BSIntrusiveRefCounted() : uiRefCount(0) {}
};
class BSStorage;
namespace REFREventCallbacks {
class IEventCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IEventCallback();
    virtual void operator()() = 0;
    virtual bool Save(BSStorage&) const;
protected:
    virtual const BSFixedString& GetType() const = 0;
    virtual bool Load(const BSStorage&);
};
}
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
    T* pObject;
    explicit BSTSmartPointer(T* p) : pObject(p) {
        if (p) _InterlockedIncrement(reinterpret_cast<long*>(&p->uiRefCount));
    }
    ~BSTSmartPointer() {
        T* p = pObject;
        if (p && !_InterlockedDecrement(reinterpret_cast<long*>(&p->uiRefCount))) delete p;
    }
};
namespace TESObjectREFR_Events {
void SendScene(unsigned int, TESSceneEvent::SceneEventType, unsigned short,
               const BSTSmartPointer<REFREventCallbacks::IEventCallback>&);
}
namespace {
class SceneResultsCallBack : public REFREventCallbacks::IEventCallback {
public:
    unsigned int iSceneFormID;
    explicit SceneResultsCallBack(unsigned int formID) : iSceneFormID(formID) {}
    static void* operator new(size_t size) throw() { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* p) { MemoryManager::Instance().Deallocate(p, false); }
    virtual ~SceneResultsCallBack();
    virtual void operator()();
    virtual bool Save(BSStorage&) const;
protected:
    virtual const BSFixedString& GetType() const;
    virtual bool Load(const BSStorage&);
};
}
extern const unsigned short TESQuestStage_usInvalidStageIndexC;
struct SceneStages {
    unsigned short begin, end;
    SceneStages() : begin(TESQuestStage_usInvalidStageIndexC), end(TESQuestStage_usInvalidStageIndexC) {}
};
struct SceneStageEntry { BGSScene* scene; SceneStages stages; SceneStageEntry* next; };
extern unsigned BGSScene_AllQuestStageDataMap_uiSize;
extern SceneStageEntry* BGSScene_AllQuestStageDataMap_pTerminator;
extern SceneStageEntry* BGSScene_AllQuestStageDataMap_pTable;


template<class T, class Owner> class NiTFlags {
public:
    T Flags;
    bool GetBit(unsigned bit) const { return ((Flags >> bit) & 1u) != 0; }
    void SetBit(unsigned bit, bool value) {
        T mask = T(1) << bit;
        if (value) Flags |= mask;
        else Flags &= ~mask;
    }
};
template<class K> struct BSTScatterTableDefaultHashPolicy {
    static unsigned GetHash(K key) {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
        return hash;
    }
};
class BGSScene : public TESForm {
public:
    void* keywordInterface;
    NiTFlags<unsigned, BGSScene> m_uFlags;
    char phaseArray[0x18];
    BSTArray<unsigned> ActorsA;
    char remainingArrays[0x48];
    TESQuest* pParentQuest;
    BGSScene* pTemplateScene;
    char sceneData[0x14];
    unsigned iCurrentActivePhase;
    const BSTArray<unsigned>& GetActors() const;
    enum SceneFlagBit { Active = 0, Starting = 2, Stopping = 20 };
    bool IsPlaying() const { return m_uFlags.GetBit(Active); }
    void SetActiveFlag(bool active) {
        const bool playing = IsPlaying();
        if (playing && !active) {
            AddChange(0x80000000);
            m_uFlags.SetBit(Active, false);
        } else if (!playing && active) {
            AddChange(0x80000000);
            m_uFlags.SetBit(Active, true);
        }
    }
    const SceneStageEntry* FindStages() const {
        const unsigned hash = BSTScatterTableDefaultHashPolicy<const BGSScene*>::GetHash(this);
        const SceneStageEntry* found = 0;
        if (BGSScene_AllQuestStageDataMap_pTable) {
            const SceneStageEntry* entry = BGSScene_AllQuestStageDataMap_pTable + (hash & (BGSScene_AllQuestStageDataMap_uiSize - 1));
            if (entry && entry->next) {
                do {
                    if (entry->scene == this) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != BGSScene_AllQuestStageDataMap_pTerminator);
            }
        }
        return found;
    }
    void GetQuestStages(unsigned short& begin, unsigned short& end) const {
        SceneStages stages;
        const SceneStageEntry* entry = FindStages();
        if (entry) stages = entry->stages;
        begin = stages.begin;
        end = stages.end;
    }
    void ForceSceneStart();
protected:
    void AddorRemoveSceneOnActors(bool);
};

// src: PC_PDB_2019 0x14058de30
void BGSScene::ForceSceneStart() {
    const BSTArray<unsigned>& actors = pTemplateScene ? pTemplateScene->GetActors() : ActorsA;
    for (unsigned i = 0; i < actors.size; ++i) {
        NiPointer<TESObjectREFR> spref(pParentQuest->GetAliasedRef(actors[i]));
        if (spref.ptr) {
            BGSScene* previous = spref.ptr->GetCurrentScene();
            if (previous) {
                if (previous->IsPlaying()) previous->m_uFlags.SetBit(Stopping, true);
                spref.ptr->SetCurrentScene(0);
            }
        }
    }
    m_uFlags.SetBit(Stopping, false);
    SetActiveFlag(true);
    BSTSmartPointer<REFREventCallbacks::IEventCallback> spcallback(new SceneResultsCallBack(iFormID));
    unsigned short begin, end;
    GetQuestStages(begin, end);
    TESObjectREFR_Events::SendScene(iFormID, TESSceneEvent::BeginScene, begin, spcallback);
    iCurrentActivePhase = 0;
    AddorRemoveSceneOnActors(true);
    m_uFlags.SetBit(Starting, true);
}
}   // namespace ns_BGSScene_ForceSceneStart

// @f4 0x14058e330  shared/tesforms/character/BGSScene.cpp:2670
namespace ns_BGSScene_RestartActiveActionForAlias {

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // An empty handle; with a constructor of its own the handle is returned through memory, as the game does.
    BSPointerHandle() {}

    Handle m_handle;
};



// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (TESQuest)
class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;   // src: PC_PDB_2019 0x1405dcf60
};

class BGSScene;

// src: PC_PDB_2019 (BGSSceneAction; 0x20 bytes)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual void Load(); virtual void InitItem(); virtual void OnDelete(); virtual void ClearData();
    virtual void Copy(); virtual void QIsLooping(); virtual void QFaceHeadTrackTarget(); virtual void GetActionType();
    virtual void QActionCanEnd(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void SetInput();
    virtual void GetActionPercentDone();
    // src: reasoned name (starts the action again for its scene)
    virtual void RestartAction(BGSScene* apScene);     // 12

    // src: PC_PDB_2019 0x140597910
    bool GetInPhaseRange(unsigned int auiPhase);

    unsigned int iActorID;          // 08
    unsigned short iStartPhase;     // 0c
    unsigned short iEndPhase;       // 0e
    unsigned int iFlags;            // 10
    bool bActive : 1;               // 14
    bool bActionComplete : 1;       // 14
    unsigned int iUniqueID : 30;    // 18
};


// src: PC_PDB_2019 (BSTArray<T,BSTArrayHeapAllocator>: the heap block at 00, then the count at 10)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    // src: reasoned name (the first element, or no element when the array is empty)
    iterator begin()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(this->data));
    }

    // src: reasoned name (one past the last element, or no element when the array is empty)
    iterator end()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size);
    }
};


// src: PC_PDB_2019 (BGSScene: its TESForm base is at 0)
class BGSScene : public TESForm
{
public:
    void RestartActiveActionForAlias(unsigned int auiID);
protected:
    // src: PC_PDB_2019 0x14058fca0
    void AddorRemoveSceneOnActors(bool abAdd);
public:
    uint64_t unk20;                                                         // 20  IKeywordFormBase
    uint32_t m_uFlags;                                                      // 28
    BSTArray<BGSScenePhase*, BSTArrayHeapAllocator> PhasesA;                // 30
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorsA;                  // 48
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorFlagsA;              // 60
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorProgressionFlagsA;   // 78
    BSTArray<BGSSceneAction*, BSTArrayHeapAllocator> ActionsA;              // 90
    TESQuest* pParentQuest;                                                 // a8
    BGSScene* pTemplateScene;                                               // b0
    unsigned int uiFlags;                                                   // b8
    TESConditionItem* pRepeatConditions;                                                // c0  RepeatConditions (TESCondition)
    unsigned int iSpeakerID;                                                // c8
    unsigned int iCurrentActivePhase;                                       // cc
};

// src: PC_PDB_2019 0x14058e330
void BGSScene::RestartActiveActionForAlias(unsigned int auiID)
{
    // Look up the reference that fills the alias in the scene's quest.
    // Q14: the lookup goes through LookupRefByHandle into a second holder; one holder handed straight to
    // GetSmartPointer saves other registers and lays the frame out differently.
    BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(pParentQuest->GetAliasedRef(auiID)));
    if (spref) {
        // Put the scene back on its actors.
        AddorRemoveSceneOnActors(true);
        // Q14: the active phase is read once into a local; read in the loop it is loaded again after every call.
        unsigned int uiPhase = iCurrentActivePhase;
        // Restart every action of this alias that is running or belongs to the active phase.
        BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>::iterator it = ActionsA.begin();
        BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>::iterator itEnd = ActionsA.end();
        for (; it != itEnd; ++it) {
            // Q14: the element is reached through a const reference to the iterator; dereferencing the iterator
            // directly keeps it in a register, where the game keeps it on the stack and computes the end apart.
            const BSTArray<BGSSceneAction*, BSTArrayHeapAllocator>::iterator& itCurrent = it;
            BGSSceneAction* pAction = *itCurrent;
            // Q14: the alias is compared as auiID == iActorID; the other order swaps the operands of the compare.
            if (pAction && (pAction->bActive || pAction->GetInPhaseRange(uiPhase)) && auiID == pAction->iActorID) {
                pAction->RestartAction(this);
                pAction->bActionComplete = false;
            }
        }
        // Clear scene flag 2.
        m_uFlags &= ~2u;
    }
}
}   // namespace ns_BGSScene_RestartActiveActionForAlias

// @f4 0x14058e930  shared/tesforms/character/BGSScene.cpp:2456
namespace ns_BGSScene_LoadGame {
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

class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* apData, unsigned int auiSize, unsigned int auiCount);
    bool LoadFormID(unsigned int& arFormID);
};
class BGSLoadFormBuffer : public BGSLoadGameBuffer, public BGSLoadFormData {};

class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    // Placeholders for virtual slots this function does not use (keep the slot offsets).
    virtual void Unused008(), Unused010(), Unused018(), Unused020(), Unused028(), Unused030();
    virtual void Unused038(), Unused040(), Unused048(), Unused050(), Unused058(), Unused060();
    virtual void Unused068(), Unused070(), Unused078(), Unused080(), Unused088();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void Unused098(), Unused0A0(), Unused0A8(), Unused0B0(), Unused0B8(), Unused0C0();
    virtual void Unused0C8(), Unused0D0(), Unused0D8(), Unused0E0(), Unused0E8(), Unused0F0();
    virtual void Unused0F8(), Unused100(), Unused108(), Unused110(), Unused118(), Unused120();
    virtual void Unused128(), Unused130(), Unused138(), Unused140(), Unused148(), Unused150();
    virtual void Unused158(), Unused160(), Unused168(), Unused170(), Unused178(), Unused180();
    virtual void Unused188(), Unused190(), Unused198(), Unused1A0(), Unused1A8(), Unused1B0();
    virtual void Unused1B8(), Unused1C0(), Unused1C8(), Unused1D0(), Unused1D8(), Unused1E0();
    virtual void Unused1E8(), Unused1F0(), Unused1F8(), Unused200(), Unused208(), Unused210();
    virtual void Unused218(), Unused220(), Unused228(), Unused230(), Unused238(), Unused240();
    virtual void Unused248();
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

template<class T, class A = BSTArrayHeapAllocator>
class BSTArray : public A, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
};

template<class T> class BSTEventSink { public: virtual ~BSTEventSink(); };
template <class T>
class BSTEventSource
{
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink<T>*> pSinksA;
    BSTArray<BSTEventSink<T>*> pPendingRegistersA;
    BSTArray<BSTEventSink<T>*> pPendingUnregistersA;
    unsigned char cNotifying;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };

// Layout not modelled (48 bytes).
struct OBJ_REFR
{
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;   // meaning unknown
};
class TESObjectCELL;
class LOADED_REF_DATA;
class BGSInventoryList;

class BGSScene;
class TESObjectREFR;
class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject);
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;

extern const BSPointerHandle<TESObjectREFR> BSUntypedPointerHandle_21_5_hNull;   // the null reference handle

// Bases and members from the 2019 symbols.
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase,
    public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    // Placeholders for the TESObjectREFR virtual slots this function does not use (keep the slot offsets).
    virtual void Unused250(), Unused258(), Unused260(), Unused268(), Unused270(), Unused278();
    virtual void Unused280(), Unused288(), Unused290(), Unused298(), Unused2A0(), Unused2A8();
    virtual void Unused2B0(), Unused2B8(), Unused2C0(), Unused2C8(), Unused2D0(), Unused2D8();
    virtual BGSScene* UnknownVirtual2E0() const;   // returns the reference's current scene

    // Inline here; the game keeps an out-of-line copy (0x140411410).
    BSPointerHandle<TESObjectREFR> GetHandle()
    {
        if (this && !(uiRefCount & 0x3ff))
            return BSUntypedPointerHandle_21_5_hNull;
        return RefManager::CreateHandle(this);
    }

    TESObjectCELL* pParentCell;   // +0xB8
    OBJ_REFR data;   // +0xC0
    LOADED_REF_DATA* pLoadedData;   // +0xF0
    BGSInventoryList* pInventoryList;   // +0xF8
    uint64_t uiUnknown100;
    unsigned short usRefScale;   // +0x108
    unsigned char eModelState;   // +0x10A
    bool bPredestroyed;   // +0x10B
    uint32_t uiUnknown10C;
};

struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];  // the handle table of HandleManager

// Inline in the engine header; the game keeps an out-of-line copy of it per type.
template <class T, class Manager>
inline bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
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
        {
            aspObject = 0;
        }
    }
    else
    {
        aspObject = 0;
    }
    return aspObject != 0;
}

template<class T, class Owner> struct NiTFlags
{
    T flags; // name is a guess
};

enum SCENE_ACTION_TYPE {};

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    // Placeholders for virtual slots this function does not use (keep the slot offsets).
    virtual void Unused08(), Unused10(), Unused18(), Unused20(), Unused28(), Unused30(), Unused38();
    virtual SCENE_ACTION_TYPE UnknownVirtual40() const = 0;   // returns the action's type
    virtual void Unused48(), Unused50();
    virtual void LoadGame(BGSScene* apScene, BGSLoadFormBuffer* apLoadGameBuffer);
    static BGSSceneAction* CreateAction(SCENE_ACTION_TYPE aeType);
};

class BGSScenePhase
{
public:
    BGSScenePhase();
    ~BGSScenePhase();
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};

class TESQuest;

class BGSScene : public TESForm, public IKeywordFormBase
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    NiTFlags<unsigned int, BGSScene> m_uFlags;
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<unsigned int> ActorsA;
    BSTArray<unsigned int> ActorFlagsA;
    BSTArray<unsigned int> ActorProgressionFlagsA;
    BSTArray<BGSSceneAction*> ActionsA;
    TESQuest* pParentQuest;
    BGSScene* pTemplateScene;
    unsigned int uiFlags;
    TESCondition RepeatConditions;
    unsigned int iSpeakerID;
    unsigned int iCurrentActivePhase;
    unsigned int iStartPhase;
    float fRandomSceneTimer;
    float fMaxREFDistanceCenter;
    BSPointerHandle<TESObjectREFR> hTargetRef;
    bool bShouldNotRotateToTrack;
};

class MenuOpenCloseEvent;
struct PositionPlayerEvent;
template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Storage> struct BSTSDMTraits { typedef Storage Allocator; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};
template <class T, template <class> class Storage>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Storage<T> > > {};
class BSInputEnableLayer;

class MenuTopicManager : public BSTEventSink<MenuOpenCloseEvent>,
    public BSTEventSink<PositionPlayerEvent>, public BSTSingletonSDM<MenuTopicManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    // Field names reasoned from the MenuTopicManager methods in the symbol map.
    BSPointerHandle<TESObjectREFR> hSpeaker;
    BSPointerHandle<TESObjectREFR> hLastSpeaker;
    BSInputEnableLayer* pInputLayer;
    float fLookTimer;
    float fOutofDialogueMenuTimer;
    float uiUnknown30; // meaning unknown
    float uiUnknown34; // meaning unknown
    float uiUnknown38; // meaning unknown
    NiPoint3 CenterPoint;
    unsigned uiUnknown48; // meaning unknown
    bool uiUnknown4C; // meaning unknown
    bool uiUnknown4D; // meaning unknown
};
extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager; // MenuTopicManager::pinstanceS

class IPostAnimationChannelUpdateFunctor { public: virtual ~IPostAnimationChannelUpdateFunctor(); };
class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
struct MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { struct PerkValueChangedEvent; struct PerkEntryUpdatedEvent; }
struct ActorCPMEvent;
class BGSLocation;
class BGSKeyword;
class TESPackage;
class CombatController;
class TESFaction;
class MagicItem;
class CastPowerItem;
class TESRace;
class Perks;
struct Modifiers { float fModifiers[3]; };


template <class Key, class Value> class BSTDefaultScatterTable;
// Layout not modelled (48 bytes).
template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;   // meaning unknown
};
// Layout not modelled (32 bytes).
template <class Key, class Value>
class NiTMap
{
public:
    virtual ~NiTMap();
    uint64_t uiUnknown08, uiUnknown10, uiUnknown18;   // meaning unknown
};
// Layout not modelled (24 bytes).
template <class T>
class BSTValueEventSource
{
public:
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10;   // meaning unknown
};
// Layout not modelled (44 bytes).
struct PlayerCoverData
{
    uint32_t uiUnknown00, uiUnknown04, uiUnknown08, uiUnknown0C, uiUnknown10, uiUnknown14;   // meaning unknown
    uint32_t uiUnknown18, uiUnknown1C, uiUnknown20, uiUnknown24, uiUnknown28;   // meaning unknown
};
// Layout not modelled (96 bytes).
struct PLAYER_TARGET_LOC
{
    uint64_t uiUnknown00, uiUnknown08, uiUnknown10, uiUnknown18, uiUnknown20, uiUnknown28;   // meaning unknown
    uint64_t uiUnknown30, uiUnknown38, uiUnknown40, uiUnknown48, uiUnknown50, uiUnknown58;   // meaning unknown
};
enum PLAYER_ACTION {};
enum DEFAULT_OBJECT {};
class MenuModeChangeEvent;
class UserEventEnabledEvent;
class OtherEventEnabledEvent;
class TESHitEvent;
class BGSActorDeathEvent;
class PickRefUpdateEvent;
class TESQuestStageItem;
class BGSInstancedQuestObjective;
class TESQuest;
class QuestTargetArray;
struct CrimeGoldStruct; struct StolenItemValueStruct; struct FriendshipFactionsStruct; struct SayOnceTimeStampStruct;
class Projectile;
class TESImageSpaceModifier;
class ImageSpaceModifierInstanceForm;
class TESWorldSpace;
class BSPathingSolution;
class DialoguePackage;
class ImageSpaceModifierInstanceDOF;
class NiAVObject;
class BGSNote;
class NiNode;
class TeleportPath;
class TESClass;
class AlchemyItem;
class BSLight;
class NiLight;
class CombatGroup;
class EquippedItem;
class PlayerCommandTypeEvent;
class PlayerAutoAimActorEvent;

// Bases and members from the 2019 symbols up to +0xCEC; the symbols leave out the members after it.
class PlayerCharacter : public Actor, public BSTEventSink<MenuOpenCloseEvent>,
    public BSTEventSink<MenuModeChangeEvent>, public BSTEventSink<UserEventEnabledEvent>,
    public BSTEventSink<OtherEventEnabledEvent>, public BSTEventSink<TESHitEvent>,
    public BSTEventSink<PerkValueEvents::PerkEntryUpdatedEvent>, public IMovementPlayerControlsFilter,
    public BSTEventSource<BGSActorCellEvent>, public BSTEventSource<BGSActorDeathEvent>,
    public BSTEventSource<PositionPlayerEvent>, public BSTEventSource<PickRefUpdateEvent>
{
public:
    // 12 bytes; the player's constructor sets each entry to -1.0, the null handle and 16 (names unknown).
    struct PlayerActionObject
    {
        float fUnknown00;   // meaning unknown
        uint32_t uiUnknown04;   // meaning unknown
        uint32_t uiUnknown08;   // meaning unknown
    };
    enum GrabbingType {};

    BSSpinLock ActorToDisplayOnHUDLock;   // +0x628
    BSSpinLock QuestTargetLock;   // +0x630
    BSTHashMap<const TESFaction*, CrimeGoldStruct> CrimeGoldMap;   // +0x638
    BSTHashMap<const TESFaction*, StolenItemValueStruct> StolenItemValueMap;   // +0x668
    PlayerCoverData CoverData;   // +0x698
    BSPointerHandle<TESObjectREFR> hCommandWaitMarker;   // +0x6C4
    BSTHashMap<const TESFaction*, FriendshipFactionsStruct> FactionOwnerFriendsMap;   // +0x6C8
    uint64_t uiUnknown6F8;
    uint64_t uiUnknown700;
    uint64_t uiUnknown708;
    uint64_t uiUnknown710;
    uint64_t uiUnknown718;
    NiPoint3 BulletAutoAim;   // +0x720
    NiPoint3 CachedVelocity;   // +0x72C
    BSTArray<BSPointerHandle<TESObjectREFR> > CurrentMapMarkers;   // +0x738
    uint64_t uiUnknown750;
    uint64_t uiUnknown758;
    uint64_t uiUnknown760;
    BSTArray<BSPointerHandle<Projectile> > RunesCast;   // +0x768
    BSTArray<TESImageSpaceModifier*> pAnimationImageSpaceModifierA;   // +0x780
    BSTArray<ImageSpaceModifierInstanceForm*> pAnimationImageSpaceInstanceA;   // +0x798
    uint64_t uiUnknown7B0;
    uint64_t uiUnknown7B8;
    uint64_t uiUnknown7C0;
    BSSimpleList<TESQuestStageItem*> listQuestLog;   // +0x7C8
    BSTArray<BGSInstancedQuestObjective> listObjectives;   // +0x7D8
    BSTHashMap<TESQuest*, QuestTargetArray*> QuestTargets;   // +0x7F0
    BSTHashMap<unsigned int, SayOnceTimeStampStruct> CurrentSayOnceInfosMap;   // +0x820
    BSTHashMap<unsigned int, SayOnceTimeStampStruct> CurrentSpeechRepeatMap;   // +0x850
    BSSimpleList<BSPointerHandle<TESObjectREFR> > DroppedRefList;   // +0x880
    NiTMap<unsigned int, unsigned char> RandomDoorSpaceMap;   // +0x890
    TESWorldSpace* pCachedWorldspace;   // +0x8B0
    NiPoint3 ExteriorPosition;   // +0x8B8
    uint32_t uiUnknown8C4;
    uint64_t uiUnknown8C8;
    uint64_t uiUnknown8D0;
    uint64_t uiUnknown8D8;
    uint64_t uiUnknown8E0;
    PLAYER_TARGET_LOC kQueuedTargetLoc;   // +0x8E8
    PLAYER_TARGET_LOC QueuedFlightLoc;   // +0x948
    uint64_t uiUnknown9A8;
    uint64_t uiUnknown9B0;
    uint64_t uiUnknown9B8;
    BSPathingSolution* pFlightMountPathingSolution;   // +0x9C0
    const TESObjectCELL* pFlightMountPreloadCell;   // +0x9C8
    BSSoundHandle MagicFailureSound;   // +0x9D0
    BSTArray<unsigned int> RumorTopicInfoList;   // +0x9D8
    unsigned int TestChallangeInfoID;   // +0x9F0
    uint32_t uiUnknown9F4;
    DialoguePackage* pClosestConversation;   // +0x9F8
    DialoguePackage* pAIConversationRunning;   // +0xA00
    int iNumberofStealWarnings;   // +0xA08
    float fStealWarningTimer;   // +0xA0C
    int iNumberofPickpocketWarnings;   // +0xA10
    float fPickPocketWarningTimer;   // +0xA14
    AITimeStamp WarnToLeaveTimeStamp;   // +0xA18
    AITimeStamp UsingTeleportDoorTimeStamp;   // +0xA1C
    NiPointer<ImageSpaceModifierInstanceDOF> spIronsightsDOFInstance;   // +0xA20
    TESFaction* pCurrentPrisonFaction;   // +0xA28
    unsigned int iJailSentence;   // +0xA30
    uint32_t uiUnknownA34;
    NiPointer<NiAVObject> spAutoAimDebugSphere;   // +0xA38
    BGSNote* pCurrHolotape;   // +0xA40
    BSSoundHandle soundHand;   // +0xA48
    int iVampireFeedDetection;   // +0xA50
    unsigned int uiMapMarkerIterator;   // +0xA54
    BSPointerHandle<TESObjectREFR> hForceActivateRef;   // +0xA58
    BSPointerHandle<TESObjectREFR> hLoopingActivateRef;   // +0xA5C
    unsigned int uiDialogueCameraLastSceneID;   // +0xA60
    PlayerActionObject PlayerActionObjectsA[15];   // +0xA64
    PLAYER_ACTION eMostRecentAction;   // +0xB18
    BSPointerHandle<Actor> hActorDoingPlayerCommand;   // +0xB1C
    BSTValueEventSource<PlayerCommandTypeEvent> PlayerCurrentCommandType;   // +0xB20
    uint64_t uiUnknownB38;
    uint64_t uiUnknownB40;
    uint64_t uiUnknownB48;
    NiPoint3 GrabUserRotation;   // +0xB50
    BSPointerHandle<TESObjectREFR> hGrabbedObject;   // +0xB5C
    float fGrabObjectWeight;   // +0xB60
    float fGrabDistance;   // +0xB64
    unsigned int uiSecondsToSleepPerUpdate;   // +0xB68
    unsigned int uiSleepSeconds;   // +0xB6C
    uint64_t uiUnknownB70;
    NiPointer<NiNode> sp1stPerson3D;   // +0xB78
    NiAVObject* p1stPersonTorso;   // +0xB80
    NiAVObject* p1stPersonEye;   // +0xB88
    float fEyeHeight;   // +0xB90
    float fGreetTimer;   // +0xB94
    float fEncumberedTimer;   // +0xB98
    float fPowerAttackTimer;   // +0xB9C
    float fAutoReloadTimer;   // +0xBA0
    float fPivotToFaceCamera;   // +0xBA4
    int ihourstosleep;   // +0xBA8
    int iAmountStolenSold;   // +0xBAC
    unsigned int uiValueStolen;   // +0xBB0
    BSPointerHandle<Actor> hLastRiddenMount;   // +0xBB4
    BSPointerHandle<Actor> hLightTarget;   // +0xBB8
    float fSortActorDistanceTimer;   // +0xBBC
    float fSitHeadingDelta;   // +0xBC0
    BSPointerHandle<TESObjectREFR> hPlayerMapMarker;   // +0xBC4
    TeleportPath* pPlayerMarkerPath;   // +0xBC8
    unsigned int uiSkillTrainingsThisLevel;   // +0xBD0
    uint32_t uiUnknownBD4;
    TESClass* pDefaultClass;   // +0xBD8
    unsigned int pCrimeCounts[7];   // +0xBE0
    uint32_t uiUnknownBFC;
    AlchemyItem* pPendingPoison;   // +0xC00
    uint64_t iLastPlayingTimeUpdate;   // +0xC08
    uint64_t iTotalPlayingTime;   // +0xC10
    unsigned int iCharacterSeed;   // +0xC18
    uint32_t uiUnknownC1C;
    TESForm* pLastKnownGoodLocation;   // +0xC20
    NiPointer<BSLight> sp1stPersonLight;   // +0xC28
    NiPointer<BSLight> sp3rdPersonLight;   // +0xC30
    NiPointer<BSLight> spPipboyLight;   // +0xC38
    NiPointer<NiLight> spNiPipboyLight;   // +0xC40
    float fDropAngleMod;   // +0xC48
    float fLastDropAngleMod;   // +0xC4C
    BSTValueEventSource<PlayerAutoAimActorEvent> hAutoAimActor;   // +0xC50
    BSPointerHandle<TESObjectREFR> hHomingTarget;   // +0xC68
    float fHomingTargetTimer;   // +0xC6C
    NiPointer<NiAVObject> spTargeted3D;   // +0xC70
    CombatGroup* pCombatGroup;   // +0xC78
    BSTArray<BSPointerHandle<Actor> > ActorsToDisplayOnTheHUDArray;   // +0xC80
    BSTArray<EquippedItem> LastOneHandItemArray;   // +0xC98
    unsigned int iTeammateCount;   // +0xCB0
    float fCombatTimer;   // +0xCB4
    float fYieldTimer;   // +0xCB8
    float fChaseTimer;   // +0xCBC
    float fDrawSheatheSafetyTimer;   // +0xCC0
    unsigned int uiActiveCombatantCount;   // +0xCC4
    BGSLocation* pCurrentLocation;   // +0xCC8
    AITimeStamp fCachedVelocityTimeStamp;   // +0xCD0
    float fTelekinesisDistance;   // +0xCD4
    float fCommandTimer;   // +0xCD8
    float fDialogueCameraChangeRate;   // +0xCDC
    float fFireWeaponEventTimer;   // +0xCE0
    DEFAULT_OBJECT aeAnimationObjectAction;   // +0xCE4
    GrabbingType eGrabType;   // +0xCE8
    BSPointerHandle<Actor> hAssumedIdentity;   // +0xCEC
    bool bIsAMurderer;   // +0xCF0 (name reasoned: SetIsAMurderer sets it)
    uint8_t ucUnknownCF1;
    uint16_t usUnknownCF2;
    uint32_t uiUnknownCF4;
    uint64_t uiUnknownCF8;
    uint64_t uiUnknownD00;
    uint64_t uiUnknownD08;
    uint64_t uiUnknownD10;
    uint64_t uiUnknownD18;
    uint64_t uiUnknownD20;
    uint64_t uiUnknownD28;
    uint64_t uiUnknownD30;
    uint64_t uiUnknownD38;
    uint64_t uiUnknownD40;
    float fVATSCriticalCharge;   // +0xD48 (name reasoned: SetVATSCriticalCharge stores it)
    unsigned int uiVATSCriticalCount;   // +0xD4C (name reasoned: SetVATSCriticalCount stores it)
    uint64_t uiUnknownD50;
    uint64_t uiUnknownD58;
    uint64_t uiUnknownD60;
    uint64_t uiUnknownD68;
    uint64_t uiUnknownD70;
    uint64_t uiUnknownD78;
    uint64_t uiUnknownD80;
    uint64_t uiUnknownD88;
    BSPointerHandle<TESObjectREFR> hLastUsedPowerArmor;   // +0xD90 (name reasoned: SetLastUsedPowerArmor and RemoveLastUsedPowerArmor store it)
    uint32_t uiUnknownD94;
    uint64_t uiUnknownD98;
    uint64_t uiUnknownDA0;
    uint64_t uiUnknownDA8;
    uint64_t uiUnknownDB0;
    uint64_t uiUnknownDB8;
    uint64_t uiUnknownDC0;
    uint64_t uiUnknownDC8;
    uint64_t uiUnknownDD0;
    uint64_t uiUnknownDD8;
    uint64_t uiUnknownDE0;
    uint64_t uiUnknownDE8;
    uint64_t uiUnknownDF0;
    uint64_t uiUnknownDF8;
    uint8_t ucUnknownE00;   // +0xE00 flag bits (meaning unknown)
};
extern PlayerCharacter* pPlayer_2;   // the player

// src: PC_PDB_2019 0x14058e930
void BGSScene::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESForm::LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&iCurrentActivePhase, 4, 4);

    unsigned int uisize = 0;
    apLoadGameBuffer->LoadDataEndian(&uisize, 4, 4);
    bool flags = uisize != ActionsA.size;
    for (unsigned int i = 0; i < uisize; ++i) {
        unsigned int uiloadtype = 0;
        apLoadGameBuffer->LoadDataEndian(&uiloadtype, 4, 4);
        SCENE_ACTION_TYPE eType = (SCENE_ACTION_TYPE)uiloadtype;
        if (!flags && i < ActionsA.size)
            flags = eType != ActionsA[i]->UnknownVirtual40();
        if (flags) {
            BGSSceneAction* pAction = BGSSceneAction::CreateAction(eType);
            pAction->LoadGame(this, apLoadGameBuffer);
            delete pAction;
        } else {
            ActionsA[i]->LoadGame(this, apLoadGameBuffer);
        }
    }
    if (flags)
        iCurrentActivePhase = (unsigned int)-1;

    apLoadGameBuffer->LoadDataEndian(&uisize, 4, 4);
    for (unsigned int i = 0; i < uisize; ++i) {
        if (i < PhasesA.size) {
            PhasesA[i]->LoadGame(apLoadGameBuffer);
        } else {
            BGSScenePhase phase;
            phase.LoadGame(apLoadGameBuffer);
            iCurrentActivePhase = (unsigned int)-1;
        }
    }

    unsigned int uiSceneFlags = 0;
    apLoadGameBuffer->LoadDataEndian(&uiSceneFlags, 4, 4);
    m_uFlags.flags = uiSceneFlags;
    apLoadGameBuffer->LoadDataEndian(&iSpeakerID, 4, 4);

    unsigned int uiTargetID = 0;
    apLoadGameBuffer->LoadFormID(uiTargetID);
    TESObjectREFR* pTarget = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(uiTargetID));
    hTargetRef = pTarget->GetHandle();
    apLoadGameBuffer->LoadDataEndian(&bShouldNotRotateToTrack, 1, 1);

    // Scene flag bit 6 comes from the template scene when there is one.
    bool bSceneFlag6;
    if (pTemplateScene)
        bSceneFlag6 = static_cast<bool>((pTemplateScene->uiFlags >> 6) & 1);
    else
        bSceneFlag6 = static_cast<bool>((uiFlags >> 6) & 1);
    if (bSceneFlag6) {
        bool bFlag6;   // the game reads the flag again before it clears bit 9
        if (pTemplateScene)
            bFlag6 = static_cast<bool>((pTemplateScene->uiFlags >> 6) & 1);
        else
            bFlag6 = static_cast<bool>((uiFlags >> 6) & 1);
        m_uFlags.flags &= ~0x200u;
        if (!bFlag6) {
            NiPointer<TESObjectREFR> spspeaker;
            RefManager::GetSmartPointer(BSPointerHandle<TESObjectREFR>(BSTSingletonSDMBase_pinstanceS_MenuTopicManager->hSpeaker), spspeaker);
            if (spspeaker && spspeaker->UnknownVirtual2E0() == this)
                BSTSingletonSDMBase_pinstanceS_MenuTopicManager->uiUnknown4D = true;
            pPlayer_2->ucUnknownE00 &= ~0x40;
        }
    }
}
}   // namespace ns_BGSScene_LoadGame

// @f4 0x14058ed90  shared/tesforms/character/BGSScene.cpp:2860
namespace ns_BGSScene_SetPlayerWalkAway {
class BGSScene;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // An empty handle; with a constructor of its own the handle is returned through memory, as the game does.
    BSPointerHandle() {}

    Handle m_handle;
};


// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    TESFileArray* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
// src: reasoned names (the virtual function this function calls, by slot)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03(); virtual void Virtual04();
    virtual void Virtual05(); virtual void Virtual06(); virtual void Virtual07(); virtual void Virtual08();
    virtual void Virtual09(); virtual void Virtual0a(); virtual void Virtual0b(); virtual void Virtual0c();
    virtual void Virtual0d(); virtual void Virtual0e(); virtual void Virtual0f(); virtual void Virtual10();
    virtual void Virtual11(); virtual void Virtual12(); virtual void Virtual13(); virtual void Virtual14();
    virtual void Virtual15(); virtual void Virtual16(); virtual void Virtual17(); virtual void Virtual18();
    virtual void Virtual19(); virtual void Virtual1a(); virtual void Virtual1b(); virtual void Virtual1c();
    virtual void Virtual1d(); virtual void Virtual1e(); virtual void Virtual1f(); virtual void Virtual20();
    virtual void Virtual21(); virtual void Virtual22(); virtual void Virtual23(); virtual void Virtual24();
    virtual void Virtual25(); virtual void Virtual26(); virtual void Virtual27(); virtual void Virtual28();
    virtual void Virtual29(); virtual void Virtual2a(); virtual void Virtual2b(); virtual void Virtual2c();
    virtual void Virtual2d(); virtual void Virtual2e(); virtual void Virtual2f(); virtual void Virtual30();
    virtual void Virtual31(); virtual void Virtual32(); virtual void Virtual33(); virtual void Virtual34();
    virtual void Virtual35(); virtual void Virtual36(); virtual void Virtual37(); virtual void Virtual38();
    virtual void Virtual39(); virtual void Virtual3a(); virtual void Virtual3b(); virtual void Virtual3c();
    virtual void Virtual3d(); virtual void Virtual3e(); virtual void Virtual3f(); virtual void Virtual40();
    virtual void Virtual41(); virtual void Virtual42(); virtual void Virtual43(); virtual void Virtual44();
    virtual void Virtual45(); virtual void Virtual46(); virtual void Virtual47(); virtual void Virtual48();
    virtual void Virtual49(); virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c();
    virtual void Virtual4d(); virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50();
    virtual void Virtual51(); virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54();
    virtual void Virtual55(); virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58();
    virtual void Virtual59(); virtual void Virtual5a(); virtual void Virtual5b();
    virtual BGSScene* GetCurrentScene() const;          // 5c
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (TESQuest)
class TESQuest;

// src: PC_PDB_2019 (MenuTopicManager)
// src: reasoned layout (the speaker handle at 14, the walk-away flag at 4d)
class MenuTopicManager
{
public:
    uint64_t unk00;                                 // 00
    uint64_t unk08;                                 // 08
    uint32_t unk10;                                 // 10
    // src: reasoned name (the reference the player is in dialogue with)
    BSPointerHandle<TESObjectREFR> GetSpeaker() const { return hSpeaker; }

    BSPointerHandle<TESObjectREFR> hSpeaker;        // 14
    uint64_t unk18;                                 // 18
    uint64_t pInputLayer_pPtr;                                 // 20
    uint64_t unk28;                                 // 28
    uint64_t unk30;                                 // 30
    uint64_t unk38;                                 // 38
    uint64_t unk40;                                 // 40
    uint32_t uiNumRefsInScene;                                 // 48
    uint8_t bMenuOpen;                                  // 4c
    bool bPlayerWalkedAway;                         // 4d
};

// src: PC_PDB_2019 (PlayerCharacter)
// src: reasoned layout (a byte of state flags at e00; bit 6 is cleared once the player may walk away from a scene)
class PlayerCharacter
{
public:
    uint8_t& GetStateFlagsE00()
    {
        return *(reinterpret_cast<uint8_t*>(this) + 0xe00);
    }
};

extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;             // MenuTopicManager::pinstanceS
extern PlayerCharacter* pPlayer_2;

// src: PC_PDB_2019 (BGSScene: its TESForm base is at 0)
class BGSScene : public TESForm
{
public:
    void SetPlayerWalkAway(bool abFlag);

    // src: reasoned name (scene flag 40: the scene does not let the player walk away; a scene made from a
    // template takes the flag from the template)
    // Q14: the flag is read through a per-scene getter in each arm; picking the flags word with ?: and testing
    // the bit once compiles the test as a single bit test instead of a mask followed by a test.
    bool GetFlag40() const
    {
        return pTemplateScene ? pTemplateScene->GetOwnFlag40() : GetOwnFlag40();
    }

    // src: reasoned name (scene flag 40 of this scene itself)
    bool GetOwnFlag40() const
    {
        return (uiFlags >> 6) & 1;
    }

    uint64_t unk20;             // 20
    uint32_t m_uFlags;          // 28
    uint64_t PhasesA_pBuffer;             // 30
    uint64_t unk38;             // 38
    uint64_t unk40;             // 40
    uint64_t ActorsA_pBuffer;             // 48
    uint64_t unk50;             // 50
    uint64_t unk58;             // 58
    uint64_t ActorFlagsA_pBuffer;             // 60
    uint64_t unk68;             // 68
    uint64_t unk70;             // 70
    uint64_t ActorProgressionFlagsA_pBuffer;             // 78
    uint64_t unk80;             // 80
    uint64_t unk88;             // 88
    uint64_t ActionsA_pBuffer;             // 90
    uint64_t unk98;             // 98
    uint64_t unka0;             // a0
    TESQuest* pParentQuest;     // a8
    BGSScene* pTemplateScene;   // b0
    uint32_t uiFlags;           // b8
};

// src: PC_PDB_2019 0x14058ed90
void BGSScene::SetPlayerWalkAway(bool abFlag)
{
    if (!GetFlag40()) {
        // Set or clear the walk-away flag of the scene.
        if (abFlag)
            m_uFlags |= 0x200;
        else
            m_uFlags &= ~0x200u;
        // Look up the reference the player is talking to; if it is acting in this scene, note that the player
        // walked away from it.
        // Q14: the topic manager is read into a local for the lookup; read inside the call expression the handle
        // is loaded before the pointer slot is cleared.
        MenuTopicManager* pManager = BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
        BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(pManager->GetSpeaker()));
        if (spref && spref->GetCurrentScene() == this)
            BSTSingletonSDMBase_pinstanceS_MenuTopicManager->bPlayerWalkedAway = true;
        pPlayer_2->GetStateFlagsE00() &= ~0x40;
    } else {
        // A scene the player may not walk away from never keeps the walk-away flag.
        m_uFlags &= ~0x200u;
    }
}
}   // namespace ns_BGSScene_SetPlayerWalkAway

// @f4 0x14058fb70  shared/tesforms/character/BGSScene.cpp:1470
namespace ns_BGSScene_StopAllActions {
class Actor;
class BGSLoadFormBuffer;
class BGSScene;
class TESFile;
class TESFileArray;



class TESForm {
public:
    virtual ~TESForm();

protected:
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    Actor* AsActor();
};

class Actor : public TESObjectREFR {};

inline Actor* TESObjectREFR::AsActor()
{
    const uint8_t kActorReference = 0x41;
    return formType == kActorReference ? static_cast<Actor*>(this) : nullptr;
}

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    const uint32_t* GetHandle() const { return &value; }

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

struct SmartPtr {
    SmartPtr() : object(nullptr) {}
    TESObjectREFR* object;
};

bool ResolveHandle(const uint32_t* handle, SmartPtr& reference);

template <class T>
class NiPointer {
public:
    explicit NiPointer(const BSPointerHandle<T>& handle)
    {
        SmartPtr reference;
        ResolveHandle(handle.GetHandle(), reference);
        ptr = reference.object;
    }
    ~NiPointer()
    {
        if (ptr)
            ptr->DecRefCount();
    }
    T* get() const { return ptr; }

private:
    NiPointer(const NiPointer&);
    NiPointer& operator=(const NiPointer&);
    T* ptr;
};

class TESQuest {
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(uint32_t aliasID) const;
};

namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* entry = nullptr) : entry(entry) {}
    BSTArrayConstIterator(const BSTArrayConstIterator& other) : entry(other.entry) {}
    bool operator==(const BSTArrayConstIterator& other) const { return entry == other.entry; }
    bool operator!=(const BSTArrayConstIterator& other) const { return !(*this == other); }

protected:
    const T* entry;
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T> {
public:
    explicit BSTArrayIterator(T* entry = nullptr) : BSTArrayConstIterator<T>(entry) {}
    const T& operator*() const { return *this->entry; }
    BSTArrayIterator& operator++()
    {
        ++this->entry;
        return *this;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin()
    {
        if (!size)
            return iterator();
        return iterator(static_cast<T*>(this->data));
    }

    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(!size ? nullptr : static_cast<const T*>(this->data) + size);
    }

    template <class Visitor>
    BSContainer::ForEachResult ForEach(Visitor& visit)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        auto&& cursor = begin();
        const BSTArrayConstIterator<T> finish = end();
        if (cursor == finish)
            return result;
        do {
            result = visit(*cursor);
            if (result != BSContainer::kContinue)
                break;
        } while (++cursor != finish);
        return result;
    }
};

class BGSSceneAction {
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* file);
    virtual void ActionSlot02();
    virtual void ActionSlot03();
    virtual void ActionSlot04();
    virtual void Copy(BGSSceneAction* action);
    virtual bool AllowsMissingActor() const;
    virtual void ActionSlot07();
    virtual void ActionSlot08();
    virtual void ActionSlot09();
    virtual void ActionSlot10();
    virtual void LoadGame(BGSScene* scene, BGSLoadFormBuffer* loadBuffer);
    virtual void SaveGame(BGSSaveFormBuffer* saveBuffer);
    virtual void ActionSlot13();
    virtual void ActionSlot14();
    virtual void ResetActionData(BGSScene* scene);
    virtual void ActionSlot16();
    virtual void ActionSlot17();
    virtual void ActionSlot18();
    virtual void EndAction(BGSScene* scene);

    bool IsRunning() const { return (flags & kRunning) != 0; }
    uint32_t GetActorID() const { return actorID; }
    void SetComplete() { flags |= kComplete; }

private:
    enum ActionFlag { kRunning = 1, kComplete = 2 };

    uint32_t actorID;
    uint8_t actionData[0x14 - 0xc];
    uint8_t flags;
};

class BGSScene {
protected:
    void StopAllActions();

private:
    struct StopAllActionsFunctor {
        BSContainer::ForEachResult operator()(BGSSceneAction* action);
        BGSScene* scene;
    };

    uint8_t formAndKeywordData[0x28];
    uint32_t m_uFlags;
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<uint32_t> ActorsA;
    BSTArray<uint32_t> ActorFlagsA;
    BSTArray<uint32_t> ActorProgressionFlagsA;
    BSTArray<BGSSceneAction*> ActionsA;
    TESQuest* pParentQuest;
};

inline BSContainer::ForEachResult BGSScene::StopAllActionsFunctor::operator()(BGSSceneAction* action)
{
    if (action->IsRunning()) {
        const NiPointer<TESObjectREFR> reference(scene->pParentQuest->GetAliasedRef(action->GetActorID()));
        Actor* actor = nullptr;
        if (TESObjectREFR* actorRef = reference.get())
            actor = actorRef->AsActor();
        if (!actor && !action->AllowsMissingActor())
            action->SetComplete();
        action->EndAction(scene);
    }
    action->ResetActionData(scene);
    return BSContainer::kContinue;
}

// src: PC_PDB_2019 0x14058fb70
void BGSScene::StopAllActions()
{
    StopAllActionsFunctor stopAction = { this };
    ActionsA.ForEach(stopAction);
}
}   // namespace ns_BGSScene_StopAllActions

// @f4 0x14058fde0  shared/tesforms/character/BGSScene.cpp:1870
namespace ns_BGSScene_SetCurrentActionCompleteFunctor_operator_call {
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};


// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const ObjectRefHandle& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// Looks up the reference a handle stands for.
static inline NiPointer<TESObjectREFR> GetHandleReference(const ObjectRefHandle& arHandle)
{
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(arHandle, spRef);
    return spRef;
}

// src: PC_PDB_2019 (TESQuest::GetAliasedRef)
class TESQuest
{
public:
    ObjectRefHandle GetAliasedRef(unsigned int auiAliasID) const throw();
};

class BGSScene;


BSExtraData* GetSayToTopicInfoExtraData(const ExtraDataList* apList) throw();



// src: PC_PDB_2019 (BGSSceneAction: alias 0x08, flags 0x14; type in slot 8)
class BGSSceneAction
{
public:
    enum SCENE_ACTION_TYPE
    {
        SCENE_ACTION_DIALOGUE = 0,
        SCENE_ACTION_PLAYER_DIALOGUE = 3,
        SCENE_ACTION_NPC_RESPONSE_DIALOGUE = 5,
    };

    virtual ~BGSSceneAction();
    virtual void Load();
    virtual void InitItem();
    virtual void OnDelete();
    virtual void ClearData();
    virtual void Copy();
    virtual bool QIsLooping() const throw();
    virtual void QFaceHeadTrackTarget();
    virtual SCENE_ACTION_TYPE GetActionType() const throw();
    virtual void QActionCanEnd();
    virtual void IsPackageActive();
    virtual void LoadGame();
    virtual void SaveGame();
    virtual void Revert();
    virtual void InitLoadGame();
    virtual void ResetActionData(BGSScene* apScene) throw();
    virtual void SetInput();
    virtual void GetActionPercentDone();
    virtual void StartAction();
    virtual void EndAction(BGSScene* apScene) throw();

    unsigned int uiActorID;      // 0x08
    unsigned short usStartPhase; // 0x0c
    unsigned short usEndPhase;   // 0x0e
    unsigned int uiFlags;        // 0x10
    bool bActive : 1;            // 0x14
    bool bActionComplete : 1;
};

// src: PC_PDB_2019 (BGSSceneActionDialogue: the topic at 0x20)
class BGSSceneActionDialogue : public BGSSceneAction
{
public:
    char cPad018[0x20 - 0x18];
    TESTopic* pTopic;   // 0x20
};

// src: PC_PDB_2019 (BGSSceneActionPlayerDialogue: the NPC topic at 0x88)
class BGSSceneActionPlayerDialogue : public BGSSceneAction
{
public:
    char cPad018[0x88 - 0x18];
    TESTopic* pNPCTopic;   // 0x88
};

// src: PC_PDB_2019 (BGSSceneActionNPCResponseDialogue: the NPC topic at 0x88)
class BGSSceneActionNPCResponseDialogue : public BGSSceneAction
{
public:
    char cPad018[0x88 - 0x18];
    TESTopic* pNPCTopic;   // 0x88
};

// src: PC_PDB_2019 (BGSScene: the parent quest at 0xa8)
class BGSScene
{
public:
    char cPad000[0xa8];
    TESQuest* pParentQuest;   // 0xa8

    struct SetCurrentActionCompleteFunctor
    {
        BSContainer::ForEachResult operator()(BGSSceneAction* apAction);

        BGSScene* pScene;              // 0x00
        TESObjectREFR* pActorRef;      // 0x08
        BGSSceneAction::SCENE_ACTION_TYPE eType;   // 0x10
    };
};

// Ends the active action of the given type that belongs to the given actor once the actor has said
// the action's line (or skipped the rest of a greeting); stops the walk at that action.
// src: PC_PDB_2019 0x14058fde0
BSContainer::ForEachResult BGSScene::SetCurrentActionCompleteFunctor::operator()(BGSSceneAction* apAction)
{
    bool bContinue = true;
    if (apAction)
    {
        TESQuest* pQuest = pScene->pParentQuest;
        NiPointer<TESObjectREFR> spRef = GetHandleReference(pQuest->GetAliasedRef(apAction->uiActorID));
        if (spRef)
        {
            if (spRef == pActorRef && apAction->bActive && apAction->GetActionType() == eType)
            {
                if (!apAction->QIsLooping())
                {
                    Actor* pActor = spRef->cFormType == 65 ? static_cast<Actor*>(spRef.m_pObject) : 0;
                    TESTopic* pSpeakingTopic = 0;
                    TESTopic* pActionTopic = 0;
                    if (!pActor)
                    {
                        ExtraSayToTopicInfo* pSayTo = reinterpret_cast<ExtraSayToTopicInfo*>(GetSayToTopicInfoExtraData(spRef->spExtraList.pPtr));
                        if (pSayTo)
                            pSpeakingTopic = pSayTo->pTopic;
                    }
                    else if (pActor->pCurrentProcess)
                    {
                        pSpeakingTopic = pActor->pCurrentProcess->GetSpeakingTopic();
                    }

                    if (apAction->GetActionType() == BGSSceneAction::SCENE_ACTION_DIALOGUE)
                        pActionTopic = static_cast<BGSSceneActionDialogue*>(apAction)->pTopic;
                    else if (apAction->GetActionType() == BGSSceneAction::SCENE_ACTION_PLAYER_DIALOGUE)
                        pActionTopic = static_cast<BGSSceneActionPlayerDialogue*>(apAction)->pNPCTopic;
                    else if (apAction->GetActionType() == BGSSceneAction::SCENE_ACTION_NPC_RESPONSE_DIALOGUE)
                        pActionTopic = static_cast<BGSSceneActionNPCResponseDialogue*>(apAction)->pNPCTopic;
                    else
                        apAction->EndAction(pScene);

                    if (pSpeakingTopic && (pSpeakingTopic == pActionTopic
                        || (apAction->GetActionType() == BGSSceneAction::SCENE_ACTION_DIALOGUE && pActor
                            && pActor->pCurrentProcess && pActor->pCurrentProcess->GetSkippingRestofGreeting())))
                        apAction->EndAction(pScene);
                }
                bContinue = false;
            }
        }
    }
    return bContinue ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace ns_BGSScene_SetCurrentActionCompleteFunctor_operator_call

// @f4 0x140590080  shared/tesforms/character/BGSScene.cpp:1546
namespace ns_BGSScene_AddorRemoveSceneOnActorsFunctor_operator_call {
class Actor;
class TESObjectREFR;
class BGSScene;
class TESQuest;
class BGSBaseAlias;
class TESIdleForm;

namespace BSContainer { enum ForEachResult { Stop, Continue }; }
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long refCount;
    void DecRef() {
        unsigned count = _InterlockedDecrement(&refCount);
        if (!(count & 0x3ff)) DeleteThis();
    }
};
class TESForm {
public:
    struct Methods {
        void* beforeScene[0x5c];
        BGSScene* (*GetCurrentScene)(TESObjectREFR*);
        void (*SetCurrentScene)(TESObjectREFR*, BGSScene*);
        void* dialogue[3];
        void (*StopCurrentDialogue)(TESObjectREFR*, bool);
        void* actorMethods[0xfe - 0x62];
        bool (*IsInCombat)(Actor*);
    };
    virtual ~TESForm();
    const Methods* Dispatch() const { return *reinterpret_cast<const Methods* const*>(this); }
    char formData[0x12];
    unsigned char formType;
    char formTail[5];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceState[0xd0];
    ExtraDataList* spExtraList;
};
struct BSNonReentrantSpinLock {
    volatile long lock;
    bool TryLock() {
        bool acquired = _InterlockedCompareExchange(&lock, 1, 0) == 0;
        if (acquired) _mm_mfence();
        return acquired;
    }
    void Unlock() { _mm_mfence(); _InterlockedExchange(&lock, 0); }
};
class Actor : public TESObjectREFR {
public:
    char actorState[0x1f8];
    AIProcess* pCurrentProcess;
    char processState[0x128];
    BSNonReentrantSpinLock AddingToOrRemovingFromScene;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRef();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->DecRef();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
struct AliasReference : NiPointer<TESObjectREFR> {
    explicit AliasReference(const RefHandle& handle) {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, *this);
    }
};
class TESQuest { public: RefHandle GetAliasedRef(unsigned) const; };
class BGSBaseAlias { public: char aliasData[0x1c]; unsigned uiFlags;
    bool hasFlag(unsigned bit) const { return ((unsigned char)(uiFlags >> bit) & 1) != 0; }
};
struct DialogueCameraState { char state[0x4c]; bool active; };
extern DialogueCameraState* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;
extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern TESObjectREFR* pPlayer_2;
extern bool BGSScene_QPlayerDialogueScene(const BGSScene*);

extern bool PlayerCamera_QCameraEquals(PlayerCamera const *self, unsigned int auiState);
extern unsigned int BGSScene_GetReferencesSceneID(BGSScene const *self, class TESObjectREFR const * apRef);
extern class BGSBaseAlias * TESQuest_GetAlias_uint(TESQuest const *self, unsigned int aiAliasID);
extern bool BGSScene_GetSceneActorFlagValue(BGSScene const *self, unsigned int aiAliasID, int aeFlag);
extern void BGSScene_EvaluateOutsideActorAction(BGSScene *self, class TESObjectREFR const * apRef, int aeAction, bool abActionDone);
extern int Actor_GetCurrentProcessType(Actor const *self);
extern bool ExtraDataList_HasExtra(ExtraDataList const *self, unsigned char acType);
extern void AIProcess_SetReturnFaceTimer(AIProcess *self, float afDelay);
extern void Actor_StopMoving(Actor *self, float afDecelerationMult);
extern void AIProcess_SetPickNewIdle(AIProcess *self, bool abNew);
extern bool AIProcess_SetupSpecialIdle(AIProcess *self, class Actor & arActor, int aeDefaultAction, class TESIdleForm * apIdle, bool abTestConditions, class TESObjectREFR * apTargetOverride);
extern void AIProcess_SetSoundOutPutModel(AIProcess *self, class BGSSoundOutput * apModel);
class BGSScene {
public:
    char formData[0x28];
    unsigned m_uFlags;
    char sceneData[0x7c];
    TESQuest* pParentQuest;
    BGSScene* pTemplateScene;
    unsigned uiFlags;
    TESQuest* GetParentQuest() const { return pParentQuest; }
    bool flag(unsigned bit) const { return ((m_uFlags >> bit) & 1) != 0; }
    __forceinline bool dialogueScene() const {
        if (pTemplateScene) return BGSScene_QPlayerDialogueScene(pTemplateScene);
        return ((uiFlags >> 5) & 1) != 0;
    }
    __forceinline bool ignoresAction(TESObjectREFR* ref) const {
        unsigned id = BGSScene_GetReferencesSceneID(this, ref);
        BGSBaseAlias* alias = TESQuest_GetAlias_uint(pParentQuest, id);
        bool protectedAlias = alias ? alias->hasFlag(24) : false;
        if (protectedAlias) return true;
        return BGSScene_GetSceneActorFlagValue(this, id, SAF_OPTIONAL);
    }
    struct AddorRemoveSceneOnActorsFunctor {
        BGSScene* pScene;
        bool bAdd;
        BSContainer::ForEachResult operator()(unsigned auiAliasID);
    };
};
// src: PC_PDB_2019 0x140590080
BSContainer::ForEachResult BGSScene::AddorRemoveSceneOnActorsFunctor::operator()(unsigned auiAliasID) {
    if (auiAliasID != ~0u) {
        const unsigned& aliasID = auiAliasID;
        AliasReference spref(pScene->GetParentQuest()->GetAliasedRef(aliasID));
        if (spref.ptr) {
            Actor* actor = spref.ptr->formType == 0x41 ? static_cast<Actor*>(spref.ptr) : 0;
            if (!actor || actor->AddingToOrRemovingFromScene.TryLock()) {
                if (bAdd) {
                    BGSScene* playerScene = pPlayer_2->Dispatch()->GetCurrentScene(pPlayer_2);
                    if (playerScene && playerScene->dialogueScene() &&
                        (BSTSingletonSDMBase_pinstanceS_MenuTopicManager->active || PlayerCamera_QCameraEquals(BSTSingletonSDMBase_pinstanceS_PlayerCamera, 12)) && !pScene->ignoresAction(spref.ptr))
                        BGSScene_EvaluateOutsideActorAction(pScene, spref.ptr, ACTOR_ACTION_PLAYER_DIALOGUE, false);
                    if (actor && Actor_GetCurrentProcessType(actor) == 0 && actor->Dispatch()->IsInCombat(actor) && !pScene->ignoresAction(spref.ptr))
                        BGSScene_EvaluateOutsideActorAction(pScene, spref.ptr, ACTOR_ACTION_COMBAT, false);
                    if (pScene->flag(0) && !pScene->flag(2)) {
                        if (ExtraDataList_HasExtra(spref.ptr->spExtraList, 100))
                            pScene->uiFlags |= 0x100;
                        BGSScene* previous = spref.ptr->Dispatch()->GetCurrentScene(spref.ptr);
                        bool ignore = false;
                        if (previous && previous->ignoresAction(spref.ptr)) ignore = true;
                        if (!previous || previous->flag(2) || !previous->flag(0) || previous->flag(4) ||
                            (ignore && !pScene->ignoresAction(spref.ptr))) {
                            spref.ptr->Dispatch()->SetCurrentScene(spref.ptr, pScene);
                            if (actor && actor->pCurrentProcess)
                                AIProcess_SetReturnFaceTimer(actor->pCurrentProcess, 0.0f);
                        }
                        if (actor && pScene->dialogueScene())
                            Actor_StopMoving(actor, 1.0f);
                    }
                } else if (spref.ptr->Dispatch()->GetCurrentScene(spref.ptr) == pScene) {
                    if (pScene->dialogueScene() && actor && actor->pCurrentProcess) {
                        AIProcess_SetReturnFaceTimer(actor->pCurrentProcess, 20.0f);
                        AIProcess_SetPickNewIdle(actor->pCurrentProcess, true);
                        AIProcess_SetupSpecialIdle(actor->pCurrentProcess, *actor, 90, 0, true, 0);
                        AIProcess_SetSoundOutPutModel(actor->pCurrentProcess, 0);
                    }
                    if (!actor) spref.ptr->Dispatch()->StopCurrentDialogue(spref.ptr, false);
                    spref.ptr->Dispatch()->SetCurrentScene(spref.ptr, 0);
                }
                if (actor) actor->AddingToOrRemovingFromScene.Unlock();
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSScene_AddorRemoveSceneOnActorsFunctor_operator_call

// @f4 0x140590810  shared/tesforms/character/BGSScene.cpp:1775
namespace ns_BGSScene_StopAllActionsFunctor_operator_call {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

class TESQuest;
class BGSScene;

template <class T>
class NiPointer;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Q14: interprocedural non-escape of arSmartPtr (inlined/LTCG in the original build)
    __declspec(noalias) static bool GetSmartPointer(
        const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
        NiPointer<T>& arSmartPtr);
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle) : m_pObject(0) {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arHandle, *this);
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class TESQuest {
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAliasedRef(unsigned int auiAliasID) const;
};

class BGSSceneAction {
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* apFile);
    virtual void InitItem(BGSScene* apScene);
    virtual void ClearData();
    virtual void VFunc04();
    virtual void Copy(BGSSceneAction* apCopy);
    virtual bool QLoops() const;
    virtual bool QFaceHeadTrackTarget(const BGSScene* apScene) const;
    virtual unsigned int GetType() const = 0;
    virtual void QActionCanEnd();
    virtual bool IsPackageActive(BGSScene* apScene, TESPackage* apPackage, Actor* apActor) const;
    virtual void LoadGame(BGSScene* apScene, BGSLoadFormBuffer* apBuffer);
    virtual void SaveGame(BGSSaveFormBuffer* apBuffer);
    virtual void Reset(void* apData);
    virtual void InitLoadGame(BGSScene* apScene, BGSLoadFormBuffer* apBuffer);
    virtual void ResetActionData(BGSScene* apScene);
    virtual void SetInput();
    virtual float GetActionPercentDone(const BGSScene* apScene) const;
    virtual void StartAction(BGSScene* apScene);
    virtual void EndAction(BGSScene* apScene);
    virtual void CleanUpActionActor(BGSScene* apScene);
    virtual void UpdateAction(BGSScene* apScene);

    unsigned int iActorID;
    unsigned short iStartPhase;
    unsigned short iEndPhase;
    unsigned int iFlags;
    bool bActive : 1;
    bool bActionComplete : 1;
    unsigned int iUniqueID : 30;
};

class BGSScene : public TESForm, public IKeywordFormBase {
public:
    class StopAllActionsFunctor {
    public:
        BSContainer::ForEachResult operator()(BGSSceneAction* apAction);
        BGSScene* pParentScene;
    };

    TESQuest* GetParentQuest() const { return pParentQuest; }

    unsigned int uiFlags;
    BSTArray<BGSScenePhase*, BSTArrayHeapAllocator> PhasesA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorsA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorFlagsA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> ActorBehaviorFlagsA;
    BSTArray<BGSSceneAction*, BSTArrayHeapAllocator> ActionsA;
    TESQuest* pParentQuest;
};

static inline Actor* CastRefToActor(TESObjectREFR* apRef)
{
    return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;
}

// src: PC_PDB_2019 0x140590810
BSContainer::ForEachResult BGSScene::StopAllActionsFunctor::operator()(BGSSceneAction* apAction)
{
    if (apAction->bActive) {
        NiPointer<TESObjectREFR> spref(pParentScene->GetParentQuest()->GetAliasedRef(apAction->iActorID));
        if ((!spref || !CastRefToActor(spref)) && !apAction->QLoops()) {
            apAction->bActionComplete = true;
        }
        apAction->EndAction(pParentScene);
    }
    if (apAction) {
        apAction->ResetActionData(pParentScene);
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BGSScene_StopAllActionsFunctor_operator_call

// @f4 0x140590990  shared/tesforms/character/BGSScene.cpp:2260
namespace ns_BGSScene_CanActorsRunSceneFunctor_operator_call {
// Checks whether the reference behind a handle may join the owner's group and
// records the answer in the request's result flag.

struct BSHandleRefObject
{
    virtual void V0();
    virtual void DeleteThis();
    long refCount;      // +0x08
};

struct GroupMember
{
    uint8_t unk00[0x1f];
    uint8_t memberFlags;         // +0x1f
};

class TESQuest;
struct BGSScene
{
    uint8_t  unk00[0x28];
    uint32_t m_uFlags;              // +0x28
    uint8_t  unk2c[0x7c];
    TESQuest*    pParentQuest;            // +0xa8
    BGSScene*   pTemplateScene;             // +0xb0
    uint32_t uiFlags;         // +0xb8
};

class TESObjectREFR
{
public:
    virtual void V0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void V5();
    virtual void V6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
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
    virtual void V50();
    virtual void V51();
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
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void V76();
    virtual void V77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual struct BGSScene* GetGroup();
    virtual void SetGroup(struct BGSScene* group);
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void V112();
    virtual void V113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void V139();
    virtual void V140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void V161();
    virtual void V162();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void V179();
    virtual void V180();
    virtual void V181();
    virtual void V182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool IsInCombatState(bool any);
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void ClearGroupState();

    uint8_t  unk08[0x12];
    uint8_t  formType;           // +0x1a
    uint8_t  unk1b[5];
    BSHandleRefObject handleRef; // +0x20
    uint8_t  unk30[0x100];
    uint32_t actorFlags;         // +0x130
    uint8_t  unk134[0x308];
    uint32_t actorFlags2;        // +0x43c
};

struct RefRelease
{
    explicit RefRelease(TESObjectREFR* r) : ref(r) {}
    ~RefRelease()
    {
        BSHandleRefObject* handleRef = &ref->handleRef;
        if ((_InterlockedDecrement(&handleRef->refCount) & 0x3ff) == 0)
            handleRef->DeleteThis();
    }
    TESObjectREFR* ref;
};

struct GroupRequest
{
    BGSScene* owner;
    bool   result;
};

void*  TESQuest_GetAliasedRef(void* members, uint32_t* handleOut, uint32_t handle);
void   BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void* handle, TESObjectREFR** refOut);
bool   BGSScene_QPlayerDialogueScene(BGSScene* group);
int    BGSScene_GetReferencesSceneID(BGSScene* group, TESObjectREFR* ref);
int    BGSScene_GetSceneProgressionType(BGSScene* group, int index, int mode);
void   BGSScene_EvaluateProgressionFlag(BGSScene* group, int index, int unused, int mode);
GroupMember* TESQuest_GetAlias_uint(void* members, int index);
bool   BGSScene_GetSceneActorFlagValue(BGSScene* group, int index, int mode);
BGSScene* PlayerCharacter_QHoloTapeScene(void* manager);
int    Actor_GetProcessLevel(TESObjectREFR* actor);
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern void* pPlayer_2;

static inline bool IsLocked(GroupMember* member)
{
    if (!member)
        return false;
    return (bool)(member->memberFlags & 1);
}

static inline bool GroupFlag6(BGSScene* group, BGSScene* parent)
{
    if (parent)
        return (bool)((parent->uiFlags >> 6) & 1);
    return (bool)((group->uiFlags >> 6) & 1);
}

static inline bool GroupFlag5(BGSScene* group)
{
    if (group->pTemplateScene)
        return BGSScene_QPlayerDialogueScene(group->pTemplateScene);
    return (bool)((group->uiFlags >> 5) & 1);
}

int BGSScene_CanActorsRunSceneFunctor_operator_call(GroupRequest* request, uint32_t auiAliasID)
{
    if (auiAliasID != 0xffffffff && request->owner) {
        uint32_t handleCopy;
        void* refHandle = TESQuest_GetAliasedRef(request->owner->pParentQuest, &handleCopy, auiAliasID);
        TESObjectREFR* spref = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(refHandle, &spref);
        TESObjectREFR* ref = spref;
        if (ref) {
            RefRelease release(ref);
            BGSScene* group = ref->GetGroup();
            if (group != request->owner) {
                TESObjectREFR* actor = ref->formType == 0x41 ? ref : 0;
                if (group) {
                    if (!(group->m_uFlags & 1)) {
                        ref->SetGroup(0);
                        group = 0;
                    } else if (GroupFlag5(request->owner)) {
                        int index = BGSScene_GetReferencesSceneID(group, ref);
                        if (index != -1)
                            BGSScene_EvaluateProgressionFlag(group, BGSScene_GetSceneProgressionType(group, index, ACTOR_ACTION_PLAYER_DIALOGUE), 0, ACTOR_ACTION_PLAYER_DIALOGUE);
                    }
                }
                if (actor && (actor->IsInCombatState(true) || (actor->actorFlags & 0x1e0000) == 0x80000)) {
                    BGSScene* owner = request->owner;
                    int index = BGSScene_GetReferencesSceneID(owner, actor);
                    if (index != -1)
                        BGSScene_EvaluateProgressionFlag(owner, BGSScene_GetSceneProgressionType(owner, index, ACTOR_ACTION_DEATH), 0, ACTOR_ACTION_DEATH);
                }
                if (!(request->owner->m_uFlags & 1)) {
                    request->result = false;
                } else if (group) {
                    int index = BGSScene_GetReferencesSceneID(group, actor);
                    GroupMember* member = TESQuest_GetAlias_uint(group->pParentQuest, index);
                    if (IsLocked(member) || BGSScene_GetSceneActorFlagValue(group, index, SAF_OPTIONAL)
                        || GroupFlag5(group) || !(bool)((group->uiFlags >> 4) & 1)) {
                        request->result = false;
                    } else {
                        if (actor) {
                            actor->ClearGroupState();
                            actor->actorFlags2 &= ~0x10;
                        }
                        group->m_uFlags |= 0x100000;
                        ref->SetGroup(0);
                    }
                }
                bool join;
                if (request->result) {
                    join = false;
                } else if (actor && actor == TESObjectREFR_pPlayerRefr) {
                    join = true;
                } else if (group && (bool)((group->m_uFlags >> 2) & 1)) {
                    join = true;
                } else {
                    join = false;
                    if (group) {
                        int index = BGSScene_GetReferencesSceneID(group, ref);
                        GroupMember* member = TESQuest_GetAlias_uint(group->pParentQuest, index);
                        if (IsLocked(member) || BGSScene_GetSceneActorFlagValue(group, index, SAF_OPTIONAL))
                            join = true;
                    }
                    if (!join) {
                        BGSScene* owner = request->owner;
                        int index = BGSScene_GetReferencesSceneID(owner, ref);
                        GroupMember* member = TESQuest_GetAlias_uint(owner->pParentQuest, index);
                        if (IsLocked(member) || BGSScene_GetSceneActorFlagValue(owner, index, SAF_OPTIONAL))
                            join = true;
                    }
                }
                if (join) {
                    if (actor && actor == TESObjectREFR_pPlayerRefr && group) {
                        BGSScene* parent = group->pTemplateScene;
                        bool flag5 = parent ? BGSScene_QPlayerDialogueScene(parent) : (bool)((group->uiFlags >> 5) & 1);
                        if (flag5 && GroupFlag6(group, parent)) {
                            group->m_uFlags |= 0x400004;
                        } else if (request->owner != PlayerCharacter_QHoloTapeScene(pPlayer_2)
                                   && group != PlayerCharacter_QHoloTapeScene(pPlayer_2)) {
                            group->m_uFlags |= 0x100000;
                        }
                        actor->SetGroup(0);
                    }
                    request->result = true;
                } else if (GroupFlag5(request->owner) && actor && Actor_GetProcessLevel(actor)) {
                    BGSScene* owner = request->owner;
                    int index = BGSScene_GetReferencesSceneID(owner, ref);
                    GroupMember* member = TESQuest_GetAlias_uint(owner->pParentQuest, index);
                    if (!IsLocked(member) && !BGSScene_GetSceneActorFlagValue(owner, index, SAF_OPTIONAL))
                        request->result = false;
                }
            }
        }
    }
    return request->result != 0;
}
}   // namespace ns_BGSScene_CanActorsRunSceneFunctor_operator_call

// @f4 0x140590f40  shared/tesforms/character/BGSScene.cpp:2394
namespace ns_BGSScene_IsDialogueWaitFunctor_operator_call {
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



class Actor;

// A placed reference.  src: PC_PDB_2019 (TESObjectREFR bases)
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    Actor* AsActor();
};

// src: PC_PDB_2019 Actor
class Actor : public TESObjectREFR {
};

// Form type 0x41 is an actor.
inline Actor* TESObjectREFR::AsActor()
{
    return formType == 0x41 ? static_cast<Actor*>(this) : nullptr;
}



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


// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};


// A NiPointer that takes its object from a handle.  src: PC_PDB_2019 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >
template <class Interface>
class BSPointerHandleSmartPointer;

template <class T, class Manager>
class BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, Manager> > : public NiPointer<T> {
public:
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(ahHandle, *this);
    }
};

// What a container's visitor tells the loop after one item.  src: PC_PDB_2019 BSContainer::ForEachResult
namespace BSContainer {
enum ForEachResult {
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};
}

// A quest.  src: PC_PDB_2019 TESQuest
class TESQuest : public TESForm {
public:
    // src: f4decomp_symbols.json (TESQuest::GetAliasedRef)
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetAliasedRef(unsigned int auiAliasID) const;
};




// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
template <class T>
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// A scene: its phases, actors and actions; the members up to its quest.  src: PC_PDB_2019 BGSScene
class BGSScene : public TESForm, public IKeywordFormBase {
public:
    // Finds the speaker and the target among the scene's aliases; fails on an alias that is not an actor.
    // src: PC_PDB_2019 BGSScene::IsDialogueWaitFunctor
    class IsDialogueWaitFunctor {
    public:
        BSContainer::ForEachResult operator()(unsigned int auiAliasID);

        BGSScene* pScene;
        Actor* pSpeaker;
        Actor* pTarget;
        bool bResult;
    };

    NiTFlags<unsigned int, BGSScene> m_uFlags;
    Unknown_Array<BGSScenePhase*> PhasesA;
    Unknown_Array<unsigned int> ActorsA;
    Unknown_Array<unsigned int> ActorFlagsA;
    Unknown_Array<unsigned int> ActorProgressionFlagsA;
    Unknown_Array<BGSSceneAction*> ActionsA;
    TESQuest* pParentQuest;
};

// Takes the actor of the alias as the speaker, else as the target; an alias that is not an actor ends the search.
// src: PC_PDB_2019 0x140590f40
BSContainer::ForEachResult BGSScene::IsDialogueWaitFunctor::operator()(unsigned int auiAliasID)
{
    if (auiAliasID != 0xffffffff && pScene) {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(pScene->pParentQuest->GetAliasedRef(auiAliasID));
        if (spref) {
            Actor* pActor = spref->AsActor();
            if (pActor) {
                if (!pSpeaker) {
                    pSpeaker = pActor;
                } else if (!pTarget) {
                    pTarget = pActor;
                }
            } else {
                bResult = false;
            }
        }
    }
    return bResult ? BSContainer::FOR_EACH_CONTINUE : BSContainer::FOR_EACH_STOP;
}
}   // namespace ns_BGSScene_IsDialogueWaitFunctor_operator_call

// @f4 0x1405915f0  shared/tesforms/character/BGSScene.cpp:1735
namespace ns_CalculateDialogueActionPlayerFOVFunctor_operator_call {
class BGSScene;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // An empty handle; with a constructor of its own the handle is returned through memory, as the game does.
    BSPointerHandle() {}

    Handle m_handle;
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (TESQuest)
class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;   // src: PC_PDB_2019 0x1405dcf60
};

namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

// src: PC_PDB_2019 (BGSSceneAction; 0x20 bytes)
// src: reasoned names (the virtual functions this function calls, by slot)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual void Load(); virtual void InitItem(); virtual void OnDelete(); virtual void ClearData();
    virtual void Copy();
    virtual bool IsPlayerAction();                  // 06
    virtual void QFaceHeadTrackTarget();
    virtual int GetActionType() const;              // 08
    virtual void QActionCanEnd(); virtual void Virtual0a();
    virtual void Virtual0b(); virtual void Virtual0c(); virtual void Virtual0d(); virtual void Virtual0e();
    virtual void ResetActionData(BGSScene* apScene);    // 0f
    virtual void SetInput(); virtual void GetActionPercentDone(); virtual void StartAction();
    virtual void EndAction(BGSScene* apScene);          // 13

    unsigned int iActorID;          // 08
    unsigned short iStartPhase;     // 0c
    unsigned short iEndPhase;       // 0e
    unsigned int iFlags;            // 10
    bool bActive : 1;               // 14
    bool bActionComplete : 1;       // 14
    unsigned int iUniqueID : 30;    // 18
};

// src: PC_PDB_2019 (BGSScene: its TESForm base is at 0)
// src: reasoned layout (the parent quest at a8)
class BGSScene : public TESForm
{
public:
    uint64_t unk20;             // 20
    uint64_t unk28;             // 28
    uint64_t PhasesA_pBuffer;             // 30
    uint64_t unk38;             // 38
    uint64_t unk40;             // 40
    uint64_t ActorsA_pBuffer;             // 48
    uint64_t unk50;             // 50
    uint64_t unk58;             // 58
    uint64_t ActorFlagsA_pBuffer;             // 60
    uint64_t unk68;             // 68
    uint64_t unk70;             // 70
    uint64_t ActorProgressionFlagsA_pBuffer;             // 78
    uint64_t unk80;             // 80
    uint64_t unk88;             // 88
    uint64_t ActionsA_pBuffer;             // 90
    uint64_t unk98;             // 98
    uint64_t unka0;             // a0
    TESQuest* pParentQuest;     // a8
};

// src: PC_PDB_2019 (BGSSceneActionDialogue)
class BGSSceneActionDialogue : public BGSSceneAction
{
public:
    float GetMaxDialogueFOV() const;    // src: PC_PDB_2019 0x1405956d0
    float GetFOVChangeRate() const;     // src: PC_PDB_2019 0x140595620
};

// src: reasoned name (the player's reference)
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;

// src: PC_PDB_2019 (CalculateDialogueActionPlayerFOVFunctor; 0x10 bytes)
class CalculateDialogueActionPlayerFOVFunctor
{
public:
    BSContainer::ForEachResult operator()(BGSSceneAction* apAction);

    BGSScene* pParentScene;     // 00
    float fFOV;                 // 08
    float fChangeRate;          // 0c
};

// src: PC_PDB_2019 0x1405915f0
BSContainer::ForEachResult CalculateDialogueActionPlayerFOVFunctor::operator()(BGSSceneAction* apAction)
{
    if (apAction && apAction->bActive) {
        // Q14: the parent quest is read into a local first; read inside the call expression the scene pointer is
        // loaded into the argument register itself rather than a scratch register.
        TESQuest* pQuest = pParentScene->pParentQuest;
        // Look up the reference that fills the action's alias.
        // Q14: the lookup goes through LookupRefByHandle into a second holder; one holder handed straight to
        // GetSmartPointer is zeroed before the alias getter runs and grows the function.
        BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(pQuest->GetAliasedRef(apAction->iActorID)));
        // A dialogue action spoken by the player sets the field of view and the rate it changes at; stop the walk.
        if (spref && apAction->GetActionType() == 0 && spref == TESObjectREFR_pPlayerRefr) {
            BGSSceneActionDialogue* pDialogue = static_cast<BGSSceneActionDialogue*>(apAction);
            fFOV = pDialogue->GetMaxDialogueFOV();
            fChangeRate = pDialogue->GetFOVChangeRate();
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_CalculateDialogueActionPlayerFOVFunctor_operator_call

// @f4 0x1405916f0  shared/tesforms/character/BGSScene.cpp:1756
namespace ns_CompleteReferenceCurrentActionFunctor_operator_call {
class BGSScene;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // An empty handle; with a constructor of its own the handle is returned through memory, as the game does.
    BSPointerHandle() {}

    Handle m_handle;
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (TESQuest)
class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;   // src: PC_PDB_2019 0x1405dcf60
};

namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

// src: PC_PDB_2019 (BGSSceneAction; 0x20 bytes)
// src: reasoned names (the virtual functions this function calls, by slot)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual void Load(); virtual void InitItem(); virtual void OnDelete(); virtual void ClearData();
    virtual void Copy();
    virtual bool IsPlayerAction();                  // 06
    virtual void QFaceHeadTrackTarget(); virtual void GetActionType(); virtual void QActionCanEnd(); virtual void Virtual0a();
    virtual void Virtual0b(); virtual void Virtual0c(); virtual void Virtual0d(); virtual void Virtual0e();
    virtual void ResetActionData(BGSScene* apScene);    // 0f
    virtual void SetInput(); virtual void GetActionPercentDone(); virtual void StartAction();
    virtual void EndAction(BGSScene* apScene);          // 13

    unsigned int iActorID;          // 08
    unsigned short iStartPhase;     // 0c
    unsigned short iEndPhase;       // 0e
    unsigned int iFlags;            // 10
    bool bActive : 1;               // 14
    bool bActionComplete : 1;       // 14
    unsigned int iUniqueID : 30;    // 18
};

// src: PC_PDB_2019 (BGSScene: its TESForm base is at 0)
// src: reasoned layout (the parent quest at a8)
class BGSScene : public TESForm
{
public:
    uint64_t unk20;             // 20
    uint64_t unk28;             // 28
    uint64_t PhasesA_pBuffer;             // 30
    uint64_t unk38;             // 38
    uint64_t unk40;             // 40
    uint64_t ActorsA_pBuffer;             // 48
    uint64_t unk50;             // 50
    uint64_t unk58;             // 58
    uint64_t ActorFlagsA_pBuffer;             // 60
    uint64_t unk68;             // 68
    uint64_t unk70;             // 70
    uint64_t ActorProgressionFlagsA_pBuffer;             // 78
    uint64_t unk80;             // 80
    uint64_t unk88;             // 88
    uint64_t ActionsA_pBuffer;             // 90
    uint64_t unk98;             // 98
    uint64_t unka0;             // a0
    TESQuest* pParentQuest;     // a8
};

// src: PC_PDB_2019 (CompleteReferenceCurrentActionFunctor; 0x10 bytes)
class CompleteReferenceCurrentActionFunctor
{
public:
    BSContainer::ForEachResult operator()(BGSSceneAction* apAction);

    BGSScene* pParentScene;     // 00
    TESObjectREFR* pRef;        // 08
};

// src: PC_PDB_2019 0x1405916f0
BSContainer::ForEachResult CompleteReferenceCurrentActionFunctor::operator()(BGSSceneAction* apAction)
{
    if (apAction && apAction->bActive) {
        // Q14: the parent quest is read into a local first; read inside the call expression the scene pointer is
        // loaded into the argument register itself rather than a scratch register.
        TESQuest* pQuest = pParentScene->pParentQuest;
        // Look up the reference that fills the action's alias.
        // Q14: the lookup goes through LookupRefByHandle into a second holder; one holder handed straight to
        // GetSmartPointer is zeroed before the alias getter runs and saves the registers differently.
        BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(pQuest->GetAliasedRef(apAction->iActorID)));
        // The action belongs to the reference this functor completes actions for: end it and stop the walk.
        if (spref && spref == pRef) {
            apAction->EndAction(pParentScene);
            return BSContainer::Stop;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_CompleteReferenceCurrentActionFunctor_operator_call

// @f4 0x140591900  shared/tesforms/character/BGSScene.cpp:1148
namespace ns_GetSceneActorsInCombat {
class BGSScene;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // An empty handle; with a constructor of its own the handle is returned through memory, as the game does.
    BSPointerHandle() {}

    Handle m_handle;
};


// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    TESFileArray* sourceFiles;          // 08  container of the files that define or change the form
    uint32_t formFlags;         // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
// src: reasoned names (placeholders for the virtual slots before FE)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05();
    virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09(); virtual void Unk0A();
    virtual void Unk0B(); virtual void Unk0C(); virtual void Unk0D(); virtual void Unk0E(); virtual void Unk0F();
    virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14();
    virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19();
    virtual void Unk1A(); virtual void Unk1B(); virtual void Unk1C(); virtual void Unk1D(); virtual void Unk1E();
    virtual void Unk1F(); virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23();
    virtual void Unk24(); virtual void Unk25(); virtual void Unk26(); virtual void Unk27(); virtual void Unk28();
    virtual void Unk29(); virtual void Unk2A(); virtual void Unk2B(); virtual void Unk2C(); virtual void Unk2D();
    virtual void Unk2E(); virtual void Unk2F(); virtual void Unk30(); virtual void Unk31(); virtual void Unk32();
    virtual void Unk33(); virtual void Unk34(); virtual void Unk35(); virtual void Unk36(); virtual void Unk37();
    virtual void Unk38(); virtual void Unk39(); virtual void Unk3A(); virtual void Unk3B(); virtual void Unk3C();
    virtual void Unk3D(); virtual void Unk3E(); virtual void Unk3F(); virtual void Unk40(); virtual void Unk41();
    virtual void Unk42(); virtual void Unk43(); virtual void Unk44(); virtual void Unk45(); virtual void Unk46();
    virtual void Unk47(); virtual void Unk48(); virtual void Unk49(); virtual void Unk4A(); virtual void Unk4B();
    virtual void Unk4C(); virtual void Unk4D(); virtual void Unk4E(); virtual void Unk4F(); virtual void Unk50();
    virtual void Unk51(); virtual void Unk52(); virtual void Unk53(); virtual void Unk54(); virtual void Unk55();
    virtual void Unk56(); virtual void Unk57(); virtual void Unk58(); virtual void Unk59(); virtual void Unk5A();
    virtual void Unk5B(); virtual void Unk5C(); virtual void Unk5D(); virtual void Unk5E(); virtual void Unk5F();
    virtual void Unk60(); virtual void Unk61(); virtual void Unk62(); virtual void Unk63(); virtual void Unk64();
    virtual void Unk65(); virtual void Unk66(); virtual void Unk67(); virtual void Unk68(); virtual void Unk69();
    virtual void Unk6A(); virtual void Unk6B(); virtual void Unk6C(); virtual void Unk6D(); virtual void Unk6E();
    virtual void Unk6F(); virtual void Unk70(); virtual void Unk71(); virtual void Unk72(); virtual void Unk73();
    virtual void Unk74(); virtual void Unk75(); virtual void Unk76(); virtual void Unk77(); virtual void Unk78();
    virtual void Unk79(); virtual void Unk7A(); virtual void Unk7B(); virtual void Unk7C(); virtual void Unk7D();
    virtual void Unk7E(); virtual void Unk7F(); virtual void Unk80(); virtual void Unk81(); virtual void Unk82();
    virtual void Unk83(); virtual void Unk84(); virtual void Unk85(); virtual void Unk86(); virtual void Unk87();
    virtual void Unk88(); virtual void Unk89(); virtual void Unk8A(); virtual void Unk8B(); virtual void Unk8C();
    virtual void Unk8D(); virtual void Unk8E(); virtual void Unk8F(); virtual void Unk90(); virtual void Unk91();
    virtual void Unk92(); virtual void Unk93(); virtual void Unk94(); virtual void Unk95(); virtual void Unk96();
    virtual void Unk97(); virtual void Unk98(); virtual void Unk99(); virtual void Unk9A(); virtual void Unk9B();
    virtual void Unk9C(); virtual void Unk9D(); virtual void Unk9E(); virtual void Unk9F(); virtual void UnkA0();
    virtual void UnkA1(); virtual void UnkA2(); virtual void UnkA3(); virtual void UnkA4(); virtual void UnkA5();
    virtual void UnkA6(); virtual void UnkA7(); virtual void UnkA8(); virtual void UnkA9(); virtual void UnkAA();
    virtual void UnkAB(); virtual void UnkAC(); virtual void UnkAD(); virtual void UnkAE(); virtual void UnkAF();
    virtual void UnkB0(); virtual void UnkB1(); virtual void UnkB2(); virtual void UnkB3(); virtual void UnkB4();
    virtual void UnkB5(); virtual void UnkB6(); virtual void UnkB7(); virtual void UnkB8(); virtual void UnkB9();
    virtual void UnkBA(); virtual void UnkBB(); virtual void UnkBC(); virtual void UnkBD(); virtual void UnkBE();
    virtual void UnkBF(); virtual void UnkC0(); virtual void UnkC1(); virtual void UnkC2(); virtual void UnkC3();
    virtual void UnkC4(); virtual void UnkC5(); virtual void UnkC6(); virtual void UnkC7(); virtual void UnkC8();
    virtual void UnkC9(); virtual void UnkCA(); virtual void UnkCB(); virtual void UnkCC(); virtual void UnkCD();
    virtual void UnkCE(); virtual void UnkCF(); virtual void UnkD0(); virtual void UnkD1(); virtual void UnkD2();
    virtual void UnkD3(); virtual void UnkD4(); virtual void UnkD5(); virtual void UnkD6(); virtual void UnkD7();
    virtual void UnkD8(); virtual void UnkD9(); virtual void UnkDA(); virtual void UnkDB(); virtual void UnkDC();
    virtual void UnkDD(); virtual void UnkDE(); virtual void UnkDF(); virtual void UnkE0(); virtual void UnkE1();
    virtual void UnkE2(); virtual void UnkE3(); virtual void UnkE4(); virtual void UnkE5(); virtual void UnkE6();
    virtual void UnkE7(); virtual void UnkE8(); virtual void UnkE9(); virtual void UnkEA(); virtual void UnkEB();
    virtual void UnkEC(); virtual void UnkED(); virtual void UnkEE(); virtual void UnkEF(); virtual void UnkF0();
    virtual void UnkF1(); virtual void UnkF2(); virtual void UnkF3(); virtual void UnkF4(); virtual void UnkF5();
    virtual void UnkF6(); virtual void UnkF7(); virtual void UnkF8(); virtual void UnkF9(); virtual void UnkFA();
    virtual void UnkFB(); virtual void UnkFC(); virtual void UnkFD();
    // src: reasoned name (virtual slot FE of TESObjectREFR and Actor; Actor's own function answers for actors)
    virtual bool IsInCombat() const;
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (TESQuest)
class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;   // src: PC_PDB_2019 0x1405dcf60
};
// src: PC_PDB_2019 (BSTArray<unsigned int,BSTArrayHeapAllocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(this->data)[auiIndex]; }
};

// src: RTTI (Actor: TESObjectREFR at 0; its own virtual function answers slot FE)
class Actor : public TESObjectREFR
{
};



// src: PC_PDB_2019 (BGSScene: TESForm at 0, IKeywordFormBase at 20; members up to the template scene)
class BGSScene : public TESForm, public IKeywordFormBase
{
public:
    // src: PC_PDB_2019 0x14058cb40
    const BSTArray<unsigned int>& GetActors() const;

    // src: reasoned name (the actor alias list, taken from the template scene when the scene has one)
    const BSTArray<unsigned int>& GetSceneActorList() const
    {
        return pTemplateScene ? pTemplateScene->GetActors() : ActorsA;
    }

    uint32_t m_uFlags;                                  // 28
    BSTArray<BGSScenePhase*> PhasesA;                   // 30
    BSTArray<unsigned int> ActorsA;                     // 48
    BSTArray<unsigned int> ActorFlagsA;                 // 60
    BSTArray<unsigned int> ActorProgressionFlagsA;      // 78
    BSTArray<BGSSceneAction*> ActionsA;                 // 90
    TESQuest* pParentQuest;                             // a8
    BGSScene* pTemplateScene;                           // b0
};

// src: PC_PDB_2019 0x140591900
bool GetSceneActorsInCombat(BGSScene* apScene)
{
    bool bInCombat = false;
    // Only an active scene (flag 1) of a quest has actors to ask.
    if (apScene && (apScene->m_uFlags & 1)) {
        TESQuest* pQuest = apScene->pParentQuest;
        if (pQuest) {
            const BSTArray<unsigned int>& actors = apScene->GetSceneActorList();
            // Walk the scene's actor aliases until one of them is in combat.
            for (uint32_t i = 0; i < actors.size && !bInCombat; ++i) {
                // Q14: the alias ID is read as *(&actors[0] + i); written as actors[i], the array data and the
                // index are loaded into each other's scratch registers.
                BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(pQuest->GetAliasedRef(*(&actors[0] + i))));
                if (spref) {
                    // Only an actor can be in combat.
                    Actor* pActor = spref->formType == 0x41 ? static_cast<Actor*>(spref.m_pObject) : 0;
                    if (pActor)
                        bInCombat = pActor->IsInCombat();
                }
            }
        }
    }
    return bInCombat;
}
}   // namespace ns_GetSceneActorsInCombat

// @f4 0x140591a40  shared/tesforms/character/BGSScene.cpp:1169
namespace ns_GetSceneActorsInObserveCombat {
class BGSScene;
class TESPackage;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // An empty handle; with a constructor of its own the handle is returned through memory, as the game does.
    BSPointerHandle() {}

    Handle m_handle;
};



// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    // src: PC_PDB_2019 0x140e2a710 (AIProcess::GetPackageThatIsRunning)
    TESPackage* GetPackageThatIsRunning();
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0, the members start at 2d0)
class Actor : public TESObjectREFR
{
public:

    // src: PC_PDB_2019 (base sub-objects: MagicTarget at 110, ActorState at 128, six event sinks from 138,
    // IPostAnimationChannelUpdateFunctor at 168 and four event sources of 0x58 bytes each from 170)
    void* magicTarget;                      // 110  MagicTarget (its virtual table pointer)
    uint64_t pPostUpdateDispelList;                        // 118
    uint64_t unk120;                        // 120
    void* actorState;                       // 128  ActorState (its virtual table pointer)
    uint64_t unk130;                        // 130
    void* movementDataChangedEventSink;     // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;          // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationUpdateSink;     // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;     // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;       // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;    // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdateFunctor;   // 168  IPostAnimationChannelUpdateFunctor
    // BSTEventSource<MovementMessageUpdateRequestImmediate>, 170 to 1c8
    uint64_t unk170;                        // 170
    uint64_t unk178;                        // 178
    uint64_t unk180;                        // 180
    uint64_t unk188;                        // 188
    uint64_t unk190;                        // 190
    uint64_t unk198;                        // 198
    uint64_t unk1a0;                        // 1a0
    uint64_t pPendingUnregistersA_pBuffer;                        // 1a8
    uint64_t unk1b0;                        // 1b0
    uint64_t unk1b8;                        // 1b8
    uint64_t unk1c0;                        // 1c0
    // BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, 1c8 to 220
    uint64_t unk1c8;                        // 1c8
    uint64_t unk1d0;                        // 1d0
    uint64_t unk1d8;                        // 1d8
    uint64_t unk1e0;                        // 1e0
    uint64_t unk1e8;                        // 1e8
    uint64_t unk1f0;                        // 1f0
    uint64_t unk1f8;                        // 1f8
    uint64_t unk200;                        // 200
    uint64_t unk208;                        // 208
    uint64_t unk210;                        // 210
    uint64_t unk218;                        // 218
    // BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, 220 to 278
    uint64_t unk220;                        // 220
    uint64_t unk228;                        // 228
    uint64_t unk230;                        // 230
    uint64_t unk238;                        // 238
    uint64_t unk240;                        // 240
    uint64_t unk248;                        // 248
    uint64_t unk250;                        // 250
    uint64_t unk258;                        // 258
    uint64_t unk260;                        // 260
    uint64_t unk268;                        // 268
    uint64_t unk270;                        // 270
    // BSTEventSource<ActorCPMEvent>, 278 to 2d0
    uint64_t unk278;                        // 278
    uint64_t pSinksA_pBuffer;                        // 280
    uint64_t unk288;                        // 288
    uint64_t unk290;                        // 290
    uint64_t pPendingRegistersA_pBuffer;                        // 298
    uint64_t unk2a0;                        // 2a0
    uint64_t unk2a8;                        // 2a8
    uint64_t unk2b0;                        // 2b0
    uint64_t unk2b8;                        // 2b8
    uint64_t unk2c0;                        // 2c0
    uint64_t unk2c8;                        // 2c8
    // src: PC_PDB_2019 (the members)
    uint32_t m_uFlags;                      // 2d0  NiTFlags<unsigned int,Actor>
    float fUpdateTargetTimer;               // 2d4
    NiPoint3 EditorLocCoord;                // 2d8
    NiPoint3 EditorLocRot;                  // 2e4
    TESForm* pEditorLocForm;                // 2f0
    BGSLocation* pEditorLocation;           // 2f8
    AIProcess* pCurrentProcess;             // 300
};

// src: PC_PDB_2019 (TESPackage: its TESForm base is at 0, PACKAGE_DATA PackData at 20)
// src: modding-community layout (the package flags at 20, the package type at 24)
class TESPackage : public TESForm
{
public:
    uint32_t uiPackFlags;           // 20
    uint8_t cPackageType;           // 24
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

// src: reasoned name (looks a reference up by handle; a pointer that is not null carries one added reference)
inline NiPointer<TESObjectREFR> LookupRefByHandle(const BSPointerHandle<TESObjectREFR>& handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (TESQuest)
class TESQuest
{
public:
    BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int auiAliasID) const;   // src: PC_PDB_2019 0x1405dcf60
};
// src: PC_PDB_2019 (BSTArray<unsigned int,BSTArrayHeapAllocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) const { return static_cast<T*>(this->data)[auiIndex]; }
};



// src: PC_PDB_2019 (BGSScene: TESForm at 0, IKeywordFormBase at 20; members up to the template scene)
class BGSScene : public TESForm, public IKeywordFormBase
{
public:
    // src: PC_PDB_2019 0x14058cb40
    const BSTArray<unsigned int>& GetActors() const;

    // src: reasoned name (the actor alias list, taken from the template scene when the scene has one)
    const BSTArray<unsigned int>& GetSceneActorList() const
    {
        return pTemplateScene ? pTemplateScene->GetActors() : ActorsA;
    }

    uint32_t m_uFlags;                                  // 28
    BSTArray<BGSScenePhase*> PhasesA;                   // 30
    BSTArray<unsigned int> ActorsA;                     // 48
    BSTArray<unsigned int> ActorFlagsA;                 // 60
    BSTArray<unsigned int> ActorProgressionFlagsA;      // 78
    BSTArray<BGSSceneAction*> ActionsA;                 // 90
    TESQuest* pParentQuest;                             // a8
    BGSScene* pTemplateScene;                           // b0
};

// src: PC_PDB_2019 0x140591a40
bool GetSceneActorsInObserveCombat(BGSScene* apScene)
{
    bool bObserving = false;
    // Only an active scene (flag 1) of a quest has actors to ask.
    if (apScene && (apScene->m_uFlags & 1)) {
        TESQuest* pQuest = apScene->pParentQuest;
        if (pQuest) {
            const BSTArray<unsigned int>& actors = apScene->GetSceneActorList();
            // Walk the scene's actor aliases until one of them runs an observe-combat package.
            for (uint32_t i = 0; i < actors.size && !bObserving; ++i) {
                // Q14: the alias ID is read as *(&actors[0] + i); written as actors[i], the array data and the
                // index are loaded into each other's scratch registers.
                BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(pQuest->GetAliasedRef(*(&actors[0] + i))));
                if (spref) {
                    // Only an actor runs packages.
                    Actor* pActor = spref->cFormType == 0x41 ? static_cast<Actor*>(spref.m_pObject) : 0;
                    if (pActor && pActor->pCurrentProcess) {
                        // Package type 0x18 is the observe-combat package.
                        TESPackage* pPackage = pActor->pCurrentProcess->GetPackageThatIsRunning();
                        if (pPackage && pPackage->cPackageType == 0x18)
                            bObserving = true;
                    }
                }
            }
        }
    }
    return bObserving;
}
}   // namespace ns_GetSceneActorsInObserveCombat

// @f4 0x142b6dde0
namespace ns_atexit_sSceneFactory {
// Destroys the global ConcreteFormFactory<BGSScene, 126>: clears the factory slot of form type 126 (0x7e), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

class BGSScene;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for BGSScene (form type 126).
extern ConcreteFormFactory<BGSScene, 126> sSceneFactory;

// Destroys the global factory at shutdown.
void atexit_sSceneFactory()
{
    sSceneFactory.ConcreteFormFactory<BGSScene, 126>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sSceneFactory
