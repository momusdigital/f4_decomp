// Functions of game/ai/combat/CombatBehaviorMovementTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "shared/NodeData.h"
#include "shared/HandleManager.h"
#include "shared/BGSEquipIndex.h"
#include "TESForm.h"
#include "MagicTarget.h"
#include "ActorState.h"
#include "ActorValueStorage.h"
#include "NiPointer.h"
#include "Setting.h"
#include "shared/CombatBehaviorIdle.h"
#include "shared/OpNot.h"
#include "shared/OpGreaterThan.h"
#include "Actor.h"
#include "shared/CombatState.h"
#include "types/BGSLocation.h"
#include "AIProcess.h"
#include "types/ActorMover.h"
#include "types/BGSKeyword.h"
#include "types/BGSDialogueBranch.h"
#include "types/BipedAnim.h"
#include "types/CombatBehaviorMovementIdle.h"
#include "types/CombatBehaviorAcquireResource.h"
#include "types/CombatBehaviorSequence.h"
#include "types/CombatBehaviorParallel.h"
#include "types/CombatBehaviorRepeat.h"
#include "types/ConditionalChildSelector.h"
#include "types/OpOr.h"
#include "types/OpNotEquals.h"
#include "types/CastPowerItem.h"
#include "types/CombatBehaviorTrackTarget.h"

// @f4 0x1411846b0  game/ai/combat/CombatBehaviorMovementTree.cpp:37
namespace ns_CheckShouldSearch {
class TESObjectCELL;


class CombatController;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};
// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;          // 08
};


// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
// src: modding-community layout (its own virtual functions fill slots 4a to c5 of the primary virtual table;
// none of them is used here, each carries its slot number)
class ExtraDataList;
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    virtual void Virtual4a(); virtual void Virtual4b(); virtual void Virtual4c(); virtual void Virtual4d();
    virtual void Virtual4e(); virtual void Virtual4f(); virtual void Virtual50(); virtual void Virtual51();
    virtual void Virtual52(); virtual void Virtual53(); virtual void Virtual54(); virtual void Virtual55();
    virtual void Virtual56(); virtual void Virtual57(); virtual void Virtual58(); virtual void Virtual59();
    virtual void Virtual5a(); virtual void Virtual5b(); virtual void Virtual5c(); virtual void Virtual5d();
    virtual void Virtual5e(); virtual void Virtual5f(); virtual void Virtual60(); virtual void Virtual61();
    virtual void Virtual62(); virtual void Virtual63(); virtual void Virtual64(); virtual void Virtual65();
    virtual void Virtual66(); virtual void Virtual67(); virtual void Virtual68(); virtual void Virtual69();
    virtual void Virtual6a(); virtual void Virtual6b(); virtual void Virtual6c(); virtual void Virtual6d();
    virtual void Virtual6e(); virtual void Virtual6f(); virtual void Virtual70(); virtual void Virtual71();
    virtual void Virtual72(); virtual void Virtual73(); virtual void Virtual74(); virtual void Virtual75();
    virtual void Virtual76(); virtual void Virtual77(); virtual void Virtual78(); virtual void Virtual79();
    virtual void Virtual7a(); virtual void Virtual7b(); virtual void Virtual7c(); virtual void Virtual7d();
    virtual void Virtual7e(); virtual void Virtual7f(); virtual void Virtual80(); virtual void Virtual81();
    virtual void Virtual82(); virtual void Virtual83(); virtual void Virtual84(); virtual void Virtual85();
    virtual void Virtual86(); virtual void Virtual87(); virtual void Virtual88(); virtual void Virtual89();
    virtual void Virtual8a(); virtual void Virtual8b(); virtual void Virtual8c(); virtual void Virtual8d();
    virtual void Virtual8e(); virtual void Virtual8f(); virtual void Virtual90(); virtual void Virtual91();
    virtual void Virtual92(); virtual void Virtual93(); virtual void Virtual94(); virtual void Virtual95();
    virtual void Virtual96(); virtual void Virtual97(); virtual void Virtual98(); virtual void Virtual99();
    virtual void Virtual9a(); virtual void Virtual9b(); virtual void Virtual9c(); virtual void Virtual9d();
    virtual void Virtual9e(); virtual void Virtual9f(); virtual void Virtuala0(); virtual void Virtuala1();
    virtual void Virtuala2(); virtual void Virtuala3(); virtual void Virtuala4(); virtual void Virtuala5();
    virtual void Virtuala6(); virtual void Virtuala7(); virtual void Virtuala8(); virtual void Virtuala9();
    virtual void Virtualaa(); virtual void Virtualab(); virtual void Virtualac(); virtual void Virtualad();
    virtual void Virtualae(); virtual void Virtualaf(); virtual void Virtualb0(); virtual void Virtualb1();
    virtual void Virtualb2(); virtual void Virtualb3(); virtual void Virtualb4(); virtual void Virtualb5();
    virtual void Virtualb6(); virtual void Virtualb7(); virtual void Virtualb8(); virtual void Virtualb9();
    virtual void Virtualba(); virtual void Virtualbb(); virtual void Virtualbc(); virtual void Virtualbd();
    virtual void Virtualbe(); virtual void Virtualbf();
    virtual void Virtualc0(); virtual void Virtualc1();
    virtual void Virtualc2(); virtual void Virtualc3(); virtual void Virtualc4(); virtual void Virtualc5();

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t pSinksA_pBuffer;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t pPendingRegistersA_pBuffer;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t pPendingUnregistersA_pBuffer;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    uint64_t unkc0;                         // c0
    uint64_t unkc8;                         // c8
    uint64_t unkd0;                         // d0
    uint64_t unkd8;                         // d8
    // src: PC_PDB_2019 (TESObjectREFR is 0x110 bytes)
    uint64_t data_pObjectReference;                         // e0
    uint64_t unke8;                         // e8
    uint64_t pLoadedData;                         // f0
    uint64_t pInventoryList;                         // f8
    // src: PC_PDB_2019 (spExtraList, the reference's extra data)
    ExtraDataList* spExtraList;             // 100
    uint64_t unk108;                        // 108

};




// src: PC_PDB_2019 (BSTEventSource<...>, 0x58 bytes; its members are not used here)
struct ActorEventSource
{
    void* pSinks;                           // 00
    uint64_t unk08;                         // 08
    uint64_t unk10;                         // 10
    uint64_t unk18;                         // 18
    uint64_t unk20;                         // 20
    uint64_t unk28;                         // 28
    uint64_t unk30;                         // 30
    uint64_t unk38;                         // 38
    uint64_t unk40;                         // 40
    uint64_t unk48;                         // 48
    uint64_t unk50;                         // 50
};


// src: PC_PDB_2019 (Actor: TESObjectREFR at 0, MagicTarget at 110, ActorState at 128, pCombatController at 328)

class MovementControllerNPC;
class TESPackage;
class TESFaction;
class TESRace;
class Perks;
class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    // src: PC_PDB_2019 0x140daf800 (Actor::IsPathing)
    bool IsPathing() const;
    // src: PC_PDB_2019 0x140e00a20
    bool IsAttacking(BGSEquipIndex aEquipIndex) const;


    // src: PC_PDB_2019 (Actor base sub-objects: six event sinks, the animation channel functor, four event sources)
    void* movementDataChangedEventSink;     // 138  BSTEventSink<BSMovementDataChangedEvent>
    void* transformDeltaEventSink;          // 140  BSTEventSink<BSTransformDeltaEvent>
    void* subGraphActivationEventSink;      // 148  BSTEventSink<BSSubGraphActivationUpdate>
    void* characterMoveFinishEventSink;     // 150  BSTEventSink<bhkCharacterMoveFinishEvent>
    void* nonSupportContactEventSink;       // 158  BSTEventSink<bhkNonSupportContactEvent>
    void* characterStateChangeEventSink;    // 160  BSTEventSink<bhkCharacterStateChangeEvent>
    void* postAnimationChannelUpdate;       // 168  IPostAnimationChannelUpdateFunctor
    ActorEventSource movementMessageSource; // 170  BSTEventSource<MovementMessageUpdateRequestImmediate>
    ActorEventSource perkValueChangedSource;    // 1c8  BSTEventSource<PerkValueEvents::PerkValueChangedEvent>
    ActorEventSource perkEntryUpdatedSource;    // 220  BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>
    ActorEventSource actorCPMSource;        // 278  BSTEventSource<ActorCPMEvent>
    // src: PC_PDB_2019 (the members of Actor from 2d0 on, with simplified types)
    uint32_t m_uFlags;                      // 2d0
    float fUpdateTargetTimer;               // 2d4
    float EditorLocCoord[3];                // 2d8
    float EditorLocRot[3];                  // 2e4
    TESForm* pEditorLocForm;                // 2f0
    BGSLocation* pEditorLocation;                  // 2f8
    AIProcess* pCurrentProcess;                  // 300
    ActorMover* pActorMover;                      // 308
    BGSKeyword* pSpeakingAnimArchType;            // 310
    MovementControllerNPC* spMovementController;             // 318
    TESPackage* pInitialPackage;                  // 320
    CombatController* pCombatController;          // 328
    TESFaction* pVendorFaction;                   // 330
    ActorValueStorage AVStorage;            // 338
    BGSDialogueBranch* pExclusiveBranch;                 // 370
    uint32_t eCriticalStage;                // 378
    uint32_t hDialogueItemTarget;           // 37c
    uint32_t hCurrentCombatTarget;          // 380
    uint32_t hMyKiller;                     // 384
    float fCheckMyDeadBodyTimer;            // 388
    float fVoiceTimer;                      // 38c
    float fVoiceLengthTotal;                // 390
    float fUnderWaterTimer;                 // 394
    int32_t iThiefCrimeStamp;               // 398
    int32_t iActionValue;                   // 39c
    float fTimeronAction;                   // 3a0
    uint32_t fCalculateVendorFactionTimer;  // 3a4
    uint32_t iIntimidateBribeDayStamp;      // 3a8
    float fEquippedWeight;                  // 3ac
    void* AddedSpellsData;                  // 3b0  BSTSmallArray<SpellItem *,1>
    void* AddedSpellsSize;                  // 3b8
    void* AddedSpellsInline;                // 3c0
    void* pMagicCastersA[4];                // 3c8
    void* pSelectedSpell[4];                // 3e8
    CastPowerItem* pCastPowerItems;                  // 408
    TESForm* pSelectedPower;                // 410
    TESRace* pRace;                            // 418
    Perks* pPerks;                           // 420
    BipedAnim* spBiped;                          // 428
    uint32_t AddingToOrRemovingFromScene;   // 430  BSNonReentrantSpinLock
    uint32_t PerkArrayLockWriter;           // 434  BSReadWriteLock
    uint32_t PerkArrayLockCount;            // 438
    uint32_t uiFlags;                       // 43c
};


class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arSmartPointer = static_cast<T*>(static_cast<TESObjectREFR*>(entry.m_pObject));
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer->QHandleIndex() != uiIndex) {
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

// src: reasoned name (the null actor handle)
extern BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? BSUntypedPointerHandle_21_5_hNull : ahObject) {}

    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arProxy.pObject;
        }
    }

    // src: reasoned name (the object it stands for)
    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: reasoned name (the behavior tree data of a combat controller; the count of its entries at 98)
struct CombatGroup
{
    uint64_t unk0;                      // 0
    uint64_t TargetArray_pBuffer;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t MemberArray_pBuffer;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t spDetectionListener;                     // 38
    uint64_t ClusterArray_pBuffer;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t CombatStrengthTimer;                     // 58
    uint64_t UpdateTimer;                     // 60
    uint64_t CombatMusicUpdateTimer;                     // 68
    uint64_t StealthPointUpdateTimer;                     // 70
    uint64_t pCombatBlackboard;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint32_t uiSearchCount;                   // 98
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (the behavior tree data at 40, the attacker handle at 68, the combat state at 78 and the
// cached attacker pointer at 178)
class CombatController
{
public:
    // src: reasoned name (the actor this controller fights for)
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(pAttacker, hAttacker);
    }

    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t Map_pTerminator;                     // 18
    uint64_t unk20;                     // 20
    uint64_t Map_pTable;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    CombatGroup* pTreeData;  // 40
    uint64_t pCombatState;                     // 48
    uint64_t pCombatInventory;                     // 50
    uint64_t pCombatBlackboard;                     // 58
    uint64_t pBehaviorController;                     // 60
    BSPointerHandle<Actor> hAttacker;   // 68
    uint32_t hTarget_iBits;                     // 6c
    uint64_t unk70;                     // 70
    uint32_t eState;                    // 78
    uint32_t unk7c;                     // 7c
    uint64_t pCurrentCombatStyle;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t AimControllerArray_pBuffer;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t pActiveAimController;                     // b0
    uint64_t pCurrentAimController;                     // b8
    uint64_t ViewControllerArray_pBuffer;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t pActiveViewController;                     // d8
    uint64_t CombatAreaArray_pBuffer;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t pActiveCombatArea;                     // f8
    uint64_t TargetSelectorArray_pBuffer;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t spDefaultTargetSelector_m_pObject;                    // 118
    uint64_t pActiveTargetSelector;                    // 120
    uint64_t CombatObjectArray_pBuffer;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    uint64_t BehaviorTreeMap_pTerminator;                    // 158
    uint64_t unk160;                    // 160
    uint64_t BehaviorTreeMap_pTable;                    // 168
    uint64_t unk170;                    // 170
    Actor* pAttacker;                   // 178
};

// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString(const char* apString);                    // src: PC_PDB_2019 0x141b41d40
    ~BSFixedString();                                       // src: PC_PDB_2019 0x141b41e60

    // src: reasoned name (pooled strings are equal when they are the same entry)
    bool operator==(const BSFixedString& arOther) const { return pString == arOther.pString; }

    const char* pString;
};

// src: PC_PDB_2019 (CombatBehaviorTreeNode)
// src: reasoned layout (its name getter in virtual slot 1)
class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();
    virtual const BSFixedString& GetName() const;
};

class ConditionalChildSelector;

// src: PC_PDB_2019 (CombatBehaviorDynamicSelector<ConditionalChildSelector>)
template <class T>
class CombatBehaviorDynamicSelector
{
public:
    // src: PC_PDB_2019 0x141187ef0
    static const CombatBehaviorTreeNode* GetSelectedNode();
};

// src: PC_PDB_2019 (the default equip index)
extern BGSEquipIndex BGSEquipIndex_INVALID;

// src: PC_PDB_2019 (searchLinkName, the function-local name of the search link node, and its guard bits)
extern BSFixedString searchLinkName;
extern unsigned int S2_CombatBehaviorMovementTree;
// src: PC_PDB_2019 (the exit function that destroys searchLinkName)
void __cdecl atexit_CheckShouldSearch_searchLinkName();

// src: PC_PDB_2019 0x1411846b0
bool CheckShouldSearch(Actor* apActor)
{
    bool bResult = false;
    CombatController* pController = apActor->pCombatController;
    if (pController && pController->pTreeData->uiSearchCount > 0) {
        const CombatBehaviorTreeNode* pNode = CombatBehaviorDynamicSelector<ConditionalChildSelector>::GetSelectedNode();
        if (!(S2_CombatBehaviorMovementTree & 1)) {
            S2_CombatBehaviorMovementTree |= 1;
            ::new (&searchLinkName) BSFixedString("Search Link");
            atexit(atexit_CheckShouldSearch_searchLinkName);
        }
        if (pNode && !(pNode->GetName() == searchLinkName)) {
            CombatHandlePtr<Actor> spattacker(pController->GetAttacker());
            if (pController->eState != 3) {
                Actor* pAttacker = spattacker.GetPointer();
                if (!pAttacker->IsPathing() && !pAttacker->IsAttacking(BGSEquipIndex_INVALID))
                    bResult = true;
            }
        } else {
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_CheckShouldSearch

// @f4 0x141184b80  game/ai/combat/CombatBehaviorMovementTree.cpp:110
namespace ns_CombatBehaviorTreeMovement_Initialize {
// Movement combat behavior tree, virtual function slot 0: builds the movement behavior tree.
// src: RTTI (node, expression and behavior class names), strings in the executable (node names)

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();

class BSFixedString {
public:
    BSFixedString(const char* text) throw();
    BSFixedString(const BSFixedString& other) throw();
    ~BSFixedString() throw();
    BSFixedString& BSFixedString_operator_assign_2(const BSFixedString& other) throw();
    const char* data;
};
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...) throw();

enum FLY_STATE { FLY_STATE_0 };

class ActorState {
public:
    virtual void Unk00();
    FLY_STATE ActorState_GetFlyState() const;
};
class ActorForm {
public:
    virtual void Unk00();
};
class Actor : public ActorForm, public ActorState {
public:
    bool Actor_IsInBleedout() const;
    bool CanFly() const;
    bool CanMove() const;
};
class CombatState {
public:
    bool CheckShouldFlee() const;
    bool CheckShouldHide() const;
};
class CombatInventory {
public:
    float CombatInventory_QRawMaxRange() const;
};
class CombatController {
public:
    bool CheckCombatArea(Actor* actor) const;
};

class CombatBehaviorResource {
public:
    enum PRIORITY { PRIORITY_0, PRIORITY_1, PRIORITY_2 };
};

bool CheckShouldSearch_CombatBehaviorMovementTree(Actor* actor);
bool HasInvalidLocation(Actor* actor);
bool IsEquippingItem(Actor* actor);
float GetGameSettingValue_float(SettingT<GameSettingCollection>* setting);
extern SettingT<GameSettingCollection> fCombatInitialMovementDelayTime;
extern float fCombatRangedDistance_uValue_str;
extern BSFixedString CombatMovementResource;

class CombatBehaviorTreeNode_ctor_;
void CombatBehaviorTreeNode_AddChild(CombatBehaviorTreeNode_ctor_* parent, CombatBehaviorTreeNode_ctor_* child) throw();

// The base tree node; its constructor is the function at 0x1410cb900.
class CombatBehaviorTreeNode_ctor_ {
public:
    CombatBehaviorTreeNode_ctor_() throw();
    virtual void Unk00();

    void* operator new(size_t size) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
    }

    BSFixedString name;
    CombatBehaviorTreeNode_ctor_* parent;
    CombatBehaviorTreeNode_ctor_** children;
    uint32_t childCount;
    uint32_t childCapacity;
};
typedef CombatBehaviorTreeNode_ctor_ TreeNode;

class CombatBehaviorTree {
public:
    class CombatBehaviorAttacker {};
    class CombatBehaviorTarget {};
};

class CombatBehaviorWaitForCondition;
template <class S> class CombatBehaviorDynamicSelector;
template <class A, class B> class CombatBehaviorComposite;

template <class C, class F, class A>
class CombatBehaviorMemberFunc1 {
public:
    CombatBehaviorMemberFunc1(F f) : func(f) {}
    F func;
    A arg;
};
template <class E, class V, class Op>
class CombatBehaviorBinaryExpression {
public:
    CombatBehaviorBinaryExpression(const E& e, V v) : expr(e), value(v) {}
    E expr;
    V value;
};
template <class C, class F>
class CombatBehaviorMemberFunc {
public:
    CombatBehaviorMemberFunc(F f) : func(f) {}
    F func;
};
template <class F, class A>
class CombatBehaviorFunc1 {
public:
    CombatBehaviorFunc1(F f) : func(f) {}
    CombatBehaviorFunc1(F f, const A& a) : func(f), arg(a) {}
    F func;
    A arg;
};
template <class E, class Op>
class CombatBehaviorUnaryExpression {
public:
    CombatBehaviorUnaryExpression(const E& e) : expr(e) {}
    E expr;
};
template <class E>
class CombatBehaviorExpression : public E {
public:
    CombatBehaviorExpression(const E& e) : E(e) {}
};

template <class T>
class CombatBehaviorTreeNodeObject : public TreeNode {
public:
    CombatBehaviorTreeNodeObject() {}
    virtual void Unk00();
};
template <class T, class A>
class CombatBehaviorTreeNodeObject1 : public TreeNode {
public:
    CombatBehaviorTreeNodeObject1(A a) : arg(a) {}
    virtual void Unk00();
    A arg;
};
template <class T, class A, class B>
class CombatBehaviorTreeNodeObject2 : public TreeNode {
public:
    CombatBehaviorTreeNodeObject2(const A& a, B b) : arg1(a), arg2(b) {}
    virtual void Unk00();
    A arg1;
    B arg2;
};
// The part of a value node that does not depend on the value type.
class CombatBehaviorTreeValueNode : public TreeNode {
public:
    CombatBehaviorTreeValueNode(TreeNode* c) : child(c) {}
    TreeNode* child;
};
template <class V, class E>
class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeValueNode {
public:
    CombatBehaviorTreeValueNodeT(TreeNode* c, E e) : CombatBehaviorTreeValueNode(c), expr(e) {}
    virtual void Unk00();
    E expr;
};
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();

// A tree under construction: the node plus the children collected so far.
// Its constructor is the function at 0x1410c95a0.
class TreeBuilder_CombatBehaviorTree_AddNode {
public:
    TreeBuilder_CombatBehaviorTree_AddNode(const char* name, TreeNode* node) throw();
    ~TreeBuilder_CombatBehaviorTree_AddNode() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
    TreeBuilder_CombatBehaviorTree_AddNode& CombatBehaviorTree_TreeBuilder_operator_comma(const TreeBuilder_CombatBehaviorTree_AddNode& sibling) throw();
    TreeBuilder_CombatBehaviorTree_AddNode& CombatBehaviorTree_TreeBuilder_operator_index(const TreeBuilder_CombatBehaviorTree_AddNode& children) throw();
    TreeNode* CombatBehaviorTree_TreeBuilder_GetNode() throw();

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
typedef TreeBuilder_CombatBehaviorTree_AddNode TreeBuilder;
void CombatBehaviorTree_CreateTree(CombatBehaviorTree* tree, TreeNode* root) throw();
TreeNode* CombatBehaviorTree_CreateLink(const char* name) throw();

template <class T>
inline TreeNode* CreateObject() {
    return new CombatBehaviorTreeNodeObject<T>;
}

class NodeHolder {
public:
    NodeHolder(TreeNode* n) : node(n) {}
    operator TreeNode*() const { return node; }
    TreeNode* node;
};

template <class T, class A>
inline NodeHolder CreateHeld1(A arg) {
    return NodeHolder(new CombatBehaviorTreeNodeObject1<T, A>(arg));
}

template <class T, class A, class B>
inline NodeHolder CreateHeld2(const A& arg1, B arg2) {
    return NodeHolder(new CombatBehaviorTreeNodeObject2<T, A, B>(arg1, arg2));
}

template <class T, class V, class E>
inline TreeBuilder CreateValueNode(const char* name, const E& e, TreeNode* child) {
    TreeNode* node = new CombatBehaviorTreeValueNodeT<V, E>(child, e);
    child->name.BSFixedString_operator_assign_2(BSFixedString(name));
    char buffer[260];
    FormatTextBuffer(buffer, sizeof(buffer), "ValueNode - %s", name);
    return TreeBuilder(buffer, node);
}

typedef CombatBehaviorTree::CombatBehaviorAttacker Attacker;
typedef SettingT<GameSettingCollection> GameSetting;
typedef CombatBehaviorMemberFunc<Actor, bool (Actor::*)() const> ActorFunc;
typedef CombatBehaviorExpression<ActorFunc> ActorTest;
typedef CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const> StateFunc;
typedef CombatBehaviorExpression<StateFunc> StateTest;
typedef CombatBehaviorMemberFunc<Actor, FLY_STATE (ActorState::*)() const> FlyStateFunc;
typedef CombatBehaviorBinaryExpression<FlyStateFunc, FLY_STATE, OpNotEquals> FlyStateNotOp;
typedef CombatBehaviorExpression<FlyStateNotOp> FlyStateNot;
typedef CombatBehaviorBinaryExpression<ActorFunc, FlyStateNot, OpOr> FlightOp;
typedef CombatBehaviorExpression<FlightOp> FlightTest;
typedef CombatBehaviorBinaryExpression<StateFunc, ActorTest, OpOr> FleeOp;
typedef CombatBehaviorExpression<FleeOp> FleeTest;
typedef CombatBehaviorMemberFunc<CombatInventory, float (CombatInventory::*)() const> InventoryFunc;
typedef CombatBehaviorBinaryExpression<InventoryFunc, float, OpGreaterThan> RangeOp;
typedef CombatBehaviorExpression<RangeOp> RangeTest;
typedef CombatBehaviorFunc1<bool (*)(Actor*), Attacker> AttackerBoolFunc;
typedef CombatBehaviorExpression<AttackerBoolFunc> AttackerBool;
typedef CombatBehaviorUnaryExpression<AttackerBoolFunc, OpNot> NotAttackerOp;
typedef CombatBehaviorExpression<NotAttackerOp> NotAttacker;
typedef CombatBehaviorMemberFunc1<CombatController, bool (CombatController::*)(Actor*) const, Attacker> ControllerFunc;
typedef CombatBehaviorUnaryExpression<ControllerFunc, OpNot> NotControllerOp;
typedef CombatBehaviorExpression<NotControllerOp> NotController;
typedef CombatBehaviorUnaryExpression<ActorFunc, OpNot> NotActorOp;
typedef CombatBehaviorExpression<NotActorOp> NotActor;
typedef CombatBehaviorFunc1<float (*)(GameSetting*), GameSetting*> SettingFunc;
typedef CombatBehaviorExpression<SettingFunc> SettingFloat;
typedef CombatBehaviorComposite<CombatBehaviorMovementIdle, CombatBehaviorTrackTarget> IdleTrackTarget;

inline NotActor NotActorCall(bool (Actor::*func)() const) {
    return NotActorOp(ActorFunc(func));
}

inline FleeTest StateOrActor(bool (CombatState::*state)() const, bool (Actor::*actor)() const) {
    return FleeOp(StateFunc(state), ActorFunc(actor));
}

inline FlightTest ActorOrFlyStateNot(bool (Actor::*actor)() const, FLY_STATE (ActorState::*getter)() const, FLY_STATE state) {
    return FlightOp(ActorFunc(actor), FlyStateNotOp(FlyStateFunc(getter), state));
}

inline AttackerBool AttackerTest(bool (*func)(Actor*)) {
    return AttackerBoolFunc(func);
}

inline NotAttacker NotAttackerTest(bool (*func)(Actor*)) {
    return NotAttackerOp(AttackerBoolFunc(func));
}

inline NotController NotControllerCall(bool (CombatController::*func)(Actor*) const) {
    return NotControllerOp(ControllerFunc(func));
}

inline StateTest StateCall(bool (CombatState::*func)() const) {
    return StateFunc(func);
}

inline RangeTest InventoryGreater(float (CombatInventory::*func)() const, float value) {
    return RangeOp(InventoryFunc(func), value);
}

inline SettingFloat SettingValue(float (*func)(GameSetting*), GameSetting* setting) {
    return SettingFunc(func, setting);
}

template <class T, class A>
inline NodeHolder CreateHeldRef1(const A& arg) {
    return NodeHolder(new CombatBehaviorTreeNodeObject1<T, A>(arg));
}

void CombatBehaviorTreeMovement_Initialize(CombatBehaviorTree* tree) {
    float rangedDistance = fCombatRangedDistance_uValue_str;
    CombatBehaviorTree_CreateTree(tree,
        TreeBuilder("Movement Sequence", CreateObject<CombatBehaviorSequence>()).CombatBehaviorTree_TreeBuilder_operator_index(
            TreeBuilder("Initial Movement Delay", CreateHeldRef1<CombatBehaviorIdle, SettingFloat>(SettingValue(GetGameSettingValue_float, &fCombatInitialMovementDelayTime))).CombatBehaviorTree_TreeBuilder_operator_comma(
                CreateValueNode<CombatBehaviorWaitForCondition, unsigned int, NotAttacker>("Wait for Equip", NotAttackerTest(IsEquippingItem), CreateObject<CombatBehaviorWaitForCondition>())).CombatBehaviorTree_TreeBuilder_operator_comma(
                TreeBuilder("Movement Parallel", CreateObject<CombatBehaviorParallel>()).CombatBehaviorTree_TreeBuilder_operator_index(
                    TreeBuilder("Check Unreachable Target Link", CombatBehaviorTree_CreateLink("CheckUnreachableTarget")).CombatBehaviorTree_TreeBuilder_operator_comma(
                        TreeBuilder("Movement Request Link", CombatBehaviorTree_CreateLink("MovementRequest"))).CombatBehaviorTree_TreeBuilder_operator_comma(
                        TreeBuilder("Acquire Object Link", CombatBehaviorTree_CreateLink("AcquireObject"))).CombatBehaviorTree_TreeBuilder_operator_comma(
                        TreeBuilder("Acquire Movement Resource", CreateHeld2<CombatBehaviorAcquireResource, BSFixedString, CombatBehaviorResource::PRIORITY>(CombatMovementResource, CombatBehaviorResource::PRIORITY_2)).CombatBehaviorTree_TreeBuilder_operator_index(
                            TreeBuilder("Movement Repeat", CreateObject<CombatBehaviorRepeat>()).CombatBehaviorTree_TreeBuilder_operator_index(
                                TreeBuilder("!Movement Selector", CreateHeld1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>(0.25f)).CombatBehaviorTree_TreeBuilder_operator_index(
                                    CreateValueNode<IdleTrackTarget, unsigned int, NotActor>("Cannot Move ", NotActorCall(&Actor::CanMove), CreateHeld1<IdleTrackTarget, float>(10000.0f)).CombatBehaviorTree_TreeBuilder_operator_comma(
                                        CreateValueNode<TreeNode, unsigned int, FlightTest>("Flight Link", ActorOrFlyStateNot(&Actor::CanFly, &ActorState::ActorState_GetFlyState, FLY_STATE_0), CombatBehaviorTree_CreateLink("Flight"))).CombatBehaviorTree_TreeBuilder_operator_comma(
                                        CreateValueNode<TreeNode, unsigned int, AttackerBool>("Find Valid Location Link", AttackerTest(HasInvalidLocation), CombatBehaviorTree_CreateLink("FindValidLocation"))).CombatBehaviorTree_TreeBuilder_operator_comma(
                                        CreateValueNode<TreeNode, unsigned int, NotController>("Return to Combat Area Link", NotControllerCall(&CombatController::CheckCombatArea), CombatBehaviorTree_CreateLink("ReturnToCombatArea"))).CombatBehaviorTree_TreeBuilder_operator_comma(
                                        CreateValueNode<TreeNode, unsigned int, FleeTest>("Flee Link", StateOrActor(&CombatState::CheckShouldFlee, &Actor::Actor_IsInBleedout), CombatBehaviorTree_CreateLink("Flee"))).CombatBehaviorTree_TreeBuilder_operator_comma(
                                        CreateValueNode<TreeNode, unsigned int, StateTest>("Hide Link", StateCall(&CombatState::CheckShouldHide), CombatBehaviorTree_CreateLink("Hide"))).CombatBehaviorTree_TreeBuilder_operator_comma(
                                        CreateValueNode<TreeNode, unsigned int, AttackerBool>("Search Link", AttackerTest(CheckShouldSearch_CombatBehaviorMovementTree), CombatBehaviorTree_CreateLink("Search"))).CombatBehaviorTree_TreeBuilder_operator_comma(
                                        CreateValueNode<TreeNode, unsigned int, RangeTest>("Ranged Movement Link", InventoryGreater(&CombatInventory::CombatInventory_QRawMaxRange, rangedDistance), CombatBehaviorTree_CreateLink("RangedMovement"))).CombatBehaviorTree_TreeBuilder_operator_comma(
                                        CreateValueNode<TreeNode, unsigned int, int>("Close Movement Link", 1, CombatBehaviorTree_CreateLink("CloseMovement")))))))
                    .CombatBehaviorTree_TreeBuilder_operator_comma(
                        TreeBuilder("Avoid Threat Link", CombatBehaviorTree_CreateLink("AvoidThreat"))))))
        .CombatBehaviorTree_TreeBuilder_GetNode());
}
}   // namespace ns_CombatBehaviorTreeMovement_Initialize

// @f4 0x1411864c0  game/ai/combat/CombatBehaviorTree.inl:86
namespace ns_CombatBehaviorTree_AddValueNodeT_OpNotEquals {
// BSFixedString: a pooled engine string, one pointer wide. The constructor from text and the destructor are bound
// by name; the move assignment is called by its address.
class BSFixedString
{
public:
	BSFixedString(const char* a_string);
	BSFixedString() {}
	~BSFixedString();
	BSFixedString& BSFixedString_operator_assign_2(BSFixedString&& a_other);

	const char* m_data;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

int FormatTextBuffer(char* a_buffer, size_t a_size, const char* a_format, ...);

// src: RTTI (??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$
// CombatBehaviorMemberFunc@VActor@@P81@EBA_NXZ@@V?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$
// CombatBehaviorMemberFunc@VActor@@P8ActorState@@EBA?AW4FLY_STATE@@XZ@@W4FLY_STATE@@UOpNotEquals@@@@@@UOpOr@@@@@@@@6B@
// at CombatBehaviorTreeValueNodeT_vftable_OpNotEquals, the vtable installed here).
extern const void* const CombatBehaviorTreeValueNodeT_vftable_OpNotEquals;


// The two other bases that make the actor a class with multiple inheritance (its member function pointers are a
// pointer and an adjustment).
class ActorFirstBase
{
};

class ActorSecondBase
{
};


// The actor's flying state.
enum FLY_STATE
{
};

// actor.Function(): a const bool member function of the actor.
struct ActorFlagExpression
{
	bool (Actor::*m_function)() const;  // 00
};

// actor.GetFlyState() != value: a const member function of the actor's state part, compared with a fly state.
struct FlyStateNotEqualsExpression
{
	FLY_STATE (ActorState::*m_function)() const;  // 00
	FLY_STATE m_value;                            // 08
};

// The value expression: actor.Function() || (actor.GetFlyState() != value).
struct ActorFlagOrFlyStateExpression
{
	ActorFlagExpression m_left;           // 00
	FlyStateNotEqualsExpression m_right;  // 10
};

struct CombatBehaviorTreeNode;
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* a_node);

// A behaviour-tree node: vtable, name, the rest of the base part (built by CombatBehaviorTreeNode_ctor).
struct CombatBehaviorTreeNode
{
	const void* const* m_vtable;  // 00
	BSFixedString m_name;         // 08
	CombatBehaviorTreeNode* pParent;                  // 10
	void* pChildArray;                  // 18
	void* unk20;                  // 20

	CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
};

// The value node built here: the base node, the child it decides for and its expression.
struct ActorFlagOrFlyStateValueNode : CombatBehaviorTreeNode
{
	CombatBehaviorTreeNode* m_child;                // 28
	ActorFlagOrFlyStateExpression m_expression;     // 30

	ActorFlagOrFlyStateValueNode(CombatBehaviorTreeNode* a_child, const ActorFlagOrFlyStateExpression& a_expression) :
		m_child(a_child)
	{
		m_vtable = &CombatBehaviorTreeValueNodeT_vftable_OpNotEquals;
		m_expression = a_expression;
	}
};

// The value returned: what CombatBehaviorTree_AddNode makes of a node name and a node.
struct TreeNodeResult
{
	void* m_first;   // 00
	void* m_second;  // 08

	TreeNodeResult(const TreeNodeResult& a_other);
};

TreeNodeResult CombatBehaviorTree_AddNode(const char* a_name, CombatBehaviorTreeNode* a_node);

// Creates a value node over a child: the child takes the given name, the value node is named "ValueNode - <name>",
// and the result for the value node is returned.
TreeNodeResult CombatBehaviorTree_AddValueNodeT_OpNotEquals(const char* apName, const ActorFlagOrFlyStateExpression* arValue, CombatBehaviorTreeNode* apNode)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ActorFlagOrFlyStateValueNode* node = new (MemoryManager_Instance_cbuffer.Allocate(sizeof(ActorFlagOrFlyStateValueNode), 0, false))
		ActorFlagOrFlyStateValueNode(apNode, *arValue);

	apNode->m_name.BSFixedString_operator_assign_2(BSFixedString(apName));
	char pname[260];
	FormatTextBuffer(pname, 260, "ValueNode - %s", apName);
	return CombatBehaviorTree_AddNode(pname, node);
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_OpNotEquals

// @f4 0x1411865d0  game/ai/combat/CombatBehaviorTree.inl:86
namespace ns_CombatBehaviorTree_AddValueNodeT_CombatInventory {
struct BSFixedString
{
    const char* data;
    BSFixedString(const char* text);
    ~BSFixedString();
};

struct NodeBase
{
    void* vtable;
    uint8_t field_08[0x20];
    void* owner;
    NodeData data;
};

struct Owner
{
    uint8_t field_00[8];
    uint8_t registry[8];
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char CombatBehaviorTreeValueNodeT_vftable_CombatInventory;

void MemoryManager_UpdateInitState(MemoryManager* heap, int* state);
void CombatBehaviorTreeNode_ctor(NodeBase* node);
void BSFixedString_operator_assign_2(void* registry, const BSFixedString& name);
void* CombatBehaviorTree_AddNode(void* result, const char* label, NodeBase* node);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Builds a node, registers its name with the owner and wraps it in a labelled result.
void* CombatBehaviorTree_AddValueNodeT_CombatInventory(void* result, const char* apName, const NodeData* arValue, Owner* apNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    NodeBase* memory = static_cast<NodeBase*>(MemoryManager_Instance_cbuffer.Allocate(0x40, 0, false));
    NodeBase* node;
    if (memory)
    {
        CombatBehaviorTreeNode_ctor(memory);
        memory->owner = apNode;
        memory->vtable = &CombatBehaviorTreeValueNodeT_vftable_CombatInventory;
        memory->data = *arValue;
        node = memory;
    }
    else
    {
        node = 0;
    }
    BSFixedString_operator_assign_2(apNode->registry, BSFixedString(apName));
    char pname[0x104];
    FormatTextBuffer(pname, sizeof(pname), "ValueNode - %s", apName);
    CombatBehaviorTree_AddNode(result, pname, node);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_CombatInventory

// @f4 0x1411866d0  game/ai/combat/CombatBehaviorTree.inl:86
namespace ns_CombatBehaviorTree_AddValueNodeT_CombatState_OpOr {
// BSFixedString: a pooled engine string, one pointer wide. The constructor from text and the destructor are bound
// by name; the move assignment is called by its address.
class BSFixedString
{
public:
	BSFixedString(const char* a_string);
	BSFixedString() {}
	~BSFixedString();
	BSFixedString& BSFixedString_operator_assign_2(BSFixedString&& a_other);

	const char* m_data;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

int FormatTextBuffer(char* a_buffer, size_t a_size, const char* a_format, ...);

// src: RTTI (??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorBinaryExpression@V?$CombatBeh
// aviorMemberFunc@VCombatState@@P81@EBA_NXZ@@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VActor@@P81
// @EBA_NXZ@@@@UOpOr@@@@@@@@6B@
// at CombatBehaviorTreeValueNodeT_vftable_CombatState_OpOr, the vtable installed here).
extern const void* const CombatBehaviorTreeValueNodeT_vftable_CombatState_OpOr;



// The two other bases that make the actor a class with multiple inheritance (its member function pointers are a
// pointer and an adjustment).
class ActorFirstBase
{
};

class ActorSecondBase
{
};


// state.Function(): a const bool member function of the combat state.
struct StateFlagExpression
{
	bool (CombatState::*m_function)() const;  // 00
};

// actor.Function(): a const bool member function of the actor.
struct ActorFlagExpression
{
	bool (Actor::*m_function)() const;  // 00
};

// The value expression: state.Function() || actor.Function().
struct StateFlagOrActorFlagExpression
{
	StateFlagExpression m_left;   // 00
	ActorFlagExpression m_right;  // 08
};

struct CombatBehaviorTreeNode;
void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeNode* a_node);

// A behaviour-tree node: vtable, name, the rest of the base part (built by CombatBehaviorTreeNode_ctor).
struct CombatBehaviorTreeNode
{
	const void* const* m_vtable;  // 00
	BSFixedString m_name;         // 08
	CombatBehaviorTreeNode* pParent;                  // 10
	void* pChildArray;                  // 18
	void* unk20;                  // 20

	CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
};

// The value node built here: the base node, the child it decides for and its expression.
struct StateFlagOrActorFlagValueNode : CombatBehaviorTreeNode
{
	CombatBehaviorTreeNode* m_child;  // 28
	StateFlagOrActorFlagExpression m_expression;     // 30

	StateFlagOrActorFlagValueNode(CombatBehaviorTreeNode* a_child, const StateFlagOrActorFlagExpression& a_expression) :
		m_child(a_child)
	{
		m_vtable = &CombatBehaviorTreeValueNodeT_vftable_CombatState_OpOr;
		m_expression = a_expression;
	}
};

// The value returned: what CombatBehaviorTree_AddNode makes of a node name and a node.
struct TreeNodeResult
{
	void* m_first;   // 00
	void* m_second;  // 08

	TreeNodeResult(const TreeNodeResult& a_other);
};

TreeNodeResult CombatBehaviorTree_AddNode(const char* a_name, CombatBehaviorTreeNode* a_node);

// Creates a value node over a child: the child takes the given name, the value node is named "ValueNode - <name>",
// and the result for the value node is returned.
TreeNodeResult CombatBehaviorTree_AddValueNodeT_CombatState_OpOr(const char* apName, const StateFlagOrActorFlagExpression* arValue, CombatBehaviorTreeNode* apNode)
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	StateFlagOrActorFlagValueNode* node = new (MemoryManager_Instance_cbuffer.Allocate(sizeof(StateFlagOrActorFlagValueNode), 0, false)) StateFlagOrActorFlagValueNode(apNode, *arValue);

	apNode->m_name.BSFixedString_operator_assign_2(BSFixedString(apName));
	char pname[260];
	FormatTextBuffer(pname, 260, "ValueNode - %s", apName);
	return CombatBehaviorTree_AddNode(pname, node);
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_CombatState_OpOr

// @f4 0x1411867d0  game/ai/combat/CombatBehaviorTree.inl:86
namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorFunc1_Actor_CombatBehaviorAttacker {
struct BSFixedString
{
    const char* data;
    BSFixedString(const char* text);
    ~BSFixedString();
};

struct NodeBase
{
    void* vtable;
    uint8_t field_08[0x20];
    void* owner;
    NodeData data;
};

struct Owner
{
    uint8_t field_00[8];
    uint8_t registry[8];
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char CombatBehaviorTreeValueNodeT_vftable_uint_CombatBehaviorExpression_CombatBehaviorFunc1;

void MemoryManager_UpdateInitState(MemoryManager* heap, int* state);
void CombatBehaviorTreeNode_ctor(NodeBase* node);
void BSFixedString_operator_assign_2(void* registry, const BSFixedString& name);
void* CombatBehaviorTree_AddNode(void* result, const char* label, NodeBase* node);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Builds a node, registers its name with the owner and wraps it in a labelled result.
void* CombatBehaviorTree_AddValueNodeT_CombatBehaviorFunc1_Actor_CombatBehaviorAttacker(void* result, const char* apName, const NodeData* arValue, Owner* apNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    NodeBase* memory = static_cast<NodeBase*>(MemoryManager_Instance_cbuffer.Allocate(0x40, 0, false));
    NodeBase* node;
    if (memory)
    {
        CombatBehaviorTreeNode_ctor(memory);
        memory->owner = apNode;
        memory->vtable = &CombatBehaviorTreeValueNodeT_vftable_uint_CombatBehaviorExpression_CombatBehaviorFunc1;
        memory->data = *arValue;
        node = memory;
    }
    else
    {
        node = 0;
    }
    BSFixedString_operator_assign_2(apNode->registry, BSFixedString(apName));
    char pname[0x104];
    FormatTextBuffer(pname, sizeof(pname), "ValueNode - %s", apName);
    CombatBehaviorTree_AddNode(result, pname, node);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorFunc1_Actor_CombatBehaviorAttacker

// @f4 0x1411868d0  game/ai/combat/CombatBehaviorTree.inl:86
namespace ns_CombatBehaviorTree_AddValueNodeT_uint_CombatBehaviorUnaryExpression {
struct BSFixedString
{
    const char* data;
    BSFixedString(const char* text);
    ~BSFixedString();
};

struct NodeBase
{
    void* vtable;
    uint8_t field_08[0x20];
    void* owner;
    NodeData data;
};

struct Owner
{
    uint8_t field_00[8];
    uint8_t registry[8];
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char CombatBehaviorTreeValueNodeT_vftable_uint_CombatBehaviorExpression_CombatBehaviorUnaryExpression;

void MemoryManager_UpdateInitState(MemoryManager* heap, int* state);
void CombatBehaviorTreeNode_ctor(NodeBase* node);
void BSFixedString_operator_assign_2(void* registry, const BSFixedString& name);
void* CombatBehaviorTree_AddNode(void* result, const char* label, NodeBase* node);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Builds a node, registers its name with the owner and wraps it in a labelled result.
void* CombatBehaviorTree_AddValueNodeT_uint_CombatBehaviorUnaryExpression(void* result, const char* apName, const NodeData* arValue, Owner* apNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    NodeBase* memory = static_cast<NodeBase*>(MemoryManager_Instance_cbuffer.Allocate(0x40, 0, false));
    NodeBase* node;
    if (memory)
    {
        CombatBehaviorTreeNode_ctor(memory);
        memory->owner = apNode;
        memory->vtable = &CombatBehaviorTreeValueNodeT_vftable_uint_CombatBehaviorExpression_CombatBehaviorUnaryExpression;
        memory->data = *arValue;
        node = memory;
    }
    else
    {
        node = 0;
    }
    BSFixedString_operator_assign_2(apNode->registry, BSFixedString(apName));
    char pname[0x104];
    FormatTextBuffer(pname, sizeof(pname), "ValueNode - %s", apName);
    CombatBehaviorTree_AddNode(result, pname, node);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_uint_CombatBehaviorUnaryExpression

// @f4 0x1411869d0  game/ai/combat/CombatBehaviorTree.inl:86
namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorUnaryExpression_OpNot {
struct BSFixedString
{
    const char* data;
    BSFixedString(const char* text);
    ~BSFixedString();
};

struct NodeBase
{
    void* vtable;
    uint8_t field_08[0x20];
    void* owner;
    NodeData data;
};

struct Owner
{
    uint8_t field_00[8];
    uint8_t registry[8];
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern char CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorUnaryExpression_OpNot;

void MemoryManager_UpdateInitState(MemoryManager* heap, int* state);
void CombatBehaviorTreeNode_ctor(NodeBase* node);
void BSFixedString_operator_assign_2(void* registry, const BSFixedString& name);
void* CombatBehaviorTree_AddNode(void* result, const char* label, NodeBase* node);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

// Builds a node, registers its name with the owner and wraps it in a labelled result.
void* CombatBehaviorTree_AddValueNodeT_CombatBehaviorUnaryExpression_OpNot(void* result, const char* apName, const NodeData* arValue, Owner* apNode)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    NodeBase* memory = static_cast<NodeBase*>(MemoryManager_Instance_cbuffer.Allocate(0x40, 0, false));
    NodeBase* node;
    if (memory)
    {
        CombatBehaviorTreeNode_ctor(memory);
        memory->owner = apNode;
        memory->vtable = &CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorUnaryExpression_OpNot;
        memory->data = *arValue;
        node = memory;
    }
    else
    {
        node = 0;
    }
    BSFixedString_operator_assign_2(apNode->registry, BSFixedString(apName));
    char pname[0x104];
    FormatTextBuffer(pname, sizeof(pname), "ValueNode - %s", apName);
    CombatBehaviorTree_AddNode(result, pname, node);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorUnaryExpression_OpNot
