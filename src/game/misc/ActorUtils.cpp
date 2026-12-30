// Functions of game/misc/ActorUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include "Actor.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include <string.h>
#include <new>
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include <stdlib.h>
#include "shared/Collector.h"
#include "shared/DatabaseHandles.h"
#include "shared/EntryManager.h"
#include "shared/Form.h"
#include "shared/HashMap.h"
#include "shared/InitObject.h"
#include "shared/ManagedObject.h"
#include "shared/MatchContext.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/PointerList.h"
#include "shared/ReadWriteLock.h"
#include "shared/ScatterTable.h"
#include "shared/SourceStruct.h"
#include "shared/TableEntry.h"
#include "shared/HashEntry.h"
#include "shared/HashTable.h"
#include "NiPointer.h"
#include "types/BGSKeyword.h"
#include "types/TBO_InstanceData.h"
#include "types/ExtraDataList.h"
#include "types/BGSDamageType.h"
#include "types/ScrapHeap.h"
#include "AIProcess.h"
#include "types/EquippedItemData.h"

// @f4 0x140ca5280  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActorUtils_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ActorUtils_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ActorUtils_lambda_3917b636_operator_call

// @f4 0x140ca52d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorUtils_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool ActorUtils_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_ActorUtils_lambda_4b841932_operator_call

// @f4 0x140ca5320  game/misc/ActorUtils.cpp:66
namespace ns_ActorUtils_IsDogmeat {
struct AnimationManager;
struct AnimationGraph;
struct GraphHolder;

struct AnimationGraphInterface
{
    virtual void ResetGraph();
    virtual bool TestGraph(AnimationManager* manager, AnimationGraph* graph);
};

struct TESObjectREFR
{
    uint8_t referenceState[0x50];
    AnimationGraphInterface graphInterface;
    uint8_t graphState[0xa8];
    GraphHolder* spExtraList;
};

extern AnimationManager* DogmeatKeyword_pForm;
AnimationGraph* ExtraDataList_GetInstanceData(GraphHolder* holder);

bool ActorUtils_IsDogmeat(TESObjectREFR* arActor)
{
    AnimationManager* manager = DogmeatKeyword_pForm;
    if (manager)
    {
        GraphHolder* holder = arActor->spExtraList;
        AnimationGraph* graph = ExtraDataList_GetInstanceData(holder);
        if (arActor->graphInterface.TestGraph(manager, graph))
            return true;
    }
    return false;
}
}   // namespace ns_ActorUtils_IsDogmeat

// @f4 0x140ca5380  game/misc/ActorUtils.cpp:75
namespace ns_ActorUtils_IsLegendaryNPC {
// ActorUtils_IsLegendaryNPC: asks the object's part at +0x50 (its virtual at +8) about the global in LegendaryNPCKeyword_pForm and what
// ExtraDataList_GetInstanceData gives for the object's entry at +0x100; false when the global is not set. The object, its part, its
// entry and the global's type are private stand-ins in own words.

struct GlobalSubject;
struct ObjectEntry;
struct EntryValue;

extern GlobalSubject* LegendaryNPCKeyword_pForm;

EntryValue* ExtraDataList_GetInstanceData(ObjectEntry* entry);

class ObjectPart
{
public:
    virtual void unknown000();
    virtual bool GetFormComponentType(GlobalSubject* subject, EntryValue* value);
};

struct TESObjectREFR
{
    bool ActorUtils_IsLegendaryNPC();

    uint8_t unknown000[0x50];
    ObjectPart part;
    uint8_t unknown058[0xa8];
    ObjectEntry* spExtraList;
};

bool TESObjectREFR::ActorUtils_IsLegendaryNPC()
{
    GlobalSubject* subject = LegendaryNPCKeyword_pForm;
    if (subject)
    {
        EntryValue* value = ExtraDataList_GetInstanceData(spExtraList);
        if (part.GetFormComponentType(subject, value))
            return true;
    }
    return false;
}
}   // namespace ns_ActorUtils_IsLegendaryNPC

// @f4 0x140ca53e0  game/misc/ActorUtils.cpp:84
namespace ns_ActorUtils_PlayerCanStimpak {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
extern uint64_t KeywordPlayerCanStimpak_pForm;
uint64_t ExtraDataList_GetInstanceData(uint64_t);
uint64_t ActorUtils_IsRobot(uint64_t);

uint8_t ActorUtils_PlayerCanStimpak(int64_t arActor)

{
  uint64_t instanceData;
  int64_t value2;
  char value3;

  value2 = KeywordPlayerCanStimpak_pForm;
  if (KeywordPlayerCanStimpak_pForm != 0) {
    instanceData = ExtraDataList_GetInstanceData((uint64_t)(*(uint64_t *)(arActor + 0x100)));
    value3 = (char)((*reinterpret_cast<const StoredCallback1*>((*(int64_t *)(arActor + 0x50) + 8)))((uint64_t)(arActor + 0x50), (uint64_t)(value2), (uint64_t)(instanceData)));
    if (value3 != '\0') {
      value3 = (char)(ActorUtils_IsRobot((uint64_t)(arActor)));
      if (value3 == '\0') {
        return 1;
      }
    }
  }
  return 0;
}
}   // namespace ns_ActorUtils_PlayerCanStimpak

// @f4 0x140ca5450  game/misc/ActorUtils.cpp:93
namespace ns_ActorUtils_IsRobot {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
uint64_t BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
uint64_t ExtraDataList_GetInstanceData(uint64_t);

uint8_t ActorUtils_IsRobot(int64_t arActor)

{
  int64_t value1;
  uint64_t instanceData;
  char value3;

  value1 = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
  value1 = *(int64_t *)(value1 + 0x850);
  if (value1 != 0) {
    instanceData = ExtraDataList_GetInstanceData((uint64_t)(*(uint64_t *)(arActor + 0x100)));
    value3 = (char)((*reinterpret_cast<const StoredCallback1*>((*(int64_t *)(arActor + 0x50) + 8)))((uint64_t)(arActor + 0x50), (uint64_t)(value1), (uint64_t)(instanceData)));
    if (value3 != '\0') {
      return 1;
    }
  }
  return 0;
}
}   // namespace ns_ActorUtils_IsRobot

// @f4 0x140ca54b0  game/misc/ActorUtils.cpp:102
namespace ns_ActorUtils_HasStimpaks {
struct TrackedForm;

// Virtual table of the tracked form; only the slot used here is named.
struct TrackedFormVtbl {
    void* earlierSlots[46];
    bool (*IsActive)(TrackedForm* form); // 170
};

// The globally tracked form.
struct TrackedForm {
    TrackedFormVtbl* vtable; // 00
    uint8_t unk08[0xc];               // 08
    uint32_t formID;                  // 14
};

extern TrackedForm* StimpakObject_pForm;
bool TESObjectREFR_HasObjectId(void* owner, uint32_t formID, void* extra);

// src: reasoned name (the tracked form is active and known to the owner)
bool IsTrackedFormActiveForOwner(void* arActor)
{
    TrackedForm* form = StimpakObject_pForm;
    if (form && form->vtable->IsActive(form) && TESObjectREFR_HasObjectId(arActor, form->formID, 0)) {
        return true;
    }
    return false;
}
}   // namespace ns_ActorUtils_HasStimpaks

// @f4 0x140ca5510  game/misc/ActorUtils.cpp:111
namespace ns_ActorUtils_PlayerHasHealObjectForTargetActor {
struct CheckContext;
struct CheckTarget;
struct SelectionManager;
struct SelectionForm;
struct SelectionFilter;

struct SelectionFilterDispatch
{
    void (*destroy)(SelectionFilter* filter);
    bool (*accept)(SelectionFilter* filter, SelectionForm* form, CheckTarget* target);
};

struct SelectionFilter
{
    const SelectionFilterDispatch* dispatch;
};

struct SelectionFormDispatch
{
    void (*operations[46])();
    bool (*isAvailable)(SelectionForm* form);
};

struct SelectionForm
{
    const SelectionFormDispatch* dispatch;
    const void* sourceFile;
    uint32_t flags;
    uint32_t id;
};

struct Actor
{
    uint8_t baseState[0x50];
    SelectionFilter filter;
    uint8_t filterState[0xa8];
    CheckContext* spExtraList;

    bool ActorUtils_PlayerHasHealObjectForTargetActor();
};

extern SelectionForm* KeywordPlayerCanStimpak_pForm;
extern SelectionForm* StimpakObject_pForm;
extern SelectionManager* pPlayer_2;

CheckTarget* ExtraDataList_GetInstanceData(CheckContext* context);
bool ActorUtils_IsRobot(Actor* check);
bool ActorUtils_PlayerCanRepairKit(Actor* check);
bool ActorUtils_HasRepairKits(SelectionManager* manager);
bool TESObjectREFR_HasObjectId(SelectionManager* manager, uint32_t formId, bool allowInactive);

bool Actor::ActorUtils_PlayerHasHealObjectForTargetActor()
{
    SelectionForm* candidate = KeywordPlayerCanStimpak_pForm;
    if (candidate)
    {
        CheckTarget* target = ExtraDataList_GetInstanceData(spExtraList);
        if (filter.dispatch->accept(&filter, candidate, target) && !ActorUtils_IsRobot(this))
        {
            SelectionForm* form = StimpakObject_pForm;
            SelectionManager* manager = pPlayer_2;
            if (form && form->dispatch->isAvailable(form) && TESObjectREFR_HasObjectId(manager, form->id, false))
            {
                return true;
            }
            return false;
        }
    }
    if (ActorUtils_PlayerCanRepairKit(this))
    {
        return ActorUtils_HasRepairKits(pPlayer_2);
    }
    return false;
}
}   // namespace ns_ActorUtils_PlayerHasHealObjectForTargetActor

// @f4 0x140ca55d0  game/misc/ActorUtils.cpp:128
namespace ns_ActorUtils_PlayerCanCommandHealTarget {
class AIProcess;
enum COMMAND_TYPE {};
class PlayerCharacter;
namespace ActorUtils { bool PlayerHasHealObjectForTargetActor(Actor const &); }
namespace ActorUtils { bool PlayerCanCommandHealTarget(Actor const & arActor); }
class AIProcess {
public:
    COMMAND_TYPE QCommandType();
};
class PlayerCharacter {
public:
    bool CloseEnoughForPlayerToActivate(TESObjectREFR const *) const;
};

extern uint8_t * pPlayer_2;

inline bool bit_26(uint32_t f) { return (f >> 26) & 1; }

inline uint8_t * acc_0x300_1(uint8_t *r) { return *(uint8_t * *)(r + 0x300); }

// src: PC_PDB_2019 0x140ca55d0
bool ActorUtils::PlayerCanCommandHealTarget(Actor const & arActor)
{
    uint8_t * a1 = (uint8_t *)&arActor;
    bool v1;
    uint32_t CVar2;

    v1 = ActorUtils::PlayerHasHealObjectForTargetActor(*(Actor const *)(a1));
    if ((v1) && ((*(uint32_t *)(a1 + 0x130) >> 0x11 & 0xf) - 7 <= 1)) {
        v1 = ((Actor *)(a1))->GetCanDoFavor(true);
        if ((v1) || (bit_26(*(uint32_t *)(a1 + 0x2d0)))) {
            v1 = ((PlayerCharacter *)(pPlayer_2))->CloseEnoughForPlayerToActivate((TESObjectREFR const *)(a1));
            if (v1) {
                CVar2 = ((uint32_t)(((AIProcess *)(acc_0x300_1((uint8_t *)(pPlayer_2))))->QCommandType()));
                if (CVar2 == 0) {
                    return true;
                }
            }
        }
    }
    return false;
}
}   // namespace ns_ActorUtils_PlayerCanCommandHealTarget

// @f4 0x140ca5660  game/misc/ActorUtils.cpp:141
namespace ns_ActorUtils_IsReconScopeTarget {
// The sub-object's vtable: slot 1 takes the payload and a flag.  src: reasoned name
struct SubVtbl {
    void* m_pad00;                                        // +0x00
    void (*slot1)(void* self, void* pPayload, uint32_t uFlags);  // +0x08
};

// The sub-object at +0x50.  src: reasoned name
struct SubObject {
    SubVtbl* m_pVtable;   // +0x00
};

// The object that owns the sub-object.  src: reasoned name
struct Actor {
    uint8_t m_pad00[0x50];
    SubObject m_kSub50;   // +0x50
};

// The world object returned by the lookup.  src: reasoned name
struct Target {
    uint8_t m_pad000[0xbf8];
    void* m_pFieldBF8;    // +0xbf8
};

// Looks the world object up.  src: traced callee
extern "C" Target* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(void* self);

// Forwards the payload to the sub-object's slot.  src: reasoned name
void ActorUtils_IsReconScopeTarget(Actor* arActor)
{
    Target* pTarget = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance(arActor);

    SubObject* pSub = &arActor->m_kSub50;
    pSub->m_pVtable->slot1(pSub, pTarget->m_pFieldBF8, 0);
}
}   // namespace ns_ActorUtils_IsReconScopeTarget

// @f4 0x140ca5690  game/misc/ActorUtils.cpp:149
namespace ns_ActorUtils_IsInRoboticsExpertCommandMode {
// ActorUtils_IsInRoboticsExpertCommandMode: asks the object's part at +0x50 (its virtual at +8) about the global in KeywordRoboticsExpertCommandMode_pForm and what
// ExtraDataList_GetInstanceData gives for the object's entry at +0x100; false when the global is not set. The object, its part, its
// entry and the global's type are private stand-ins in own words.

struct GlobalSubject;
struct ObjectEntry;
struct EntryValue;

extern GlobalSubject* KeywordRoboticsExpertCommandMode_pForm;

EntryValue* ExtraDataList_GetInstanceData(ObjectEntry* entry);

class TESObjectREFR
{
public:
    virtual void unknown000();
    virtual bool GetFormComponentType(GlobalSubject* subject, EntryValue* value);
};

struct Actor
{
    bool ActorUtils_IsInRoboticsExpertCommandMode();

    uint8_t unknown000[0x50];
    TESObjectREFR part;
    uint8_t unknown058[0xa8];
    ObjectEntry* spExtraList;
};

bool Actor::ActorUtils_IsInRoboticsExpertCommandMode()
{
    GlobalSubject* subject = KeywordRoboticsExpertCommandMode_pForm;
    if (subject)
    {
        EntryValue* value = ExtraDataList_GetInstanceData(spExtraList);
        if (part.GetFormComponentType(subject, value))
            return true;
    }
    return false;
}
}   // namespace ns_ActorUtils_IsInRoboticsExpertCommandMode

// @f4 0x140ca56f0  game/misc/ActorUtils.cpp:158
namespace ns_ActorUtils_PlayerCanRepairKit {
class Checker
{
public:
    virtual void Slot0();
    virtual bool Check(void* target, void* context);
};

class ExtraDataList;
class TESObjectREFR
{
public:
    bool ActorUtils_PlayerCanRepairKit();

    char pad00[0x50];
    Checker checker;      // 0x50
    char pad58[0x100 - 0x58];
    ExtraDataList* spExtraList;                   // 0x100
};

void* ExtraDataList_GetInstanceData(void* source);
bool ActorUtils_IsRobot(TESObjectREFR* owner);

extern void* KeywordPlayerCanRepairKit_pForm;

bool TESObjectREFR::ActorUtils_PlayerCanRepairKit()
{
    void* target = KeywordPlayerCanRepairKit_pForm;
    if (target)
    {
        void* context = ExtraDataList_GetInstanceData(spExtraList);
        if (checker.Check(target, context) && ActorUtils_IsRobot(this))
            return true;
    }
    return false;
}
}   // namespace ns_ActorUtils_PlayerCanRepairKit

// @f4 0x140ca5760  game/misc/ActorUtils.cpp:167
namespace ns_ActorUtils_HasRepairKits {
// src: reasoned (the current quest object: slot 46 says whether it is running, form id at 0x14)
class TESForm
{
public:
    virtual void Unk00();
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
    virtual bool IsRunning(); // slot 46

    uint8_t  unk08[0xC];
    uint32_t iFormID; // 0x14
};

extern TESForm* RepairKitObject_pForm;

// src: reasoned
struct TESObjectREFR
{
    bool ActorUtils_HasRepairKits();
    bool TESObjectREFR_HasObjectId(uint32_t formID, void* unused);
};

// Whether the reference belongs to the running current quest.
bool TESObjectREFR::ActorUtils_HasRepairKits()
{
    TESForm* quest = RepairKitObject_pForm;
    if (quest && quest->IsRunning() && TESObjectREFR_HasObjectId(quest->iFormID, NULL))
        return true;
    return false;
}
}   // namespace ns_ActorUtils_HasRepairKits

// @f4 0x140ca57c0  game/misc/ActorUtils.cpp:173
namespace ns_ActorUtils_HasHealObject {


class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class TESForm
{
public:
    virtual void v000(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void v028(); virtual void v030(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange(); virtual void FindInFileFast();
    virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile(); virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown();
    virtual void GetRandomAnim(); virtual void GetPlayable(); virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker();
    virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle(); virtual void QIsLODLandObject();
    virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadObjectBound();
    virtual void SavePreviewTransform(); virtual void LoadPreviewTransform();
    virtual bool IsBoundObject() const;

    uint8_t pad08[0x0c];
    uint32_t uiFormID;
};

class TESObjectREFR
{
public:
    uint8_t pad00[0x50];
    IKeywordFormBase KeywordForm;
    uint8_t pad58[0xa8];
    ExtraDataList* spExtraList;

    bool HasKeyword(const BGSKeyword* apKeyword) const
    {
        TBO_InstanceData* pInst = spExtraList->GetInstanceData();
        return KeywordForm.HasKeyword(apKeyword, pInst);
    }

    bool HasObjectId(uint32_t auiFormID, bool abCheckBase) const;
};

extern BGSKeyword* KeywordPlayerCanStimpak_pForm;
extern TESForm* StimpakObject_pForm;
extern BGSKeyword* KeywordPlayerCanRepairKit_pForm;
extern TESForm* RepairKitObject_pForm;

namespace ActorUtils
{
    bool IsRobot(const TESObjectREFR& arActor);

    // src: PC_PDB_2019 0x140ca57c0
    bool HasHealObject(const TESObjectREFR& arActor);
}

// src: PC_PDB_2019 0x140ca57c0
bool ActorUtils::HasHealObject(const TESObjectREFR& arActor)
{
    bool bResult = false;
    BGSKeyword* pKwStimpak = KeywordPlayerCanStimpak_pForm;
    if (pKwStimpak && arActor.HasKeyword(pKwStimpak) && !IsRobot(arActor))
    {
        TESForm* pStimpak = StimpakObject_pForm;
        if (pStimpak && pStimpak->IsBoundObject() && arActor.HasObjectId(pStimpak->uiFormID, false))
        {
            bResult = true;
        }
    }
    if (!bResult)
    {
        BGSKeyword* pKwRepair = KeywordPlayerCanRepairKit_pForm;
        if (pKwRepair && arActor.HasKeyword(pKwRepair) && IsRobot(arActor))
        {
            TESForm* pKit = RepairKitObject_pForm;
            if (pKit && pKit->IsBoundObject() && arActor.HasObjectId(pKit->uiFormID, false))
            {
                bResult = true;
            }
        }
    }
    return bResult;
}
}   // namespace ns_ActorUtils_HasHealObject

// @f4 0x140ca58f0  game/misc/ActorUtils.cpp:188
namespace ns_ActorUtils_GetHealObjectForTarget {
struct ConditionTester
{
    virtual void Destroy();
    virtual bool Test(void* form, void* target);
};

class ExtraDataList;
struct TESObjectREFR
{
    char header[0x50];
    ConditionTester tester;
    char body[0xa8];
    ExtraDataList* spExtraList;
};

void* ExtraDataList_GetInstanceData(void* reference);
bool ActorUtils_IsRobot(TESObjectREFR* owner);
bool ActorUtils_HasStimpaks(void* owner);
bool ActorUtils_HasRepairKits(void* owner);

extern void* KeywordPlayerCanStimpak_pForm;
extern void* KeywordPlayerCanRepairKit_pForm;
extern void* pPlayer_2;
extern void* StimpakObject_pForm;
extern void* RepairKitObject_pForm;

void* ActorUtils_GetHealObjectForTarget(TESObjectREFR* arActor, bool abFinish)
{
    void* firstForm = KeywordPlayerCanStimpak_pForm;
    if (firstForm)
    {
        void* target = ExtraDataList_GetInstanceData(arActor->spExtraList);
        if (arActor->tester.Test(firstForm, target) && !ActorUtils_IsRobot(arActor))
        {
            if ((abFinish && ActorUtils_HasStimpaks(arActor)) || (!abFinish && ActorUtils_HasStimpaks(pPlayer_2)))
            {
                return StimpakObject_pForm;
            }
        }
    }
    void* secondForm = KeywordPlayerCanRepairKit_pForm;
    if (secondForm)
    {
        void* target = ExtraDataList_GetInstanceData(arActor->spExtraList);
        if (arActor->tester.Test(secondForm, target) && ActorUtils_IsRobot(arActor))
        {
            if ((abFinish && ActorUtils_HasRepairKits(arActor)) || (!abFinish && ActorUtils_HasRepairKits(pPlayer_2)))
            {
                return RepairKitObject_pForm;
            }
        }
    }
    return nullptr;
}
}   // namespace ns_ActorUtils_GetHealObjectForTarget

// @f4 0x140ca5a10  game/misc/ActorUtils.cpp:208
namespace ns_ActorUtils_IsIncorrectHealObject {
// ActorUtils::IsIncorrectHealObject: whether a heal item is the wrong kind for the actor (a stimpak on a robot,
// a robot repair kit on anyone else).

class TESBoundObject;


class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apInstanceData) const;
};

class TESObjectREFR
{
public:
    IKeywordFormBase& QKeywordFormBase() const { return *const_cast<IKeywordFormBase*>(reinterpret_cast<const IKeywordFormBase*>(reinterpret_cast<const char*>(this) + 0x50)); }
    ExtraDataList* QExtraList() const { return *reinterpret_cast<ExtraDataList* const*>(reinterpret_cast<const char*>(this) + 0x100); }
    __forceinline bool HasKeyword(const BGSKeyword* apKeyword) const { return QKeywordFormBase().HasKeyword(apKeyword, QExtraList()->GetInstanceData()); }
};

class Actor : public TESObjectREFR
{
};

extern TESBoundObject* StimpakObject_pForm;   // the stimpak
extern Actor* TESObjectREFR_pPlayerRefr;            // the actor allowed any heal item
extern TESBoundObject* RepairKitObject_pForm;   // the robot repair kit
extern BGSKeyword* KeywordPlayerCanRepairKit_pForm;       // the robot actor-type keyword

namespace ActorUtils
{
    bool IsIncorrectHealObject(const TESBoundObject& arItemToEquip, const Actor& arActor);
    bool PlayerCanStimpak(const TESObjectREFR& arRef);
    bool IsRobot(const TESObjectREFR& arRef);

    __forceinline int IsRobotWithKeyword(const TESObjectREFR& arRef)
    {
        const BGSKeyword* pKeyword = KeywordPlayerCanRepairKit_pForm;
        if (!pKeyword)
            return false;
        TBO_InstanceData* pInstance = arRef.QExtraList()->GetInstanceData();
        if (arRef.QKeywordFormBase().HasKeyword(pKeyword, pInstance) && IsRobot(arRef))
            return true;
        return false;
    }
}

// src: PC_PDB_2019 0x140ca5a10
bool ActorUtils::IsIncorrectHealObject(const TESBoundObject& arItemToEquip, const Actor& arActor)
{
    if (&arItemToEquip == StimpakObject_pForm)
    {
        if (&arActor != TESObjectREFR_pPlayerRefr && !PlayerCanStimpak(arActor))
            return true;
    }
    else if (&arItemToEquip == RepairKitObject_pForm)
    {
        return (unsigned char)IsRobotWithKeyword(arActor) ? false : true;
    }
    return false;
}
}   // namespace ns_ActorUtils_IsIncorrectHealObject

// @f4 0x140ca5ac0  game/misc/ActorUtils.cpp:228
namespace ns_ActorUtils_GetBodyPart3D_Actor {
char* Actor_GetBodyPartData(char*);
void ActorUtils_GetBodyPart3D_BGSBodyPartData(char*, char*, char*, uint8_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ActorUtils_GetBodyPart3D_Actor(char* arActor, char* arePart, bool abCheckFirst, bool abTarget)
{
    char* value1 = *reinterpret_cast<char**>(arActor);
    char* result2 = (*reinterpret_cast<char* (***)(char*, uint8_t)>(arActor))[139](arActor, abCheckFirst);
    if (result2 != 0) {
        char* result3 = Actor_GetBodyPartData(arActor);
        ActorUtils_GetBodyPart3D_BGSBodyPartData(result3, result2, arePart, abTarget);
    }
}
}   // namespace ns_ActorUtils_GetBodyPart3D_Actor

// @f4 0x140ca5b30  game/misc/ActorUtils.cpp:239
namespace ns_ActorUtils_GetBodyPart3D_Actor_NiAVObject {
extern "C" void* Actor_GetBodyPartData(void* self);
extern "C" void ActorUtils_GetBodyPart3D_BGSBodyPartData(void* a, void* b, void* c, uint8_t d);

extern "C" void ActorUtils_GetBodyPart3D_Actor_NiAVObject(void* arActor, void* ar3D, void* arePart, bool abTarget)
{
    void* r = Actor_GetBodyPartData(arActor);
    ActorUtils_GetBodyPart3D_BGSBodyPartData(r, ar3D, arePart, abTarget);
}
}   // namespace ns_ActorUtils_GetBodyPart3D_Actor_NiAVObject

// @f4 0x140ca5b80  game/misc/ActorUtils.cpp:256
namespace ns_ActorUtils_GetAttackAction_Actor {
struct RefCounted
{
    void** vtable;
    long count;
};

struct LocalState
{
    void* field00;
    RefCounted* field08;
    void* field10;
    RefCounted* field18;
};
void BGSObjectInstance_ctor_TESForm(void*,uint32_t,uint32_t);
uint32_t* Actor_GetWeaponEquipIndex(void* self, void* extra, LocalState* state);
void* Actor_GetCurrentWeapon(void* self, void* out, uint32_t code);
int ActorUtils_GetAttackAction_BGSObjectInstanceT(void* object);

int ActorUtils_GetAttackAction_Actor(void* arActor)
{
    LocalState state;
    uint64_t extra;

    BGSObjectInstance_ctor_TESForm((void*)&state, 0, 0);

    uint32_t* result = Actor_GetWeaponEquipIndex(arActor, &extra, &state);
    uint32_t code = *result;

    void* object = Actor_GetCurrentWeapon(arActor, &state.field10, code);
    int status = ActorUtils_GetAttackAction_BGSObjectInstanceT(object);

    RefCounted* first = state.field18;
    if (first != 0)
    {
        if (_InterlockedDecrement(&first->count) == 0)
            delete reinterpret_cast<TBO_InstanceData*>(first);
    }

    RefCounted* second = state.field08;
    if (second != 0)
    {
        if (_InterlockedDecrement(&second->count) == 0)
            delete reinterpret_cast<TBO_InstanceData*>(second);
    }

    return status;
}
}   // namespace ns_ActorUtils_GetAttackAction_Actor

// @f4 0x140ca5c10  game/misc/ActorUtils.cpp:264
namespace ns_ActorUtils_GetAttackAction_BGSObjectInstanceT {

class BGSObjectInstance
{
public:
    TESForm* object;
    TBO_InstanceData* instanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

class TESObjectWEAP
{
public:
    enum WEAPON_TYPE
    {
        kGun = 9
    };

    enum WEAPON_FLAGS
    {
        kChargingAttackBit = 9,
        kHoldInputToPowerBit = 11,
        kAutomaticBit = 15
    };

    class InstanceData
    {
    public:
        uint64_t unk000;
        uint64_t SourceFiles_pArray;
        uint64_t unk010;
        uint64_t unk018;
        uint64_t unk020;
        uint64_t unk028;
        uint64_t unk030;
        uint64_t ObjectTemplate_ItemA_pBuffer;
        uint64_t unk040;
        uint64_t unk048;
        uint64_t unk050;
        uint64_t PreviewTransform_pTransform;
        uint64_t SoundTagComponent;
        uint64_t unk068;
        uint64_t strFullName_StringData_pData;
        uint64_t unk078;
        uint64_t cModel_pData;
        uint64_t pTexturesA;
        uint64_t pMaterialsA;
        uint64_t pAddonsA;
        uint64_t unk0A0;
        uint64_t pSwapForm;
        uint64_t unk0B0;
        uint64_t unk0B8;
        uint64_t TextureName_pData;
        uint64_t unk0C8;
        uint64_t pFormEnchanting;
        uint64_t unk0D8;
        uint64_t unk0E0;
        uint64_t pData;
        uint64_t unk0F0;
        uint64_t pEquipSlot;
        uint64_t unk100;
        uint64_t unk108;
        uint32_t flags;
        uint32_t unk114;
        uint32_t unk118;
        uint32_t unk11C;
        uint32_t unk120;
        uint32_t unk124;
        uint32_t unk128;
        uint32_t unk12C;
        uint32_t unk130;
        uint8_t unk134;
        uint8_t unk135;
        uint8_t unk136;
        int8_t type;
    };

    uint64_t unk000;
    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk068;
    uint64_t strFullName_StringData_pData;
    uint64_t unk078;
    uint64_t cModel_pData;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unk0A0;
    uint64_t pSwapForm;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t TextureName_pData;
    uint64_t unk0C8;
    uint64_t pFormEnchanting;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t pData;
    uint64_t unk0F0;
    uint64_t pEquipSlot;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t pBlockBashImpactDataSet;
    uint64_t pAltBlockMaterialType;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t pKeywordsA;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t pInstanceNamingRules;
    InstanceData weaponData;
};

namespace ActorUtils
{
    inline bool HasWeaponFlag(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, uint32_t aBit)
    {
        const TESObjectWEAP::InstanceData* data = (const TESObjectWEAP::InstanceData*)arWeapon.instanceData;
        if (data)
            return ((data->flags >> aBit) & 1) != 0;
        return ((((const TESObjectWEAP*)arWeapon.object)->weaponData.flags >> aBit) & 1) != 0;
    }

    int GetAttackAction(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
}

// src: PC_PDB_2019 0x140ca5c10
int ActorUtils::GetAttackAction(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
    int action = 0x25;
    const TESObjectWEAP* weapon = (const TESObjectWEAP*)arWeapon.object;
    if (weapon)
    {
        int8_t type = weapon->weaponData.type;
        // Melee types run from -1 (none) to 6 (two-handed axe); everything above is ranged.
        if ((unsigned int)(type + 1) > 7)
        {
            if (HasWeaponFlag(arWeapon, TESObjectWEAP::kHoldInputToPowerBit))
                return 0x73;
            if (HasWeaponFlag(arWeapon, TESObjectWEAP::kChargingAttackBit))
                return 0x72;
            if (HasWeaponFlag(arWeapon, TESObjectWEAP::kAutomaticBit))
                return 0x74;
            if (type == TESObjectWEAP::kGun)
                action = 0x71;
        }
    }
    return action;
}
}   // namespace ns_ActorUtils_GetAttackAction_BGSObjectInstanceT

// @f4 0x140ca5cc0  game/misc/ActorUtils.cpp:291
namespace ns_ActorUtils_GetKeywordForType {
extern "C" void BSTArray_BGSKeyword_BSTArrayHeapAllocator_ForEach_lambda_006c0694(void* self, void* arg);
extern "C" uint8_t BGSKeyword_pTypedKeywordsA;

struct Cls {
    void* ptr;
    void* out;
};

extern "C" void* ActorUtils_GetKeywordForType(void* self, int aeType)
{
    void* result = nullptr;
    Cls local;
    local.ptr = self;
    local.out = &result;
    if (aeType < BGSKeyword::TYPE_COUNT) {
        uint8_t* table = &BGSKeyword_pTypedKeywordsA + static_cast<int64_t>(aeType) * 0x18;
        BSTArray_BGSKeyword_BSTArrayHeapAllocator_ForEach_lambda_006c0694(table, &local);
        return result;
    }
    return nullptr;
}
}   // namespace ns_ActorUtils_GetKeywordForType

// @f4 0x140ca5d20  game/misc/ActorUtils.cpp:311
namespace ns_ActorUtils_ChangeAnimArchetype {

// The value AIProcess::SetArchetypeChangeType takes; 2 = the anim archetype changed.
enum ArchetypePendingChangeType : unsigned char {};

// IKeywordFormBase's virtual functions (slot 1 is HasKeyword).
class KeywordFormInterface {
public:
    virtual ~KeywordFormInterface();
    virtual bool HasKeyword(const BGSKeyword *apKeyword, const void *apInstanceData) const;
};

void TESObjectREFR_AddKeyword(TESObjectREFR &arRefr, const BGSKeyword *apKeyword);                       // TESObjectREFR::AddKeyword
void TESObjectREFR_RemoveKeyword(TESObjectREFR &arRefr, const BGSKeyword *apKeyword);                       // TESObjectREFR::RemoveKeyword
void BSTArray_BGSKeyword_BSTArrayHeapAllocator_ForEach_lambda_006c0694(BSTArray<BGSKeyword *, BSTArrayHeapAllocator> &arArray, void *apFunctor);
void ActorSounds_UpdateAwakeSound(Actor &arActor);                                                          // ActorSounds::UpdateAwakeSound
void Actor_HandleDefaultAnimationsSwitch(Actor &arActor);                                                          // Actor::HandleDefaultAnimationsSwitch
void Actor_HandleItemEquip(Actor &arActor, bool abAllowCulling);                                      // Actor::HandleItemEquip
void Actor_OnArchetypeChanged(Actor &arActor, const BSFixedString &arName);                              // Actor::OnArchetypeChanged
void AIProcess_SetArchetypeChangeType(AIProcess &arProcess, const ArchetypePendingChangeType &aeChange);          // AIProcess::SetArchetypeChangeType
BSFixedString &BSFixedString_ctor_char(BSFixedString &arString, const char *apChars);                   // BSFixedString::BSFixedString
void BSFixedString_dtor(BSFixedString &arString);                                                   // BSFixedString::~BSFixedString

namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

extern BSTArray<BGSKeyword *, BSTArrayHeapAllocator> BGSKeyword_pTypedKeywordsA_7_pBuffer;

// TESObjectREFR's bytes below its keyword form: TESForm up to 0x20 and the bases that follow it.
// The keyword form itself (IKeywordFormBase) starts at 0x50 and has its own vftable there.
class ActorBelowKeywords {
public:
    virtual ~ActorBelowKeywords();
    unsigned char pad_0008[0x48];
};

class ActorKeywordForm : public ActorBelowKeywords, public KeywordFormInterface {
};

struct FindOwnedKeyword {
    Actor *pActor;
    BGSKeyword **ppFound;
    BSContainer::ForEachResult operator()(BGSKeyword *apKeyword) const
    {
        if (apKeyword && apKeyword->GetFormEditorID() && reinterpret_cast<ActorKeywordForm *>(pActor)->HasKeyword(apKeyword, nullptr)) {
            *ppFound = apKeyword;
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
};

static __forceinline BGSKeyword **FirstItem()
{
    return BGSKeyword_pTypedKeywordsA_7_pBuffer.size == 0 ? 0 : static_cast<BGSKeyword **>(BGSKeyword_pTypedKeywordsA_7_pBuffer.data);
}

static __forceinline BGSKeyword **EndItem()
{
    return BGSKeyword_pTypedKeywordsA_7_pBuffer.size == 0 ? 0 : static_cast<BGSKeyword **>(BGSKeyword_pTypedKeywordsA_7_pBuffer.data) + BGSKeyword_pTypedKeywordsA_7_pBuffer.size;
}

// The game calls ForEach out of line for the first search and has it inlined in the loop.
static __forceinline BGSKeyword *FindArchetype(Actor &arActor)
{
    BGSKeyword *pFound = 0;
    FindOwnedKeyword finder = { &arActor, &pFound };
    BSTArray_BGSKeyword_BSTArrayHeapAllocator_ForEach_lambda_006c0694(BGSKeyword_pTypedKeywordsA_7_pBuffer, &finder);
    return pFound;
}

static __forceinline BGSKeyword *FindArchetypeInline(Actor &arActor)
{
    BGSKeyword *pFound = 0;
    FindOwnedKeyword finder = { &arActor, &pFound };
    BGSKeyword **ppItem = FirstItem();
    BGSKeyword **ppEnd = EndItem();
    for (; ppItem != ppEnd; ++ppItem) {
        if (finder(*ppItem) == BSContainer::Stop)
            break;
    }
    return pFound;
}

namespace ActorUtils {
bool ChangeAnimArchetype(Actor &arActor, const BGSKeyword *apKeyword);
}

// src: PC_PDB_2019 0x140ca5d20
bool ActorUtils::ChangeAnimArchetype(Actor &arActor, const BGSKeyword *apKeyword)
{
    bool bResult = false;
    if (!apKeyword || !reinterpret_cast<ActorKeywordForm *>(&arActor)->HasKeyword(apKeyword, nullptr)) {
        BGSKeyword *pCurrent = FindArchetype(arActor);
        BGSKeyword *pPrevious = 0;
        while (pCurrent && pCurrent != pPrevious) {
            TESObjectREFR_RemoveKeyword(arActor, pCurrent);
            pPrevious = pCurrent;
            pCurrent = FindArchetypeInline(arActor);
        }

        if (apKeyword) {
            TESObjectREFR_AddKeyword(arActor, apKeyword);
            BSFixedString name;
            Actor_OnArchetypeChanged(arActor, BSFixedString_ctor_char(name, apKeyword->GetFormEditorID()));
            BSFixedString_dtor(name);
        }
        ActorSounds_UpdateAwakeSound(arActor);
        if (arActor.pCurrentProcess) {
            ArchetypePendingChangeType eChange = ArchetypePendingChangeType(2);
            AIProcess_SetArchetypeChangeType(*arActor.pCurrentProcess, eChange);
        }
        Actor_HandleDefaultAnimationsSwitch(arActor);
        Actor_HandleItemEquip(arActor, false);
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_ActorUtils_ChangeAnimArchetype

// @f4 0x140ca5ed0  game/misc/ActorUtils.cpp:353
namespace ns_ActorUtils_ChangeAnimFlavor {
class Actor;
class AIProcess;


class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword *apKeyword, const TBO_InstanceData *apData) const;
};

enum ArchetypePendingChangeType : unsigned char {};

class AIProcess {
public:
    void SetArchetypeChangeType(const ArchetypePendingChangeType &aeAnimArchetypeChangeType);
};

// The bases of TESObjectREFR between TESForm (0x20) and IKeywordFormBase (0x50), as one block.
class TESObjectREFRBases {
public:
    virtual ~TESObjectREFRBases();
    unsigned char pad_0008[0x28];
};

class TESObjectREFR : public TESForm, public TESObjectREFRBases, public IKeywordFormBase {
public:
    void RemoveKeyword(const BGSKeyword *apKeyword);
    void AddKeyword(const BGSKeyword *apKeyword);
};

class Actor : public TESObjectREFR {
public:
    unsigned char pad_0058[0x300 - 0x58];
    AIProcess *pCurrentProcess;
    void HandleDefaultAnimationsSwitch();
    void HandleItemEquip(bool aAllowCulling);
};

namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct Iterator {
        T *pItem;
        Iterator(T *apItem) : pItem(apItem) {}
        T &operator*() const { return *pItem; }
        Iterator &operator++() { ++pItem; return *this; }
        bool operator!=(const Iterator &arOther) const { return pItem != arOther.pItem; }
    };
    Iterator begin() const { return Iterator(size == 0 ? 0 : static_cast<T *>(data)); }
    Iterator end() const { return Iterator(size == 0 ? 0 : static_cast<T *>(data) + size); }
    template <class F>
    BSContainer::ForEachResult ForEach(const F &arFunctor) const;
};

extern BSTArray<BGSKeyword *, BSTArrayHeapAllocator> BGSKeyword_pTypedKeywordsA_13_pBuffer;

struct FindOwnedKeyword {
    Actor *pActor;
    BGSKeyword **ppFound;
    BSContainer::ForEachResult operator()(BGSKeyword *apKeyword) const
    {
        if (apKeyword && apKeyword->GetFormEditorID() && pActor->HasKeyword(apKeyword, 0)) {
            *ppFound = apKeyword;
            return BSContainer::Stop;
        }
        return BSContainer::Continue;
    }
};

// The game calls ForEach out of line for the first search and has it inlined in the loop.
static __forceinline BGSKeyword *FindArchetype(Actor &arActor)
{
    BGSKeyword *pFound = 0;
    FindOwnedKeyword finder = { &arActor, &pFound };
    BGSKeyword_pTypedKeywordsA_13_pBuffer.ForEach(finder);
    return pFound;
}

static __forceinline BGSKeyword *FindArchetypeInline(Actor &arActor)
{
    BGSKeyword *pFound = 0;
    FindOwnedKeyword finder = { &arActor, &pFound };
    for (BSTArray<BGSKeyword *, BSTArrayHeapAllocator>::Iterator it = BGSKeyword_pTypedKeywordsA_13_pBuffer.begin(), itEnd = BGSKeyword_pTypedKeywordsA_13_pBuffer.end(); it != itEnd; ++it) {
        if (finder(*it) == BSContainer::Stop)
            break;
    }
    return pFound;
}

namespace ActorUtils {
bool ChangeAnimFlavor(Actor &arActor, const BGSKeyword *apKeyword);
}

// src: PC_PDB_2019 0x140ca5ed0
bool ActorUtils::ChangeAnimFlavor(Actor &arActor, const BGSKeyword *apKeyword)
{
    bool bResult = false;
    if (!apKeyword || !arActor.HasKeyword(apKeyword, 0)) {
        BGSKeyword *pCurrent = FindArchetype(arActor);
        BGSKeyword *pPrevious = 0;
        while (pCurrent && pCurrent != pPrevious) {
            arActor.RemoveKeyword(pCurrent);
            pPrevious = pCurrent;
            pCurrent = FindArchetypeInline(arActor);
        }

        if (apKeyword)
            arActor.AddKeyword(apKeyword);
        if (arActor.pCurrentProcess)
            arActor.pCurrentProcess->SetArchetypeChangeType(ArchetypePendingChangeType(1));
        arActor.HandleDefaultAnimationsSwitch();
        arActor.HandleItemEquip(false);
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_ActorUtils_ChangeAnimFlavor

// @f4 0x140ca63f0  game/misc/ActorUtils.cpp:599
namespace ns_ActorUtils_CanAlterActorValue {
struct ActorValueInfo;
struct Actor;
struct Object3;

struct ActorValueInfo
{
    uint8_t pad0[0x170];
    int eAVType; // +0x170
};

struct Actor
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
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
    virtual void vf50();
    virtual void vf51();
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
    virtual void vf76();
    virtual void vf77();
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
    virtual void vf112();
    virtual void vf113();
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
    virtual void vf139();
    virtual void vf140();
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
    virtual void vf161();
    virtual void vf162();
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
    virtual void vf179();
    virtual void vf180();
    virtual void vf181();
    virtual void vf182();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual unsigned char IsDead(unsigned char);
};

struct Object3
{
    uint8_t pad0[0x128];
    void* m128; // +0x128
    uint8_t pad130[0xd8];
    void* m208; // +0x208
};

Object3* BSTSingletonImplicit_ActorValue_QInstance();
unsigned char ActorUtils_IsConditionDismembered(void*, void*);

bool ActorUtils_CanAlterActorValue(Actor& arActor, ActorValueInfo* arInfo)
{
    if (arInfo->eAVType == 5)
    {
        if (arActor.IsDead(1) == 0)
        {
            if (arInfo != BSTSingletonImplicit_ActorValue_QInstance()->m128 && arInfo != BSTSingletonImplicit_ActorValue_QInstance()->m208)
            {
                return ((ActorUtils_IsConditionDismembered(&arActor, arInfo)) == 0);
            }
            if ((ActorUtils_IsConditionDismembered(&arActor, BSTSingletonImplicit_ActorValue_QInstance()->m128)) != 0 || (ActorUtils_IsConditionDismembered(&arActor, BSTSingletonImplicit_ActorValue_QInstance()->m208)) != 0)
            {
                return false;
            }
        }
    }
    return true;
}
}   // namespace ns_ActorUtils_CanAlterActorValue

// @f4 0x140ca64b0  game/misc/ActorUtils.cpp:620
namespace ns_ActorUtils_IsConditionDismembered {

struct Actor
{
    bool (**unk00)(Actor*, bool);
    uint8_t unk08[0xf8];
    ExtraDataList* spExtraList;
};

struct Limb
{
    uint8_t unk00[0x24];
    uint8_t limb;
};

struct ExtraDismemberedLimbs
{
    uint8_t unk00[0x20];
    Limb** DismemberedLimbs_pBuffer;
    uint8_t unk28[8];
    uint32_t DismemberedLimbs_iSize;
};

struct Match
{
    uint8_t unk00[0x100];
    const void* bound;
};

extern Actor* TESObjectREFR_pPlayerRefr;

extern "C" ExtraDismemberedLimbs* ExtraDataList_GetDismembermentExtra(const ExtraDataList* list);
extern "C" bool ExtraDataList_RemoveDismembermentExtra(ExtraDataList* list);
extern "C" void* Actor_GetBodyPartData(Actor* owner);
extern "C" Match* BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(void* source, uint8_t limb);

bool ActorUtils_IsConditionDismembered(Actor* arActor, const void* arCondition)
{
    bool found = false;
    ExtraDismemberedLimbs* limbData = ExtraDataList_GetDismembermentExtra(arActor->spExtraList);
    if (limbData != 0)
    {
        if (arActor == TESObjectREFR_pPlayerRefr && !arActor->unk00[192](arActor, false))
        {
            ExtraDataList_RemoveDismembermentExtra(arActor->spExtraList);
        }
        else if (limbData->DismemberedLimbs_iSize > 0)
        {
            void* source = Actor_GetBodyPartData(arActor);
            if (source != 0)
            {
                for (uint32_t i = 0; i < limbData->DismemberedLimbs_iSize && !found; ++i)
                {
                    Limb* limb = limbData->DismemberedLimbs_pBuffer[i];
                    Match* match = BGSBodyPartData_GetBodyPart_BGSBodyPartDefs(source, limb->limb);
                    found = match != 0 && match->bound == arCondition;
                }
            }
        }
    }
    return found;
}
}   // namespace ns_ActorUtils_IsConditionDismembered

// @f4 0x140ca6740  game/misc/ActorUtils.cpp:717
namespace ns_ActorUtils_GetDrawnWeaponWeight {
struct Actor
{
    uint8_t unknown000[0x134];
    uint32_t unknown134;
    uint8_t unknown138[0x1c8];
    AIProcess* pCurrentProcess;
};

void AIProcess_ForEachEquippedItem_lambda_ee49d3d5(void* target, uint8_t index, float*** result);

float ActorUtils_GetDrawnWeaponWeight(const Actor& object)
{
    float result = 0.0f;
    if (object.pCurrentProcess != 0)
    {
        int32_t state = (object.unknown134 >> 1) & 7;
        if (state >= 3)
        {
            float* value = &result;
            float** values = &value;
            AIProcess_ForEachEquippedItem_lambda_ee49d3d5(object.pCurrentProcess, 0x2b, &values);
        }
    }
    return result;
}
}   // namespace ns_ActorUtils_GetDrawnWeaponWeight

// @f4 0x140ca6aa0  game/misc/ActorUtils.cpp:853
namespace ns_ActorUtils_GetActorBoundLocation {
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A() {}
    explicit NiPoint3A(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
    }
    void SetVector(__m128 point) { _mm_store_ps(&x, point); }
    __m128 GetVector() const { return _mm_load_ps(&x); }
};

class TESObjectREFR {
public:
    float GetScale() const;
    const NiPoint3A& GetPosition() const { return position; }

    const NiPoint3& QueryBoundMax(NiPoint3& result) const { return dispatch->getBoundMax(this, result); }
    const NiPoint3& QueryBoundMin(NiPoint3& result) const { return dispatch->getBoundMin(this, result); }

private:
    struct Dispatch {
        void* precedingBounds[0x498 / sizeof(void*)];
        const NiPoint3& (*getBoundMin)(const TESObjectREFR*, NiPoint3&);
        const NiPoint3& (*getBoundMax)(const TESObjectREFR*, NiPoint3&);
    };
    const Dispatch* dispatch;
    unsigned char precedingPosition[0xc8];
    NiPoint3A position;
};

class Actor : public TESObjectREFR {
public:
    NiPoint3& GetActorRotation(NiPoint3& rotation) const;
};

namespace ActorUtils {
void ApplyActorRotation(const NiPoint3& rotation, NiPoint3& position);

// src: PC_PDB_2019 0x140ca6aa0
float GetActorBoundLocation(const Actor& arActor, NiPoint3& arBoundLocation)
{
    NiPoint3 bound;
    const NiPoint3A boundsMax(arActor.QueryBoundMax(bound));
    const NiPoint3A boundsMin(arActor.QueryBoundMin(bound));
    NiPoint3A centerOffset;
    const float scale = arActor.GetScale();
    const __m128 bottom = boundsMin.GetVector();
    const __m128 top = boundsMax.GetVector();
    const __m128 dimensions = _mm_sub_ps(top, bottom);
    const float width = _mm_cvtss_f32(dimensions);
    const float length = _mm_cvtss_f32(_mm_shuffle_ps(dimensions, dimensions, _MM_SHUFFLE(1, 1, 1, 1)));
    const float diameter = width > length ? width : length;
    centerOffset.SetVector(_mm_mul_ps(_mm_mul_ps(_mm_add_ps(top, bottom), _mm_set1_ps(0.5f)),
                               _mm_set1_ps(scale)));
    NiPoint3 actorRotation;
    ApplyActorRotation(arActor.GetActorRotation(actorRotation), centerOffset);
    centerOffset.z = 0.0f;
    const __m128 location = _mm_add_ps(arActor.GetPosition().GetVector(), centerOffset.GetVector());
    arBoundLocation.x = _mm_cvtss_f32(location);
    arBoundLocation.y = _mm_cvtss_f32(_mm_shuffle_ps(location, location, _MM_SHUFFLE(1, 1, 1, 1)));
    arBoundLocation.z = _mm_cvtss_f32(_mm_shuffle_ps(location, location, _MM_SHUFFLE(2, 2, 2, 2)));
    return diameter * 0.5f * scale;
}
}
}   // namespace ns_ActorUtils_GetActorBoundLocation

// @f4 0x140ca6d90  game/misc/ActorUtils.cpp:876
namespace ns_ActorUtils_ShouldRedressForObject {
struct TESBoundObject
{
    void* vtable;
    uint64_t SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

struct TESRace
{
    uint8_t ruleState[0x1c0];
    uint32_t Data_eShieldObject;
};

struct Actor
{
    uint8_t menuState[0x418];
    TESRace* pRace;
};

bool Actor_IsInActiveCombat(Actor* menu);
bool TESObjectARMO_GetShield(TESBoundObject* form, uint32_t keywordId);

bool ActorUtils_ShouldRedressForObject(Actor* arActor, TESBoundObject* arObject)
{
    if (Actor_IsInActiveCombat(arActor))
    {
        if (arObject->cFormType == 0x1d && !TESObjectARMO_GetShield(arObject, arActor->pRace->Data_eShieldObject))
            return true;
    }
    else
    {
        const uint32_t formType = arObject->cFormType;
        if (formType == 29 || formType == 34 || formType == 43 || formType == 44)
            return true;
    }
    return false;
}
}   // namespace ns_ActorUtils_ShouldRedressForObject

// @f4 0x140ca7020  game/misc/ActorUtils.cpp:1026
namespace ns_ActorUtils_FixupCollisionForLandedFlyingActor {
// ActorUtils_FixupCollisionForLandedFlyingActor: when the character is eligible and has a free controller, tries to move it to
// its current position scaled into world units; on failure flags it (0x20000) and returns
// false. Returns true in every other case.

extern __m128 vHk2BSScaleSC_ActorUtils;

struct MoveFlags
{
    unsigned char a;
    unsigned char b;
    unsigned char c;
    unsigned char d;
    unsigned char e;
};

struct MoveController
{
    int hknpCharacterContext_getState();
};

class Actor
{
public:
    bool ActorUtils_FixupCollisionForLandedFlyingActor();
    bool Actor_DoesFly();
    Actor* Actor_GetCharController();
    bool bhkCharacterController_CheckGoodPos(__m128* a_position, MoveFlags* a_flags, int a_unk);

    virtual void Unk_00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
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
    virtual void InitPhysicsSystemImpl();
    virtual __m128* GetPosition(__m128* a_out, bool a_world);

    unsigned char pad08[0x298];
    MoveController controller;
    unsigned char pad2a1[0x5f];
    unsigned int flags;
};

bool Actor::ActorUtils_FixupCollisionForLandedFlyingActor()
{
    if (Actor_DoesFly()) {
        Actor* actor = Actor_GetCharController();
        if (actor && actor->controller.hknpCharacterContext_getState() == 0) {
            MoveFlags checkParam;
            checkParam.a = 0;
            checkParam.b = 0;
            checkParam.c = 1;
            checkParam.d = 1;
            checkParam.e = 0;
            __m128 position;
            actor->GetPosition(&position, true);
            __m128 controllerPos = _mm_mul_ps(vHk2BSScaleSC_ActorUtils, position);
            if (!actor->bhkCharacterController_CheckGoodPos(&controllerPos, &checkParam, 0)) {
                actor->flags |= 0x20000;
                return false;
            }
        }
    }
    return true;
}
}   // namespace ns_ActorUtils_FixupCollisionForLandedFlyingActor

// @f4 0x140ca7130  game/misc/ActorUtils.cpp:987
namespace ns_ActorUtils_ArmorRatingVisitorBase_operator_call {

class TBO_InstanceData {
public:
  virtual void DeleteThis(unsigned int auiFlags) throw();
  volatile long uiRefCount;
  char cData[0x48];
  unsigned short usRating;
};

class TESObjectARMO {
public:
  void *vtbl;
  char cFormData[0x12];
  unsigned char cFormType;
  char cArmorData[0x289];
  unsigned short usRating;
};

class BGSInventoryItem {
public:
  class Stack {
  public:
    char cRefCount[0x10];
    Stack *spNextStack;
    ExtraDataList *spExtra;
    unsigned int uiCount;
    unsigned short usFlags;
    ExtraDataList *GetExtra() const { return spExtra; }
    bool IsEquipped() const { return (usFlags & 7) != 0; }
  };
  TESObjectARMO *pObject;
  Stack *spStackData;
  template <class Visitor> void VisitStacks(Visitor &arVisitor) const {
    const Stack *pStack = spStackData;
    bool bMore;
    do {
      if (!pStack)
        break;
      bMore = arVisitor(pStack);
      pStack = pStack->spNextStack;
    } while (bMore);
  }
};

class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *pData = spInstanceData;
    if (pData && _InterlockedDecrement(&pData->uiRefCount) == 0)
      pData->DeleteThis(1);
  }
};

extern const BGSInventoryItem::Stack *BGSInventoryItem_GetStackAt(const BGSInventoryItem *self, unsigned int auiIndex) throw();
extern TBO_InstanceData *ExtraDataList_GetInstanceData(const ExtraDataList *self) throw();
extern float ExtraDataList_GetHealthPerc(const ExtraDataList *self) throw();
extern float GamePlayFormulas_CalculateItemHealthArmorBonus(float afItemHealth, const TESObjectARMO *apArmor, const TBO_InstanceData *apData) throw();
extern bool BGSEntryPoint_HandleEntryPoint(int aeEntryPoint, Actor *apActor, ...) throw();

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace ActorUtils {
class ArmorRatingVisitorBase {
public:
  virtual bool ShouldVisit(const TESObjectARMO *apArmor);
  virtual void PostVisit(const TESObjectARMO *apArmor);
  bool CallShouldVisit(const TESObjectARMO *apArmor) throw() { return ShouldVisit(apArmor); }
  void CallPostVisit(const TESObjectARMO *apArmor) throw() { PostVisit(apArmor); }
  BSContainer::ForEachResult operator()(const BGSInventoryItem &arItem, unsigned int auiStackID);

  const Actor &rActor;
  float fRating;
  float fArmorPerks;
  bool bCheckEquipped;
};

// src: PC_PDB_2019 0x140ca7130
BSContainer::ForEachResult ArmorRatingVisitorBase::operator()(const BGSInventoryItem &arItem,
                                                              unsigned int auiStackID) {
  TESObjectARMO *pArmor = arItem.pObject;
  if (pArmor && pArmor->cFormType == 0x1d && CallShouldVisit(pArmor)) {
    const BGSInventoryItem::Stack *pcurrentStack = 0;
    if (auiStackID == 0xFFFFFFFF) {
      auto kFindStack = [&](const BGSInventoryItem::Stack *apStack) -> bool {
        pcurrentStack = (!bCheckEquipped || apStack->IsEquipped()) ? apStack : 0;
        return pcurrentStack == 0;
      };
      arItem.VisitStacks(kFindStack);
    } else {
      pcurrentStack = BGSInventoryItem_GetStackAt(&arItem, auiStackID);
    }
    TBO_InstanceData *pData = pcurrentStack ? ExtraDataList_GetInstanceData(pcurrentStack->spExtra) : 0;
    float fvalue = -1.0f;
    ExtraDataList *pExtra = arItem.spStackData->spExtra;
    float fHealth = ExtraDataList_GetHealthPerc(pExtra);
    float fBonus = GamePlayFormulas_CalculateItemHealthArmorBonus(fHealth > 1.0f ? fHealth : 1.0f, pArmor, ExtraDataList_GetInstanceData(pExtra));
    float fRaw = ((pData ? pData->usRating : pArmor->usRating) + fBonus) * fArmorPerks;
    float fRounded = (float)(int)fRaw;
    fvalue = fRounded - fRaw >= 0.0f ? fRounded : fRounded + 1.0f;
    Actor *pActor = const_cast<Actor *>(&rActor);
    BGSObjectInstance instance((TESForm *)pArmor, ExtraDataList_GetInstanceData(arItem.spStackData->GetExtra()));
    BGSEntryPoint_HandleEntryPoint(0x55, pActor, &instance, &fvalue);
    fRating += fvalue;
    CallPostVisit(pArmor);
  }
  return BSContainer::kContinue;
}
}
}   // namespace ns_ActorUtils_ArmorRatingVisitorBase_operator_call

// @f4 0x140ca7340  game/ai/AIProcess.h:1380
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int ActorUtils_lambda_a3416aed_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}

// @f4 0x140ca7370  game/ai/AIProcess.h:1395
namespace ns_ActorUtils_lambda_fb3c1545_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int ActorUtils_lambda_fb3c1545_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_ActorUtils_lambda_fb3c1545_operator_call

// @f4 0x140ca73b0  game/misc/ActorUtils.cpp:295
namespace ns_ActorUtils_lambda_006c0694_operator_call {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t ActorUtils_lambda_006c0694_operator_call(char* self, char* apKeyword)
{
    if (apKeyword != 0) {
        char* value1 = *reinterpret_cast<char**>(apKeyword);
        char* result2 = (*reinterpret_cast<char* (***)(char*)>(apKeyword))[58](apKeyword);
        if (result2 != 0) {
            char* value3 = *reinterpret_cast<char**>(self);
            char* value4 = *reinterpret_cast<char**>((value3 + 0x50));
            uint8_t result5 = (*reinterpret_cast<uint8_t (***)(char*, char*, uint32_t)>((value3 + 0x50)))[1]((value3 + 0x50), apKeyword, 0);
            if (result5 != 0) {
                char* value6 = *reinterpret_cast<char**>((self + 0x8));
                *reinterpret_cast<char**>(value6) = apKeyword;
            }
        }
    }
    char* value9 = *reinterpret_cast<char**>((self + 0x8));
    char* value10 = *reinterpret_cast<char**>(value9);
    bool value11 = value10 == 0;
    return value11;
}
}   // namespace ns_ActorUtils_lambda_006c0694_operator_call

// @f4 0x140ca7560  game/misc/ActorUtils.cpp:496
namespace ns_ActorUtils_lambda_5dbedc48_operator_call {
class Actor
{
public:
    virtual void v00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void Apply(void* target, float amount);
};

struct Source
{
    char pad00[0x20];
    void* target; // +0x20

    void* QTarget() const;
};

inline void* Source::QTarget() const
{
    return target;
}

struct Manager
{
    char pad00[0x58];
    Actor handler; // +0x58
};

struct Owner
{
    Manager* manager; // +0x0

    int operator()(Source* apDamageType, int aiValue);
};

// src: PC_PDB_2019 0x140ca7560
int Owner::operator()(Source* apDamageType, int aiValue)
{
    void* target = apDamageType ? apDamageType->QTarget() : NULL;
    if (target && aiValue)
        manager->handler.Apply(target, (float)aiValue);
    return true;
}
}   // namespace ns_ActorUtils_lambda_5dbedc48_operator_call

// @f4 0x140ca75b0  game/misc/ActorUtils.cpp:509
namespace ns_ActorUtils_lambda_27bc849b_operator_call {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t ActorUtils_lambda_27bc849b_operator_call(char* self, char* arData, void* arg2, void* arg3)
{
    char* value1 = *reinterpret_cast<char**>(self);
    float value2 = *reinterpret_cast<float*>((arData + 0x8));
    char* value3 = *reinterpret_cast<char**>(arData);
    char* value4 = *reinterpret_cast<char**>((value1 + 0x58));
    (*reinterpret_cast<void (***)(char*, char*, float, void*)>((value1 + 0x58)))[5]((value1 + 0x58), value3, value2, arg3);
    return 1;
}
}   // namespace ns_ActorUtils_lambda_27bc849b_operator_call

// @f4 0x140ca7600  game/misc/ActorUtils.cpp:662
namespace ns_ActorUtils_lambda_f91bca49_operator_call {
extern "C" bool BGSEquipSlot_ConditionRequired(void* self, void* arg);
extern "C" void ActorEquipManager_UnequipSlot(void* a, void* b, void* c, bool d, bool e);
extern "C" void* BSTSingletonSDMBase_pinstanceS_ActorEquipManager;

struct Cls {
    void* unk00;
    void* unk08;
};

extern "C" uint32_t ActorUtils_lambda_f91bca49_operator_call(Cls* self, void* arEquippedItem)
{
    void* rdi = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arEquippedItem) + 0x10);
    void* rdx = self->unk00;
    if (BGSEquipSlot_ConditionRequired(rdi, rdx)) {
        ActorEquipManager_UnequipSlot(BSTSingletonSDMBase_pinstanceS_ActorEquipManager, self->unk08, rdi, true, false);
        return 0;
    }
    return 1;
}
}   // namespace ns_ActorUtils_lambda_f91bca49_operator_call

// @f4 0x140ca7670  game/misc/ActorUtils.cpp:680
namespace ns_ActorUtils_lambda_1d0727b0_operator_call {
struct Resolver;

struct Node
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual Resolver* unk2b8();

    uint8_t unk08Bytes[0x12];
    uint8_t kind;
};

struct Context
{
    Node* node;
};

struct Source
{
    void* unk00;
};

struct Info
{
    void* unk00;
    union {
        uint16_t unk08;
        void* unk08Ptr;
    };
    Node* unk10;
    void* unk18;
};

struct Resolver
{
    uint64_t unk00[7];
    void* unk38;
    uint64_t unk40[0xf];
    void* unkB8;
};

void BGSInventoryItem_ForEachStack_BGSInventoryItem_GetEquippedStackFunctor(Context* context, Info* info);
Resolver* BGSInventoryItem_GetInstanceData(Context* context, uint16_t index);
void BGSTypedFormValuePair_ForEachPair_lambda_a2a3701d(Info* info, void* target);
void BGSTypedFormValuePair_ForEachPair_lambda_acc8e3ff(Info* info, void* target);

int ActorUtils_lambda_1d0727b0_operator_call(Source* source, Context* context)
{
    Node* node = context->node;
    if (node == 0)
        return 1;

    Info func;
    bool flag;

    uint8_t kind = node->kind;
    if (kind == 0x1d)
    {
        func.unk00 = 0;
        func.unk08 = 0;
        func.unk10 = node;
        func.unk18 = 0;
        BGSInventoryItem_ForEachStack_BGSInventoryItem_GetEquippedStackFunctor(context, &func);

        Resolver* __restrict resolved = BGSInventoryItem_GetInstanceData(context, func.unk08);
        if (resolved == 0)
            resolved = node->unk2b8();

        flag = true;
        if (resolved != 0)
        {
            func.unk00 = source->unk00;
            func.unk08Ptr = &flag;
            BGSTypedFormValuePair_ForEachPair_lambda_a2a3701d(&func, resolved->unk38);
        }
    }
    else if (kind == 0x2b)
    {
        func.unk00 = 0;
        func.unk08 = 0;
        func.unk10 = node;
        func.unk18 = 0;
        BGSInventoryItem_ForEachStack_BGSInventoryItem_GetEquippedStackFunctor(context, &func);

        Resolver* __restrict resolved = BGSInventoryItem_GetInstanceData(context, func.unk08);
        if (resolved == 0)
            resolved = node->unk2b8();

        flag = true;
        if (resolved != 0)
        {
            func.unk00 = source->unk00;
            func.unk08Ptr = &flag;
            BGSTypedFormValuePair_ForEachPair_lambda_acc8e3ff(&func, resolved->unkB8);
        }
    }

    return 1;
}
}   // namespace ns_ActorUtils_lambda_1d0727b0_operator_call

// @f4 0x140ca7860  bsmain/BSQueuedResourceCollection.h:216
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool ActorUtils_lambda_8a2e8a6b_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}

// @f4 0x140ca78e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_ActorUtils_lambda_e7c4731d_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool ActorUtils_lambda_e7c4731d_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_ActorUtils_lambda_e7c4731d_operator_call

// @f4 0x140ca7990  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorUtils_lambda_8e5e8c47_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActorUtils_lambda_8e5e8c47_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ActorUtils_lambda_8e5e8c47_operator_call

// @f4 0x140ca79e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorUtils_lambda_8e5e8c47_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ActorUtils_lambda_8e5e8c47_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_ActorUtils_lambda_8e5e8c47_helper_func_cdecl

// @f4 0x140ca7a60  bsmain/BSQueuedResourceCollection.h:251
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ActorUtils_lambda_3790b1fb_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}

// @f4 0x140ca7a80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_ActorUtils_lambda_3790b1fb_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool ActorUtils_lambda_3790b1fb_helper_func_cdecl(void* aHandle)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
	return true;
}
}   // namespace ns_ActorUtils_lambda_3790b1fb_helper_func_cdecl

// @f4 0x140ca7b20  game/ai/AIProcess.h:1441
namespace ns_ActorUtils_lambda_44f92950_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int ActorUtils_lambda_44f92950_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return 1;
}
}   // namespace ns_ActorUtils_lambda_44f92950_operator_call

// @f4 0x140ca7b60  game/ai/AIProcess.h:1453
namespace ns_ActorUtils_lambda_f26f4973_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int ActorUtils_lambda_f26f4973_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_ActorUtils_lambda_f26f4973_operator_call

// @f4 0x140ca7b90  shared/tesforms/world/TESObjectREFR.h:1062
namespace ns_ActorUtils_lambda_b7a29f16_operator_call {
uint64_t BGSInventoryItem_IsEquipped_uint(uint64_t, uint32_t);
uint64_t BGSInventoryItem_GetInstanceData(uint64_t, uint32_t);
uint64_t BGSTypedFormValuePair_ForEachPair_ResistanceCollection(uint64_t, uint64_t);
typedef uint64_t (*MemberCallback_49)(uint64_t);

uint32_t ActorUtils_lambda_b7a29f16_operator_call(uint64_t self, uint64_t arItem)
{
    const uint64_t callResult211 = BGSInventoryItem_IsEquipped_uint(arItem, 0);
    if (!(static_cast<uint8_t>(callResult211) == 0)) {
        const uint64_t value301 = *reinterpret_cast<const uint64_t*>(self);
        const uint64_t value381 = *reinterpret_cast<const uint64_t*>(arItem);
        if (!(value381 == 0)) {
            const uint8_t value461 = *reinterpret_cast<const uint8_t*>(value381 + 0x1a);
            if (!(value461 != 0x1d)) {
                const uint64_t callResult571 = BGSInventoryItem_GetInstanceData(arItem, 0);
                if (callResult571 != 0) {
                    const uint64_t value841 = *reinterpret_cast<const uint64_t*>(callResult571 + 0x30);
                    const uint64_t callResult911 = BGSTypedFormValuePair_ForEachPair_ResistanceCollection(value301, value841);
                } else {
                    const uint64_t value671 = *reinterpret_cast<const uint64_t*>(value381);
                    const uint64_t callResult731 = (*reinterpret_cast<const MemberCallback_49*>(value671 + 0x2b8))(value381);
                    if (!(callResult731 == 0)) {
                        const uint64_t value841 = *reinterpret_cast<const uint64_t*>(callResult731 + 0x30);
                        const uint64_t callResult911 = BGSTypedFormValuePair_ForEachPair_ResistanceCollection(value301, value841);
                    }
                }
            }
        }
    }
    return 1;
}
}   // namespace ns_ActorUtils_lambda_b7a29f16_operator_call

// @f4 0x140ca7c30  shared/tesforms/world/TESObjectREFR.h:1062
namespace ns_ActorUtils_lambda_bfa7a2eb_operator_call {
extern "C" bool BGSInventoryItem_IsEquipped_uint(void*, int);
extern "C" int DamageResistanceCollector_operator_call(void*, void*);
int ActorUtils_lambda_bfa7a2eb_operator_call(void** self, void* arItem) {
    if (BGSInventoryItem_IsEquipped_uint(arItem, 0)) {
        return DamageResistanceCollector_operator_call(*self, arItem);
    }
    return 1;
}
}   // namespace ns_ActorUtils_lambda_bfa7a2eb_operator_call

// @f4 0x140ca7ca0  game/misc/ActorUtils.h:61
namespace ns_ActorUtils_lambda_a2a3701d_operator_call {
extern "C" {
    extern float real_3f800000;
    extern float real_bf800000;
}

struct ActorUtils_lambda_a2a3701d_operator_call_Inner {
    uint8_t unk00[0x58];
};

struct ActorUtils_lambda_a2a3701d_operator_call_Outer {
    ActorUtils_lambda_a2a3701d_operator_call_Inner* inner;
    uint8_t* flag;
};

struct ActorUtils_lambda_a2a3701d_operator_call_Target {
    uint8_t unk00[0x1a];
    uint8_t type;
};

typedef void (*ActorUtils_lambda_a2a3701d_operator_call_VFunc)(void*, int, ActorUtils_lambda_a2a3701d_operator_call_Target*, float);

extern "C" int32_t ActorUtils_lambda_a2a3701d_operator_call(ActorUtils_lambda_a2a3701d_operator_call_Outer* self, ActorUtils_lambda_a2a3701d_operator_call_Target* apForm, uint32_t auiValue)
{
    if (apForm != nullptr && apForm->type == 0x62 && auiValue != 0) {
        float scale;
        if (*self->flag != 0) {
            scale = real_3f800000;
        } else {
            scale = real_bf800000;
        }
        ActorUtils_lambda_a2a3701d_operator_call_Inner* inner = self->inner;
        void** vtable = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(inner) + 0x58);
        ActorUtils_lambda_a2a3701d_operator_call_VFunc func = reinterpret_cast<ActorUtils_lambda_a2a3701d_operator_call_VFunc>(vtable[6]);
        float value = static_cast<float>(static_cast<int64_t>(auiValue)) * scale;
        func(reinterpret_cast<uint8_t*>(inner) + 0x58, 1, apForm, value);
    }
    return 1;
}
}   // namespace ns_ActorUtils_lambda_a2a3701d_operator_call

// @f4 0x140ca7d30  game/misc/ActorUtils.h:61
namespace ns_ActorUtils_lambda_acc8e3ff_operator_call {
extern "C" {
    extern float real_3f800000;
    extern float real_bf800000;
}

struct ActorUtils_lambda_a2a3701d_operator_call_Inner {
    uint8_t unk00[0x58];
};

struct ActorUtils_lambda_a2a3701d_operator_call_Outer {
    ActorUtils_lambda_a2a3701d_operator_call_Inner* inner;
    uint8_t* flag;
};

struct ActorUtils_lambda_a2a3701d_operator_call_Target {
    uint8_t unk00[0x1a];
    uint8_t type;
};

typedef void (*ActorUtils_lambda_a2a3701d_operator_call_VFunc)(void*, int, ActorUtils_lambda_a2a3701d_operator_call_Target*, float);

extern "C" int32_t ActorUtils_lambda_acc8e3ff_operator_call(ActorUtils_lambda_a2a3701d_operator_call_Outer* self, ActorUtils_lambda_a2a3701d_operator_call_Target* apForm, uint32_t auiValue)
{
    if (apForm != nullptr && apForm->type == 0x62 && auiValue != 0) {
        float scale;
        if (*self->flag != 0) {
            scale = real_3f800000;
        } else {
            scale = real_bf800000;
        }
        ActorUtils_lambda_a2a3701d_operator_call_Inner* inner = self->inner;
        void** vtable = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(inner) + 0x58);
        ActorUtils_lambda_a2a3701d_operator_call_VFunc func = reinterpret_cast<ActorUtils_lambda_a2a3701d_operator_call_VFunc>(vtable[6]);
        float value = static_cast<float>(static_cast<int64_t>(auiValue)) * scale;
        func(reinterpret_cast<uint8_t*>(inner) + 0x58, 1, apForm, value);
    }
    return 1;
}
}   // namespace ns_ActorUtils_lambda_acc8e3ff_operator_call

// @f4 0x140ca7db0  shared/tesforms/world/TESObjectREFR.h:1072
extern "C" bool BGSInventoryItem_IsEquipped_uint(void*, int);
extern "C" int ActorUtils_lambda_1d0727b0_operator_call(void*, void*);
int ActorUtils_lambda_ba723688_operator_call(void** self, void* arItem) {
    if (BGSInventoryItem_IsEquipped_uint(arItem, 0)) {
        return ActorUtils_lambda_1d0727b0_operator_call(*self, arItem);
    }
    return 1;
}

// @f4 0x140ca7ea0  game/ai/AIProcess.h:1441
namespace ns_ActorUtils_lambda_cc3b6c6f_operator_call {

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t ActorUtils_lambda_cc3b6c6f_operator_call(Functor* self, Form** arEquippedItem)
{
    return (*self)(arEquippedItem);
}
}   // namespace ns_ActorUtils_lambda_cc3b6c6f_operator_call

// @f4 0x140ca7f30  bscore/BSTObjectArena.h:207
namespace ns_BSTObjectArena_Add_ActorValueInfo {
extern "C" void* BSTObjectArena_Reserve_ActorValueInfo(void* self);

struct Node {
    void* unk00;
    float unk08;
};

extern "C" uint32_t BSTObjectArena_Add_ActorValueInfo(void* self, void* aP0, float aP1)
{
    Node* node = static_cast<Node*>(BSTObjectArena_Reserve_ActorValueInfo(self));
    if (node != nullptr) {
        node->unk08 = aP1;
        node->unk00 = aP0;
    }
    return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x38) - 1;
}
}   // namespace ns_BSTObjectArena_Add_ActorValueInfo

// @f4 0x140ca7f70  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BGSDamageType_ActorUtils: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BGSDamageType_ActorUtils(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x140ca7f90  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BGSDamageType_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

// Hashes the value the source points at and returns the result.
uint32_t BSCRC32_CRC_BGSDamageType_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_BGSDamageType_BSIntToType

// @f4 0x140ca7fb0  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_EquippedItem {
class BGSEquipSlot;

// src: PC_PDB_2019 (BGSObjectInstance; operator= is out of line, BGSObjectInstance_operator_assign)
class BGSObjectInstance
{
public:
    BGSObjectInstance& operator=(const BGSObjectInstance& arOther);

    TESForm* pObject;
    TBO_InstanceData* pInstanceData;
};



// src: PC_PDB_2019 (EquippedItem)
class EquippedItem
{
public:
    BGSObjectInstance item;
    const BGSEquipSlot* equipSlot;
    uint32_t equipIndex;
    NiPointer<EquippedItemData> data;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apItem) : pItem(apItem) {}
        const T& operator*() const { return *pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }

        const T* pItem;
    };

    T* GetData() const { return static_cast<T*>(this->data); }
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : GetData()); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : GetData() + size); }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiCount);

    // Grows the buffer to hold auiCount items.
    bool Reserve(uint32_t auiCount)
    {
        const uint32_t uiCapacity = this->capacity;
        return uiCapacity >= auiCount || BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), uiCapacity, auiCount, sizeof(T));
    }

    // Copies the items into arDestArray, assigning over the items it already has.
    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const
    {
        bool bResult = false;
        if (arDestArray.size >= size)
        {
            uint32_t uiIndex = 0;
            for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
                arDestArray.GetData()[uiIndex++] = *it;
            arDestArray.SetSize(size);
            bResult = true;
        }
        else if (arDestArray.Reserve(size))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
            {
                if (uiIndex < uiDestSize)
                    arDestArray.GetData()[uiIndex++] = *it;
                else
                    arDestArray.Add(*it);
            }
            bResult = true;
        }
        return bResult;
    }
};

// src: PC_PDB_2019 0x140ca7fb0
template bool BSTArray<EquippedItem, BSTArrayHeapAllocator>::CopyTo<EquippedItem, BSScrapArrayAllocator>(BSTArray<EquippedItem, BSScrapArrayAllocator>&) const;
}   // namespace ns_BSTArray_CopyTo_EquippedItem

// @f4 0x140ca8170  bscore/BSTArray.h:700
namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_ForEach_lambda_006c0694 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// Form base: the first 58 virtual slots are not used here.
class TESForm
{
public:
    virtual void FormVirtual00();
    virtual void FormVirtual01();
    virtual void FormVirtual02();
    virtual void FormVirtual03();
    virtual void FormVirtual04();
    virtual void FormVirtual05();
    virtual void FormVirtual06();
    virtual void FormVirtual07();
    virtual void FormVirtual08();
    virtual void FormVirtual09();
    virtual void FormVirtual10();
    virtual void FormVirtual11();
    virtual void FormVirtual12();
    virtual void FormVirtual13();
    virtual void FormVirtual14();
    virtual void FormVirtual15();
    virtual void FormVirtual16();
    virtual void FormVirtual17();
    virtual void FormVirtual18();
    virtual void FormVirtual19();
    virtual void FormVirtual20();
    virtual void FormVirtual21();
    virtual void FormVirtual22();
    virtual void FormVirtual23();
    virtual void FormVirtual24();
    virtual void FormVirtual25();
    virtual void FormVirtual26();
    virtual void FormVirtual27();
    virtual void FormVirtual28();
    virtual void FormVirtual29();
    virtual void FormVirtual30();
    virtual void FormVirtual31();
    virtual void FormVirtual32();
    virtual void FormVirtual33();
    virtual void FormVirtual34();
    virtual void FormVirtual35();
    virtual void FormVirtual36();
    virtual void FormVirtual37();
    virtual void FormVirtual38();
    virtual void FormVirtual39();
    virtual void FormVirtual40();
    virtual void FormVirtual41();
    virtual void FormVirtual42();
    virtual void FormVirtual43();
    virtual void FormVirtual44();
    virtual void FormVirtual45();
    virtual void FormVirtual46();
    virtual void FormVirtual47();
    virtual void FormVirtual48();
    virtual void FormVirtual49();
    virtual void FormVirtual50();
    virtual void FormVirtual51();
    virtual void FormVirtual52();
    virtual void FormVirtual53();
    virtual void FormVirtual54();
    virtual void FormVirtual55();
    virtual void FormVirtual56();
    virtual void FormVirtual57();
    virtual void* GetPrimaryKeywordForm();
};

class BGSKeyword : public TESForm
{
};

// Interface that answers whether a keyword is present.
class BGSKeywordForm
{
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, void* apCache) const;
};

// Owner whose keyword form sits at +0x50.
struct KeywordOwner
{
    uint8_t pad00[0x50];
    BGSKeywordForm keywordForm;
};

// The closure that records the first keyword the owner has.
struct FindOwnedKeyword
{
    KeywordOwner* pOwner;
    BGSKeyword** ppFound;

    BSContainer::ForEachResult operator()(BGSKeyword* const& rpKeyword) const
    {
        BGSKeyword* pKeyword = rpKeyword;
        if (pKeyword && pKeyword->GetPrimaryKeywordForm() && pOwner->keywordForm.HasKeyword(pKeyword, 0))
            *ppFound = pKeyword;
        return static_cast<BSContainer::ForEachResult>(*ppFound == 0);
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        const_iterator(const T* apEntry) : pEntry(apEntry) {}
        const T& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

    private:
        const T* pEntry;
    };

    const_iterator begin() const { return size == 0 ? 0 : static_cast<const T*>(data); }
    const_iterator end() const { return size == 0 ? 0 : static_cast<const T*>(data) + size; }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

// src: PC_PDB_2019 0x140ca8170
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSKeyword*, BSTArrayHeapAllocator>::ForEach<FindOwnedKeyword>(const FindOwnedKeyword& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (BGSKeyword* const& rpKeyword : *this)
    {
        eResult = functor(rpKeyword);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_ForEach_lambda_006c0694

// @f4 0x140ca8230  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_ActorValueInfo {
struct Cls {
    uint8_t unk00[8];
    uint8_t* unk08;
    uint8_t unk10[0x20];
    uint8_t* unk30;
    uint32_t unk38;
};

struct Item {
    void* unk00;
    uint32_t unk08;
};

extern "C" int BSTObjectArena_ForEach_ActorValueInfo(Cls* self, void* aFunctor)
{
    uint8_t* rbx = self->unk08;
    uint32_t esi = self->unk38;
    Item* rdi = reinterpret_cast<Item*>(self->unk30);
    uint8_t* rbp = rbx + 0x200;
    void* r14 = aFunctor;
    if (esi != 0) {
        do {
            void** rcx = *reinterpret_cast<void***>(r14);
            void* rdx = rdi->unk00;
            float xmm2 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rdi) + 8);
            void** vtbl = reinterpret_cast<void**>(rcx[0xb]);
            void* obj = reinterpret_cast<uint8_t*>(rcx) + 0x58;
            --esi;
            reinterpret_cast<void(*)(void*, void*, float)>(vtbl[5])(obj, rdx, xmm2);
            rdi = reinterpret_cast<Item*>(reinterpret_cast<uint8_t*>(rdi) + 0x10);
            if (reinterpret_cast<uint8_t*>(rdi) >= rbp) {
                rbx = *reinterpret_cast<uint8_t**>(rbx + 0x200);
                if (rbx != nullptr) {
                    rdi = reinterpret_cast<Item*>(rbx);
                    rbp = rbx + 0x200;
                }
            }
        } while (esi != 0);
    }
    return 1;
}
}   // namespace ns_BSTObjectArena_ForEach_ActorValueInfo

// @f4 0x140ca8420  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ba723688 {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
};

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size; }
};

extern bool BGSInventoryItem_IsEquipped_uint(Element* element, int flags);
extern int DamageResistanceCollector_operator_call(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (BGSInventoryItem_IsEquipped_uint(element, 0)) {
        return DamageResistanceCollector_operator_call(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ba723688(ElementList* list, void** functor) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, functor);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ba723688

// @f4 0x140ca84b0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_ba723688 {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_ba723688(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ba723688(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ba723688 on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_ba723688(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_ba723688(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_ba723688

// @f4 0x140ca8500  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bfa7a2eb {
struct Element {
    uint64_t field_00;
    uint64_t field_08;
};

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element* begin() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data); }
    Element* end() const { return base.size == 0 ? 0 : static_cast<Element*>(allocator.data) + base.size; }
};

extern bool BGSInventoryItem_IsEquipped_uint(Element* element, int flags);
extern int ActorUtils_lambda_1d0727b0_operator_call(void* context, Element* element);

inline int Visit(Element* element, void** context) {
    if (BGSInventoryItem_IsEquipped_uint(element, 0)) {
        return ActorUtils_lambda_1d0727b0_operator_call(*context, element);
    }
    return 1;
}

// Visits each element; stops at the first result other than 1.
int BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bfa7a2eb(ElementList* list, void** functor) {
    int result = 1;
    for (Element& element : *list) {
        result = Visit(&element, functor);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bfa7a2eb

// @f4 0x140ca8590  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_bfa7a2eb {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_bfa7a2eb(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bfa7a2eb(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bfa7a2eb on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_bfa7a2eb(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bfa7a2eb(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_bfa7a2eb

// @f4 0x140ca85e0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b7a29f16 {
// src: PC_PDB_2019 0x140ca85e0

namespace BSContainer {
    enum ForEachResult {
        STOP = 0,
        CONTINUE = 1
    };
}

extern "C" void BGSTypedFormValuePair_ForEachPair_ResistanceCollection(void* a, void* b);

bool HasIndexedStackActivity(void const*, unsigned int);

class TBO_InstanceData {
public:
    char pad[0x30];
    void* pair;
};

struct ItemVTable {
    char pad[0x2b8];
    TBO_InstanceData* (*getInst)(void* self);
};

class TESBoundObject {
public:
    ItemVTable* vt;
    char pad[0x12];
    unsigned char type;
};

class BGSInventoryItem {
public:
    TESBoundObject* object;
    void* stackData;
    TBO_InstanceData* GetInstanceData(unsigned int) const;
};

class Functor {
public:
    void* target;
};

template <class T, class Allocator>
class BSTArrayT : public Allocator, public BSTArrayBase {
public:
    T* begin() const { return size == 0 ? nullptr : (T*)data; }
    T* end() const { return size == 0 ? nullptr : (T*)data + size; }
};

BSContainer::ForEachResult BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b7a29f16(BSTArrayT<BGSInventoryItem, BSTArrayHeapAllocator> const* self, Functor const& functor)
{
    BGSInventoryItem* it = self->begin();
    BGSInventoryItem* last = self->end();
    for (; it != last; ++it) {
        if (HasIndexedStackActivity(it, 0)) {
            TESBoundObject* obj = it->object;
            void* target = functor.target;
            if (obj && obj->type == 0x1d) {
                TBO_InstanceData* data = it->GetInstanceData(0);
                if (!data) {
                    data = (obj->vt)->getInst(obj);
                }
                if (data) {
                    BGSTypedFormValuePair_ForEachPair_ResistanceCollection(target, data->pair);
                }
            }
        }
    }
    return BSContainer::CONTINUE;
}
}   // namespace ns_BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b7a29f16

// @f4 0x140ca86a0  shared/misc/BGSInventoryList.h:151
namespace ns_BGSInventoryList_ForEach_lambda_b7a29f16 {
void BSReadWriteLock_LockForRead(ReadWriteLock* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard {
    explicit ReadLockGuard(ReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock* lock;
};

struct BGSInventoryList {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock lock;  // 78

    void BGSInventoryList_ForEach_lambda_b7a29f16(void* argument);
};
// Work on the items with `argument`.
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b7a29f16(void* items, void* argument) throw();

// Run BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b7a29f16 on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_lambda_b7a29f16(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b7a29f16(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_lambda_b7a29f16

// @f4 0x140ca86f0  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_dfefadc8 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_e417bb30_lambda_821a44ef(void* element, void* first, void* second);

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_dfefadc8(PointerList* list, MatchContext* functor) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_e417bb30_lambda_821a44ef(element, functor->first, functor->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_dfefadc8

// @f4 0x140ca8870  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_e417bb30_lambda_821a44ef {
struct BGSEquipSlot;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    BGSEquipSlot** begin() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data); }
    BGSEquipSlot** end() const { return base.size == 0 ? 0 : static_cast<BGSEquipSlot**>(allocator.data) + base.size; }
};

struct BGSEquipSlot {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_e417bb30_lambda_821a44ef(BGSEquipSlot* list, void* arCheckSlotFunctor, Key** arFunctor)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (BGSEquipSlot* item : list->entries) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_e417bb30_lambda_821a44ef(item, arCheckSlotFunctor, arFunctor);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_e417bb30_lambda_821a44ef

// @f4 0x140ca8940  shared/tesforms/objects/TESObjectARMO.h:129
namespace ns_TESObjectARMO_InstanceData_ForEachDamageType_DamageResistanceCollector {

// src: PC_PDB_2019 (BSTTuple<T1, T2>: a pair)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        const T& operator*() const { return *pItem; }
        const_iterator& operator++() { ++pItem; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pItem != arOther.pItem; }

    private:
        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

    // Calls the functor on each item until it returns Stop.
    template <class F>
    void ForEach(F& arFunctor) const
    {
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            const BSContainer::ForEachResult eResult = arFunctor(*it);
            if (eResult == BSContainer::Stop)
                break;
        }
    }
};

// src: PC_PDB_2019 (TESObjectARMO::InstanceData: the damage types with their values at 0x30; other fields assumed)
struct InstanceData
{
    char cInstanceData[0x30];
    BSTArray<BSTTuple<BGSDamageType*, unsigned int> >* pDamageTypesA;   // 0x30
};

namespace
{
    // src: PC_PDB_2019 (DamageResistanceCollector: sums the values of the damage types; fields assumed)
    struct DamageResistanceCollector
    {
        void operator()(const BGSDamageType* apDamageType, unsigned int auiValue)
        {
            if (apDamageType->cFormType == 0xc)   // a damage type
                fResistance += auiValue;
        }

        void* pUnknown00;
        float fResistance;   // 0x08
    };
}

namespace
{
    // Passes an entry to the caller's functor when it has a damage type and a value.
    template <class F>
    struct DamageTypeVisitor
    {
        explicit DamageTypeVisitor(F& arFunctor) : rFunctor(arFunctor) {}

        BSContainer::ForEachResult operator()(const BSTTuple<BGSDamageType*, unsigned int>& arEntry)
        {
            BGSDamageType* const pDamageType = arEntry.first;
            const unsigned int uiValue = arEntry.second;
            if (pDamageType && uiValue)
                rFunctor(pDamageType, uiValue);
            return BSContainer::Continue;
        }

        F& rFunctor;
    };
}

// TESObjectARMO::InstanceData::ForEachDamageType<DamageResistanceCollector> (the instance data is its first
// parameter): passes each damage type that has a value to the functor.
// src: PC_PDB_2019 0x140ca8940
void TESObjectARMO_InstanceData_ForEachDamageType_DamageResistanceCollector(const InstanceData* apInstanceData, DamageResistanceCollector& arFunc)
{
    if (apInstanceData->pDamageTypesA)
    {
        DamageTypeVisitor<DamageResistanceCollector> kVisitor(arFunc);
        apInstanceData->pDamageTypesA->ForEach(kVisitor);
    }
}
}   // namespace ns_TESObjectARMO_InstanceData_ForEachDamageType_DamageResistanceCollector

// @f4 0x140ca89b0  shared/tesforms/objects/TESObjectARMO.h:129
namespace ns_TESObjectARMO_InstanceData_ForEachDamageType_ResistanceCollection {
struct InstanceData {
    char m_pad_0[0x30];
    void* pDamageTypesA;
    void ForEachDamageType(unsigned __int64 a);
};

extern "C" void BGSTypedFormValuePair_ForEachPair_ResistanceCollection(unsigned __int64, void*);
void InstanceData::ForEachDamageType(unsigned __int64 arFunc) { BGSTypedFormValuePair_ForEachPair_ResistanceCollection(arFunc, pDamageTypesA); }
}   // namespace ns_TESObjectARMO_InstanceData_ForEachDamageType_ResistanceCollection

// @f4 0x140ca89c0  shared/tesforms/world/TESObjectREFR.h:1058
namespace ns_TESObjectREFR_ForEachEquippedItem_DamageResistanceCollector {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock {
    uint32_t words[2];
};

void BSReadWriteLock_LockForRead(EntryLock* lock) throw();
void BSReadWriteLock_UnlockRead(EntryLock* lock) throw();

struct ReadLockGuard {
    EntryLock* lock;
    ReadLockGuard(EntryLock* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct LocalEntry {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList {
    uint8_t unk00[0x58];
    LocalEntry* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock lock;

    inline LocalEntry* Begin() { return !count ? 0 : entries; }
    inline LocalEntry* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner {
    uint8_t unk00[0xf8];
    EntryList* list;
};

struct EntryVisitor;

bool BGSInventoryItem_IsEquipped_uint(LocalEntry* entry, void* filter) throw();
uint32_t DamageResistanceCollector_operator_call(EntryVisitor* visitor, LocalEntry* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries(EntryOwner* owner, EntryVisitor* arFunctor)
{
    EntryList* list = owner->list;
    if (!list)
        return;
    ReadLockGuard guard(&list->lock);
    struct { LocalEntry* p; } it;
    it.p = list->Begin();
    LocalEntry* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped_uint(it.p, 0)) {
            if (DamageResistanceCollector_operator_call(arFunctor, it.p) != 1)
                break;
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_DamageResistanceCollector

// @f4 0x140ca8a70  shared/tesforms/world/TESObjectREFR.h:1058
namespace ns_TESObjectREFR_ForEachEquippedItem_ResistanceCollection {
extern "C" void BSReadWriteLock_LockForRead(void* self);
extern "C" void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b7a29f16(void* self, void* param);
extern "C" void BSReadWriteLock_UnlockRead(void* self);

class BGSInventoryList;

extern "C" void TESObjectREFR_ForEachEquippedItem_ResistanceCollection(TESObjectREFR* self, void* arFunctor)
{
    void* p = self->pInventoryList;
    if (p != nullptr)
    {
        void* rbx = (uint8_t*)p + 0x78;
        void* local = arFunctor;
        BSReadWriteLock_LockForRead(rbx);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_b7a29f16((uint8_t*)p + 0x58, &local);
        if (rbx != nullptr)
        {
            BSReadWriteLock_UnlockRead(rbx);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_ResistanceCollection

// @f4 0x140ca8ac0  shared/tesforms/world/TESObjectREFR.h:1068
namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_1d0727b0 {
// Read lock taken around the walk.  src: reasoned (lock/unlock pair on +0x78)
struct EntryLock {
    uint32_t words[2];
};

void BSReadWriteLock_LockForRead(EntryLock* lock) throw();
void BSReadWriteLock_UnlockRead(EntryLock* lock) throw();

struct ReadLockGuard {
    EntryLock* lock;
    ReadLockGuard(EntryLock* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

// 16-byte entry.  src: reasoned layout
struct LocalEntry {
    void* first;
    void* second;
};

// Entry list: array data at +0x58, count at +0x68, lock at +0x78.  src: reasoned layout
struct EntryList {
    uint8_t unk00[0x58];
    LocalEntry* entries;
    uint32_t capacity;
    uint32_t pad64;
    uint32_t count;
    uint8_t unk6C[0xc];
    EntryLock lock;

    inline LocalEntry* Begin() { return !count ? 0 : entries; }
    inline LocalEntry* End() { return !count ? 0 : entries + count; }
};

struct EntryOwner {
    uint8_t unk00[0xf8];
    EntryList* list;
};

struct EntryVisitor;

bool BGSInventoryItem_IsEquipped_uint(LocalEntry* entry, void* filter) throw();
uint32_t ActorUtils_lambda_1d0727b0_operator_call(EntryVisitor* visitor, LocalEntry* entry) throw();

// src: reasoned name (under the list's read lock, passes every accepted entry to the visitor until it stops)
void EntryOwner_VisitEntries(EntryOwner* owner, EntryVisitor* arFunctor)
{
    EntryList* list = owner->list;
    if (!list)
        return;
    ReadLockGuard guard(&list->lock);
    struct { LocalEntry* p; } it;
    it.p = list->Begin();
    LocalEntry* end = list->End();
    for (; it.p != end; ++it.p) {
        if (BGSInventoryItem_IsEquipped_uint(it.p, 0)) {
            if (ActorUtils_lambda_1d0727b0_operator_call(arFunctor, it.p) != 1)
                break;
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachEquippedItem_lambda_1d0727b0

// @f4 0x140ca8c40  game/ai/AIProcess.h:1452
// Walks the equipped weapons of the process, calling back for the given list.
int AIProcess_ForEachEquippedItem_lambda_ee49d3d5(void* process, uint8_t listId, const void** callbackSlot);

// Visit the equipped weapons of one list, passing the caller's callback through.
int AIProcess_ForEachEquippedWeapon_lambda_40e92ce6(void* process, const void* callback)
{
    const void* slot = callback;
    return AIProcess_ForEachEquippedItem_lambda_ee49d3d5(process, 0x2b, &slot);
}

// @f4 0x140ca8c60  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_3150f22a {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct TESDataHandler {
    uint8_t field_00[0x68];
    PointerArray lists[1];
    void ForEachFormOfType(int index, void* context);
};

int ActorUtils_lambda_3150f22a_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* item : list) {
        if (item != nullptr && ActorUtils_lambda_3150f22a_operator_call(arFunc, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_3150f22a

// @f4 0x140ca8d60  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_ResistanceCollection {
extern "C" int ResistanceCollection_operator_call_TESForm(void* self, void* a, uint32_t b);
struct Pair {
    void* first;
    uint32_t second;
};
struct Arr {
    Pair* data;
    uint32_t cap;
    uint32_t unk;
    uint32_t size;
};
void BGSTypedFormValuePair_ForEachPair_ResistanceCollection(void* arFunc, Arr* apPairs) {
    if (!apPairs) return;
    Pair* end = 0;
    Pair* begin = 0;
    uint32_t n = apPairs->size;
    if (n) {
        begin = apPairs->data;
        end = begin + n;
    }
    for (Pair* it = begin; it != end; ++it) {
        if (!ResistanceCollection_operator_call_TESForm(arFunc, it->first, it->second)) break;
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_ResistanceCollection

// @f4 0x140ca8dd0  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_a2a3701d {
// BGSTypedFormValuePair::ForEachPair<<lambda_a2a3701dddf765035b85d4cc8f7f87d3> > (src: PC_PDB_2019 0x140ca8dd0)
class TESForm
{
public:
    char pad[0x1a];
    unsigned char formType;   // +0x1a
};

class ActorValueOwner
{
public:
    virtual void Fn00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Fn05();
    virtual void ModActorValue(int aeModifier, TESForm* apActorValue, float afDelta); // slot 6
};

struct Actor
{
    char pad[0x58];
    ActorValueOwner kValues;  // +0x58
};

struct SharedVal
{
    TESForm* pForm;           // +0x00
    unsigned int uiValue;     // +0x08
    unsigned int pad0c;
};

template <class T> class PairArray
{
public:
    T* begin() const { return size == 0 ? NULL : (T*)data; }
    T* end() const { return size == 0 ? NULL : (T*)data + size; }
    void* data;
    unsigned int capacity;
    unsigned int pad0c;
    unsigned int size;
};


struct Lambda
{
    Actor* pOwner;
    const bool* pbAdd;
    void operator()(TESForm* apForm, unsigned int auiValue) const
    {
        pOwner->kValues.ModActorValue(1, apForm, (float)auiValue * (*pbAdd ? 1.0f : -1.0f));
    }
};

void BGSTypedFormValuePair_ForEachPair_lambda_a2a3701d(const Lambda& arFunc, const PairArray<SharedVal>* apPairs)
{
    if (apPairs)
    {
        for (SharedVal* it = apPairs->begin(), *last = apPairs->end(); it != last; ++it)
        {
            TESForm* pForm = it->pForm;
            unsigned int uiValue = it->uiValue;
            if (pForm && pForm->formType == 0x62 && uiValue)
                arFunc(pForm, uiValue);
        }
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_a2a3701d

// @f4 0x140ca8e90  shared/formcomponents/TESForm.h:1571
namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_acc8e3ff {
// src: PC_PDB_2019 0x140ca8e90
struct PairVal { void* form; uint32_t value; };
template <class T, class Alloc> struct BSTArray { T* data; uint64_t _pad; uint32_t size; };
struct Lambda { void* p0; void* p8; };
struct FormHeader { char _pad[0x1a]; unsigned char formType; };
extern "C" { extern const float real_3f800000; extern const float real_bf800000; }
struct Range { PairVal* it; PairVal* end; };

// The target's indirect call takes four arguments: this(+0x58), 1, the form
// pointer, and the scaled value -- form lands in r8 and the float in xmm3.
void BGSTypedFormValuePair_ForEachPair_lambda_acc8e3ff(Lambda const& arFunc, BSTArray<PairVal, BSTArrayHeapAllocator> const* apPairs)
{
    if (!apPairs) return;
    Range r; r.end = 0; r.it = r.end;
    if (apPairs->size) { r.it = apPairs->data; r.end = r.it + apPairs->size; }
    PairVal* it = r.it; PairVal* end = r.end;
    if (it != end) {
        float f0 = real_3f800000; float f1 = real_bf800000;
        do {
            void* form = it->form;
            uint32_t value = it->value;
            if (form && ((FormHeader*)form)->formType == 0x62 && value)
            {
                bool flag = *(unsigned char*)arFunc.p8 != 0;
                float factor = flag ? f0 : f1;
                void* obj = arFunc.p0;
                void** vtable = *(void***)((char*)obj + 0x58);
                float scaled = (float)value * factor;
                ((void (__fastcall *)(void*, int, void*, float))vtable[6])((char*)obj + 0x58, 1, form, scaled);
            }
            it = it + 1;
        } while (it != end);
    }
}
}   // namespace ns_BGSTypedFormValuePair_ForEachPair_lambda_acc8e3ff

// @f4 0x140ca8f50  shared/tesforms/character/BGSEquipSlot.h:79
namespace ns_BGSEquipSlot_ForEachRequiredBaseSlot_lambda_821a44ef {
// An empty tag object.
struct Tag {
};
void BGSEquipSlot_ForEachBaseSlot_lambda_e417bb30_lambda_821a44ef(void* a, const Tag& tag, void* b);

void BGSEquipSlot_ForEachRequiredBaseSlot_lambda_821a44ef(void* a, void* arFunctor)
{
    BGSEquipSlot_ForEachBaseSlot_lambda_e417bb30_lambda_821a44ef(a, Tag(), arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachRequiredBaseSlot_lambda_821a44ef

// @f4 0x140ca8fc0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSDamageType_int_ActorUtils {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSDamageType_int_ActorUtils(Table* t, Entry* apTable, uint32_t auiHashValue, uint64_t* aKey, uint32_t* aValue) {
    Entry* found = 0;
    if (apTable) {
        Entry* e = &apTable[auiHashValue & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *aKey;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSDamageType_int_ActorUtils

// @f4 0x140ca9030  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSDamageType {
// BSTScatterTableBase_KillTable_BGSDamageType: clears a hash table: runs a_destroy on every used entry and marks it free;
// with a_release, also returns the entry block to the allocator and forgets it. The free
// counts are reset to the capacity.


typedef void (*EntryDestroy)(void* a_key, void* a_value);

void ScrapHeap_Deallocate(void* a_allocator, TableEntry* a_entries);

struct ClearableTable
{
    void BSTScatterTableBase_KillTable_BGSDamageType(EntryDestroy a_destroy, bool a_release);

    unsigned int unk00;
    unsigned int capacity;
    unsigned int free;
    unsigned int good;
    unsigned char pad10[0x8];
    void* allocator;
    TableEntry* entries;
};

void ClearableTable::BSTScatterTableBase_KillTable_BGSDamageType(EntryDestroy aFunctor, bool abFreeMemory)
{
    TableEntry* entry = entries;
    if (entry) {
        unsigned int remaining = capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                aFunctor(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(allocator, entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    good = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSDamageType

// @f4 0x140ca90d0  game/misc/ActorUtils.h:57
namespace ns_ActorUtils_ModifyActorValueProperties_TESObjectARMO_InstanceData {
// Runs the visitor over the object's sub-record.  src: reasoned name
extern "C" void BGSTypedFormValuePair_ForEachPair_lambda_a2a3701d(void* aContext, void* aObject);

// Runs the visitor with the argument as its context.
// src: reasoned name
void ActorUtils_ModifyActorValueProperties_TESObjectARMO_InstanceData(void* arActor, void* apInstanceData, unsigned char abEquip)
{
    if (apInstanceData == NULL)
        return;

    void* context[2];
    context[0] = arActor;
    context[1] = (void*)&abEquip;
    BGSTypedFormValuePair_ForEachPair_lambda_a2a3701d(context, *(void**)((char*)apInstanceData + 0x38));
}
}   // namespace ns_ActorUtils_ModifyActorValueProperties_TESObjectARMO_InstanceData

// @f4 0x140ca9110  game/misc/ActorUtils.h:57
namespace ns_ActorUtils_ModifyActorValueProperties_TESObjectWEAP_InstanceData {
struct InstanceData
{
    uint8_t m_auGap00[0xb8];
    void*   pActorValuesA;
};

struct Ctx
{
    void*    m_pA1;
    uint8_t* m_pA3;
};

extern "C" void BGSTypedFormValuePair_ForEachPair_lambda_acc8e3ff(void* ctx, void* arg);

void ActorUtils_ModifyActorValueProperties_TESObjectWEAP_InstanceData(void* arActor, InstanceData* apInstanceData, uint8_t abEquip)
{
    if (!apInstanceData)
        return;
    Ctx ctx;
    ctx.m_pA1 = arActor;
    ctx.m_pA3 = &abEquip;
    BGSTypedFormValuePair_ForEachPair_lambda_acc8e3ff(&ctx, apInstanceData->pActorValuesA);
}
}   // namespace ns_ActorUtils_ModifyActorValueProperties_TESObjectWEAP_InstanceData

// @f4 0x140ca9150  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSDamageType_int_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSDamageType(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BGSDamageType_int_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, aKey, aValue, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, aKey);
            if (found) {
                found->value = *aValue;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSDamageType(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, aKey, aValue, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, aKey, aValue, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSDamageType_int_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor

// @f4 0x140ca92c0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSDamageType_int_BSTScatterTableScrapAllocator_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BGSDamageType(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSDamageType_int_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSDamageType_int_BSTScatterTableScrapAllocator_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSDamageType_int_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSDamageType(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSDamageType_int_BSTScatterTableScrapAllocator_BSTScatterTableKernel

// @f4 0x140ca9380  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_BGSDamageType_int_ctor {
extern const char BSTScatterTableKernel_deadbeef_BGSDamageType[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_BGSDamageType_int_ctor(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_BGSDamageType;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_BGSDamageType_int_ctor

// @f4 0x140ca93e0  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BGSDamageType {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_BGSDamageType;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_BGSDamageType(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_BGSDamageType;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_BGSDamageType

// @f4 0x140ca9440  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_ActorValueInfo {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_ActorValueInfo(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_ActorValueInfo

// @f4 0x140ca9480  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_BGSDamageType {
extern const char BSTScatterTableKernel_deadbeef_BGSDamageType[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_BGSDamageType(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_BGSDamageType;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_BGSDamageType

// @f4 0x140ca9540  bscore/bstscraphashmap.h:32
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BGSDamageType(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}

// @f4 0x140ca9580  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_BGSDamageType_int_ctor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_BGSDamageType;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_BGSDamageType_int_ctor(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_BGSDamageType;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_BGSDamageType_int_ctor

// @f4 0x140ca9600  game/misc/ActorUtils.cpp:525
namespace ns_DamageResistanceCollector_ctor {
void TESObjectREFR_ForEachEquippedItem_DamageResistanceCollector(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* DamageResistanceCollector_ctor(char* self, char* arActor, char* arInfo)
{
    *reinterpret_cast<char**>(self) = arInfo;
    *reinterpret_cast<uint32_t*>((self + 0x8)) = 0;
    char* value1 = *reinterpret_cast<char**>((arActor + 0x300));
    if (value1 != 0) {
        TESObjectREFR_ForEachEquippedItem_DamageResistanceCollector(arActor, self);
    }
    return self;
}
}   // namespace ns_DamageResistanceCollector_ctor

// @f4 0x140ca9780  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_ActorValueInfo {
typedef uint64_t ArenaSlot[2];

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor_ActorValueInfo(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_dtor_ActorValueInfo

// @f4 0x140ca98a0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSDamageType {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BGSDamageType(void* entry, void* field);
void ScrapHeap_Deallocate(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void BSTScatterTableBase_dtor_BGSDamageType(Table* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_BGSDamageType(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(table->allocator, table->entries);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
        return;
    }
    table->count = 0;
    table->field_08 = 0;
    table->field_0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSDamageType

// @f4 0x140ca9a60  game/misc/ActorUtils.cpp:537
namespace ns_DamageResistanceCollector_operator_call {
extern "C" bool TESObjectARMO_Protects(void* self, void* a, int b);
extern "C" void* BGSInventoryItem_GetInstanceData(void* self, int a);
extern "C" void TESObjectARMO_InstanceData_ForEachDamageType_DamageResistanceCollector(void* self, void* a);

struct Cls {
    void* unk00;
    float unk08;
};

struct Sub {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
    uint8_t unk1b[0x2a4 - 0x1b];
    uint16_t unk2a4;
};

struct Inner {
    uint8_t unk00[0x54];
    uint16_t unk54;
};

extern "C" int DamageResistanceCollector_operator_call(Cls* self, void** arEquippedItem)
{
    Sub* sub = static_cast<Sub*>(*arEquippedItem);
    if (sub != nullptr && sub->unk1a == 0x1d) {
        if (TESObjectARMO_Protects(sub, self->unk00, 0)) {
            Inner* inner = static_cast<Inner*>(BGSInventoryItem_GetInstanceData(arEquippedItem, 0));
            uint16_t v;
            if (inner != nullptr) {
                v = inner->unk54;
            } else {
                v = sub->unk2a4;
            }
            float f = static_cast<float>(static_cast<int>(v));
            f = f + self->unk08;
            self->unk08 = f;
            if (inner != nullptr) {
                TESObjectARMO_InstanceData_ForEachDamageType_DamageResistanceCollector(inner, self);
            }
        }
    }
    return 1;
}
}   // namespace ns_DamageResistanceCollector_operator_call

// @f4 0x140ca9b20  game/misc/ActorUtils.cpp:403
namespace ns_ResistanceCollection_operator_call_BGSInventoryItem {
struct Armor;
struct ArmorInstance;
struct ArmorVisitor;
struct ArmorData;

struct ArmorDispatch
{
    void (*operations[0x2b8 / sizeof(void*)])();
    ArmorInstance* (*getDefaultInstance)(Armor* armor);
};

struct Armor
{
    const ArmorDispatch* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t registrationState;
    uint8_t formType;
};

struct ArmorInstance
{
    uint8_t instanceState[0x30];
    ArmorData* armorData;
};

struct InventoryEntry
{
    Armor* form;
};

ArmorInstance* BGSInventoryItem_GetInstanceData(const InventoryEntry* entry, uint32_t stackIndex);
void BGSTypedFormValuePair_ForEachPair_ResistanceCollection(ArmorVisitor* visitor, ArmorData* armorData);

uint32_t ResistanceCollection_operator_call_BGSInventoryItem(ArmorVisitor* visitor, const InventoryEntry* arEquippedItem)
{
    Armor* armor = arEquippedItem->form;
    if (armor && armor->formType == 0x1d)
    {
        ArmorInstance* instance = BGSInventoryItem_GetInstanceData(arEquippedItem, 0);
        if (!instance)
            instance = armor->dispatch->getDefaultInstance(armor);
        if (instance)
            BGSTypedFormValuePair_ForEachPair_ResistanceCollection(visitor, instance->armorData);
    }
    return 1;
}
}   // namespace ns_ResistanceCollection_operator_call_BGSInventoryItem

// @f4 0x140ca9b80  game/misc/ActorUtils.cpp:424
namespace ns_ResistanceCollection_operator_call_TESForm {
// src: PC_PDB_2019 return type, with enumerator names inferred from callback behavior.
namespace BSContainer
{
enum ForEachResult { kStop = 0, kContinue = 1 };
}


// src: reasoned layout from the scatter table lookup and PC_PDB_2019 SetAt signature.
struct ScatterEntry
{
    BGSDamageType const* key;
    int value;
    ScatterEntry* next;
};

struct ScatterTable
{
    unsigned int flags;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    ScatterEntry* sentinel;
    ScrapHeap* scrapHeap;
    ScatterEntry* entries;

    struct NoOpPreviousValueFunctor {};

    ScatterEntry const* GetAt(ScatterEntry const* buffer, unsigned int hash, void const* key) const;
    void SetAt(unsigned int hash, BGSDamageType const* const& key, int const& value);
};

// src: PC_PDB_2019 scatter table lookup and insertion names.
inline ScatterEntry const* ScatterTable::GetAt(ScatterEntry const* buffer, unsigned int hash, void const* key) const
{
    if (!buffer)
        return nullptr;

    const size_t index = static_cast<size_t>(capacity - 1) & static_cast<size_t>(hash);
    ScatterEntry const* entry = &buffer[index];
    // Q14: Keep the lookup result separate from the chain cursor.
    ScatterEntry const* found = nullptr;
    if (entry && entry->next)
    {
        do
        {
            if (entry->key == key)
            {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != sentinel);
    }
    return found;
}

namespace
{
// src: PC_PDB_2019 0x140ca9670 and 0x140ca9b80, with member names inferred from use.
class ResistanceCollection
{
public:
    BSContainer::ForEachResult operator()(TESForm const* apForm, unsigned int auiValue) const;

private:
    Actor const* actor;
    mutable ScatterTable resistances;
};
}

// src: PC_PDB_2019 0x141b10830
namespace BSCRC32
{
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}
bool BSTScatterTableKernel_SetAt_BGSDamageType_int_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(ScatterTable* table, ScatterEntry* entries, unsigned int hash,
                   BGSDamageType const* const& key, int const& value,
                   ScatterTable::NoOpPreviousValueFunctor& previousValue);
void BSTScatterTableBase_Rehash_BGSDamageType(ScatterTable* table);

// src: PC_PDB_2019 scatter table hash policy name.
inline unsigned int Hash(TESForm const* form)
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(form), 0);
    return hash;
}

inline void ScatterTable::SetAt(unsigned int hash, BGSDamageType const* const& key, int const& value)
{
    NoOpPreviousValueFunctor previousValue;
    while (!BSTScatterTableKernel_SetAt_BGSDamageType_int_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(this, entries, hash, key, value, previousValue))
        BSTScatterTableBase_Rehash_BGSDamageType(this);
}

// src: PC_PDB_2019 0x140ca9b80
BSContainer::ForEachResult ResistanceCollection::operator()(TESForm const* apForm, unsigned int auiValue) const
{
    // src: modding community form type identifier for BGSDamageType.
    const unsigned char damageTypeForm = 0x0c;
    if (apForm && auiValue && apForm->cFormType == damageTypeForm)
    {
        ScatterTable* table = &resistances;
        BGSDamageType const* const pdamageType = reinterpret_cast<BGSDamageType const*>(apForm);
        int resistance = 0;
        {
            unsigned int hash;
            BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(apForm), 0);

            ScatterEntry const* found = table->GetAt(table->entries, hash, apForm);
            if (found)
                resistance = found->value;
        }

        const int value = resistance + static_cast<int>(auiValue);
        const unsigned int insertHash = Hash(apForm);
        table->SetAt(insertHash, pdamageType, value);
    }

    return BSContainer::kContinue;
}
}   // namespace ns_ResistanceCollection_operator_call_TESForm

// @f4 0x140ca9cc0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSDamageType {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSDamageType(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSDamageType

// @f4 0x140ca9db0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_ActorValueInfo {
typedef uint64_t ArenaSlot[2];

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear_ActorValueInfo(ObjectArena* arena, bool abFreeMemory)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, abFreeMemory);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, abFreeMemory);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (abFreeMemory) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace ns_BSTObjectArena_Clear_ActorValueInfo

// @f4 0x140ca9f00  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_ActorValueInfo {
// The page allocator of an object arena: pages from the scrap heap.  src: modding community (Buffout 4 PDB)
class ScrapHeap;
class BSTObjectArenaScrapAlloc {
public:
    // BSTObjectArenaScrapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTObjectArenaScrapAlloc_Deallocate(void* block);

    ScrapHeap* heap;  // src: reasoned (8 bytes before the arena's fields)
};

// A stand-in for BSTTuple<ActorValueInfo&,float> (16 bytes, read from the page size).  src: reasoned
struct BSTTupleActorValueInfoFloatItem {
    uint8_t bytes[0x10];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page (RemoveHeadPage,
// with the page's link address kept).  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BSTTupleActorValueInfoFloatItem, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool abFreeMemory)
{
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<BSTTupleActorValueInfoFloatItem*>(link)) {
        Page* next = *link;
        if (page == last) {
            tail = &head;
            back = 0;
            front = 0;
            last = 0;
        } else {
            front = next->items;
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(page);
            head = next;
        } else {
            *link = freePages;
            freePages = head;
            head = next;
        }
    }
    --size;
}
}   // namespace ns_BSTObjectArena_ClearFront_ActorValueInfo

// @f4 0x140ca9f90  shared/tesforms/character/BGSEquipSlot.h:67
class ActorValueInfo;
namespace BSContainer {
    enum ForEachResult { kStop, kContinue };
}

// src: PC_PDB_2019 (class name).  Reasoned layout: only the members this function reads.
class BGSEquipSlot {
public:
    bool ConditionRequired(const ActorValueInfo* apActorValue) const;

    uint8_t pad00[0x20];
    BSTArray<BGSEquipSlot*, BSTArrayHeapAllocator> kParentSlots;   // 0x20
    uint32_t uiFlags;                                              // 0x38
    const ActorValueInfo* pConditionActorValue;                    // 0x40
};

// src: PC_PDB_2019 (functor roles).  Reasoned: the base-slot walk skips parents of slots flagged 0x2.
struct CheckSlotFunctor {
    bool operator()(const BGSEquipSlot* apSlot) const { return !((apSlot->uiFlags >> 1) & 1); }
};

struct ConditionSlotFunctor {
    BSContainer::ForEachResult operator()(const BGSEquipSlot* apSlot) const
    {
        return apSlot->pConditionActorValue != rpActorValue ? BSContainer::kContinue : BSContainer::kStop;
    }
    const ActorValueInfo* const& rpActorValue;
};

// The out-of-line instance of BGSEquipSlot::ForEachBaseSlot for these two functors.
extern BSContainer::ForEachResult BGSEquipSlot_ForEachBaseSlot_lambda_e417bb30_lambda_821a44ef(const BGSEquipSlot* apSlot, const CheckSlotFunctor& arCheck, const ConditionSlotFunctor& arVisit);

inline BSContainer::ForEachResult ForEachParent(const BSTArray<BGSEquipSlot*, BSTArrayHeapAllocator>& arSlots, const CheckSlotFunctor& arCheck, const ConditionSlotFunctor& arVisit)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    BGSEquipSlot* const* ppSlot = arSlots.size == 0 ? nullptr : static_cast<BGSEquipSlot* const*>(arSlots.data);
    BGSEquipSlot* const* ppEnd = arSlots.size == 0 ? nullptr : static_cast<BGSEquipSlot* const*>(arSlots.data) + arSlots.size;
    for (; ppSlot != ppEnd; ++ppSlot) {
        eResult = BGSEquipSlot_ForEachBaseSlot_lambda_e417bb30_lambda_821a44ef(*ppSlot, arCheck, arVisit);
        if (eResult != BSContainer::kContinue) {
            break;
        }
    }
    return eResult;
}

inline BSContainer::ForEachResult ForEachBaseSlot(const BGSEquipSlot* apSlot, const CheckSlotFunctor& arCheck, const ConditionSlotFunctor& arVisit)
{
    if (apSlot->kParentSlots.size != 0) {
        if (!arCheck(apSlot)) {
            return BSContainer::kContinue;
        }
        return ForEachParent(apSlot->kParentSlots, arCheck, arVisit);
    }
    return arVisit(apSlot);
}

// src: PC_PDB_2019 0x140ca9f90
bool BGSEquipSlot::ConditionRequired(const ActorValueInfo* apActorValue) const {
    const ConditionSlotFunctor kVisit = {apActorValue};
    const CheckSlotFunctor kCheck = {};
    return ForEachBaseSlot(this, kCheck, kVisit) == BSContainer::kStop;
}

// @f4 0x140caa040  bscore/BSTArray.inl:1313
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ConstructDefaultItems {
void BGSObjectInstance_ctor_TESForm(void* member, uint32_t zero, uint32_t unused);

struct Slot
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t pad1c;
    void* unk20;
};

struct SlotTable
{
    void* unk00;
    Slot* slots;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_ConstructDefaultItems(SlotTable* table, uint32_t aiStartIndex, uint32_t aiCount)
{
    Slot* slot = table->slots + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (slot != 0)
        {
            BGSObjectInstance_ctor_TESForm(slot, 0, 0);
            slot->unk10 = 0;
            slot->unk18 = 0xffffffff;
            slot->unk20 = 0;
        }
        ++slot;
    }
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_ConstructDefaultItems

// @f4 0x140caa180  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSDamageType_int_ActorUtils_2 {
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t m_next;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSDamageType_int_ActorUtils_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSDamageType_int_ActorUtils_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* res = 0;
    if (apTable) {
        TableEntry* entry = &apTable[aHashValue & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = aKey;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSDamageType_int_ActorUtils_2

// @f4 0x140caa200  bscore/BSTScatterTable.h:1133
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_BGSDamageType(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}

// @f4 0x140caa2a0  game/ai/AIProcess.h:1372
namespace ns_AIProcess_GetEquippedItems_ActorUtils {
struct AIProcess_GetEquippedItems_ActorUtils_Owner;
struct AIProcess_GetEquippedItems_ActorUtils_Target;

BSSpinLock* AIProcess_GetEquippedItemArrayLock(AIProcess_GetEquippedItems_ActorUtils_Owner* owner);
AIProcess_GetEquippedItems_ActorUtils_Target* AIProcess_GetEquippedItemArray(AIProcess_GetEquippedItems_ActorUtils_Owner* owner);
void BSSpinLock_Lock(BSSpinLock* lock, int spins);
void BSTArray_CopyTo_EquippedItem(AIProcess_GetEquippedItems_ActorUtils_Target* target, void* argument);

// Forwards the argument to the owner's target while holding the owner's lock, when it has one.
void AIProcess_GetEquippedItems_ActorUtils(AIProcess_GetEquippedItems_ActorUtils_Owner* owner, void* arEquippedItemArray)
{
    BSSpinLock* lock = AIProcess_GetEquippedItemArrayLock(owner);
    if (lock) {
        BSSpinLock_Lock(lock, 0);
    }
    AIProcess_GetEquippedItems_ActorUtils_Target* target = AIProcess_GetEquippedItemArray(owner);
    if (target) {
        BSTArray_CopyTo_EquippedItem(target, arEquippedItemArray);
    }
    if (lock) {
        lock->Unlock();
    }
}
}   // namespace ns_AIProcess_GetEquippedItems_ActorUtils

// @f4 0x140caa330  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSDamageType {


HashEntry* BSTScatterTableKernel_GetNewEntry_BGSDamageType(HashTable* table, HashEntry* apTable)
{
    HashEntry* freeEntry = nullptr;
    const uint32_t freeCount = table->freeCount;
    if (freeCount != 0)
    {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do
        {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            HashEntry* entry = &apTable[index];
            freeEntry = entry->next == nullptr ? entry : freeEntry;
        }
        while (freeEntry == nullptr);
        table->freeCount = freeCount - 1;
    }
    return freeEntry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSDamageType

// @f4 0x140caa3b0  bshavok/bhkCharacterController.inl:143
namespace ns_bhkCharacterController_GetPosition_NiPoint3A {
extern __m128 vHk2BSScaleSC_ActorUtils;

struct bhkCharacterController
{
    virtual void unknown000() {}
    virtual void DeleteThis() {}
    virtual void GetRTTI() {}
    virtual void unknown018() {}
    virtual void unknown020() {}
    virtual void IsSwitchNode() {}
    virtual void IsFadeNode() {}
    virtual void IsMultiBoundNode() {}
    virtual void IsGeometry() {}
    virtual void IsTriStrips() {}
    virtual void IsTriShape() {}
    virtual void IsDynamicTriShape() {}
    virtual void IsSegmentedTriShape() {}
    virtual void IsSubIndexTriShape() {}
    virtual void IsNiGeometry() {}
    virtual void IsNiTriBasedGeom() {}
    virtual void IsNiTriShape() {}
    virtual void IsParticlesGeom() {}
    virtual void IsParticleSystem() {}
    virtual void IsLinesGeom() {}
    virtual void IsLight() {}
    virtual void IsBhkNiCollisionObject() {}
    virtual void IsBhkBlendCollisionObject() {}
    virtual void IsBhkRigidBody() {}
    virtual void IsBhkLimitedHingeConstraint() {}
    virtual void IsbhkNPCollisionObject() {}
    virtual void CreateClone() {}
    virtual void LoadBinary() {}
    virtual void LinkObject() {}
    virtual void RegisterStreamables() {}
    virtual void SaveBinary() {}
    virtual void IsEqual() {}
    virtual void ProcessClone() {}
    virtual void PostLinkObject() {}
    virtual void StreamCanSkip() {}
    virtual void GetStreamableRTTI() {}
    virtual void GetBlockAllocationSize() {}
    virtual void GetGroup() {}
    virtual void SetGroup() {}
    virtual void IsNiControllerManager() {}
    virtual void SetSceneGraphObject() {}
    virtual void UpdateWorldData() {}
    virtual void Initialize() {}
    virtual void Convert() {}
    virtual void LockMotionImpl() {}
    virtual void CreateInstance() {}
    virtual void AddToWorld() {}
    virtual void RemoveFromWorld() {}
    virtual void SetCollisionFilterInfo() {}
    virtual void GetKeepDistanceImpl() {}
    virtual void InitPhysicsSystemImpl() {}
    virtual void GetPositionImpl(__m128* values, uint8_t flag) {}
    void GetPosition(__m128* result);
};

void bhkCharacterController::GetPosition(__m128* arPos)
{
    __m128 hkp;
    GetPositionImpl(&hkp, 1);
    *arPos = _mm_mul_ps(vHk2BSScaleSC_ActorUtils, hkp);
}
}   // namespace ns_bhkCharacterController_GetPosition_NiPoint3A

// @f4 0x140caa3e0  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BGSDamageType_Hash {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_BGSDamageType_Hash(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BGSDamageType_Hash

// @f4 0x140caa4a0  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSDamageType()
{
}

// @f4 0x140caa4b0  bscore/BSTObjectArena.h:66
void* BSTObjectArena_PageEnd_ActorValueInfo(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}

// @f4 0x140caa4c0  bscore/BSTObjectArena.h:68
namespace ns_BSTObjectArena_PageEndT_ActorValueInfo {
void* BSTObjectArena_PageEndT_ActorValueInfo(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x200);
}
}   // namespace ns_BSTObjectArena_PageEndT_ActorValueInfo

// @f4 0x140caa4d0  game/misc/ActorUtils.h:112
namespace ns_ActorUtils_ArmorRatingVisitorBase_PostProcess {
namespace ActorUtils {
    class ArmorRatingVisitorBase;
}

// src: RTTI (slot 1 of ActorUtils::ArmorRatingVisitorBase's vtable); the function's name is not known. It does nothing (an empty virtual function).
void ActorUtils_ArmorRatingVisitorBase_PostProcess(ActorUtils::ArmorRatingVisitorBase* object)
{
}
}   // namespace ns_ActorUtils_ArmorRatingVisitorBase_PostProcess

// @f4 0x140caa4e0  bscore/BSTArray.inl:367
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_QAllocSize {
// The object this getter reads.
struct UnkObject {
    int32_t unk00;  // +0x00
    int32_t unk04;  // +0x04
    int32_t unk08;  // +0x08
    int32_t unk0c;  // +0x0c
    int32_t unk10;  // +0x10
};

int32_t BSTArray_EquippedItem_BSScrapArrayAllocator_QAllocSize(UnkObject *object)
{
    return object->unk10;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_QAllocSize

// @f4 0x140caa4f0  bscore/BSTObjectArena.h:157
namespace ns_BSTObjectArena_QEmpty_ActorValueInfo {
class NiAVObject {
public:
    bool BSTObjectArena_QEmpty_ActorValueInfo();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_QEmpty_ActorValueInfo()
{
    return flags == 0;
}
}   // namespace ns_BSTObjectArena_QEmpty_ActorValueInfo

// @f4 0x140caa500  shared/ai/ActorValue.h:323
namespace ns_ActorValue_QIGNORE_PLAYER_WHILE_FRENZIED {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot418() {
    return BSTSingletonImplicit_ActorValue_QInstance()[131];
}
}   // namespace ns_ActorValue_QIGNORE_PLAYER_WHILE_FRENZIED

// @f4 0x140caa590  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSDamageType {
// Element of the hashed array (0x18 bytes).
struct Node {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node* f20;     // +0x20 data

    void BSTScatterTableBase_Rehash_BGSDamageType();
};

extern void* ScrapHeap_Allocate(void*, uint64_t, int);
extern void BSCRC32_GenerateCRC_uint64(int*, void*, int);
extern void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSDamageType(Cls*, Node*, int, Node*);
extern void ScrapHeap_Deallocate(void*, void*);

void Cls::BSTScatterTableBase_Rehash_BGSDamageType()
{
    uint32_t count = f04;
    Node* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node* data = (Node*)ScrapHeap_Allocate(f18, (uint64_t)cap * sizeof(Node), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                BSCRC32_GenerateCRC_uint64(&h, p->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSDamageType(this, f20, h, p);
            }
            ++p;
        }
        ScrapHeap_Deallocate(f18, old);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSDamageType

// @f4 0x140caa660  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_ActorValueInfo {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_ActorValueInfo(Object* object, bool abFreeMemory)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_ActorValueInfo

// @f4 0x140caa6e0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_ActorValueInfo {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x200];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_ActorValueInfo(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x200) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x208);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x10;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_ActorValueInfo

// @f4 0x140caa770  bscore/BSTArray.inl:451
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_SetAllocSize {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_EquippedItem_BSScrapArrayAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_EquippedItem_BSScrapArrayAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 40);
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_SetAllocSize

// @f4 0x140caa7c0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSDamageType {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSDamageType(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_BGSDamageType(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSDamageType(Entry* entries, uint32_t auiHashValue, const Entry* apEntry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[auiHashValue & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_BGSDamageType(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_uint64(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), apEntry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), apEntry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BGSDamageType

// @f4 0x140caa910  bscore/BSTScatterTable.h:1077
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSDamageType_int_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSDamageType(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BGSDamageType(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSDamageType_int_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BGSDamageType(map);
}

// @f4 0x140caa9a0  bscore/BSTArray.inl:380
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_SetSize {
void* BSTArray_EquippedItem_BSScrapArrayAllocator_ConstructDefaultItems(void* self, uint32_t auiStart, uint32_t auiCount);
void BSTArray_EquippedItem_BSScrapArrayAllocator_DestructItems(void* self, uint32_t auiStart, uint32_t auiCount);
bool BSScrapArrayAllocator_Allocate(void* self, uint32_t auiCount, uint32_t auiItemSize);
extern "C" bool BSScrapArrayAllocator_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long uiRefCount;
};

class EquippedItemData
{
public:
    virtual void Unused00();
    virtual void DeleteThis();

    long m_uiRefCount;
};

class EquipOwningPointer
{
public:
    void DecRefCount()
    {
        TBO_InstanceData* pObject = m_pObject;
        if (pObject != NULL)
        {
            long lNewCount = _InterlockedDecrement(&pObject->uiRefCount);
            if (lNewCount == 0)
                delete pObject;
        }
    }

    TBO_InstanceData* m_pObject;
};

class EquipInstancePointer
{
public:
    void DecRefCount()
    {
        EquippedItemData* pObject = m_pObject;
        if (pObject != NULL)
        {
            long lNewCount = _InterlockedDecrement(&pObject->m_uiRefCount);
            if (!lNewCount)
                pObject->DeleteThis();
        }
    }

    EquippedItemData* m_pObject;
};

class EquippedItem
{
public:
    void Destroy()
    {
        pInstance.DecRefCount();
        pOwner.DecRefCount();
    }

    uint32_t uiUnk00;
    uint32_t uiUnk04;
    EquipOwningPointer pOwner;
    uint32_t uiUnk10;
    uint32_t uiUnk14;
    uint32_t uiUnk18;
    uint32_t uiUnk1C;
    EquipInstancePointer pInstance;
};

class EquippedArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    bool BSTArray_EquippedItem_BSScrapArrayAllocator_SetSize(uint32_t aiNewSize);

    __forceinline void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        EquippedItem* pItem = static_cast<EquippedItem*>(data) + aiStartIndex;
        if (aiCount == 0)
            return;
        size_t uiLeft = aiCount;
        do
        {
            pItem->Destroy();
            ++pItem;
        } while (--uiLeft);
    }
};

bool EquippedArray::BSTArray_EquippedItem_BSScrapArrayAllocator_SetSize(uint32_t aiNewSize)
{
    bool bResult = true;

    if (aiNewSize == 0)
    {
        if (data != NULL)
        {
            DestructItems(0, size);
            size = 0;
        }
    }
    else if (aiNewSize == size)
    {
        bResult = true;
    }
    else
    {
        if (aiNewSize > capacity)
        {
            if (!capacity)
                bResult = BSScrapArrayAllocator_Allocate(this, aiNewSize, sizeof(EquippedItem));
            else
                bResult = BSScrapArrayAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(EquippedItem));

            if (bResult)
                BSTArray_EquippedItem_BSScrapArrayAllocator_ConstructDefaultItems(this, size, aiNewSize - size);
        }
        else if (aiNewSize < size)
        {
            BSTArray_EquippedItem_BSScrapArrayAllocator_DestructItems(this, aiNewSize, size - aiNewSize);
        }
        else
        {
            BSTArray_EquippedItem_BSScrapArrayAllocator_ConstructDefaultItems(this, size, aiNewSize - size);
        }
    }

    if (bResult)
        size = aiNewSize;
    return bResult;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_SetSize

// @f4 0x140caaaf0  game/misc/ActorUtils.h:111
namespace ns_ActorUtils_ArmorRatingVisitorBase_ShouldProcess {
namespace ActorUtils {
class ArmorRatingVisitorBase {
public:
    virtual bool ShouldProcess() const;
};

bool ArmorRatingVisitorBase::ShouldProcess() const
{
    return true;
}
}
}   // namespace ns_ActorUtils_ArmorRatingVisitorBase_ShouldProcess

// @f4 0x140caab00  bscore/BSTArray.inl:286
namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_begin {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* BSTArray_BGSKeyword_BSTArrayHeapAllocator_begin(Owner* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_begin

// @f4 0x140caab20  bscore/BSTArray.inl:286

extern "C" uint64_t* BSTArray_EquippedItem_BSScrapArrayAllocator_begin(SourceStruct* self, uint64_t* dest)
{
    SourceStruct* pSelf = self;
    uint32_t* pUnk18 = (uint32_t*)((uint8_t*)pSelf + 0x18);

    if (*pUnk18 == 0)
    {
        *dest = 0;
    }
    else
    {
        uint64_t* pUnk08 = (uint64_t*)((uint8_t*)pSelf + 0x8);
        uint64_t val = *pUnk08;
        *dest = val;
    }
    return dest;
}

// @f4 0x140caab40  bscore/BSTArray.inl:308
namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_end {
extern "C" uint64_t* BSTArray_BGSKeyword_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BGSKeyword_BSTArrayHeapAllocator_end

// @f4 0x140caab70  bscore/BSTArray.inl:308
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_end {
struct SourceStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

extern "C" uint64_t* BSTArray_EquippedItem_BSScrapArrayAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk18;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t base = self->unk08;
        uint64_t multiplier = static_cast<uint64_t>(count) * 5;
        *dest = base + (multiplier << 3);
    }

    return dest;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_end

// @f4 0x142a9ad90  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorUtils {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorUtils();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorUtils() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorUtils);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorUtils

// @f4 0x142a9adc0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ActorUtils()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a9add0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorUtils {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorUtils();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorUtils

// @f4 0x142a9ade0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorUtils {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorUtils();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorUtils

// @f4 0x142a9adf0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorUtils {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorUtils();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorUtils);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorUtils

// @f4 0x142a9ae00  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorUtils();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorUtils()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorUtils);
}

// @f4 0x142a9ae10  bscore/bscoremath.h:47
namespace ns_init_DEG_15_ActorUtils {
extern float DEG_1_ActorUtils;
extern float real_41700000;
extern float DEG_15_ActorUtils;

void init_DEG_15_ActorUtils()
{
	DEG_15_ActorUtils = real_41700000 * DEG_1_ActorUtils;
}
}   // namespace ns_init_DEG_15_ActorUtils

// @f4 0x142a9ae30  bscore/bscoremath.h:44
namespace ns_init_DEG_1_ActorUtils {
extern float DEG_TO_RAD_ActorUtils;
extern float DEG_1_ActorUtils;

void init_DEG_1_ActorUtils()
{
    DEG_1_ActorUtils = DEG_TO_RAD_ActorUtils;
}
}   // namespace ns_init_DEG_1_ActorUtils

// @f4 0x142a9ae50  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ActorUtils {
extern unsigned char EmptyIdentifierSC_ActorUtils[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ActorUtils()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ActorUtils, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ActorUtils

// @f4 0x142a9ae60  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_ActorUtils;
extern float fBS2HkScaleSC_ActorUtils;

float init_bhkConvert_fBS2HkScaleSC_ActorUtils()
{
    fBS2HkScaleSC_ActorUtils = 1.0f / fHk2BSScaleSC_ActorUtils;
    return 1.0f / fHk2BSScaleSC_ActorUtils;
}

// @f4 0x142a9ae80  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorUtils {
extern float DEG_15_ActorUtils;
extern float fMaxAngleToConsiderForwardC_ActorUtils;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorUtils()
{
    fMaxAngleToConsiderForwardC_ActorUtils = DEG_15_ActorUtils;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ActorUtils

// @f4 0x142a9aea0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorUtils {
extern float DEG_15_ActorUtils;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorUtils;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorUtils()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorUtils = DEG_15_ActorUtils;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ActorUtils

// @f4 0x142a9aec0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_ActorUtils {
extern float DEG_1_ActorUtils;
extern float fSmallAngleS_ActorUtils;

void init_Movement_Constants_fSmallAngleS_ActorUtils()
{
    fSmallAngleS_ActorUtils = DEG_1_ActorUtils;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ActorUtils

// @f4 0x142a9aee0  bspathfinding/MovementDefines.h:208
extern float DEG_1_ActorUtils;
extern float fSmallAngleSpeedS_ActorUtils;

void init_Movement_Constants_fSmallAngleSpeedS_ActorUtils()
{
    fSmallAngleSpeedS_ActorUtils = DEG_1_ActorUtils;
}

// @f4 0x142a9afe0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_ActorUtils {
extern float fBS2HkScaleSC_ActorUtils;
extern float vBS2HkScaleSC_ActorUtils;
extern float vBS2HkScaleSC_m128_f32_1_ActorUtils;
extern float vBS2HkScaleSC_m128_f32_2_ActorUtils;

void init_bhkConvert_vBS2HkScaleSC_ActorUtils()
{
	vBS2HkScaleSC_ActorUtils = fBS2HkScaleSC_ActorUtils;
	vBS2HkScaleSC_m128_f32_1_ActorUtils = fBS2HkScaleSC_ActorUtils;
	vBS2HkScaleSC_m128_f32_2_ActorUtils = fBS2HkScaleSC_ActorUtils;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ActorUtils

// @f4 0x142a9b010  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_ActorUtils {
extern float fHk2BSScaleSC_ActorUtils;
extern float vHk2BSScaleSC_ActorUtils;
extern float vHk2BSScaleSC_m128_f32_1_ActorUtils;
extern float vHk2BSScaleSC_m128_f32_2_ActorUtils;

void init_bhkConvert_vHk2BSScaleSC_ActorUtils()
{
	vHk2BSScaleSC_ActorUtils = fHk2BSScaleSC_ActorUtils;
	vHk2BSScaleSC_m128_f32_1_ActorUtils = fHk2BSScaleSC_ActorUtils;
	vHk2BSScaleSC_m128_f32_2_ActorUtils = fHk2BSScaleSC_ActorUtils;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ActorUtils

// @f4 0x142bd7420
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorUtils {
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ActorUtils

// @f4 0x142bd7480
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ActorUtils()
{
}

// @f4 0x142bd7490
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ActorUtils

// @f4 0x142bd74a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ActorUtils

// @f4 0x142bd74b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorUtils {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorUtils()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ActorUtils

// @f4 0x142bd74c0
namespace ns_atexit_fVertibirdAvoidNodeSizeS {
extern "C" void SettingT_INISettingCollection_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char SettingT_INISettingCollection_vftable;

struct SettingCollection
{
    virtual void v0();
    virtual void Add();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_INISettingCollection_pCollection;

// src: STRING "fVertibirdAvoidNodeSize" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *fVertibirdAvoidNodeSizeS;

void SettingDestructor_fVertibirdAvoidNodeSize()
{
    fVertibirdAvoidNodeSizeS = &SettingT_INISettingCollection_vftable;

    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Remove(&fVertibirdAvoidNodeSizeS);

    Setting_dtor(&fVertibirdAvoidNodeSizeS);
}
}   // namespace ns_atexit_fVertibirdAvoidNodeSizeS

// @f4 0x142bd7500
namespace ns_atexit_fVertibirdAvoidNodeSpacingS {
class INISettingCollection {
public:
    virtual void Reserved00() = 0;
    virtual void Add() = 0;
    virtual void RegisterSetting(void* setting) = 0;
};

template <class Collection>
class SettingT {
public:
    SettingT() {}
    virtual void Reserved00();
};

extern SettingT<INISettingCollection> fVertibirdAvoidNodeSpacingS;
extern INISettingCollection* SettingT_INISettingCollection_pCollection;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* object);

void atexit_fVertibirdAvoidNodeSpacingS() {
    new (&fVertibirdAvoidNodeSpacingS) SettingT<INISettingCollection>();
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->RegisterSetting(&fVertibirdAvoidNodeSpacingS);
    return Setting_dtor(&fVertibirdAvoidNodeSpacingS);
}
}   // namespace ns_atexit_fVertibirdAvoidNodeSpacingS
