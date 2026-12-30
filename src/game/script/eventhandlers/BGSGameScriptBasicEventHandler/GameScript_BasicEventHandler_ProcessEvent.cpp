#include "f4_common.h"
#include "MemoryManager.h"
#include <functional>
#include "BSFixedString.h"
#include "BSHandleRefObject.h"
#include "BSTSingletonSDM.h"
#include "NiPointer.h"

class ScrapHeap
{
public:
    void* Allocate(uint64_t auiSize, uint64_t auiAlignment);
};


template <class T>
class BSTThreadScrapSTLAllocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
    ~BSTThreadScrapSTLAllocator() {}

    pointer allocate(size_type n) { return (pointer)MemoryManager::Instance().GetThreadScrapHeap()->Allocate(n * sizeof(T), 8); }
    void deallocate(pointer p, size_type n);
    template <class U> void destroy(U* p) { p->~U(); }
    size_type max_size() const { return (size_t)-1 / sizeof(T); }
};

template <>
class BSTThreadScrapSTLAllocator<void>
{
public:
    typedef void value_type;
    typedef void* pointer;
    typedef const void* const_pointer;
    template <class U> struct rebind { typedef BSTThreadScrapSTLAllocator<U> other; };

    BSTThreadScrapSTLAllocator() {}
    template <class U> BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) {}
};

template <class F>
class BSTThreadScrapFunction : public std::function<F>
{
public:
    BSTThreadScrapFunction() {}
    template <class T>
    BSTThreadScrapFunction(T&& aFunctor);
};

template <class T>
class BSScrapArray;

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    T* operator->() const { return pObject; }
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p)
        {
            if (_InterlockedDecrement(&p->iRefCount) == 0)
                delete p;
        }
    }
    T* pObject;
};

namespace BSScript
{
    class Variable;
    class Object;
    class IVirtualMachine;
    class IStackCallbackFunctor
    {
    public:
        virtual ~IStackCallbackFunctor();
        void DecRef()
        {
            if (_InterlockedDecrement(&iRefCount) == 0)
                delete this;
        }
        volatile long iRefCount;
    };
    bool ZeroFunctionArguments(BSScrapArray<Variable>& arArgs);
}


template <class T>
class BSTEventSource;

enum BSEventNotifyControl
{
    BSEventNotifyControl_kContinue = 0
};

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvt, BSTEventSource<T>* apSource) = 0;
};

struct BGSLocationLoadedEvent;
struct BGSOnPlayerCompanionDismiss;
struct BGSOnPlayerEnterVertibirdEvent;
struct BGSOnPlayerFallLongDistances;
struct BGSOnPlayerFireWeaponEvent;
struct BGSOnPlayerHealTeammateEvent;
struct BGSOnPlayerModArmorWeaponEvent;
struct BGSOnPlayerCreateRobotEvent;
struct BGSOnPlayerModRobotEvent;
struct BGSOnPlayerSwimmingEvent;
struct BGSOnPlayerUseWorkBenchEvent;
struct BGSOnSpeechChallengeAvailable;
struct TESActivateEvent;
struct TESActorLocationChangeEvent;
struct TESBookReadEvent;
struct TESCellAttachDetachEvent;
struct TESCellFullyLoadedEvent;
struct TESCombatEvent;
struct TESCommandModeCompleteCommandEvent;
struct TESCommandModeEnterEvent;
struct TESCommandModeExitEvent;
struct TESCommandModeGiveCommandEvent;
struct TESDeathEvent;
struct TESDeferredKillEvent;
struct TESDestructionStageChangedEvent;
struct TESEnterBleedoutEvent;
struct TESEnterSneakingEvent;
struct TESEscortWaitStartEvent;
struct TESEscortWaitStopEvent;
struct TESExitFurnitureEvent;
struct TESFurnitureEvent;
struct TESGrabReleaseEvent;
struct TESConsciousnessEvent;
struct TESLimbCrippleEvent;
struct TESLoadGameEvent;
struct TESLocationClearedEvent;
struct TESLockChangedEvent;
struct TESObjectLoadedEvent;
struct TESObjectREFRTranslationEvent;
struct TESOnPCDialogueTargetEvent;
struct TESOpenCloseEvent;
struct TESPickpocketFailedEvent;
struct TESQuestInitEvent;
struct TESResetEvent;
struct TESSellEvent;
struct TESSpellCastEvent;
struct TESSwitchRaceCompleteEvent;
struct TESTriggerEnterEvent;
struct TESTriggerLeaveEvent;
struct WorkshopNPCTransferEvent;
namespace PlayerDifficultySettingChanged
{
    struct Event;
}
namespace RadioManager
{
    struct PipboyTransmitterDetectionEvent;
}
namespace Workshop
{
    struct ItemDestroyedEvent;
    struct ItemMovedEvent;
    struct ItemPlacedEvent;
    struct ItemRepairedEvent;
    struct ItemGrabbedEvent;
    struct PowerOffEvent;
    struct PowerOnEvent;
    struct WorkshopModeEvent;
}

// the per-thread memory context id
extern __declspec(thread) uint32_t etMemContextS;

// sets the thread's memory context for a scope
struct MemoryContextScope
{
    explicit MemoryContextScope(uint32_t auiContext) : uiSaved(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiSaved; }

    uint32_t uiSaved;
};


class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk05();
    virtual void Unk06();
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
    virtual void Unk32();
    virtual void Unk33();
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
    virtual void Unk4C();
    virtual void Unk4D();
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
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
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
    virtual void Unk70();
    virtual void Unk71();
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
    virtual void Unk8B();
    virtual void Unk8C();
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
    virtual void UnkA1();
    virtual void UnkA2();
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
    virtual void UnkB3();
    virtual void UnkB4();
    virtual void UnkB5();
    virtual void UnkB6();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual bool IsDead(bool abNotEssential) const;    // 0xc0

    uint64_t uiUnk08;
    uint32_t uiFormFlags;     // +0x10
    uint32_t uiFormID;        // +0x14
    uint16_t usUnk18;         // +0x18
    uint8_t cFormType;        // +0x1a
    BSHandleRefObject kHandleRef;    // +0x20

    void DecRefCount() { kHandleRef.DecRefCount(); }
};

class Actor : public TESObjectREFR
{
};


struct TESActiveEffectApplyRemoveEvent
{
    NiPointer<TESObjectREFR> hCaster;           // +0x00
    NiPointer<TESObjectREFR> hTarget;           // +0x08
    uint16_t usActiveEffectUniqueID;            // +0x10
    bool bIsApplied;                            // +0x12
};

struct TESTriggerEvent
{
    NiPointer<TESObjectREFR> spTriggerRef;    // +0x00
    NiPointer<TESObjectREFR> spActionRef;     // +0x08
};

struct TESTrapHitEvent : public TESTriggerEvent
{
    enum TrapHitEventType
    {
        kStart = 0,
        kStop = 1
    };

    TrapHitEventType eEventType;    // +0x10
};

namespace GameScript
{
    class FragmentSystem;
    class ObjectBindPolicy
    {
    public:
        void InitScripts(uint64_t aHandle);
    };

    // packs the handle of one reference as the event's argument
}

namespace BSCore
{
    // wraps a functor in a std::function on the thread's scrap heap
    template <class F, class T>
    std::function<F> CreateThreadScrapFunction(T&& arFunctor)
    {
        return std::function<F>(std::forward<T>(arFunctor), BSTThreadScrapSTLAllocator<void>());
    }

}

template <class F>
template <class T>
BSTThreadScrapFunction<F>::BSTThreadScrapFunction(T&& aFunctor) : std::function<F>(std::forward<T>(aFunctor), BSTThreadScrapSTLAllocator<void>())
{
}


extern const BSFixedString sOnEffectStartEventNameC;    // sOnEffectStartEventNameC
extern const BSFixedString sOnEffectFinishEventNameC;    // sOnEffectFinishEventNameC

// GameScript::HandlePolicy::GetHandleForActiveEffectID
uint64_t GameScript_HandlePolicy_GetHandleForActiveEffectID(uint16_t ausUniqueID, uint32_t auiTargetFormID);

class GameVM
{
public:
    void ForceReleaseObject(uint64_t aHandle);
    void SendEventToObjectAndRelated(uint64_t aHandle, const BSFixedString& arEventName, const BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)>& arArgs,
                                     const BSTThreadScrapFunction<bool(const BSTSmartPointer<BSScript::Object>&)>& arFilter, const BSTSmartPointer<BSScript::IStackCallbackFunctor>& arCallback) const;
};

namespace BSScript
{
    class IObjectHandlePolicy
    {
    public:
        virtual ~IObjectHandlePolicy();
        virtual void GetFormComponentType();
        virtual void InitializeDataComponent();
        virtual void ClearDataComponent();
        virtual void InitComponent();
        virtual void Unk05();
        virtual uint64_t EmptyHandle() const;
        virtual uint64_t GetHandleForObject(uint32_t auiType, const void* apObject) const;
    };
}

namespace GameScript
{
    class HandlePolicy : public BSScript::IObjectHandlePolicy
    {
    };

    class BasicEventHandler;
}



// the arguments lambda of the active effect event: captures the event and the handler
struct ActiveEffectArgsLambda
{
    ActiveEffectArgsLambda(const TESActiveEffectApplyRemoveEvent& arEvt, GameScript::BasicEventHandler* apThis) : rEvt(arEvt), pThis(apThis) {}

    const TESActiveEffectApplyRemoveEvent& rEvt;
    GameScript::BasicEventHandler* pThis;
};

typedef BSTThreadScrapFunction<bool(BSScrapArray<BSScript::Variable>&)> ScrapArgsFunction;
typedef BSTThreadScrapFunction<bool(const BSTSmartPointer<BSScript::Object>&)> ScrapFilterFunction;

namespace BSScript
{
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        virtual void GetFormComponentType();
        virtual void InitializeDataComponent();
        virtual void ClearDataComponent();
        virtual void InitComponent();
        virtual void Unk05();
        virtual void Unk06();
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
        virtual void SendEvent(uint64_t aHandle, const BSFixedString& arEventName, const ScrapArgsFunction& arArgs, const ScrapFilterFunction& arFilter, const BSTSmartPointer<IStackCallbackFunctor>& arCallback) const;    // 0x2b
    };
}

// vftable of the _Func_impl holding the active effect arguments lambda
extern const void* const std_Func_impl_vftable_lambda_0bc91e0e[];

// the _Func_base whose vftable is set by hand
template <class R, class A>
class __declspec(novtable) ScrapFuncImplBase : public std::_Func_base<R, A>
{
protected:
    explicit ScrapFuncImplBase(const void* const* apVftable) { *(const void* const**)this = apVftable; }
};

namespace std
{
    template <>
    class __declspec(novtable) _Func_impl<_Callable_obj<ActiveEffectArgsLambda, false>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
        : public ScrapFuncImplBase<bool, BSScrapArray<BSScript::Variable>&>
    {
    public:
        typedef _Func_base<bool, BSScrapArray<BSScript::Variable>&> _Mybase;
        typedef BSTThreadScrapSTLAllocator<_Func_impl> _Myalty;

        template <class _Other>
        _Func_impl(_Other&& _Val, const _Myalty& _Ax = _Myalty())
            : ScrapFuncImplBase<bool, BSScrapArray<BSScript::Variable>&>(std_Func_impl_vftable_lambda_0bc91e0e), _Callee(std::forward<_Other>(_Val)), _Myal(_Ax)
        {
        }

        virtual _Mybase* _Copy(void* _Where);
        virtual _Mybase* _Move(void* _Where);
        virtual bool _Do_call(BSScrapArray<BSScript::Variable>& _Args);
        virtual const type_info& _Target_type() const;
        virtual void _Delete_this(bool _Deallocate);
        virtual const void* _Get() const;

        _Callable_obj<ActiveEffectArgsLambda, false> _Callee;
        _Myalty _Myal;
    };
}

namespace GameScript
{
    class BasicEventHandler : public BSTSingletonSDM<BasicEventHandler, BSTSingletonSDMOpStaticBuffer>,
                              public BSTEventSink<BGSLocationLoadedEvent>,
                              public BSTEventSink<BGSOnPlayerCompanionDismiss>,
                              public BSTEventSink<BGSOnPlayerEnterVertibirdEvent>,
                              public BSTEventSink<BGSOnPlayerFallLongDistances>,
                              public BSTEventSink<BGSOnPlayerFireWeaponEvent>,
                              public BSTEventSink<BGSOnPlayerHealTeammateEvent>,
                              public BSTEventSink<BGSOnPlayerModArmorWeaponEvent>,
                              public BSTEventSink<BGSOnPlayerCreateRobotEvent>,
                              public BSTEventSink<BGSOnPlayerModRobotEvent>,
                              public BSTEventSink<BGSOnPlayerSwimmingEvent>,
                              public BSTEventSink<BGSOnPlayerUseWorkBenchEvent>,
                              public BSTEventSink<BGSOnSpeechChallengeAvailable>,
                              public BSTEventSink<PlayerDifficultySettingChanged::Event>,
                              public BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>,
                              public BSTEventSink<TESActiveEffectApplyRemoveEvent>,
                              public BSTEventSink<TESActivateEvent>,
                              public BSTEventSink<TESActorLocationChangeEvent>,
                              public BSTEventSink<TESBookReadEvent>,
                              public BSTEventSink<TESCellAttachDetachEvent>,
                              public BSTEventSink<TESCellFullyLoadedEvent>,
                              public BSTEventSink<TESCombatEvent>,
                              public BSTEventSink<TESCommandModeCompleteCommandEvent>,
                              public BSTEventSink<TESCommandModeEnterEvent>,
                              public BSTEventSink<TESCommandModeExitEvent>,
                              public BSTEventSink<TESCommandModeGiveCommandEvent>,
                              public BSTEventSink<TESDeathEvent>,
                              public BSTEventSink<TESDeferredKillEvent>,
                              public BSTEventSink<TESDestructionStageChangedEvent>,
                              public BSTEventSink<TESEnterBleedoutEvent>,
                              public BSTEventSink<TESEnterSneakingEvent>,
                              public BSTEventSink<TESEscortWaitStartEvent>,
                              public BSTEventSink<TESEscortWaitStopEvent>,
                              public BSTEventSink<TESExitFurnitureEvent>,
                              public BSTEventSink<TESFurnitureEvent>,
                              public BSTEventSink<TESGrabReleaseEvent>,
                              public BSTEventSink<TESConsciousnessEvent>,
                              public BSTEventSink<TESLimbCrippleEvent>,
                              public BSTEventSink<TESLoadGameEvent>,
                              public BSTEventSink<TESLocationClearedEvent>,
                              public BSTEventSink<TESLockChangedEvent>,
                              public BSTEventSink<TESObjectLoadedEvent>,
                              public BSTEventSink<TESObjectREFRTranslationEvent>,
                              public BSTEventSink<TESOnPCDialogueTargetEvent>,
                              public BSTEventSink<TESOpenCloseEvent>,
                              public BSTEventSink<TESPickpocketFailedEvent>,
                              public BSTEventSink<TESQuestInitEvent>,
                              public BSTEventSink<TESResetEvent>,
                              public BSTEventSink<TESSellEvent>,
                              public BSTEventSink<TESSpellCastEvent>,
                              public BSTEventSink<TESSwitchRaceCompleteEvent>,
                              public BSTEventSink<TESTrapHitEvent>,
                              public BSTEventSink<TESTriggerEnterEvent>,
                              public BSTEventSink<TESTriggerLeaveEvent>,
                              public BSTEventSink<Workshop::ItemDestroyedEvent>,
                              public BSTEventSink<Workshop::ItemMovedEvent>,
                              public BSTEventSink<Workshop::ItemPlacedEvent>,
                              public BSTEventSink<Workshop::ItemRepairedEvent>,
                              public BSTEventSink<Workshop::ItemGrabbedEvent>,
                              public BSTEventSink<Workshop::PowerOffEvent>,
                              public BSTEventSink<Workshop::PowerOnEvent>,
                              public BSTEventSink<WorkshopNPCTransferEvent>,
                              public BSTEventSink<Workshop::WorkshopModeEvent>
    {
    public:
        virtual BSEventNotifyControl ProcessEvent(const TESActiveEffectApplyRemoveEvent& arEvt, BSTEventSource<TESActiveEffectApplyRemoveEvent>*) throw();

        GameVM& rGameVM;                                    // +0x1f8
        FragmentSystem& rFragmentSystem;                    // +0x200
        HandlePolicy& rHandlePolicy;                        // +0x208
        ObjectBindPolicy& rObjectBindPolicy;                // +0x210
        BSTSmartPointer<BSScript::IVirtualMachine> pVM;     // +0x218
    };
}

// src: PC_PDB_2019 0x1414587b0
BSEventNotifyControl GameScript::BasicEventHandler::ProcessEvent(const TESActiveEffectApplyRemoveEvent& arEvt, BSTEventSource<TESActiveEffectApplyRemoveEvent>*) throw()
{
    MemoryContextScope kContext(0x12);
    TESObjectREFR* pTarget = arEvt.hTarget;
    if (pTarget && arEvt.usActiveEffectUniqueID)
    {
        Actor* pActor = pTarget->cFormType == 0x41 ? static_cast<Actor*>(pTarget) : 0;
        if (pActor)
        {
            uint64_t hEffect = GameScript_HandlePolicy_GetHandleForActiveEffectID(arEvt.usActiveEffectUniqueID, pActor->uiFormID);
            ActiveEffectArgsLambda kSendArgs(arEvt, this);
            if (arEvt.bIsApplied)
            {
                rObjectBindPolicy.InitScripts(hEffect);
                ScrapFilterFunction kNoFilter;
                ScrapArgsFunction kArgs(kSendArgs);
                pVM->SendEvent(hEffect, sOnEffectStartEventNameC, kArgs, kNoFilter, BSTSmartPointer<BSScript::IStackCallbackFunctor>());
            }
            else
            {
                {
                    ScrapFilterFunction kNoFilter;
                    ScrapArgsFunction kArgs(kSendArgs);
                    pVM->SendEvent(hEffect, sOnEffectFinishEventNameC, kArgs, kNoFilter, BSTSmartPointer<BSScript::IStackCallbackFunctor>());
                }
                rGameVM.ForceReleaseObject(hEffect);
            }
        }
    }
    return BSEventNotifyControl_kContinue;
}
