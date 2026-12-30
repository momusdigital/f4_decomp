// Functions of shared/tesforms/character/BGSEntryPoint in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdarg.h>
#include <emmintrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "enums/BSContainer.h"

// @f4 0x140560bf0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSEntryPoint_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x140560c10  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSEntryPoint_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSEntryPoint_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140560c50  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSEntryPoint_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x140560c60  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSEntryPoint_lambda_3917b636_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x140560cb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSEntryPoint_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BGSEntryPoint_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSEntryPoint_lambda_4b841932_operator_call

// @f4 0x140560d00  shared/tesforms/character/BGSEntryPoint.cpp:281
namespace ns_BGSEntryPoint_HandleEntryPoint {
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refCount;
};
class ExtraDataList {
public:
  TBO_InstanceData *GetInstanceData() const throw();
};
class TESFileArray;
class TESForm {
public:
  virtual ~TESForm();
  TESFileArray* sourceFiles;
  unsigned int formFlags;
  unsigned int formID;
};
class BGSObjectInstance {
public:
  TESForm *object;
  TBO_InstanceData *instanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *) throw();
  ~BGSObjectInstance() throw() {
    TBO_InstanceData *p = instanceData;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
class PerkEntryVisitor;
template <class T> class BSTSmartPointer {
public:
  T *pointer;
  T *operator->() const { return pointer; }
};
class Actor : public TESForm {
public:
  virtual void GetFormComponentType();
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Unk004();
  virtual void Unk005();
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
  virtual void Unk031();
  virtual void Unk032();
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
  virtual void Unk04B();
  virtual void Unk04C();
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
  virtual void Unk06F();
  virtual void Unk070();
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
  virtual void Unk08A();
  virtual void Unk08B();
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
  virtual void Unk0A0();
  virtual void Unk0A1();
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
  virtual void Unk0B2();
  virtual void Unk0B3();
  virtual void Unk0B4();
  virtual void Unk0B5();
  virtual void OnAddCellPerformQueueReference();
  virtual void DoMoveToHigh();
  virtual void TryMoveToMiddleLow();
  virtual void TryChangeSkyCellActorsProcessLevel();
  virtual void SetDisplayGeometry();
  virtual void TryUpdateActorLastSeenTime();
  virtual void SaveGameTest();
  virtual void GetSaveParentCell();
  virtual void SetParentCell();
  virtual void IsDead();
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
  virtual void EndDialogue();
  virtual void SetUpTalkingActivatorActor();
  virtual void InitiateFlee();
  virtual void InitiateGetUpPackage();
  virtual void PutCreatedPackage();
  virtual void UpdateAlpha();
  virtual void SetAlpha();
  virtual void GetAlpha();
  virtual void IsInCombat();
  virtual void UpdateCombat();
  virtual void StopCombat();
  virtual void GetUsesAttackPercents();
  virtual void GetPowerAttackPercent();
  virtual void WeaponSwingCallBack();
  virtual void SetActorStartingPosition();
  virtual void SetLifeState();
  virtual void HasBeenAttacked();
  virtual void SetBeenAttacked();
  virtual void UseSkill();
  virtual void IsAtPoint();
  virtual void IsInFaction();
  virtual bool HasPerkEntries(unsigned char aucEntryPoint) const;
  virtual void ForEachPerkEntry(unsigned char aucEntryPoint, PerkEntryVisitor &arVisitor) const;
  void VisitPerkEntries(unsigned char aucEntryPoint, PerkEntryVisitor &arVisitor) const throw() { ForEachPerkEntry(aucEntryPoint, arVisitor); }
  char pad18[0x100 - 0x18];
  BSTSmartPointer<ExtraDataList> extraList;
};
struct EntryPointData {
  unsigned char ucNumFilters;
  char pad01[0xF];
  unsigned char eFunctionType;
  char pad11[0xF];
};
struct EntryPointFunctionData {
  unsigned char ucNumArguments;
  char pad01[3];
};
extern EntryPointData BGSEntryPoint_EntryPoints_0_FilterParameters_cCount[];
extern EntryPointFunctionData BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount[];
extern const void *HandleEntryPointVisitor_vftable[];

struct HandleEntryPointVisitor {
  const void *const *vtable;
  Actor *pPerkOwner;
  unsigned int eFunctionType;
  void **ppFilterForms;
  void **ppFunctionArguments;
  unsigned char ucNumFilters;
  unsigned char ucNumArguments;
};

class BGSEntryPoint {
public:
  enum ENTRY_POINT : int { kTotal = 158 };
  static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor *apPerkOwner, ...);
};

// src: PC_PDB_2019 0x140560d00
bool BGSEntryPoint::HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor *apPerkOwner, ...) {
  if (!apPerkOwner || !apPerkOwner->formID || aeEntryPoint >= kTotal)
    return false;
  bool handled = false;
  if (apPerkOwner->HasPerkEntries(static_cast<unsigned char>(aeEntryPoint))) {
    unsigned char ucNumFilters = BGSEntryPoint_EntryPoints_0_FilterParameters_cCount[aeEntryPoint].ucNumFilters;
    unsigned int eFunctionType = BGSEntryPoint_EntryPoints_0_FilterParameters_cCount[aeEntryPoint].eFunctionType;
    unsigned char ucNumArguments = BGSEntryPointFunction_EntryPointFunctionTypeArgumentCount[eFunctionType].ucNumArguments;
    BGSObjectInstance ownerInstance(apPerkOwner, apPerkOwner->extraList->GetInstanceData());
    void *pfilterForms[10];
    void *pfunctionArguments[10];
    pfilterForms[0] = &ownerInstance;
    va_list argList;
    va_start(argList, apPerkOwner);
    for (unsigned int i = 1; i < ucNumFilters; ++i)
      pfilterForms[i] = va_arg(argList, void *);
    bool valid = true;
    for (unsigned int i = 0; i < ucNumArguments; ++i) {
      void *pargument = va_arg(argList, void *);
      pfunctionArguments[i] = pargument;
      if (!pargument)
        valid = false;
    }
    if (valid) {
      HandleEntryPointVisitor visitor;
      visitor.vtable = HandleEntryPointVisitor_vftable;
      visitor.pPerkOwner = apPerkOwner;
      visitor.eFunctionType = eFunctionType;
      visitor.ppFilterForms = pfilterForms;
      visitor.ppFunctionArguments = pfunctionArguments;
      visitor.ucNumFilters = ucNumFilters;
      visitor.ucNumArguments = ucNumArguments;
      apPerkOwner->VisitPerkEntries(static_cast<unsigned char>(aeEntryPoint),
                                    *reinterpret_cast<PerkEntryVisitor *>(&visitor));
      handled = true;
    }
    va_end(argList);
  }
  return handled;
}
}   // namespace ns_BGSEntryPoint_HandleEntryPoint

// @f4 0x140560f00  shared/tesforms/character/BGSEntryPoint.cpp:340
namespace ns_BGSEntryPoint_SetConditionParams {
class TESForm;

// One condition tab of a perk entry point: its label and whether its argument is a form to collect.
struct EntryPointConditionTab
{
    const char* label;       // 00
    bool        collectArg;  // 08
};

// src: string in the exe (the perk entry point table: "Mod Breath Timer", ...)
struct EntryPointInfo
{
    const char*             name;      // 00
    uint8_t                 numTabs;   // 08
    EntryPointConditionTab* tabs;      // 10
    void*                   function;  // 18
};

extern EntryPointInfo BGSEntryPoint_EntryPoints[];  // the perk entry point table

// A short list of up to five forms (cleared by ConditionCheckParams_ClearExtraForms, added to without duplicates by ConditionCheckParams_AddExtraForm).
struct EntryPointFormList;

void ConditionCheckParams_ClearExtraForms(EntryPointFormList* list);                  // clears the list
void ConditionCheckParams_AddExtraForm(EntryPointFormList* list, TESForm* form);   // adds a form unless already there

// reasoned name: gathers the form arguments of an entry point's condition tabs
void CollectEntryPointArgumentForms(int aeEntryPoint, EntryPointFormList* arParams, TESForm** const* apFilterForms)
{
    ConditionCheckParams_ClearExtraForms(arParams);
    for (uint32_t i = 0; i < BGSEntryPoint_EntryPoints[aeEntryPoint].numTabs; ++i)
    {
        if (BGSEntryPoint_EntryPoints[aeEntryPoint].tabs[i].collectArg)
            ConditionCheckParams_AddExtraForm(arParams, *apFilterForms[i]);
    }
}
}   // namespace ns_BGSEntryPoint_SetConditionParams

// @f4 0x140560fa0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSEntryPoint_lambda_93a4f477_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSEntryPoint_lambda_93a4f477_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSEntryPoint_lambda_93a4f477_operator_call

// @f4 0x140561020  bsmain/BSQueuedResourceCollection.h:216
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSEntryPoint_lambda_cdfa27e4_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}

// @f4 0x1405610b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSEntryPoint_lambda_fe3bb49d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSEntryPoint_lambda_fe3bb49d_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSEntryPoint_lambda_fe3bb49d_operator_call

// @f4 0x1405610d0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSEntryPoint_lambda_fe3bb49d_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}

// @f4 0x140561120  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSEntryPoint_lambda_64e18497_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BGSEntryPoint_lambda_64e18497_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSEntryPoint_lambda_64e18497_operator_call

// @f4 0x140561170  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSEntryPoint_lambda_64e18497_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSEntryPoint_lambda_64e18497_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSEntryPoint_lambda_64e18497_helper_func_cdecl

// @f4 0x140561220  shared/tesforms/character/BGSEntryPoint.cpp:254
namespace ns_HandleEntryPointVisitor_operator_call {
typedef void (*StoredCallback1)(uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t, uint64_t, uint64_t, uint64_t);
typedef uint64_t (*StoredCallback3)(uint64_t);
typedef uint64_t (*StoredCallback4)(uint64_t);
void ConditionCheckParams_ctor_TESCondition(uint64_t);
void BGSEntryPointFunction_ExecuteFunction(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t HandleEntryPointVisitor_operator_call(int64_t argument1,int64_t *apPerkEntry)

{
  char value1;
  uint8_t value2;
  uint64_t value3;
  uint8_t params [112];

  if (apPerkEntry != (int64_t *)0x0) {
    ConditionCheckParams_ctor_TESCondition((uint64_t)(params));
    (*reinterpret_cast<const StoredCallback1*>((*apPerkEntry + 0x40)))((uint64_t)(apPerkEntry), (uint64_t)(params), (uint64_t)(*(uint64_t *)(argument1 + 0x18)));
    value1 = (char)((*reinterpret_cast<const StoredCallback2*>(*apPerkEntry))((uint64_t)(apPerkEntry), (uint64_t)(*(uint8_t *)(argument1 + 0x28)), (uint64_t)(*(uint64_t *)(argument1 + 0x18)), (uint64_t)(params)));
    if (value1 != '\0') {
      value3 = (*reinterpret_cast<const StoredCallback3*>((*apPerkEntry + 0x10)))((uint64_t)(apPerkEntry));
      value2 = (uint8_t)((*reinterpret_cast<const StoredCallback4*>((*apPerkEntry + 8)))((uint64_t)(apPerkEntry)));
      BGSEntryPointFunction_ExecuteFunction((uint64_t)(value2),(uint64_t)(*(uint64_t *)(argument1 + 8)),(uint64_t)(*(uint32_t *)(argument1 + 0x10)),(uint64_t)(
                    *(uint8_t *)(argument1 + 0x29)),(uint64_t)(*(uint64_t *)(argument1 + 0x20)),(uint64_t)(value3));
    }
  }
  return BSContainer::Continue;
}
}   // namespace ns_HandleEntryPointVisitor_operator_call

// @f4 0x1429d2d30  shared/tesforms/character/BGSEntryPoint.cpp:64
namespace ns_init_BGSEntryPoint_EntryPoints {
struct ConditionParameter;
struct ConditionSignature {
    size_t count;
    const ConditionParameter* parameters;
};

struct PerkEntryPoint {
    const char* name;
    ConditionSignature conditions;
    size_t flags;
};

extern PerkEntryPoint BGSEntryPoint_EntryPoints[];
extern const ConditionSignature pPerkOwner;
extern const ConditionSignature pPerkOwnerWeapon;
extern const ConditionSignature pPerkOwnerWeaponSpell;
extern const ConditionSignature pPerkOwnerWeaponTarget;
extern const ConditionSignature pPerkOwnerWeaponDamageTypeTarget;
extern const ConditionSignature pPerkOwnerTarget;
extern const ConditionSignature pPerkOwnerAttacker;
extern const ConditionSignature pPerkOwnerAttackerWeapon;
extern const ConditionSignature pPerkOwnerAttackerWeaponDamageType;
extern const ConditionSignature pPerkOwnerItem;
extern const ConditionSignature pPerkOwnerMine;
extern const ConditionSignature pPerkOwnerSpell;
extern const ConditionSignature pPerkOwnerSpellTarget;
extern const ConditionSignature pPerkOwnerEnchantmentItem;
extern const ConditionSignature pPerkOwnerTargetItem;
extern const ConditionSignature pPerkOwnerLockedRef;
extern const ConditionSignature pPerkOwnerCasterSpellDamageType;
extern const ConditionSignature pPerkOwnerTargetSpellDamageType;

void init_BGSEntryPoint_EntryPoints() {
    BGSEntryPoint_EntryPoints[0].conditions = pPerkOwner;  // Mod Breath Timer
    BGSEntryPoint_EntryPoints[1].conditions = pPerkOwnerWeaponTarget;  // Mod My Critical Hit Chance
    BGSEntryPoint_EntryPoints[2].conditions = pPerkOwnerWeaponTarget;  // Mod My Critical Hit Damage Mult
    BGSEntryPoint_EntryPoints[3].conditions = pPerkOwnerMine;  // Mod Mine Explode Chance
    BGSEntryPoint_EntryPoints[4].conditions = pPerkOwnerAttackerWeapon;  // Mod Incoming Limb Damage
    BGSEntryPoint_EntryPoints[5].conditions = pPerkOwner;  // Mod Book Actor Value Bonus
    BGSEntryPoint_EntryPoints[6].conditions = pPerkOwner;  // Mod Recovered Health
    BGSEntryPoint_EntryPoints[7].conditions = pPerkOwnerAttacker;  // Set Should Attack
    BGSEntryPoint_EntryPoints[8].conditions = pPerkOwnerTarget;  // Mod Buy Prices
    BGSEntryPoint_EntryPoints[9].conditions = pPerkOwnerTarget;  // Add Leveled List On Death
    BGSEntryPoint_EntryPoints[10].conditions = pPerkOwner;  // Set Max Carry Weight
    BGSEntryPoint_EntryPoints[11].conditions = pPerkOwnerSpell;  // Mod Addiction Chance
    BGSEntryPoint_EntryPoints[12].conditions = pPerkOwner;  // Mod Addiction Duration
    BGSEntryPoint_EntryPoints[13].conditions = pPerkOwner;  // Mod Positive Chem Duration
    BGSEntryPoint_EntryPoints[14].conditions = pPerkOwnerTarget;  // Activate
    BGSEntryPoint_EntryPoints[15].conditions = pPerkOwner;  // Ignore Running During Detection
    BGSEntryPoint_EntryPoints[16].conditions = pPerkOwner;  // Ignore Broken Lock
    BGSEntryPoint_EntryPoints[17].conditions = pPerkOwnerWeaponTarget;  // Mod Enemy Critical Hit Chance
    BGSEntryPoint_EntryPoints[18].conditions = pPerkOwnerWeaponTarget;  // Mod Sneak Attack Mult
    BGSEntryPoint_EntryPoints[19].conditions = pPerkOwner;  // Mod Max Placeable Mines
    BGSEntryPoint_EntryPoints[20].conditions = pPerkOwnerWeapon;  // Mod Bow Zoom
    BGSEntryPoint_EntryPoints[21].conditions = pPerkOwner;  // Mod Recover Arrow Chance
    BGSEntryPoint_EntryPoints[22].conditions = pPerkOwnerWeaponTarget;  // Mod Exp
    BGSEntryPoint_EntryPoints[23].conditions = pPerkOwner;  // Mod Telekinesis Distance
    BGSEntryPoint_EntryPoints[24].conditions = pPerkOwner;  // Mod Telekinesis Damage Mult
    BGSEntryPoint_EntryPoints[25].conditions = pPerkOwnerTarget;  // Mod Telekinesis Damage
    BGSEntryPoint_EntryPoints[26].conditions = pPerkOwnerTarget;  // Mod Bashing Damage
    BGSEntryPoint_EntryPoints[27].conditions = pPerkOwnerWeapon;  // Mod Power Attack Action Points
    BGSEntryPoint_EntryPoints[28].conditions = pPerkOwnerWeaponTarget;  // Mod Power Attack Damage
    BGSEntryPoint_EntryPoints[29].conditions = pPerkOwnerSpellTarget;  // Mod Spell Magnitude
    BGSEntryPoint_EntryPoints[30].conditions = pPerkOwnerSpellTarget;  // Mod Spell Duration
    BGSEntryPoint_EntryPoints[31].conditions = pPerkOwnerSpellTarget;  // Mod Secondary Value Weight
    BGSEntryPoint_EntryPoints[32].conditions = pPerkOwnerItem;  // Mod Armor Weight
    BGSEntryPoint_EntryPoints[33].conditions = pPerkOwnerAttacker;  // Mod Incoming Stagger
    BGSEntryPoint_EntryPoints[34].conditions = pPerkOwnerTarget;  // Mod Target Stagger
    BGSEntryPoint_EntryPoints[35].conditions = pPerkOwnerWeaponTarget;  // Mod Weapon Attack Damage
    BGSEntryPoint_EntryPoints[36].conditions = pPerkOwnerAttackerWeapon;  // Mod Incoming Weapon Damage
    BGSEntryPoint_EntryPoints[37].conditions = pPerkOwnerWeaponTarget;  // Mod Target Damage Resistance
    BGSEntryPoint_EntryPoints[38].conditions = pPerkOwnerSpell;  // Mod Spell Cost
    BGSEntryPoint_EntryPoints[39].conditions = pPerkOwner;  // Mod Percent Blocked
    BGSEntryPoint_EntryPoints[40].conditions = pPerkOwner;  // Mod Shield Deflect Arrow Chance
    BGSEntryPoint_EntryPoints[41].conditions = pPerkOwnerSpell;  // Mod Incoming Spell Magnitude
    BGSEntryPoint_EntryPoints[42].conditions = pPerkOwnerSpell;  // Mod Incoming Spell Duration
    BGSEntryPoint_EntryPoints[43].conditions = pPerkOwnerTarget;  // Mod Player Intimidation
    BGSEntryPoint_EntryPoints[44].conditions = pPerkOwnerWeaponTarget;  // Mod Ricochet Chance
    BGSEntryPoint_EntryPoints[45].conditions = pPerkOwnerWeaponTarget;  // Mod Ricochet Damage
    BGSEntryPoint_EntryPoints[46].conditions = pPerkOwnerTarget;  // Mod Bribe Amount
    BGSEntryPoint_EntryPoints[47].conditions = pPerkOwnerTarget;  // Mod Detection Light
    BGSEntryPoint_EntryPoints[48].conditions = pPerkOwnerTarget;  // Mod Detection Movement
    BGSEntryPoint_EntryPoints[49].conditions = pPerkOwner;  // Mod Scrap Reward Mult
    BGSEntryPoint_EntryPoints[50].conditions = pPerkOwnerWeapon;  // Set Sweep Attack
    BGSEntryPoint_EntryPoints[51].conditions = pPerkOwnerWeaponTarget;  // Apply Combat Hit Spell
    BGSEntryPoint_EntryPoints[52].conditions = pPerkOwnerTarget;  // Apply Bashing Spell
    BGSEntryPoint_EntryPoints[53].conditions = pPerkOwnerSpellTarget;  // Apply Reanimate Spell
    BGSEntryPoint_EntryPoints[54].conditions = pPerkOwner;  // Set Boolean Graph Variable
    BGSEntryPoint_EntryPoints[55].conditions = pPerkOwnerSpell;  // Mod Spell Casting Sound Event
    BGSEntryPoint_EntryPoints[56].conditions = pPerkOwnerTargetItem;  // Mod Pickpocket Chance
    BGSEntryPoint_EntryPoints[57].conditions = pPerkOwnerTarget;  // Mod Detection Sneak Skill
    BGSEntryPoint_EntryPoints[58].conditions = pPerkOwner;  // Mod Falling Damage
    BGSEntryPoint_EntryPoints[59].conditions = pPerkOwnerLockedRef;  // Mod Lockpick Sweet Spot
    BGSEntryPoint_EntryPoints[60].conditions = pPerkOwnerTarget;  // Mod Sell Prices
    BGSEntryPoint_EntryPoints[61].conditions = pPerkOwnerTargetItem;  // Set Pickpocket Equipped Item
    BGSEntryPoint_EntryPoints[62].conditions = pPerkOwner;  // Set Player Gate Lockpick
    BGSEntryPoint_EntryPoints[63].conditions = pPerkOwner;  // Set Lockpick Starting Arc
    BGSEntryPoint_EntryPoints[64].conditions = pPerkOwner;  // Set Progression Picking
    BGSEntryPoint_EntryPoints[65].conditions = pPerkOwner;  // Set Lockpicks Unbreakable
    BGSEntryPoint_EntryPoints[66].conditions = pPerkOwner;  // Mod Alchemy Effectiveness
    BGSEntryPoint_EntryPoints[67].conditions = pPerkOwnerAttackerWeapon;  // Apply Weapon Swing Spell
    BGSEntryPoint_EntryPoints[68].conditions = pPerkOwnerSpell;  // Mod Commanded Actor Limit
    BGSEntryPoint_EntryPoints[69].conditions = pPerkOwner;  // Apply Sneaking Spell
    BGSEntryPoint_EntryPoints[70].conditions = pPerkOwnerSpell;  // Mod Player Magic Slowdown
    BGSEntryPoint_EntryPoints[71].conditions = pPerkOwnerSpell;  // Mod Ward Magicka Absorption Pct
    BGSEntryPoint_EntryPoints[72].conditions = pPerkOwnerSpell;  // Mod Initial Ingredient Effects Learned
    BGSEntryPoint_EntryPoints[73].conditions = pPerkOwner;  // Purify Alchemy Ingredients
    BGSEntryPoint_EntryPoints[74].conditions = pPerkOwnerTarget;  // Set Filter Activation
    BGSEntryPoint_EntryPoints[75].conditions = pPerkOwnerSpell;  // Set Dual Cast
    BGSEntryPoint_EntryPoints[76].conditions = pPerkOwnerTarget;  // Mod Outgoing Explosion Limb Damage
    BGSEntryPoint_EntryPoints[77].conditions = pPerkOwnerEnchantmentItem;  // Mod Enchantment Power
    BGSEntryPoint_EntryPoints[78].conditions = pPerkOwnerTargetItem;  // Mod Soul Pct Captured to Weapon
    BGSEntryPoint_EntryPoints[79].conditions = pPerkOwnerWeaponTarget;  // Mod VATS Attack Action Points
    BGSEntryPoint_EntryPoints[80].conditions = pPerkOwnerWeaponTarget;  // Mod Reflect Damage Chance
    BGSEntryPoint_EntryPoints[81].conditions = pPerkOwnerTarget;  // Set Activate Label
    BGSEntryPoint_EntryPoints[82].conditions = pPerkOwnerTarget;  // Mod Kill Experience
    BGSEntryPoint_EntryPoints[83].conditions = pPerkOwnerWeaponSpell;  // Mod Poison Dose Count
    BGSEntryPoint_EntryPoints[84].conditions = pPerkOwnerTargetItem;  // Set Apply Placed Item
    BGSEntryPoint_EntryPoints[85].conditions = pPerkOwnerItem;  // Mod Armor Rating
    BGSEntryPoint_EntryPoints[86].conditions = pPerkOwnerLockedRef;  // Mod lockpicking crime chance
    BGSEntryPoint_EntryPoints[87].conditions = pPerkOwnerItem;  // Mod ingredients harvested
    BGSEntryPoint_EntryPoints[88].conditions = pPerkOwnerSpell;  // Mod Spell Range (Target Loc.)
    BGSEntryPoint_EntryPoints[89].conditions = pPerkOwnerTarget;  // Mod Critical Charge Mult on Ricochet
    BGSEntryPoint_EntryPoints[90].conditions = pPerkOwnerLockedRef;  // Mod lockpicking key reward chance
    BGSEntryPoint_EntryPoints[91].conditions = pPerkOwnerLockedRef;  // Mod Auto Lockpicking Chance
    BGSEntryPoint_EntryPoints[92].conditions = pPerkOwnerLockedRef;  // Mod Auto Hacking Chance
    BGSEntryPoint_EntryPoints[93].conditions = pPerkOwnerWeaponDamageTypeTarget;  // Mod Typed Weapon Attack Damage
    BGSEntryPoint_EntryPoints[94].conditions = pPerkOwnerAttackerWeaponDamageType;  // Mod Typed Incoming Weapon Damage
    BGSEntryPoint_EntryPoints[95].conditions = pPerkOwnerTarget;  // Mod Charisma Challenge Chance
    BGSEntryPoint_EntryPoints[96].conditions = pPerkOwner;  // Mod Sprint AP Drain Rate
    BGSEntryPoint_EntryPoints[97].conditions = pPerkOwner;  // Mod Drawn Weapon Weight Speed Effect
    BGSEntryPoint_EntryPoints[98].conditions = pPerkOwner;  // Set Player Gate Hacking
    BGSEntryPoint_EntryPoints[99].conditions = pPerkOwnerWeapon;  // Mod Player Explosion Damage
    BGSEntryPoint_EntryPoints[100].conditions = pPerkOwner;  // Mod Player Explosion Scale
    BGSEntryPoint_EntryPoints[101].conditions = pPerkOwner;  // Set Rads To Health Mult
    BGSEntryPoint_EntryPoints[102].conditions = pPerkOwner;  // Mod Actor Scope Stability
    BGSEntryPoint_EntryPoints[103].conditions = pPerkOwner;  // Mod Actor Grenade Speed Mult
    BGSEntryPoint_EntryPoints[104].conditions = pPerkOwner;  // Mod Explosion Force
    BGSEntryPoint_EntryPoints[105].conditions = pPerkOwnerWeapon;  // Mod VATS Penetration Min Visibility
    BGSEntryPoint_EntryPoints[106].conditions = pPerkOwner;  // Mod Rads for Rad Health Max
    BGSEntryPoint_EntryPoints[107].conditions = pPerkOwnerWeaponTarget;  // Mod VATS Player AP On Kill Chance
    BGSEntryPoint_EntryPoints[108].conditions = pPerkOwnerWeaponTarget;  // Set VATS Fill Critical Bar On Hit
    BGSEntryPoint_EntryPoints[109].conditions = pPerkOwnerWeaponTarget;  // Mod VATS Concentrated Fire Chance Bonus
    BGSEntryPoint_EntryPoints[110].conditions = pPerkOwner;  // Mod VATS Critical Count
    BGSEntryPoint_EntryPoints[111].conditions = pPerkOwnerWeaponTarget;  // Mod VATS Hold Em Steady Bonus
    BGSEntryPoint_EntryPoints[112].conditions = pPerkOwnerTargetSpellDamageType;  // Mod Typed Spell Magnitude
    BGSEntryPoint_EntryPoints[113].conditions = pPerkOwnerCasterSpellDamageType;  // Mod Typed Incoming Spell Magnitude
    BGSEntryPoint_EntryPoints[114].conditions = pPerkOwnerWeapon;  // Set VATS Gun-Fu Num Targets For Crits
    BGSEntryPoint_EntryPoints[115].conditions = pPerkOwnerAttackerWeapon;  // Mod Outgoing Limb Damage
    BGSEntryPoint_EntryPoints[116].conditions = pPerkOwner;  // Mod Restore Action Cost Value
    BGSEntryPoint_EntryPoints[117].conditions = pPerkOwner;  // Mod VATS Reload Action Points
    BGSEntryPoint_EntryPoints[118].conditions = pPerkOwnerAttackerWeapon;  // Mod Incoming Battery Damage
    BGSEntryPoint_EntryPoints[119].conditions = pPerkOwner;  // Mod VATS Critical Charge
    BGSEntryPoint_EntryPoints[120].conditions = pPerkOwner;  // Mod Exp Location
    BGSEntryPoint_EntryPoints[121].conditions = pPerkOwnerTarget;  // Mod Exp Speech
    BGSEntryPoint_EntryPoints[122].conditions = pPerkOwnerWeapon;  // Mod VATS Head Shot Chance
    BGSEntryPoint_EntryPoints[123].conditions = pPerkOwner;  // Mod VATS Hit Chance
    BGSEntryPoint_EntryPoints[124].conditions = pPerkOwner;  // Mod Incoming Explosion Damage
    BGSEntryPoint_EntryPoints[125].conditions = pPerkOwnerTarget;  // Mod Ammo Health Mult
    BGSEntryPoint_EntryPoints[126].conditions = pPerkOwner;  // Mod Hacking Guesses
    BGSEntryPoint_EntryPoints[127].conditions = pPerkOwner;  // Mod Terminal Lockout Time
    BGSEntryPoint_EntryPoints[128].conditions = pPerkOwnerTarget;  // Set Undetectable
    BGSEntryPoint_EntryPoints[129].conditions = pPerkOwnerTarget;  // Invest In Vendor
    BGSEntryPoint_EntryPoints[130].conditions = pPerkOwnerWeaponTarget;  // Mod Outgoing Limb Bash Damage
    BGSEntryPoint_EntryPoints[131].conditions = pPerkOwner;  // Set Run While Over Encumbered
    BGSEntryPoint_EntryPoints[132].conditions = pPerkOwner;  // Get Component Radar Distance
    BGSEntryPoint_EntryPoints[133].conditions = pPerkOwner;  // Show Grenade Trajectory
    BGSEntryPoint_EntryPoints[134].conditions = pPerkOwnerWeapon;  // Mod Cone-of-fire Mult
    BGSEntryPoint_EntryPoints[135].conditions = pPerkOwner;  // Mod VATS Concentrated Fire Damage Mult
    BGSEntryPoint_EntryPoints[136].conditions = pPerkOwnerWeaponTarget;  // Apply Bloody Mess Spell
    BGSEntryPoint_EntryPoints[137].conditions = pPerkOwner;  // Mod VATS Critical Fill Chance On Bank
    BGSEntryPoint_EntryPoints[138].conditions = pPerkOwner;  // Mod VATS Critical Fill Chance On Use
    BGSEntryPoint_EntryPoints[139].conditions = pPerkOwner;  // Set VATS Critical Fill On AP Reward
    BGSEntryPoint_EntryPoints[140].conditions = pPerkOwner;  // Set VATS Critical Fill On Stranger
    BGSEntryPoint_EntryPoints[141].conditions = pPerkOwnerWeapon;  // Mod Gun Range Mult
    BGSEntryPoint_EntryPoints[142].conditions = pPerkOwner;  // Mod Scope Hold Breath AP Drain Mult
    BGSEntryPoint_EntryPoints[143].conditions = pPerkOwnerWeaponTarget;  // Set Force Decapitate
    BGSEntryPoint_EntryPoints[144].conditions = pPerkOwner;  // Mod VATS Shoot Explosive Damage Mult
    BGSEntryPoint_EntryPoints[145].conditions = pPerkOwnerWeapon;  // Mod Scrounger Fill Ammo Chance
    BGSEntryPoint_EntryPoints[146].conditions = pPerkOwnerTarget;  // Set Can Explode Pants
    BGSEntryPoint_EntryPoints[147].conditions = pPerkOwnerWeapon;  // Set VATS Penetration Full Damage
    BGSEntryPoint_EntryPoints[148].conditions = pPerkOwnerWeapon;  // Mod VATS Gun-Fu 2nd Target Dmg Mult
    BGSEntryPoint_EntryPoints[149].conditions = pPerkOwnerWeapon;  // Mod VATS Gun-Fu 3rd Target Dmg Mult
    BGSEntryPoint_EntryPoints[150].conditions = pPerkOwnerWeapon;  // Mod VATS Gun-Fu 4th+ Target Dmg Mult
    BGSEntryPoint_EntryPoints[151].conditions = pPerkOwnerWeapon;  // Mod VATS Blitz Max Distance
    BGSEntryPoint_EntryPoints[152].conditions = pPerkOwnerWeapon;  // Set VATS Blitz Max Dmg Mult
    BGSEntryPoint_EntryPoints[153].conditions = pPerkOwnerWeapon;  // Mod VATS Blitz Dmg Bonus Dist
    BGSEntryPoint_EntryPoints[154].conditions = pPerkOwnerWeapon;  // Mod Bash Critical Chance
    BGSEntryPoint_EntryPoints[155].conditions = pPerkOwnerWeaponTarget;  // VATS Apply Paralyzing Palm Spell
    BGSEntryPoint_EntryPoints[156].conditions = pPerkOwner;  // Mod Fatigue for Fatigue AP Max
    BGSEntryPoint_EntryPoints[157].conditions = pPerkOwner;  // Set Fatigue to AP Mult
}
}   // namespace ns_init_BGSEntryPoint_EntryPoints

// @f4 0x1429d37d0  bscore/bscoremath.h:47
extern float DEG_1_BGSEntryPoint;
extern float real_41700000;
extern float DEG_15_BGSEntryPoint;

void init_DEG_15_BGSEntryPoint()
{
	DEG_15_BGSEntryPoint = real_41700000 * DEG_1_BGSEntryPoint;
}

// @f4 0x1429d37f0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSEntryPoint {
extern float DEG_TO_RAD_BGSEntryPoint;
extern float DEG_1_BGSEntryPoint;

void init_DEG_1_BGSEntryPoint()
{
    DEG_1_BGSEntryPoint = DEG_TO_RAD_BGSEntryPoint;
}
}   // namespace ns_init_DEG_1_BGSEntryPoint

// @f4 0x1429d3810  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSEntryPoint[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSEntryPoint()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSEntryPoint, 0);
}

// @f4 0x1429d3820  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSEntryPoint {
extern float fHk2BSScaleSC_BGSEntryPoint;
extern float fBS2HkScaleSC_BGSEntryPoint;

float init_bhkConvert_fBS2HkScaleSC_BGSEntryPoint()
{
    fBS2HkScaleSC_BGSEntryPoint = 1.0f / fHk2BSScaleSC_BGSEntryPoint;
    return 1.0f / fHk2BSScaleSC_BGSEntryPoint;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSEntryPoint

// @f4 0x1429d3840  bspathfinding/MovementDefines.h:247
extern float DEG_15_BGSEntryPoint;
extern float fMaxAngleToConsiderForwardC_BGSEntryPoint;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSEntryPoint()
{
    fMaxAngleToConsiderForwardC_BGSEntryPoint = DEG_15_BGSEntryPoint;
}

// @f4 0x1429d3860  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSEntryPoint {
extern float DEG_1_BGSEntryPoint;
extern float fSmallAngleS_BGSEntryPoint;

void init_Movement_Constants_fSmallAngleS_BGSEntryPoint()
{
    fSmallAngleS_BGSEntryPoint = DEG_1_BGSEntryPoint;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSEntryPoint

// @f4 0x1429d3880  bspathfinding/MovementDefines.h:208
extern float DEG_1_BGSEntryPoint;
extern float fSmallAngleSpeedS_BGSEntryPoint;

void init_Movement_Constants_fSmallAngleSpeedS_BGSEntryPoint()
{
    fSmallAngleSpeedS_BGSEntryPoint = DEG_1_BGSEntryPoint;
}

// @f4 0x1429d38a0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSEntryPoint {
extern float fBS2HkScaleSC_BGSEntryPoint;
extern float vBS2HkScaleSC_BGSEntryPoint;
extern float vBS2HkScaleSC_m128_f32_1_BGSEntryPoint;
extern float vBS2HkScaleSC_m128_f32_2_BGSEntryPoint;

void init_bhkConvert_vBS2HkScaleSC_BGSEntryPoint()
{
	vBS2HkScaleSC_BGSEntryPoint = fBS2HkScaleSC_BGSEntryPoint;
	vBS2HkScaleSC_m128_f32_1_BGSEntryPoint = fBS2HkScaleSC_BGSEntryPoint;
	vBS2HkScaleSC_m128_f32_2_BGSEntryPoint = fBS2HkScaleSC_BGSEntryPoint;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSEntryPoint

// @f4 0x1429d38d0  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_BGSEntryPoint;
extern float vHk2BSScaleSC_BGSEntryPoint;
extern float vHk2BSScaleSC_m128_f32_1_BGSEntryPoint;
extern float vHk2BSScaleSC_m128_f32_2_BGSEntryPoint;

void init_bhkConvert_vHk2BSScaleSC_BGSEntryPoint()
{
	vHk2BSScaleSC_BGSEntryPoint = fHk2BSScaleSC_BGSEntryPoint;
	vHk2BSScaleSC_m128_f32_1_BGSEntryPoint = fHk2BSScaleSC_BGSEntryPoint;
	vHk2BSScaleSC_m128_f32_2_BGSEntryPoint = fHk2BSScaleSC_BGSEntryPoint;
}

// @f4 0x142b6d1b0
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
