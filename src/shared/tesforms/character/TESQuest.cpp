// Functions of shared/tesforms/character/TESQuest in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include <new>
#include "TESForm.h"
#include "BSSimpleList.h"
#include <stddef.h>
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "ActorValueOwner.h"
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "BSTEventSource.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "IAnimationGraphManagerHolder.h"
#include "IKeywordFormBase.h"
#include "OBJ_REFR.h"
#include "MagicTarget.h"
#include "ActorState.h"
#include "IPostAnimationChannelUpdateFunctor.h"
#include "TESObjectREFR.h"
#include "BSScrapArray.h"
#include <cstdint>
#include <type_traits>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BlockTree.h"
#include "shared/CountedList.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/EventSourceSpinLock.h"
#include "shared/ForEachReferenceFunc.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/LookupKey.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ReferenceHandle.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableEntry.h"
#include "shared/SortedRange.h"
#include "shared/Sorter.h"
#include "shared/TreeBlock.h"
#include "shared/HashEntry.h"
#include "shared/HashTable.h"
#include "TESFileContainer.h"
#include "BSPointerHandle.h"
#include "shared/QUEST_DATA.h"
#include "BSTSingletonImplicit.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "NiPointer.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTArrayIterator.h"
#include "shared/TESDataHandler.h"
#include "shared/HandleManager.h"
#include "ENUM_FORM_ID.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/Part.h"
#include "shared/TESRegionList.h"
#include "shared/TESCondition.h"
#include "fields/TESQuest.h"
#include "types/BGSQuestInstanceText.h"
#include "types/BGSBaseAlias.h"
#include "types/BGSLocation.h"
#include "types/BGSDialogueBranch.h"
#include "types/BGSScene.h"
#include "types/BGSQuestObjective.h"
#include "types/BGSStoryEvent.h"
#include "types/BGSStoryManagerTreeForm.h"
#include "types/TESFullName.h"
#include "types/BGSStoryManagerBranchNode.h"
#include "types/TESQuestStage.h"
#include "types/TESQuestTarget.h"
#include "types/ScrapHeap.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/PeriodicUpdateTimer.h"
#include "types/QueuedPromoteQuestTask.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/QueuedPromoteReferencesTask.h"
#include "types/BGSSaveLoadGame.h"
#include "types/TESTopicInfo.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/TESTopic.h"
#include "types/BGSRefAlias.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSTransformDeltaEvent.h"
#include "types/BSSubGraphActivationUpdate.h"
#include "types/bhkCharacterMoveFinishEvent.h"
#include "types/bhkCharacterStateChangeEvent.h"
#include "types/MovementMessageUpdateRequestImmediate.h"
#include "types/Calendar.h"
#include "types/BGSKeyword.h"
#include "types/TESObjectCELL.h"
#include "types/NiNode.h"
#include "types/NiFogProperty.h"
#include "types/PositionPlayerEvent.h"
#include "types/TESConditionItem.h"
#include "types/BSFixedStringCS.h"
#include "types/DIALOGUE_DATA.h"
#include "types/TESQuestStageItem.h"
#include "types/BGSLocationRefType.h"
#include "types/BaseExtraList.h"
#include "types/GridCellArray.h"
#include "types/BGSInstancedQuestObjective.h"
#include "enums/BSContainer.h"
#include "enums/DIALOGUE_SUBTYPE.h"
#include "enums/DIALOGUE_TYPE.h"

// @f4 0x1405d3f40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESQuest_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESQuest_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESQuest_lambda_3917b636_operator_call

// @f4 0x1405d3f90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESQuest_lambda_4b841932_operator_call {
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

bool TESQuest_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESQuest_lambda_4b841932_operator_call

// @f4 0x1405d4000  bsmain/Setting.h:704
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int TESQuest_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}

// @f4 0x1405d4060  bsmain/Setting.h:728
namespace ns_TESQuest_lambda_8070c6ed_operator_call {
// TESQuest_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item;

class Checker {
public:
    virtual void Unk00();
    virtual void Add();
    virtual void Remove();
    virtual void WriteSetting();
    virtual bool ReadSetting(Item* a_item);  // 20
};

struct Callback {
    bool*              result;   // 00
    Checker* checker;  // 08

    uint32_t TESQuest_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::TESQuest_lambda_8070c6ed_operator_call(void* a_key, Item* apSetting)
{
    if (apSetting) {
        *result &= checker->ReadSetting(apSetting);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_8070c6ed_operator_call

// @f4 0x1405d40a0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int TESQuest_lambda_b4f449ec_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x1405d40d0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int TESQuest_lambda_b4f449ec_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x1405d4100  shared/tesforms/character/TESQuest.cpp:134
namespace ns_QuestStatus_RegisterSink {
struct Object;
struct Owner;
Owner* QuestStatus_QEventSource(Object* object);
void BSTEventSource_QuestStatus_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void QuestStatus_RegisterSink(Object* apSink)
{
    BSTEventSource_QuestStatus_Event_RegisterSink(QuestStatus_QEventSource(apSink), apSink);
}
}   // namespace ns_QuestStatus_RegisterSink

// @f4 0x1405d4130  shared/tesforms/character/TESQuest.cpp:139
namespace ns_QuestStatus_UnregisterSink {
struct Object;
struct Owner;
Owner* QuestStatus_QEventSource(Object* object);
void BSTEventSource_QuestStatus_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void QuestStatus_UnregisterSink(Object* apSink)
{
    BSTEventSource_QuestStatus_Event_UnregisterSink(QuestStatus_QEventSource(apSink), apSink);
}
}   // namespace ns_QuestStatus_UnregisterSink

// @f4 0x1405d4160  shared/tesforms/character/TESQuest.cpp:144
namespace ns_QuestStatus_NotifyOfQuestStatus {
class TESQuest;
// The parameter block handed to the second call.  src: reasoned name
struct CallParams
{
    int m_iField0;    // +0x00
    void* m_pField8;  // +0x08
};

extern "C" void* QuestStatus_QEventSource(void* aObject);
extern "C" void BSTEventSource_QuestStatus_Event_Notify(void* aTarget, CallParams* aParams);

// Resolves the object and applies the parameters to it.  src: reasoned name
void QuestStatus_NotifyOfQuestStatus(void* apQuest, int aeStatus)
{
    if (!apQuest)
        return;

    CallParams params;
    params.m_iField0 = aeStatus;
    params.m_pField8 = apQuest;

    BSTEventSource_QuestStatus_Event_Notify(QuestStatus_QEventSource(apQuest), &params);
}
}   // namespace ns_QuestStatus_NotifyOfQuestStatus

// @f4 0x1405d4190  shared/tesforms/character/TESQuest.cpp:161
namespace ns_TESQuestEvent_RegisterSink {
struct Object;
struct Owner;
Owner* TESQuestEvent_QEventSource(Object* object);
void BSTEventSource_TESQuestEvent_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESQuestEvent_RegisterSink(Object* apSink)
{
    BSTEventSource_TESQuestEvent_Event_RegisterSink(TESQuestEvent_QEventSource(apSink), apSink);
}
}   // namespace ns_TESQuestEvent_RegisterSink

// @f4 0x1405d41c0  shared/tesforms/character/TESQuest.cpp:166
namespace ns_TESQuestEvent_UnregisterSink {
struct Object;
struct Owner;
Owner* TESQuestEvent_QEventSource(Object* object);
void BSTEventSource_TESQuestEvent_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void TESQuestEvent_UnregisterSink(Object* apSink)
{
    BSTEventSource_TESQuestEvent_Event_UnregisterSink(TESQuestEvent_QEventSource(apSink), apSink);
}
}   // namespace ns_TESQuestEvent_UnregisterSink

// @f4 0x1405d41f0  shared/tesforms/character/TESQuest.cpp:171
namespace ns_TESQuestEvent_Notify {
struct Values
{
    uint32_t first;
    uint64_t second;
};

void* TESQuestEvent_QEventSource();
void BSTEventSource_TESQuestEvent_Event_Notify(void* object, Values* values);

void TESQuestEvent_Notify(uint32_t aeType, uint64_t apQuest)
{
    Values values;
    values.first = aeType;
    values.second = apQuest;
    void* object = TESQuestEvent_QEventSource();
    BSTEventSource_TESQuestEvent_Event_Notify(object, &values);
}
}   // namespace ns_TESQuestEvent_Notify

// @f4 0x1405d4250  shared/tesforms/character/TESQuest.cpp:235
namespace ns_TESQuest_ctor {
class TESForm;
void TESForm_ctor(TESForm *) throw();
class TESFileArray;
class __declspec(novtable) TESForm {
public:
  TESForm() { TESForm_ctor(this); }
  virtual ~TESForm();
  TESFileArray* SourceFiles;
  unsigned iFormFlags, iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;
};

class BGSStoryManagerTreeForm : public TESForm {
public:
  BGSStoryManagerTreeForm() : lastVisitorID(0) {}
  virtual ~BGSStoryManagerTreeForm();
  unsigned lastVisitorID;
};

struct BGSLocalizedString;
void BGSLocalizedString_ctor(BGSLocalizedString *) throw();
struct BGSLocalizedString {
  const char *text;
  BGSLocalizedString() { BGSLocalizedString_ctor(this); }
};
class TESFullName {
public:
  virtual ~TESFullName();
  BGSLocalizedString strFullName;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *) throw();
void BSTArrayBase_ctor(BSTArrayBase *) throw();
template <class T> class BSTArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;

public:
  BSTArray() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&count);
  }
};

extern char BSTScatterTableKernel_deadbeef_uint_BGSLocation, BSTScatterTableKernel_deadbeef_BGSDialogueBranch;
extern unsigned BSTSmallIndexScatterTableUtil_uiInvalidTableA[];
template <class K, class V> struct BSTHashMapTraits {
  unsigned char policy;
};
template <class K, class V> struct BSTScatterTableKernel {
  unsigned char hashPolicy;
  unsigned uiSize, uiFree, uiLastFree;
  const void *pTerminator;
  explicit BSTScatterTableKernel(const void *end)
      : uiSize(0), uiFree(0), uiLastFree(0), pTerminator(end) {}
};
template <class K, class V>
struct BSTScatterTableBase : BSTScatterTableKernel<K, V> {
  unsigned char allocator;
  void *pTable;
  explicit BSTScatterTableBase(const void *end)
      : BSTScatterTableKernel<K, V>(end), pTable(0) {}
};
template <class K, class V>
struct BSTHashMap : BSTHashMapTraits<K, V>, BSTScatterTableBase<K, V> {
  explicit BSTHashMap(const void *end) : BSTScatterTableBase<K, V>(end) {}
};

struct BSReadWriteLock;
BSReadWriteLock BSReadWriteLock_ctor() throw();
struct BSReadWriteLock {
  unsigned uiWriterThread;
  volatile unsigned uiLock;
  BSReadWriteLock() {}
};
struct BSFixedString;
void BSFixedString_ctor(BSFixedString *) throw();
struct BSFixedString {
  const void *pData;
  BSFixedString() { BSFixedString_ctor(this); }
};
struct QUEST_DATA {
  float delay;
  unsigned short flags;
  unsigned char priority, type;
  QUEST_DATA() : delay(0), flags(0), priority(0), type(0) {}
};
struct BSTSmallIndexScatterTable {
  void *access;
  unsigned *pTableA;
  unsigned uiSize, uiMask, uiAvail, uiLastFree;
  BSTSmallIndexScatterTable()
      : pTableA(BSTSmallIndexScatterTableUtil_uiInvalidTableA), uiSize(2), uiMask(1), uiAvail(0),
        uiLastFree(0) {}
};
struct TESCondition;
void TESCondition_ctor(TESCondition *) throw();
class TESConditionItem;
struct TESCondition {
  TESConditionItem* pHead;
  TESCondition() { TESCondition_ctor(this); }
};
template <class C> struct DynamicMemoryManagementPol {};
template <class C, int Max, template <class> class Storage>
struct BSStringT : Storage<C> {
  C *pString;
  unsigned short sLen, sMaxLen;
  BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
};
class TESFile;
class TESTopic;
class TESQuestStage;
class TESGlobal;
class QueuedPromoteQuestTask;
template <class T> struct NiPointer {
  T *ptr;
  NiPointer() : ptr(0) {}
};
template <class A, class B> struct BSTTuple {
  A first;
  B second;
};
class TESObjectREFR;
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle;
template <class T, unsigned Count> class BSTSmallArray;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
typedef BSTSmallArray<RefHandle, 1> QuestAliasHandles;
typedef BSTHashMap<BGSDialogueBranch *, BSTArray<TESTopic *> *>
    QuestDialogueMap;
struct QuestBranchMap : QuestDialogueMap {
  QuestBranchMap() : QuestDialogueMap(&BSTScatterTableKernel_deadbeef_BGSDialogueBranch) {}
};

class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
public:
  TESQuest();
  virtual ~TESQuest();
  BSTArray<BGSQuestInstanceText *> InstanceDataA;
  unsigned uiCurrentInstanceID;
  BSTArray<BSTTuple<TESFile *, unsigned>> FileOffsetA;
  BSTArray<BGSBaseAlias *> pAliasesA;
  BSTHashMap<unsigned, BGSLocation *> pAliasedLocMap;
  BSTArray<QuestAliasHandles> hAliasedHandlesA;
  BSReadWriteLock AliasAccessLock;
  BGSLocation *pNonDormantLocation;
  TESGlobal *pQuestCompleteXPGlobal;
  BSFixedString cSWFFile;
  QUEST_DATA data;
  unsigned uiEventID;
  BSTArray<TESQuestStage *> m_listStages;
  BSTArray<BGSQuestObjective *> m_listObjectives;
  BSTSmallIndexScatterTable StageTable, ObjectiveTable, AliasesTable;
  TESCondition objConditions, StoryManagerConditions;
  QuestBranchMap BranchedDialogueA[2];
  BSTArray<TESTopic *> TopicsA[6];
  BSTArray<BGSScene *> ScenesA;
  BSTArray<TESGlobal *> *pTextGlobalA;
  unsigned uiTotalRefsAliased;
  unsigned short usCurrentStage;
  bool bAlreadyRun;
  BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;
  const BGSStoryEvent *pStartEventData;
  NiPointer<QueuedPromoteQuestTask> spPromoteTask;
  BSTArray<RefHandle> PromotedRefsArray;
};

// src: PC_PDB_2019 0x1405d4250
TESQuest::TESQuest()
    : pAliasedLocMap(&BSTScatterTableKernel_deadbeef_uint_BGSLocation), AliasAccessLock(BSReadWriteLock_ctor()),
      pTextGlobalA(0), uiTotalRefsAliased(0) {
  pNonDormantLocation = 0;
  pQuestCompleteXPGlobal = 0;
  data.flags |= 0x100;
  usCurrentStage = 0;
  pStartEventData = 0;
  uiCurrentInstanceID = 0;
  bAlreadyRun = false;
  cFormType = 80;
  uiEventID = ~0u;
}
static_assert(sizeof(TESQuest) == 752, "quest layout");
}   // namespace ns_TESQuest_ctor

// @f4 0x1405d4860  shared/tesforms/character/TESQuest.cpp:263
namespace ns_TESQuest_InitializeData {
// Gives the form its default data: no non-dormant location or completion XP global, event ID 0xFFFFFFFF, flag
// 0x100 set, stage 0, no start event, instance 0, not yet run.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


class TESGlobal;

// Private stand-ins until include/ has the types; fields after CommonLibF4 BGSStoryManagerTreeForm.h.
struct QUEST_DATA
{
    float questDelayTime;
    uint16_t flags;
    int8_t priority;
    int8_t questType;
};

// src: RTTI (TESQuest)
class TESQuest
{
public:
    virtual ~TESQuest();
    void InitializeData();   // InitializeData (src: CommonLibF4 TESForms.h, slot 0x07)

    unsigned char unknown008[0x48];
    uint32_t currentInstanceID;
    unsigned char unknown054[0x84];
    BGSLocation* nonDormantLocation;
    TESGlobal* questCompleteXPGlobal;
    unsigned char unknown0E8[0x8];
    QUEST_DATA data;
    uint32_t eventID;
    unsigned char unknown0FC[0x1B8];
    uint16_t currentStage;
    bool alreadyRun;
    unsigned char unknown2B7[0x11];
    const BGSStoryEvent* startEventData;
};

void TESQuest::InitializeData()
{
    nonDormantLocation = 0;
    questCompleteXPGlobal = 0;
    eventID = 0xFFFFFFFF;
    data.flags |= 0x100;
    currentStage = 0;
    startEventData = 0;
    currentInstanceID = 0;
    alreadyRun = false;
}
}   // namespace ns_TESQuest_InitializeData

// @f4 0x1405d48b0  shared/tesforms/character/TESQuest.cpp:307
namespace ns_TESQuest_ClearData {
struct TESQuest;
struct Object2;

class BGSStoryEvent;
struct TESQuest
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
    virtual void QChildCount();
    virtual void GetChild();
    virtual void* QConditions();
    uint8_t pad8[0x30];
    unsigned char m38; // +0x38
    uint8_t pad39[0xaf];
    unsigned char me8; // +0xe8
    uint8_t pade9[0x17];
    unsigned char m100; // +0x100
    uint8_t pad101[0x17];
    unsigned char m118; // +0x118
    uint8_t pad119[0x1f];
    void* StageTable_pTableA; // +0x138
    int StageTable_uiSize; // +0x140
    uint8_t pad144[0x4];
    int StageTable_uiAvail; // +0x148
    int StageTable_uiLastFree; // +0x14c
    uint8_t pad150[0x8];
    void* ObjectiveTable_pTableA; // +0x158
    int ObjectiveTable_uiSize; // +0x160
    uint8_t pad164[0x4];
    int ObjectiveTable_uiAvail; // +0x168
    int ObjectiveTable_uiLastFree; // +0x16c
    uint8_t pad170[0x28];
    unsigned char m198; // +0x198
    uint8_t pad199[0x10f];
    Object2* pTextGlobalA; // +0x2a8
    uint8_t pad2b0[0x18];
    BGSStoryEvent* pStartEventData; // +0x2c8
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern int MemoryManager_Instance_uiinitFence;
extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char BSTSmallIndexScatterTableUtil_uiInvalidTableA[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char BSFixedString_QEmptyString_empty[];
void* TESQuest_ClearAliasArray(TESQuest*);
void ClearArray_BGSQuestInstanceText_BSTArrayHeapAllocator(void*, unsigned char);
void* ClearArray_BGSQuestObjective_BSTArrayHeapAllocator(void*, unsigned char);
void* ClearArray_TESQuestStage_BSTArrayHeapAllocator(void*, unsigned char);
void* TESCondition_ClearAllConditionItems(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);
void* BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(void*, int);
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_operator_assign(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void TESQuest_ClearData(TESQuest* apArg1)
{
    void* result = apArg1->QConditions();
    TESCondition_ClearAllConditionItems(result);
    TESCondition_ClearAllConditionItems(&apArg1->m198);
    ClearArray_TESQuestStage_BSTArrayHeapAllocator(&apArg1->m100, 1);
    if (apArg1->StageTable_pTableA != BSTSmallIndexScatterTableUtil_uiInvalidTableA)
    {
        BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(apArg1->StageTable_pTableA, apArg1->StageTable_uiSize);
        apArg1->StageTable_uiAvail = apArg1->StageTable_uiSize;
        apArg1->StageTable_uiLastFree = apArg1->StageTable_uiSize - 1;
    }
    ClearArray_BGSQuestObjective_BSTArrayHeapAllocator(&apArg1->m118, 1);
    if (apArg1->ObjectiveTable_pTableA != BSTSmallIndexScatterTableUtil_uiInvalidTableA)
    {
        BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(apArg1->ObjectiveTable_pTableA, apArg1->ObjectiveTable_uiSize);
        apArg1->ObjectiveTable_uiAvail = apArg1->ObjectiveTable_uiSize;
        apArg1->ObjectiveTable_uiLastFree = apArg1->ObjectiveTable_uiSize - 1;
    }
    TESQuest_ClearAliasArray(apArg1);
    void* value16 = apArg1->pTextGlobalA;
    if (apArg1->pTextGlobalA != 0)
    {
        Object2* value11 = apArg1->pTextGlobalA;
        if (apArg1->pTextGlobalA->m0 != 0)
        {
            Object2* value9 = apArg1->pTextGlobalA;
            BSTArrayHeapAllocator_Deallocate(apArg1->pTextGlobalA);
            value9->m10 = 0;
            value11 = value9;
        }
        BSTArrayBase_dtor(&value11->m10);
        BSTArrayHeapAllocator_dtor(value11);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value11, 0);
        apArg1->pTextGlobalA = 0;
        value16 = value11;
    }
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(BSFixedString_QEmptyString_empty, str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    BSFixedString_operator_assign(&apArg1->me8, BSFixedString_QEmptyString_empty);
    void* value22 = apArg1->pStartEventData;
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        void* value20 = apArg1->pStartEventData;
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        value22 = value20;
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value22, 0);
    apArg1->pStartEventData = 0;
    ClearArray_BGSQuestInstanceText_BSTArrayHeapAllocator(&apArg1->m38, 1);
}
}   // namespace ns_TESQuest_ClearData

// @f4 0x1405d4a70  shared/tesforms/character/TESQuest.cpp:286
namespace ns_TESQuest_InitSDM {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

// src: RTTI
class BSFixedString
{
public:
	BSFixedString(const char* string) throw();
	~BSFixedString() throw();

	const char* data;
};

// Stand-in for a stored BSFixedString; its assignment is BSFixedString_operator_assign.
class StoredName_BSFixedString_operator_assign
{
public:
	StoredName_BSFixedString_operator_assign& operator=(const BSFixedString& other) throw();

	const char* data;
};

struct PlayerDefault
{
	char pad00[8];
	StoredName_BSFixedString_operator_assign name;      // 0x08
	char pad10[0x48 - 0x10];
};

extern PlayerDefault* TESQuest_pPlayerDefaultAlias;

PlayerDefault* BGSRefAlias_ctor_TESQuest_uint(PlayerDefault* self, int a, uint32_t b) throw();

void TESQuest_InitSDM()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x48, 0, false);
	if (memory)
		TESQuest_pPlayerDefaultAlias = BGSRefAlias_ctor_TESQuest_uint((PlayerDefault*)memory, 0, 0xfffffffe);
	else
		TESQuest_pPlayerDefaultAlias = 0;
	char pname[260];
	strcpy_s(pname, sizeof(pname), "Player Default");
	TESQuest_pPlayerDefaultAlias->name = BSFixedString(pname);
}
}   // namespace ns_TESQuest_InitSDM

// @f4 0x1405d4b30  shared/tesforms/character/TESQuest.cpp:300
namespace ns_TESQuest_KillSDM {
// Reference: saved FNV singleton material teardown. Target singleton independently bound; concrete type unknown.
struct BGSRefAlias {virtual ~BGSRefAlias();};extern BGSRefAlias* TESQuest_pPlayerDefaultAlias;
void TESQuest_KillSDM(){delete TESQuest_pPlayerDefaultAlias;TESQuest_pPlayerDefaultAlias=0;}
}   // namespace ns_TESQuest_KillSDM

// @f4 0x1405d5560  shared/tesforms/character/TESQuest.cpp:4989
namespace ns_TESQuest_LoadPartial {
// src: PC_PDB_2019 (layout)
class TESFile
{
public:
    uint8_t pad000[0x2c0];
    uint32_t m_fileoffset;          // 2c0
};

class TESQuest;

// src: PC_PDB_2019 (BSTScatterTableEntry<const TESQuest*, TESFile*, BSTScatterTableDefaultKVStorage>)
struct QuestFileEntry
{
    const TESQuest* key;            // 00
    TESFile* value;                 // 08
    QuestFileEntry* next;           // 10
};

// src: PC_PDB_2019 (BSTScatterTableBase of a BSTHashMap<const TESQuest*, TESFile*>; layout from the code)
struct QuestFileMap
{
    void BSTScatterTableBase_Rehash_TESQuest_TESFile();           // Rehash (grows the table)

    // BSTScatterTableDefaultHashPolicy for pointers.  src: reasoned name
    static uint32_t CalcHash(const TESQuest* apKey)
    {
        return (uint32_t)((uintptr_t)apKey >> 3);
    }

    QuestFileEntry* Find(const TESQuest* apKey) const
    {
        const uint32_t hash = CalcHash(apKey);
        QuestFileEntry* result = 0;
        if (m_entries) {
            QuestFileEntry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == apKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // BSTScatterTable::GetFreeEntry, inlined.  src: reasoned name
    QuestFileEntry* GetFreeEntry(QuestFileEntry* apEntries)
    {
        QuestFileEntry* free = 0;
        const uint32_t freeCount = m_freeCount;
        if (freeCount) {
            do {
                m_freeIndex = (m_freeIndex - 1) & (m_capacity - 1);
                QuestFileEntry* candidate = &apEntries[m_freeIndex];
                if (!candidate->next)
                    free = candidate;
            } while (!free);
            --m_freeCount;
        }
        return free;
    }

    // BSTScatterTable insert, inlined.  src: reasoned name
    __forceinline void Insert(const TESQuest* apKey, TESFile* apValue)
    {
        const uint32_t hash = CalcHash(apKey);
        for (;;) {
            QuestFileEntry* entries = m_entries;
            if (entries) {
                const uint32_t mask = m_capacity - 1;
                QuestFileEntry* entry = &entries[hash & mask];
                if (!entry->next) {
                    QuestFileEntry* sentinel = m_sentinel;
                    entry->key = apKey;
                    entry->value = apValue;
                    entry->next = sentinel;
                    --m_freeCount;
                    return;
                }
                QuestFileEntry* iter = entry;
                do {
                    if (iter->key == apKey) {
                        iter->value = apValue;
                        return;
                    }
                    iter = iter->next;
                } while (iter != m_sentinel);
                QuestFileEntry* free = GetFreeEntry(entries);
                if (free) {
                    QuestFileEntry* home = &entries[CalcHash(entry->key) & (m_capacity - 1)];
                    if (entry == home) {
                        QuestFileEntry* next = entry->next;
                        free->key = apKey;
                        free->value = apValue;
                        free->next = next;
                        entry->next = free;
                    } else {
                        QuestFileEntry* prev = home;
                        while (prev->next != entry)
                            prev = prev->next;
                        memcpy_s(free, sizeof(QuestFileEntry), entry, sizeof(QuestFileEntry));
                        prev->next = free;
                        entry->next = m_sentinel;
                        entry->key = apKey;
                        entry->value = apValue;
                    }
                    return;
                }
            }
            BSTScatterTableBase_Rehash_TESQuest_TESFile();
        }
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;            // 04
    uint32_t m_freeCount;           // 08
    uint32_t m_freeIndex;           // 0c
    QuestFileEntry* m_sentinel;     // 10
    uint8_t pad18[0x20 - 0x18];
    QuestFileEntry* m_entries;      // 20
};

extern QuestFileMap PartialQuestDataFileMap_at_8;  // the file each partially loaded quest came from

// src: PC_PDB_2019 (layout); virtual functions: modding community
class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf05();
    virtual void vf06();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile* apFile);
    virtual bool LoadPartial(TESFile* apFile);

    TESFile* GetFile(int aiIndex);

    TESFileArray* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// src: PC_PDB_2019
class TESQuest : public TESForm
{
public:
    virtual bool LoadPartial(TESFile* apFile);
    void SetOffsetForFile(TESFile* apFile, uint32_t auiOffset);
};

// src: PC_PDB_2019 0x1405d5560
bool TESQuest::LoadPartial(TESFile* apFile)
{
    SetOffsetForFile(apFile, apFile->m_fileoffset);
    if (!PartialQuestDataFileMap_at_8.Find(this))
        PartialQuestDataFileMap_at_8.Insert(this, GetFile(-1));
    return true;
}
}   // namespace ns_TESQuest_LoadPartial

// @f4 0x1405d5760  shared/tesforms/character/TESQuest.cpp:6242
namespace ns_TESQuest_GetRevertFile {
void TESQuest_GetQuestDataFile();

void TESQuest_GetRevertFile(void)
{
    TESQuest_GetQuestDataFile();
    return;
}
}   // namespace ns_TESQuest_GetRevertFile

// @f4 0x1405d5770  shared/tesforms/character/TESQuest.cpp:5007
namespace ns_TESQuest_GetQuestDataFile {
class TESQuest;
// Hash map lookup (pointer key, value at +8), falls back to TESForm_GetFile when not found.
struct MapEntry
{
	void* key;
	void* value;
	MapEntry* next;
};

extern unsigned int PartialQuestDataFileMap_uiSize;
extern MapEntry* PartialQuestDataFileMap_pTerminator;
extern MapEntry* PartialQuestDataFileMap_pTable;

void* TESForm_GetFile(void* key, int arg);

static MapEntry* FindEntry(void* key)
{
	MapEntry* found = 0;
	if (PartialQuestDataFileMap_pTable)
	{
		MapEntry* e = &PartialQuestDataFileMap_pTable[(unsigned int)((unsigned long long)key >> 3) & (PartialQuestDataFileMap_uiSize - 1)];
		if (e && e->next)
		{
			MapEntry* sentinel = PartialQuestDataFileMap_pTerminator;
			do
			{
				if (e->key == key)
				{
					found = e;
					break;
				}
				e = e->next;
			} while (e && e != sentinel);
		}
	}
	return found;
}

static bool Lookup(void* key, void*& value)
{
	MapEntry* e = FindEntry(key);
	bool ok = e != 0;
	if (ok)
		value = e->value;
	return ok;
}

void* TESQuest_GetQuestDataFile(void* key)
{
	void* value;
	if (Lookup(key, value))
		return value;
	return TESForm_GetFile(key, -1);
}
}   // namespace ns_TESQuest_GetQuestDataFile

// @f4 0x1405d5cc0  shared/tesforms/character/TESQuest.cpp:7969
namespace ns_TESQuest_IsParentForm {
class TESQuest;

bool TESQuest_IsParentForm(const TESQuest*)
{
    return true;
}
}   // namespace ns_TESQuest_IsParentForm

// @f4 0x1405d5cd0  shared/tesforms/character/TESQuest.cpp:7978
namespace ns_TESQuest_IsFormTypeChild {
// src: RTTI
//
// The executable's RTTI names the owner: the table at 0x142cbb580 is preceded by
// an object locator that reaches the type descriptor for class TESQuest, and this
// function is the entry 62 slots into that table.  The class and the slot number
// are the evidence; nothing here says what the slot is for, so it is named for
// what it does.
//
// The function never reads the object.  It reports whether its one byte argument
// is one of four byte values; the values are what the function selects, and the
// argument's meaning is not recoverable from the function itself.  The class is
// declared with only this member, and the member is virtual because the table it
// sits in is the class's own: nothing else about TESQuest is modelled.
class TESQuest
{
public:
    virtual bool IsByteInSet(unsigned char value);
};

bool TESQuest::IsByteInSet(unsigned char aeType)
{
    switch (aeType)
    {
        case 0x4e:
        case 0x4f:
        case 0x77:
        case 0x7e:
            return true;
        default:
            return false;
    }
}
}   // namespace ns_TESQuest_IsFormTypeChild

// @f4 0x1405d5d00  shared/tesforms/character/TESQuest.cpp:7987
// Reasoned: whether the character is one of 'N', 'O', 'w', '~'.
bool TESQuest_IsFormTypeQuestChild(uint8_t c)
{
    switch (c)
    {
    case 'N':
    case 'O':
    case 'w':
    case '~':
        return true;
    }
    return false;
}

// @f4 0x1405d5d30  shared/tesforms/character/TESQuest.cpp:5414
namespace ns_TESQuest_FindInFileFast {
struct FORM {
    uint32_t form;
    uint32_t length;
    uint32_t flags;
    uint32_t formID;
};

class TESFile {
public:
    TESFile* GetThreadSafeParent();
    bool SetOffset(uint32_t auiOffset);

    uint64_t unk000;
    uint64_t pThreadSafeParent;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t ThreadSafeFileMap_pTerminator;
    uint64_t unk030;
    uint64_t ThreadSafeFileMap_pTable;
    uint64_t spPageCache_pPtr;
    uint64_t m_pLockedFile;
    uint64_t m_pFile;
    uint64_t pFormUserDataBitArray;
    uint64_t pFormVersionBitArray;
    uint64_t pFormIDBitArray;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t m_pBuffer;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t m_pCurrCell;
    uint32_t m_currRefOffset;
    FORM m_currentform;
};

void* ResolvePreparedReferenceHandle(void* apHandle);

template<class T1, class T2> struct BSTTuple {
    T1 first;
    T2 second;
};

template<class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    T* begin() { T* r = 0; if (size) r = static_cast<T*>(data); return r; }
    T* end() { T* r = 0; if (size) r = static_cast<T*>(data) + size; return r; }
};

class TESQuest {
public:
    virtual void unk00();
    uint64_t sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint64_t unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
    BSTArray<BSTTuple<TESFile*, uint32_t>, BSTArrayHeapAllocator> FileOffsetA;

    bool FindInFileFast(TESFile* apFile);
};

// src: PC_PDB_2019 0x1405d5d30
bool TESQuest::FindInFileFast(TESFile* apFile)
{
    bool bFound = false;
    if (apFile) {
        TESFile* pParent = apFile->GetThreadSafeParent();
        BSTTuple<TESFile*, uint32_t>* it = FileOffsetA.begin();
        BSTTuple<TESFile*, uint32_t>* end = FileOffsetA.end();
        for (; it != end; ++it) {
            if (it->first == pParent) {
                if (it->second) {
                    apFile->SetOffset(it->second);
                    if ((int)(intptr_t)ResolvePreparedReferenceHandle(apFile) == 0x50)
                        if (apFile->m_currentform.formID == formID) bFound = true;
                }
                break;
            }
        }
    }
    return bFound;
}
}   // namespace ns_TESQuest_FindInFileFast

// @f4 0x1405d5df0  shared/tesforms/character/TESQuest.cpp:5433
namespace ns_TESQuest_GetOffsetForFile {
// src: PC_PDB_2019 0x1405d5df0

class TESFile {
public:
    TESFile* GetThreadSafeParent();
};

struct FileEntry {
    TESFile* file;   // +0x00
    uint32_t index;  // +0x08
    uint32_t unk0C;  // +0x0C
};

class FileList {
public:
    uint32_t GetFileIndex(TESFile* file);

private:
    uint8_t unk00[0x58];       // +0x00
    FileEntry* entries;        // +0x58
    uint32_t entryCapacity;    // +0x60
    uint32_t unk64;            // +0x64
    uint32_t entryCount;       // +0x68
};

uint32_t FileList::GetFileIndex(TESFile* apFile)
{
    uint32_t result = 0;
    if (apFile) {
        TESFile* parent = apFile->GetThreadSafeParent();

        FileEntry* begin = entryCount == 0 ? 0 : entries;
        FileEntry* end = entryCount == 0 ? 0 : entries + entryCount;

        for (FileEntry* it = begin; it != end; ++it) {
            if (it->file == parent) {
                result = it->index;
                break;
            }
        }
    }

    return result;
}
}   // namespace ns_TESQuest_GetOffsetForFile

// @f4 0x1405d5e60  shared/tesforms/character/TESQuest.cpp:5457
namespace ns_TESQuest_SetOffsetForFile {
// src: PC_PDB_2019 0x140132360
class TESFile {
public:
    TESFile* GetThreadSafeParent();
};

// src: PC_PDB_2019 0x1405d5e60
template <class First, class Second>
struct BSTTuple {
    BSTTuple(First first, Second second) : first(first), second(second) {}

    First first;
    Second second;
};

// src: PC_PDB_2019 0x1405d5e60
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* entry = 0) : entry(entry) {}

        T* operator->() const { return entry; }
        iterator& operator++()
        {
            ++entry;
            return *this;
        }
        bool operator!=(const iterator& other) const { return entry != other.entry; }

    private:
        T* entry;
    };

    iterator begin()
    {
        iterator result;
        if (size) {
            result = iterator(static_cast<T*>(data));
        }
        return result;
    }

    iterator end()
    {
        iterator result;
        if (size) {
            result = iterator(static_cast<T*>(data) + size);
        }
        return result;
    }

    unsigned int AddUninitialized()
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return BSTArrayBase::AddUninitialized(allocator, capacity, sizeof(T));
    }

    T& operator[](unsigned int index) { return static_cast<T*>(data)[index]; }

    template <class First, class Second>
    unsigned int Add(First first, Second second)
    {
        unsigned int index = AddUninitialized();
        if (index != static_cast<unsigned int>(-1)) {
            new (&(*this)[index]) T(first, second);
        }
        return index;
    }

};


// src: PC_PDB_2019 0x1405d5e60
class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
public:
    void SetOffsetForFile(TESFile* apFile, unsigned int aOffset);

private:
    typedef BSTTuple<TESFile*, unsigned int> FileOffset;
    BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator> InstanceDataA;
    unsigned int uiCurrentInstanceID;
    BSTArray<FileOffset, BSTArrayHeapAllocator> FileOffsetA;
};

// src: PC_PDB_2019 0x1405d5e60
void TESQuest::SetOffsetForFile(TESFile* apFile, unsigned int aOffset)
{
    if (!apFile || !aOffset) {
        return;
    }

    TESFile* parentFile = apFile->GetThreadSafeParent();
    BSTArray<FileOffset, BSTArrayHeapAllocator>& offsets = FileOffsetA;
    for (BSTArray<FileOffset, BSTArrayHeapAllocator>::iterator entry = offsets.begin(), end = offsets.end(); entry != end; ++entry) {
        if (entry->first == parentFile) {
            entry->second = aOffset;
            return;
        }
    }

    FileOffsetA.Add(parentFile, aOffset);
}
}   // namespace ns_TESQuest_SetOffsetForFile

// @f4 0x1405d5f30  shared/tesforms/character/TESQuest.cpp:374
namespace ns_TESQuest_GetHasStage {
// addr: 0x1405d5f30
// src: reasoned name; PC_PDB_2019 0x1405d5f30

struct TESQuestStage
{
    char pad00[0x18];
    unsigned short usIndex;
};

struct StageHashTable
{
    void* pPad00;
    unsigned int* pEntries;
    unsigned int uiPad10;
    unsigned int uiMask;
};

struct TESQuest
{
    char pad000[0x100];
    TESQuestStage** pStages;
    char pad108[0x28];
    StageHashTable kTable;
    bool GetHasStage(unsigned short ausIndex);
};

bool TESQuest::GetHasStage(unsigned short ausIndex)
{
    const StageHashTable* pHead = &kTable;
    unsigned int uiEntry = pHead->pEntries[pHead->uiMask & ausIndex];
    if ((uiEntry & 0xFFFF0000) != 0xFFFF0000)
    {
        unsigned int uiCur = uiEntry;
        bool bFound;
        do
        {
            bFound = pStages[(unsigned __int64)uiEntry >> 16]->usIndex == ausIndex;
            if (bFound || (uiEntry & 0xFFFF) == 0xFFFF)
            {
                break;
            }
            const StageHashTable& rTable = kTable;
            uiEntry = rTable.pEntries[uiCur & 0xFFFF];
            uiCur = uiEntry;
        } while (true);
        return bFound;
    }
    return false;
}
}   // namespace ns_TESQuest_GetHasStage

// @f4 0x1405d5fc0  shared/tesforms/character/TESQuest.cpp:4343
namespace ns_TESQuest_GetObjective {
// src: PC_PDB_2019 and the quest member layout.
class TESFile;
class TESGlobal;
class TESQuest;


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](size_t index) const { return static_cast<const T*>(this->data)[index]; }
};

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

template <class Key, class Value>
class BSTHashMap {
    struct Entry {
        BSTTuple<Key, Value> value;
        Entry* next;
    };

    unsigned int size;
    unsigned int freeCount;
    unsigned int freeIndex;
    const Entry* sentinel;
    Entry* entries;
    BSTArrayHeapAllocator allocator;
};

template <class T, unsigned int InlineCapacity>
class BSTSmallArray {
    union {
        T inlineData[InlineCapacity];
        T* heapData;
    };
    unsigned int capacity;
    unsigned int size;
};


class BGSQuestObjective {
public:
    const char* strDisplayText;
    TESQuest* pOwnerQuest;
    TESQuestTarget** pTargetsA;
    unsigned int uiNumTargets;
    unsigned short usIndex;
};

// src: reasoned names for the packed indices and bucket mask.
struct SmallIndexEntry {
    unsigned int packed;

    bool IsEmpty() const { return (packed & 0xFFFF0000u) == 0xFFFF0000u; }
    bool HasNext() const { return (packed & 0xFFFFu) != 0xFFFFu; }
    size_t ItemIndex() const { return static_cast<size_t>(packed) >> 16; }
    size_t NextIndex() const { return packed & 0xFFFFu; }
};

struct BSTSmallIndexScatterTable {
    const void* source;
    SmallIndexEntry* entries;
    unsigned int freeCount;
    unsigned int bucketMask;
    unsigned int freeIndex;

    SmallIndexEntry GetBucket(size_t index) const { return entries[index & bucketMask]; }
    const SmallIndexEntry& GetNext(size_t link) const { return entries[static_cast<unsigned short>(link)]; }
};

class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
public:
    BGSQuestObjective* GetObjective(unsigned int aiIndex);

private:
    BSTArray<BGSQuestInstanceText*> InstanceDataA;
    unsigned int uiCurrentInstanceID;
    BSTArray<BSTTuple<TESFile*, unsigned int> > FileOffsetA;
    BSTArray<BGSBaseAlias*> pAliasesA;
    BSTHashMap<unsigned int, BGSLocation*> pAliasedLocMap;
    BSTArray<BSTSmallArray<unsigned int, 1> > hAliasedHandlesA;
    BSReadWriteLock AliasAccessLock;
    BGSLocation* pNonDormantLocation;
    TESGlobal* pQuestCompleteXPGlobal;
    const char* cSWFFile;
    QUEST_DATA data;
    unsigned int uiEventID;
    BSTArray<TESQuestStage*> m_listStages;
    BSTArray<BGSQuestObjective*> m_listObjectives;
    BSTSmallIndexScatterTable StageTable;
    BSTSmallIndexScatterTable ObjectiveTable;
};

// src: reasoned name for testing an objective against the requested index.
inline BGSQuestObjective* MatchObjective(BGSQuestObjective* const& objective, unsigned int index)
{
    if (objective->usIndex == index) {
        return objective;
    }
    return nullptr;
}

// src: PC_PDB_2019 0x1405d5fc0
BGSQuestObjective* TESQuest::GetObjective(unsigned int aiIndex)
{
    BGSQuestObjective* result = nullptr;
    SmallIndexEntry entry = ObjectiveTable.GetBucket(aiIndex);
    if (!entry.IsEmpty()) {
        size_t nextLink = entry.packed;
        result = MatchObjective(m_listObjectives[entry.ItemIndex()], aiIndex);
        if (result) {
            return result;
        }
        do {
            if (!entry.HasNext()) {
                break;
            }
            const SmallIndexEntry& next = ObjectiveTable.GetNext(nextLink);
            nextLink = next.packed;
            BGSQuestObjective* objective = m_listObjectives[next.ItemIndex()];
            if (objective->usIndex == aiIndex) {
                result = objective;
            }
            entry = next;
        } while (!result);
    }
    return result;
}
}   // namespace ns_TESQuest_GetObjective

// @f4 0x1405d6060  shared/tesforms/character/TESQuest.cpp:4506
namespace ns_TESQuest_OnObjectiveDisplayed {
class TESQuest;

namespace QuestStatus {
struct Event {
    Event(uint32_t s, TESQuest* q) throw() : status(s), quest(q) {}
    uint32_t status;
    TESQuest* quest;
};
}

namespace TESQuestEvent {
struct Event {
    Event(uint32_t s, TESQuest* q) throw() : status(s), quest(q) {}
    uint32_t status;
    TESQuest* quest;
};
}

template <class T>
class BSTEventSource {
public:
    void Notify(const T& arEvent);
};

class LocalBSTEventSource : public BSTEventSource<TESQuestEvent::Event> {
};

BSTEventSource<QuestStatus::Event>* QuestStatus_QEventSource();
LocalBSTEventSource* GetEventSource();

namespace SendHUDMessage {
void DisplayQuestStarted(TESQuest& akQuest);
}

class QuestMenuUtils {
public:
    static void SetDisplayingMiscObjectives(bool abDisplay);
};

class PlayerCharacter {
public:
    bool HasActiveQuests() const;
};

extern PlayerCharacter* pPlayer_2;

class TESQuest {
public:
    char pad[0xf4];
    uint16_t flags;     // 0xf4 QUEST_DATA::usFlags
    char pad2;
    uint8_t type;
    bool Started() const { return (flags >> 5) & 1; }
    // src: PC_PDB_2019 0x1405d6060
    void OnObjectiveDisplayed();
};

void TESQuest::OnObjectiveDisplayed()
{
    if (Started())
        return;
    if (type != 6) {
        QuestStatus_QEventSource()->Notify(QuestStatus::Event(1, this));
        SendHUDMessage::DisplayQuestStarted(*this);
        flags |= 0x20;
    }
    if (!pPlayer_2->HasActiveQuests()) {
        flags |= 0x800;
        GetEventSource()->Notify(TESQuestEvent::Event(0, this));
        if (type == 6)
            QuestMenuUtils::SetDisplayingMiscObjectives(true);
    }
}
}   // namespace ns_TESQuest_OnObjectiveDisplayed

// @f4 0x1405d6110  shared/tesforms/character/TESQuest.cpp:4377
namespace ns_TESQuest_SetAllObjectivesComplete {
// The engine's dynamic array, built on the shared allocator and base types.
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin() { return size == 0 ? NULL : static_cast<T*>(data); }
    T* end() { return size == 0 ? NULL : static_cast<T*>(data) + size; }
};

struct ListedObject
{
    bool IsOddKind() const
    {
        return kind == 1 || kind == 3 || kind == 5;
    }

    uint8_t unk00[0x1F];
    uint8_t kind; // 0x1F
};

void BGSQuestObjective_SetState(ListedObject* object, uint32_t mode);

struct TESQuest
{
    void TESQuest_SetAllObjectivesComplete();

    uint8_t                 unk000[0x118];
    BSTArray<ListedObject*> objects; // 0x118
};

// Updates every listed object, using mode 3 for kinds 1, 3 and 5 and mode 2 for the rest.
void TESQuest::TESQuest_SetAllObjectivesComplete()
{
    for (ListedObject** object = objects.begin(), **last = objects.end(); object != last; ++object)
        BGSQuestObjective_SetState(*object, (*object)->IsOddKind() ? 3 : 2);
}
}   // namespace ns_TESQuest_SetAllObjectivesComplete

// @f4 0x1405d61a0  shared/tesforms/character/TESQuest.cpp:4387
namespace ns_TESQuest_SetAllObjectivesFailed {
// Whether a state is 2 or 3.
inline bool IsSettledState(uint8_t state)
{
    return state == 2 || state == 3;
}

// Whether a state is 1 or 5.
inline bool IsPendingState(uint8_t state)
{
    return state == 1 || state == 5;
}

struct Item {
    void BGSQuestObjective_SetState(uint32_t newState);

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint16_t unk1C;
    uint8_t unk1E;
    uint8_t state;
};

// An array of item pointers, laid out as the engine's dynamic array.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(data) + size; }
};

struct TESQuest {
    void TESQuest_SetAllObjectivesFailed();

    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t strFullName;
    uint64_t InstanceDataA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t FileOffsetA_pBuffer;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t pAliasesA_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t pAliasedLocMap_pTerminator;
    uint64_t unkA8;
    uint64_t pAliasedLocMap_pTable;
    uint64_t hAliasedHandlesA_pBuffer;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t AliasAccessLock;
    uint64_t pNonDormantLocation;
    uint64_t pQuestCompleteXPGlobal;
    uint64_t cSWFFile;
    uint64_t data;
    uint64_t unkF8;
    uint64_t m_listStages_pBuffer;
    uint64_t unk108;
    uint64_t unk110;
    ItemArray items;
};

// Moves every item that is not in state 2 or 3 on: to state 5 when it was in state 1 or 5, else to state 4.
void TESQuest::TESQuest_SetAllObjectivesFailed()
{
    Item** item = items.begin();
    Item** last = items.end();
    for (; item != last; ++item) {
        if (*item) {
            uint8_t state = (*item)->state;
            if (!IsSettledState(state)) {
                (*item)->BGSQuestObjective_SetState(IsPendingState(state) ? 5 : 4);
            }
        }
    }
}
}   // namespace ns_TESQuest_SetAllObjectivesFailed

// @f4 0x1405d6230  shared/tesforms/character/TESQuest.cpp:7913
namespace ns_TESQuest_GetObjectiveORBlock {
// src: PC_PDB_2019 (BGSQuestObjective, 40 bytes: usIndex at 0x1c, uiFlags at 0x20; bit 0 read as "ORed with the previous
// objective", meaning assumed)
class BGSQuestObjective
{
public:
    bool IsORWithPrevious() const { return (uiFlags & 1) > 0; }

    char cData00[0x1c];
    unsigned short usIndex;   // 0x1c
    char cData1e[0x20 - 0x1e];
    unsigned int uiFlags;     // 0x20
};

// src: PC_PDB_2019 (BSTObjectArenaScrapAlloc)

// Objects stored in pages of PAGE_SIZE, each page ending with the link to the next.
// src: PC_PDB_2019 (BSTObjectArena<T, Allocator, PAGE_SIZE>)
template <class T, class Allocator, int PAGE_SIZE>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        Page() : pNext(0) {}

        char* Begin() { return kItems; }
        char* End() { return kItems + sizeof(T) * PAGE_SIZE; }

        char kItems[sizeof(T) * PAGE_SIZE];
        Page* pNext;
    };

    // Takes a free page, or allocates one, and links it at the tail.
    __forceinline Page* NewPage()
    {
        void* pMemory = pAvail;
        if (pMemory)
            pAvail = pAvail->pNext;
        else
            pMemory = this->Allocate(sizeof(Page));
        Page* pPage = new (pMemory) Page;
        if (pPage)
        {
            *ppTail = pPage;
            ppTail = &pPage->pNext;
        }
        return pPage;
    }

    __forceinline void push_back(const T& arItem)
    {
        if (!pCurr || pCurrAddPos == pCurr->End())
        {
            Page* pPage = NewPage();
            pCurr = pPage;
            pCurrAddPos = reinterpret_cast<char*>(pPage);
            if (!pCurrHeadPos)
                pCurrHeadPos = reinterpret_cast<char*>(pPage);
        }
        char* pPos = pCurrAddPos;
        ++Size;
        pCurrAddPos = pPos + sizeof(T);
        if (pPos)
            new (pPos) T(arItem);
    }

    Page* pHead;          // 0x08
    Page** ppTail;        // 0x10
    Page* pCurr;          // 0x18
    Page* pAvail;         // 0x20
    char* pCurrAddPos;    // 0x28
    char* pCurrHeadPos;   // 0x30
    unsigned int Size;    // 0x38
};

// src: PC_PDB_2019 (BSTSmallIndexScatterTable<...TESQuest::ListObjectivesAccess...>, 32 bytes: a slot per index hash,
// each holding the objective's position in its high half and the next slot of the chain in its low half, 0xffff
// ending either; field names assumed)
struct ObjectiveScatterTable
{
    unsigned int QFirstSlot(unsigned int auiIndex) const { return pSlots[auiIndex & uiMask]; }
    unsigned int QNextSlot(unsigned int auiSlot) const { return pSlots[auiSlot & 0xffff]; }

    void* pArray;           // 0x00
    unsigned int* pSlots;   // 0x08
    unsigned int uiSize;    // 0x10
    unsigned int uiMask;    // 0x14
    char cData18[0x20 - 0x18];
};

// src: PC_PDB_2019 (BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>: the buffer, its capacity and the size)
struct ObjectiveArray
{
    BGSQuestObjective* const& operator[](unsigned int auiIndex) const { return ppData[auiIndex]; }

    BGSQuestObjective** ppData;   // 0x00
    unsigned int uiCapacity;      // 0x08
    char cData0c[0x10 - 0xc];
    unsigned int uiSize;          // 0x10
};

// src: PC_PDB_2019 (TESQuest: the objectives BSTArray at 0x118 (buffer, then the size at 0x128), the objective table
// at 0x150)
class TESQuest
{
public:
    void GetObjectiveORBlock(BSTObjectArena<BGSQuestObjective*, BSTObjectArenaScrapAlloc, 32>& arArray, BGSQuestObjective* apObjective);

    char cData00[0x118];
    ObjectiveArray m_listObjectives;          // 0x118
    char cData130[0x150 - 0x130];
    ObjectiveScatterTable ObjectiveTable;     // 0x150
};

// Collects the objective and the ones ORed with it (the run of objectives joined by the OR flag around it).
// src: PC_PDB_2019 0x1405d6230
void TESQuest::GetObjectiveORBlock(BSTObjectArena<BGSQuestObjective*, BSTObjectArenaScrapAlloc, 32>& arArray, BGSQuestObjective* apObjective)
{
    const unsigned int uiIndex = apObjective->usIndex;
    unsigned int uiStart = m_listObjectives.uiSize;
    unsigned int uiSlot = ObjectiveTable.QFirstSlot(uiIndex);
    if ((uiSlot & 0xffff0000) != 0xffff0000)
    {
        bool bFound = m_listObjectives[uiSlot >> 16]->usIndex == uiIndex;
        const ObjectiveScatterTable& rTable = ObjectiveTable;
        while (!bFound)
        {
            if ((uiSlot & 0xffff) == 0xffff)
                break;
            uiSlot = rTable.QNextSlot(uiSlot);
            bFound = m_listObjectives[uiSlot >> 16]->usIndex == uiIndex;
        }
        if (bFound)
            uiStart = uiSlot >> 16;
    }
    if (uiStart < m_listObjectives.uiSize)
    {
        unsigned int uiEnd = uiStart + 1;
        while (uiEnd < m_listObjectives.uiSize && m_listObjectives[uiEnd]->IsORWithPrevious())
            ++uiEnd;
        while (uiStart > 0 && m_listObjectives[uiStart]->IsORWithPrevious())
            --uiStart;
        do
        {
            BGSQuestObjective** ppObjectives = m_listObjectives.ppData;
            arArray.push_back(ppObjectives[uiStart]);
            ++uiStart;
        } while (uiStart < uiEnd);
    }
}
}   // namespace ns_TESQuest_GetObjectiveORBlock

// @f4 0x1405d6400  shared/tesforms/character/TESQuest.cpp:4435
namespace ns_TESQuest_ResetAllSpeechChallenges {
struct SceneNode;
struct SceneObject;

bool BGSScene_QPlayerDialogueScene(SceneNode* node);
void BGSScene_ResetSpeechChallengeInfos(SceneObject* object);

struct SceneObject
{
    uint8_t objectState[0xb0];
    SceneNode* node;
    uint32_t flags;

    bool IsReady()
    {
        bool ready;
        if (node)
            ready = BGSScene_QPlayerDialogueScene(node);
        else
            ready = (static_cast<uint8_t>(flags >> 5) & 1) != 0;
        return ready;
    }
};

struct TESQuest
{
    uint8_t sceneState[0x290];
    SceneObject** ScenesA_pBuffer;
    uint32_t ScenesA_iAllocSize;
    uint32_t growth;
    uint32_t ScenesA_iSize;

    void TESQuest_ResetAllSpeechChallenges();
};

void TESQuest::TESQuest_ResetAllSpeechChallenges()
{
    SceneObject** end = 0;
    SceneObject** current = 0;
    if (ScenesA_iSize)
        current = ScenesA_pBuffer;
    if (ScenesA_iSize)
        end = ScenesA_pBuffer + ScenesA_iSize;

    for (; current != end; ++current)
    {
        SceneObject* object = *current;
        if (object && object->IsReady())
            BGSScene_ResetSpeechChallengeInfos(object);
    }
}
}   // namespace ns_TESQuest_ResetAllSpeechChallenges

// @f4 0x1405d6490  shared/tesforms/character/TESQuest.cpp:4397
namespace ns_TESQuest_AddScene {
struct BGSScene;
struct TESQuest;

struct BGSScene
{
	char pad00[0xa8];
	TESQuest* pParentQuest;
};

struct Member290_Object
{
	char data[0x8];
};

struct TESQuest
{
	char pad00[0xf4];
	unsigned short data_usFlags;
	char padf6[0x19a];
	Member290_Object ScenesA;
    void AddScene(BGSScene* apArg1);
};

extern __declspec(thread) unsigned int etMemContextS;
void AddUnique_BGSScene_BSTArrayHeapAllocator(void*, void*);

void TESQuest::AddScene(BGSScene* apScene)
{
	unsigned int v0 = etMemContextS;
	etMemContextS = 0x6c;
	apScene->pParentQuest = this;
	AddUnique_BGSScene_BSTArrayHeapAllocator(&ScenesA, &apScene);
	data_usFlags = data_usFlags | 0x8000;
	etMemContextS = v0;
}
}   // namespace ns_TESQuest_AddScene

// @f4 0x1405d6510  shared/tesforms/character/TESQuest.cpp:4412
struct Attachment {
    uint8_t unk00[0xa8];
    void* owner;
};

// An array of attachment pointers.
struct AttachmentArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void RemoveAt(uint32_t index) {
        if (base.size == 1) {
            if (heap.data) {
                base.size = 0;
            }
        } else {
            base.MoveItems(heap.data, index, index + 1, base.size - index - 1, sizeof(Attachment*));
            --base.size;
        }
    }
};

struct AttachmentOwner {
    uint8_t unk00[0x290];
    AttachmentArray attachments;
};

// Detaches attachment and removes it from the owner's list.
void TESQuest_RemoveScene(AttachmentOwner* owner, Attachment* attachment) {
    AttachmentArray& attachments = owner->attachments;
    attachment->owner = 0;
    uint32_t index = 0xffffffff;
    uint32_t size = attachments.base.size;
    for (uint32_t i = 0; i < size && index == 0xffffffff; ++i) {
        if (static_cast<Attachment**>(attachments.heap.data)[i] == attachment) {
            index = i;
        }
    }
    if (index < 0xffffffff) {
        attachments.RemoveAt(index);
    }
}

// @f4 0x1405d65c0  shared/tesforms/character/TESQuest.cpp:4466
struct Widget
{
    void** vtable;
    uint8_t unk08[236];
    uint16_t flag;
};

void TESQuest_SetEnabled(Widget* widget, bool enabled)
{
    if (enabled)
        widget->flag |= 1;
    else
        widget->flag &= 0xfffe;

    ((void (*)(Widget*, int))widget->vtable[13])(widget, 2);
}

// @f4 0x1405d6600  shared/tesforms/character/TESQuest.cpp:4576
namespace ns_TESQuest_SetWantDormant {
class TESForm {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t AddChange(uint32_t) = 0;
};
uint64_t TESQuest_LoadAllChildData(uint64_t);
uint64_t BGSStoryTeller_AddQuestToTopicArrays(uint64_t, uint64_t);
uint64_t BGSStoryTeller_HandleGoDormant(uint64_t, uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;

void TESQuest_SetWantDormant(uint64_t self, uint64_t abVal)
{
    const uint16_t value91 = *reinterpret_cast<const uint16_t*>(self + 0xf4);
    if (!(static_cast<uint8_t>(abVal) == (static_cast<uint8_t>((static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(static_cast<uint32_t>(value91)))) >> 14)) & 1))) {
        if (!(static_cast<uint8_t>(abVal) == 0)) {
            *reinterpret_cast<uint16_t*>(self + 0xf4) = (static_cast<uint16_t>(static_cast<uint32_t>(value91)) | static_cast<uint16_t>(0x4000));
            const uint64_t value511 = BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
            BGSStoryTeller_HandleGoDormant(value511, self);
        } else {
            const uint8_t value651 = *reinterpret_cast<const uint8_t*>(self + 0xf4);
            if (!((value651 & 1) == 0)) {
                TESQuest_LoadAllChildData(self);
                const uint64_t value821 = BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
                BGSStoryTeller_AddQuestToTopicArrays(value821, self);
            }
            *reinterpret_cast<uint16_t*>(self + 0xf4) = (*reinterpret_cast<const uint16_t*>(self + 0xf4) & static_cast<uint16_t>(0xbfff));
        }
        const uint64_t value1091 = *reinterpret_cast<const uint64_t*>(self);
        reinterpret_cast<TESForm*>(self)->AddChange(2);
    }
}
}   // namespace ns_TESQuest_SetWantDormant

// @f4 0x1405d6690  shared/tesforms/character/TESQuest.cpp:4534
namespace ns_TESQuest_SetFailed {
class LocalBSTEventSource;
LocalBSTEventSource* GetEventSource();
void BSTEventSource_TESQuestEvent_Event_Notify(LocalBSTEventSource* source, void* event);
void SendHUDMessage_DisplayQuestFailed(void* obj);

struct StateEvent {
    uint32_t type;
    void* object;
};

class TESFileArray;
class BGSLocation;
class TESGlobal;
class TESQuest {
public:
    virtual void Slot00(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4(); virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9(); virtual void S10(); virtual void S11(); virtual void S12();
    virtual void SetMode(uint32_t mode);
    TESFileArray* SourceFiles;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* strFullName;
    void* InstanceDataA_pBuffer;
    void* unk40;
    void* unk48;
    void* unk50;
    void* FileOffsetA_pBuffer;
    void* unk60;
    void* unk68;
    void* pAliasesA_pBuffer;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* pAliasedLocMap_pTerminator;
    void* unkA8;
    void* pAliasedLocMap_pTable;
    void* hAliasedHandlesA_pBuffer;
    void* unkC0;
    void* unkC8;
    void* AliasAccessLock;
    BGSLocation* pNonDormantLocation;
    TESGlobal* pQuestCompleteXPGlobal;
    void* cSWFFile;
    uint32_t data_fQuestDelayTime;
    uint16_t data_usFlags;
    uint8_t data_ucPriority;
    uint8_t data_ucQuestType;
public:
    void SetFailed(bool enable);
};

void TESQuest::SetFailed(bool abFailed)
{
    if (abFailed) {
        uint16_t f = data_usFlags;
        if ((uint8_t)((uint32_t)f >> 1) & 1) return;
        if (f & 0x40) return;
        data_usFlags = f | 0x42;
        SetMode(2);
        if ((uint8_t)((uint32_t)data_usFlags >> 5) & 1)
            SendHUDMessage_DisplayQuestFailed(this);
        StateEvent ev;
        if (data_ucQuestType != 6) {
            ev.type = 0;
            ev.object = this;
            data_usFlags &= 0xf7ff;
            BSTEventSource_TESQuestEvent_Event_Notify(GetEventSource(), &ev);
        }
        ev.type = 1;
        ev.object = this;
        BSTEventSource_TESQuestEvent_Event_Notify(GetEventSource(), &ev);
    } else {
        uint16_t f = data_usFlags;
        if (f & 0x40) {
            data_usFlags = f & 0xffbf;
            SetMode(2);
        }
    }
}
}   // namespace ns_TESQuest_SetFailed

// @f4 0x1405d6780  shared/tesforms/character/TESQuest.cpp:4422
extern "C" void TESQuest_SetKeepInstance(void* self, uint8_t value);

extern "C" void TESQuest_SetKeepInstance(void* self, uint8_t value)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint16_t flags = *reinterpret_cast<uint16_t*>(p + 0xF4);
    uint8_t current = static_cast<uint8_t>((flags >> 13) & 1);
    if (value == current) {
        return;
    }
    if (value != 0) {
        flags |= 0x2000;
    } else {
        flags &= 0xDFFF;
    }
    *reinterpret_cast<uint16_t*>(p + 0xF4) = flags;
    void** vtable = *reinterpret_cast<void***>(p);
    typedef void (*Func)(void*, int);
    Func func = reinterpret_cast<Func>(vtable[0x68 / 8]);
    func(p, 2);
}

// @f4 0x1405d69b0  shared/tesforms/character/TESQuest.cpp:4475
namespace ns_TESQuest_SetCompleted {
uint64_t TESQuestEvent_QEventSource();
uint64_t BSTEventSource_TESQuestEvent_Event_Notify(uint64_t, uint64_t);
class DispatchInterface_b8 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t AddChange(uint32_t) = 0;
};
class TESForm {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t AddChange(uint32_t) = 0;
};
uint64_t QuestStatus_QEventSource();
uint64_t BSTEventSource_QuestStatus_Event_Notify(uint64_t, uint64_t);
uint64_t PlayerCharacter_OnQuestCompleted(uint64_t, uint64_t);

extern uint64_t pPlayer_2;

uint64_t TESQuest_SetCompleted(uint64_t self, bool abCompleted)
{
    struct LocalHelperState1 {
        uint32_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint16_t value61 = *reinterpret_cast<const uint16_t*>(self + 0xf4);
    if (!(abCompleted == 0)) {
        if (!((static_cast<uint8_t>(static_cast<uint32_t>(value61)) & 2) != 0)) {
            *reinterpret_cast<uint16_t*>(self + 0xf4) = static_cast<uint16_t>(((static_cast<uint64_t>(static_cast<uint32_t>(value61)) & 0xffffffffffff0000ULL) | (static_cast<uint16_t>(static_cast<uint32_t>(value61)) | 2)));
            const uint64_t value481 = *reinterpret_cast<const uint64_t*>(self);
            reinterpret_cast<TESForm*>(self)->AddChange(2);
            localState1.value1 = 0;
            localState1.value2 = self;
            const uint64_t callResult671 = QuestStatus_QEventSource();
            BSTEventSource_QuestStatus_Event_Notify(callResult671, reinterpret_cast<uintptr_t>(&localState1));
            const uint64_t value851 = pPlayer_2;
            PlayerCharacter_OnQuestCompleted(value851, self);
            const uint8_t value1001 = *reinterpret_cast<const uint8_t*>(self + 0xf7);
            if (!(value1001 == 6)) {
                localState1.value1 = 0;
                localState1.value2 = self;
                *reinterpret_cast<uint16_t*>(self + 0xf4) = (*reinterpret_cast<const uint16_t*>(self + 0xf4) & static_cast<uint16_t>(0xf7ff));
                const uint64_t callResult1341 = TESQuestEvent_QEventSource();
                BSTEventSource_TESQuestEvent_Event_Notify(callResult1341, reinterpret_cast<uintptr_t>(&localState1));
            }
        }
    } else {
        if (!((static_cast<uint8_t>(static_cast<uint32_t>(value61)) & 2) == 0)) {
            *reinterpret_cast<uint16_t*>(self + 0xf4) = static_cast<uint16_t>(((static_cast<uint64_t>(static_cast<uint32_t>(value61)) & 0xffffffffffff0000ULL) | (static_cast<uint16_t>(static_cast<uint32_t>(value61)) & static_cast<uint16_t>(0xfffd))));
            const uint64_t value1811 = *reinterpret_cast<const uint64_t*>(self);
            reinterpret_cast<DispatchInterface_b8*>(self)->AddChange(2);
        }
    }
    localState1.value1 = 1;
    localState1.value2 = self;
    const uint64_t callResult2001 = TESQuestEvent_QEventSource();
    const uint64_t callResult2131 = BSTEventSource_TESQuestEvent_Event_Notify(callResult2001, reinterpret_cast<uintptr_t>(&localState1));
    return callResult2131;
}
}   // namespace ns_TESQuest_SetCompleted

// @f4 0x1405d6aa0  shared/tesforms/character/TESQuest.cpp:4606
// An object with packed flags at +0xf4.  src: reasoned name
struct Flags {
    char unknown000[0xf4];
    uint16_t bits;

    uint32_t TESQuest_GetActive() const;
};

// The 1-bit field at bit 11.
uint32_t Flags::TESQuest_GetActive() const
{
    return (bits >> 11) & 1;
}

// @f4 0x1405d6ac0  shared/tesforms/character/TESQuest.cpp:4612
namespace ns_TESQuest_SetActive {
struct ActorState
{
    unsigned char actorData[0xf4];
    uint16_t flags;
};

struct ActorStateEvent
{
    uint32_t kind;
    ActorState* actor;
};

struct ActorStateEventSource;
ActorStateEventSource* TESQuestEvent_QEventSource();
void BSTEventSource_TESQuestEvent_Event_Notify(ActorStateEventSource* source, const ActorStateEvent* event);

void TESQuest_SetActive(ActorState* actor, bool abActive)
{
    const uint16_t stateMask = 0x0800;
    if (abActive)
    {
        actor->flags |= stateMask;
    }
    else
    {
        actor->flags &= static_cast<uint16_t>(~stateMask);
    }

    const ActorStateEvent event = { 0, actor };
    BSTEventSource_TESQuestEvent_Event_Notify(TESQuestEvent_QEventSource(), &event);
}
}   // namespace ns_TESQuest_SetActive

// @f4 0x1405d6b10  shared/tesforms/character/TESQuest.cpp:4824
namespace ns_TESQuest_CheckForRepeatConditions {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_ScrapAllocator {
    void BSScrapArrayAllocator_Deallocate();

    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_ScrapAllocator* allocator;
};

void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

class Unknown_Target;

// A BSScrapArray of targets.
struct Unknown_Array {
    Unknown_Array()
    {
        allocator.heap = nullptr;
        allocator.data = nullptr;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&base);
    }
    void Release()
    {
        if (allocator.data) {
            allocator.BSScrapArrayAllocator_Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    Unknown_Target** Data() const { return static_cast<Unknown_Target**>(allocator.data); }

    void Push(Unknown_Target* target)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&Data()[index]) Unknown_Target*(target);
        }
    }

    Unknown_ScrapAllocator allocator;
    BSTArrayBase base;
};

bool TESCondition_Compare(Unknown_Target* target, Unknown_Target* other);

// The type record an entry reports.
struct Unknown_Type {
    void* unk00;
};

extern void* BGSRefAlias_Type;
extern void* BGSRefAlias_CollType;

// An entry of the owner's list.
class Unknown_Entry {
public:
    virtual void Unk00();
    virtual void Load();
    virtual void InitItem();
    virtual Unknown_Type* QType();

    uint64_t AliasName_pData;
    uint64_t pOwningQuest;
    uint64_t unk18;
    uint16_t eFillType;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Unknown_Target* target;
};

// The owner of the entries.
class TESQuest {
public:
    void TESQuest_CheckForRepeatConditions();

    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t strFullName;
    uint64_t InstanceDataA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t FileOffsetA_pBuffer;
    uint64_t unk60;
    uint64_t unk68;
    Unknown_Entry** pAliasesA_pBuffer;
    uint32_t pAliasesA_iAllocSize;
    uint32_t unk7C;
    uint32_t pAliasesA_iSize;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t pAliasedLocMap_pTerminator;
    uint64_t unkA8;
    uint64_t pAliasedLocMap_pTable;
    uint64_t hAliasedHandlesA_pBuffer;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t AliasAccessLock;
    uint64_t pNonDormantLocation;
    uint64_t pQuestCompleteXPGlobal;
    uint64_t cSWFFile;
    uint32_t data_fQuestDelayTime;
    uint16_t data_usFlags;
};

static const uint16_t kUnknown_Conflict = 0x1000;

// Collects the targets of the entries and sets the conflict flag when two of them clash.
void TESQuest::TESQuest_CheckForRepeatConditions()
{
    bool conflict = false;
    Unknown_Array knownconditionsA;
    uint32_t count = pAliasesA_iSize;
    uint32_t added = 0;
    for (uint32_t i = 0; i < count && !conflict; ++i) {
        Unknown_Entry* entry = pAliasesA_pBuffer[i];
        if (entry && (entry->QType()->unk00 == BGSRefAlias_Type || entry->QType()->unk00 == BGSRefAlias_CollType)) {
            if (entry->eFillType == 0 && entry->target) {
                for (uint32_t j = 0; j < added && !conflict; ++j) {
                    conflict = !TESCondition_Compare(entry->target, knownconditionsA.Data()[j]);
                }
                if (!conflict) {
                    knownconditionsA.Push(entry->target);
                    ++added;
                }
            }
        }
    }
    if (conflict) {
        data_usFlags |= kUnknown_Conflict;
    } else {
        data_usFlags &= ~kUnknown_Conflict;
    }
    knownconditionsA.Release();
}
}   // namespace ns_TESQuest_CheckForRepeatConditions

// @f4 0x1405d6d10  shared/tesforms/character/TESQuest.cpp:7553
namespace ns_TESQuest_CompleteREFSceneAction {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A reference.  src: RTTI

// A scene of a quest.  src: RTTI
class BGSScene {
public:
    // BGSScene::CompleteActionforRef  // src: modding community (Buffout 4 PDB)
    void CompleteActionforRef(TESObjectREFR* ref);

    uint8_t pad000[0x28];
    uint8_t stateFlags;  // src: reasoned (+0x28; bit 0: the scene is running)
};

// A quest.  src: RTTI
class TESQuest {
public:
    // TESQuest::CompleteREFSceneAction  // src: modding community (Buffout 4 PDB)
    void CompleteREFSceneAction(TESObjectREFR* ref);

    uint8_t pad000[0x290];  // src: reasoned (the scenes start at +0x290)
    PointerArray<BGSScene> scenes;
};

// Completes the actions of the reference in every running scene.
void TESQuest::CompleteREFSceneAction(TESObjectREFR* apRef)
{
    for (BGSScene* scene : scenes) {
        if (scene && (scene->stateFlags & 1)) {
            scene->CompleteActionforRef(apRef);
        }
    }
}
}   // namespace ns_TESQuest_CompleteREFSceneAction

// @f4 0x1405d6e90  shared/tesforms/character/TESQuest.cpp:8005
namespace ns_TESQuest_SortOnQuestPriority {
class TESQuest : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98;
    uint64_t unkA0, unkA8, unkB0, unkB8, unkC0, unkC8, unkD0, unkD8;
    uint64_t unkE0, unkE8;
    uint32_t data_fQuestDelayTime;
    uint16_t flags;   // 0xf4
    unsigned char priority;   // 0xf6
};

// src: reasoned name (sorts the array of TESQuest pointers in BGSStoryTeller::UpdateRunningQuests)
// Highest priority first, then highest form id; missing quests go last.
int CompareQuests(TESQuest* const& apPtr1, TESQuest* const& apPtr2)
{
    int result = 0;
    if (apPtr1) {
        if (apPtr2) {
            if (apPtr1->priority > apPtr2->priority)
                return -1;
            if (apPtr1->priority < apPtr2->priority)
                return 1;
            if (apPtr1->iFormID > apPtr2->iFormID)
                result = -1;
            else
                result = apPtr1->iFormID < apPtr2->iFormID;
        } else {
            return -1;
        }
    } else if (apPtr2) {
        result = 1;
    }
    return result;
}
}   // namespace ns_TESQuest_SortOnQuestPriority

// @f4 0x1405d6ef0  shared/tesforms/character/TESQuest.cpp:5496
namespace ns_TESQuest_RunStartUpStage {
struct Child
{
    char pad00[0x18];
    uint16_t value;     // 0x18
    uint8_t flags;      // 0x1a
};

struct TESQuest;
void TESQuestStage_SetDone(Child* child, TESQuest* owner, uint32_t arg) throw();

struct TESQuest
{
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void Notify(uint32_t flags);

    char pad08[0xf8];
    Child** m_listStages_pBuffer;     // 0x100
    uint32_t m_listStages_iAllocSize;              // 0x108
    uint32_t pad10c;
    uint32_t m_listStages_iSize;                 // 0x110
    char pad114[0x2b4 - 0x114];
    uint16_t usCurrentStage;              // 0x2b4

    void TESQuest_RunStartUpStage();
};

void TESQuest::TESQuest_RunStartUpStage()
{
    bool any = false;
    Child** it = m_listStages_iSize == 0 ? 0 : m_listStages_pBuffer;
    Child** last = m_listStages_iSize == 0 ? 0 : m_listStages_pBuffer + m_listStages_iSize;
    for (; it != last; ++it)
    {
        Child* child = *it;
        if (child->flags & 2)
        {
            TESQuestStage_SetDone(child, this, 0);
            if (child->value > usCurrentStage)
                usCurrentStage = child->value;
            any = true;
        }
    }
    if (any)
        Notify(0x80000000);
}
}   // namespace ns_TESQuest_RunStartUpStage

// @f4 0x1405d6fa0  shared/tesforms/character/TESQuest.cpp:5517
namespace ns_TESQuest_RunShutDownStage {
class TESQuest;

class TESQuestStage
{
public:
    bool SetDone(TESQuest* apQuest, bool abDone);

    char pad00[0x18];
    uint16_t index;             // 0x18
    uint8_t flags;              // 0x1a
};

class TESQuest
{
public:
    virtual void v0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void MarkChanged(uint32_t flags);       // 0x68

    void RunShutDownStage();

    char pad08[0x100 - 8];
    TESQuestStage** stagesData;     // 0x100
    uint32_t stagesCapacity;        // 0x108
    uint32_t pad10c;
    uint32_t stagesSize;            // 0x110
    char pad114[0x2b4 - 0x114];
    uint16_t usCurrentStage;        // 0x2b4

    TESQuestStage** begin() { return stagesSize == 0 ? 0 : stagesData; }
    TESQuestStage** end() { return stagesSize == 0 ? 0 : stagesData + stagesSize; }
};

// src: PC_PDB_2019 0x1405d6fa0
void TESQuest::RunShutDownStage()
{
    bool changed = false;
    TESQuestStage** it = begin();
    TESQuestStage** last = end();
    for (; it != last; ++it)
    {
        TESQuestStage* stage = *it;
        if (stage->flags & 4)
        {
            stage->SetDone(this, false);
            if (stage->index > usCurrentStage)
                usCurrentStage = stage->index;
            changed = true;
        }
    }
    if (changed)
        MarkChanged(0x80000000);
}
}   // namespace ns_TESQuest_RunShutDownStage

// @f4 0x1405d7050  shared/tesforms/character/TESQuest.cpp:7563
namespace ns_TESQuest_RestartSceneActionsOnForcedAliasRef {
struct Child {
    unsigned char pad[0x28];
    uint8_t flags;
};

void BGSScene_RestartActiveActionForAlias(Child* child, uint32_t arg);

struct TESQuest {
    unsigned char pad[0x290];
    Child** ScenesA_pBuffer;
    uint32_t ScenesA_iAllocSize;
    uint32_t pad2;
    uint32_t ScenesA_iSize;

    Child** begin() { return ScenesA_iSize == 0 ? 0 : ScenesA_pBuffer; }
    Child** end() { return ScenesA_iSize == 0 ? 0 : ScenesA_pBuffer + ScenesA_iSize; }
    void RestartSceneActionsOnForcedAliasRef(uint32_t arg);
};

void TESQuest::RestartSceneActionsOnForcedAliasRef(uint32_t aiAliasID)
{
    Child** it = begin();
    Child** last = end();
    for (; it != last; ++it) {
        Child* child = *it;
        if (child && (child->flags & 1))
            BGSScene_RestartActiveActionForAlias(child, aiAliasID);
    }
}
}   // namespace ns_TESQuest_RestartSceneActionsOnForcedAliasRef

// @f4 0x1405d70c0  shared/tesforms/character/TESQuest.cpp:5539
namespace ns_TESQuest_EnsureQuestStarted {
class TESQuest;

struct QUEST_DATA {
    uint32_t delay;
    union {
        unsigned short flags;
        struct {
            unsigned char runtimeFlags;
            unsigned char persistenceFlags;
        } flagBytes;
    };
    unsigned char priority;
    unsigned char type;
};

struct BGSLocationLoadedStoryEvent {
    TESQuest* quest;
};

extern "C" void BGSStartQuestEvent_ctor(BGSLocationLoadedStoryEvent* event, TESQuest* quest);
extern "C" unsigned int BGSStartQuestEvent_uiIndex;


class BGSStoryEventManager : public BSTSingletonImplicit<BGSStoryEventManager> {
    friend class TESQuest;

protected:
    unsigned int AddEvent(unsigned int eventID, const void* eventData);
};

class BGSStoryTeller {
public:
    void BeginStartUpQuest(TESQuest* quest);
};

extern "C" BGSStoryTeller* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;

class TESQuest {
public:
    bool EnsureQuestStarted(bool& abOutStartDelayed, bool abImmediate);
    bool FillAliases(const BGSStoryEvent* event, PeriodicUpdateTimer* timer, bool* delayed);

private:
    enum { kRunning = 1, kRunOnce = 1, kStoppingBit = 7 };
    bool CanStart() const { return !(data.flagBytes.persistenceFlags & kRunOnce) || !bAlreadyRun; }
    bool IsStopping() const { return (data.flags >> kStoppingBit) & 1; }
    bool IsStartingOrStopping() const { return IsStopping() || spPromoteTask != 0; }

    char questFormData[0xf0];
    QUEST_DATA data;
    char questContents[0x1be];
    bool bAlreadyRun;
    char startupData[0x19];
    QueuedPromoteQuestTask* spPromoteTask;
};

// src: PC_PDB_2019 0x1405d70c0
bool TESQuest::EnsureQuestStarted(bool& abOutStartDelayed, bool abImmediate)
{
    abOutStartDelayed = false;
    if (!(data.flagBytes.runtimeFlags & kRunning)) {
        const bool canStart = CanStart();
        if (abImmediate) {
            if (canStart && FillAliases(0, 0, 0)) {
                BSTSingletonSDMBase_pinstanceS_BGSStoryTeller->BeginStartUpQuest(this);
                abOutStartDelayed = true;
                return true;
            }
            return false;
        }
        if (canStart) {
            BGSLocationLoadedStoryEvent queststarter;
            BGSStartQuestEvent_ctor(&queststarter, this);
            BGSStoryEventManager::QInstance().AddEvent(BGSStartQuestEvent_uiIndex, &queststarter);
            abOutStartDelayed = true;
        }
        return canStart;
    }
    abOutStartDelayed = IsStartingOrStopping() && !IsStopping();
    return true;
}
}   // namespace ns_TESQuest_EnsureQuestStarted

// @f4 0x1405d71e0  shared/tesforms/character/TESQuest.cpp:5589
namespace ns_TESQuest_SetStage {
class TESQuest;

// src: PC_PDB_2019 (TESQuestStage: its index at 0x18)
class TESQuestStage
{
public:
    bool SetDone(TESQuest* apQuest, bool abForce);

    char cData00[0x18];
    unsigned short usIndex;   // 0x18
};

namespace TESQuestEvent
{
    // src: PC_PDB_2019 (TESQuestEvent::Event; names assumed)
    struct Event
    {
        unsigned int uiType;   // 0x00
        TESQuest* pQuest;      // 0x08
    };
}

// src: PC_PDB_2019 (BSTEventSource)
template <class Event>
class BSTEventSource
{
public:
    void Notify(const Event& arEvent);
};

namespace TESQuestEvent
{
    namespace
    {
        BSTEventSource<Event>& QEventSource();
    }
}

// src: PC_PDB_2019 (BSTSmallIndexScatterTable<...TESQuestStage...>, 32 bytes: the quest's stages by index; a slot per
// index hash, each holding the stage's position in its high half and the next slot of the chain in its low half,
// 0xffff ending either; field names assumed)
struct StageScatterTable
{
    unsigned int QFirstSlot(unsigned short ausIndex) const { return pSlots[ausIndex & uiMask]; }
    unsigned int QNextSlot(unsigned int auiSlot) const { return pSlots[auiSlot & 0xffff]; }

    void* pArray;           // 0x00
    unsigned int* pSlots;   // 0x08
    unsigned int uiSize;    // 0x10
    unsigned int uiMask;    // 0x14
    char cData18[0x20 - 0x18];
};

// src: PC_PDB_2019 (TESQuest, 752 bytes: m_listStages at 0x100, StageTable at 0x130, usCurrentStage at 0x2b4; the flags
// at 0xf4 assumed)
class TESQuest
{
public:
    virtual ~TESQuest();
    virtual void unresolved_vfunc_1();   // slot 1 (+0x8)
    virtual void unresolved_vfunc_2();   // slot 2 (+0x10)
    virtual void unresolved_vfunc_3();   // slot 3 (+0x18)
    virtual void unresolved_vfunc_4();   // slot 4 (+0x20)
    virtual void unresolved_vfunc_5();   // slot 5 (+0x28)
    virtual void unresolved_vfunc_6();   // slot 6 (+0x30)
    virtual void unresolved_vfunc_7();   // slot 7 (+0x38)
    virtual void unresolved_vfunc_8();   // slot 8 (+0x40)
    virtual void unresolved_vfunc_9();   // slot 9 (+0x48)
    virtual void unresolved_vfunc_10();   // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();   // slot 11 (+0x58)
    virtual void unresolved_vfunc_12();   // slot 12 (+0x60)
    virtual void AddChange(unsigned int auiChangeFlags);   // slot 13 (+0x68)

    bool SetStage(unsigned short ausIndex);

    char cData08[0xf4 - 8];
    unsigned int uiQuestFlags;            // 0xf4
    char cDataF8[0x100 - 0xf8];
    TESQuestStage** m_listStages;         // 0x100 (the buffer of the BSTArray<TESQuestStage*>)
    char cData108[0x130 - 0x108];
    StageScatterTable StageTable;         // 0x130
    char cData150[0x2b4 - 0x150];
    unsigned short usCurrentStage;        // 0x2b4
};

// Marks the stage done, raises the current stage to it and sends the stage event. False when the quest is not running
// or has no such stage.
// src: PC_PDB_2019 0x1405d71e0
bool TESQuest::SetStage(unsigned short ausIndex)
{
    if (uiQuestFlags & 1)
    {
        unsigned int uiSlot = StageTable.QFirstSlot(ausIndex);
        if ((uiSlot & 0xffff0000) != 0xffff0000)
        {
            bool bFound = m_listStages[uiSlot >> 16]->usIndex == ausIndex;
            const StageScatterTable& rTable = StageTable;
            while (!bFound)
            {
                if ((uiSlot & 0xffff) == 0xffff)
                    break;
                uiSlot = rTable.QNextSlot(uiSlot);
                bFound = m_listStages[uiSlot >> 16]->usIndex == ausIndex;
            }
            if (bFound)
            {
                const bool bDone = m_listStages[uiSlot >> 16]->SetDone(this, false);
                if (ausIndex > usCurrentStage)
                    usCurrentStage = ausIndex;
                AddChange(0x80000000);
                TESQuestEvent::Event kEvent = { 2, this };
                TESQuestEvent::QEventSource().Notify(kEvent);
                return bDone;
            }
        }
    }
    return false;
}
}   // namespace ns_TESQuest_SetStage

// @f4 0x1405d7370  shared/tesforms/character/TESQuest.cpp:5625
namespace ns_TESQuest_IsStageDone {
// One entry of the open-addressed table: the low 16 bits chain to the next bucket,
// the high 16 bits index the object table, and 0xffff0000 marks an empty bucket.
// src: reasoned name
struct Entry {
    char pad00[0x18];
    uint16_t key;        // +0x18
    uint8_t  flags;      // +0x1a
};

// The table itself.  src: reasoned name
struct TESQuest {
    char pad000[0x100];
    Entry** m_listStages_pBuffer;            // +0x100
    char pad108[0x30];
    volatile uint32_t* StageTable_pTableA; // +0x138
    uint32_t StageTable_uiSize;          // +0x140
    uint32_t StageTable_uiMask;              // +0x144
    bool IsStageDone(uint16_t key);
};

// Reports whether the key is present with bit 0 of the entry's flag byte set.
// src: reasoned name
bool TESQuest::IsStageDone(uint16_t ausIndex)
{
    uint32_t entry = StageTable_pTableA[ausIndex & StageTable_uiMask];
    if ((entry & 0xffff0000) != 0xffff0000) {
        Entry** objects = m_listStages_pBuffer;

        bool found = objects[entry >> 16]->key == ausIndex;
        while (!found && (entry & 0xffff) != 0xffff) {
            entry = StageTable_pTableA[entry & 0xffff];
            found = objects[entry >> 16]->key == ausIndex;
        }

        if (found && (objects[entry >> 16]->flags & 1) != 0)
            return true;
    }

    return false;
}
}   // namespace ns_TESQuest_IsStageDone

// @f4 0x1405d7420  shared/tesforms/character/TESQuest.cpp:5693
namespace ns_TESQuest_GetQuestLog {
class TESQuestStageItem;typedef BSSimpleList<TESQuestStageItem*>List;
extern int MemoryManager_Instance_uiinitFence;struct Heap{void MemoryManager_UpdateInitState(int*);void*MemoryManager_Allocate(size_t,unsigned,bool);void MemoryManager_Deallocate(void*,bool);};extern Heap MemoryManager_Instance_cbuffer;
inline void Free(void*p){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(p,false);}
inline void*Allocate(size_t n){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(n,0,false);}
class TESQuest{public:unsigned char unknown00[0xf4];unsigned char flags;static void GetQuestLog(List*,TESQuest*,bool,bool,bool);};
class TESQuestStageItem{public:unsigned char unknown00[0x16];bool displayed;TESQuest*owner;};
struct Player{unsigned char unknown00[0x7c8];List questLog;};extern Player*pPlayer_2;
struct Arena{void*data;void BSTObjectArenaScrapAllocBase_ctor();Arena(){BSTObjectArenaScrapAllocBase_ctor();}void*BSTObjectArenaScrapAlloc_Allocate(unsigned);};
struct TreeNode{unsigned char unknown00[0x30];void*child;unsigned char unknown38[0x68-0x38];unsigned count;};
struct FoundList{Arena arena;unsigned count,degree;TreeNode*root;void*last;FoundList():count(0),degree(6),root(0),last(0){TreeNode*n=(TreeNode*)arena.BSTObjectArenaScrapAlloc_Allocate(128);n->count=0;n->child=0;root=n;}void BSTBTreePolicy_dtor_TESQuest();bool BSTBTreePolicy_SetAtIfNotPresentImpl_TESQuest_BSTScrapSet(TESQuest**,TESQuest**);};
struct Node:List{Node(TESQuestStageItem*p){m_item=p;m_pkNext=0;}static void*operator new(size_t n){return Allocate(n);}};
void BSSimpleList_TESQuestStageItem_RemoveAll(List*,bool,bool);
// src: PC_PDB_2019 0x1405d7420
void TESQuest::GetQuestLog(List*out,TESQuest*apQuest,bool abShowCompleted,bool abNewestFirst,bool abShowAll){if(!out)return;
 while(out->m_pkNext){List*next=out->m_pkNext->m_pkNext;out->m_pkNext->m_pkNext=0;List*node=out->m_pkNext;if(node){BSSimpleList_TESQuestStageItem_RemoveAll(node,false,false);Free(node);}out->m_pkNext=next;}out->m_item=0;
 FoundList foundList;List*it=&pPlayer_2->questLog;
 while(it){TESQuestStageItem*item=it->m_item;if(!item)break;TESQuest*owner=item->owner;it=it->m_pkNext;
 if(!owner)continue;
 bool include = !apQuest ? ((abShowCompleted==((owner->flags>>1)&1)||abShowAll) && !foundList.BSTBTreePolicy_SetAtIfNotPresentImpl_TESQuest_BSTScrapSet(&owner,&owner)) : owner==apQuest; if(!include)continue;
 if(!item->displayed)continue;
 if(abNewestFirst){List*last=out;while(last->m_pkNext)last=last->m_pkNext;if(last->m_item)last->m_pkNext=new Node(item);else last->m_item=item;}
 else{if(out->m_item){List*node=new Node(out->m_item);node->m_pkNext=out->m_pkNext;out->m_pkNext=node;}out->m_item=item;}
 }
 foundList.BSTBTreePolicy_dtor_TESQuest();
}
}   // namespace ns_TESQuest_GetQuestLog

// @f4 0x1405d76d0  shared/tesforms/character/TESQuest.cpp:5659
namespace ns_TESQuest_GetCurrentStage {
// TESQuest_GetCurrentStage: returns the 16-bit value at +0x2B4.
// src: reasoned (name unknown)
struct TESQuest {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t strFullName;  // 30
    uint64_t InstanceDataA_pBuffer;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t FileOffsetA_pBuffer;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pAliasesA_pBuffer;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t pAliasedLocMap_pTerminator;  // A0
    uint64_t unkA8;  // A8
    uint64_t pAliasedLocMap_pTable;  // B0
    uint64_t hAliasedHandlesA_pBuffer;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t AliasAccessLock;  // D0
    uint64_t pNonDormantLocation;  // D8
    uint64_t pQuestCompleteXPGlobal;  // E0
    uint64_t cSWFFile;  // E8
    uint64_t data;  // F0
    uint64_t unkF8;  // F8
    uint64_t m_listStages_pBuffer;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t m_listObjectives_pBuffer;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t StageTable_pTableA;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t ObjectiveTable_pTableA;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t AliasesTable_pTableA;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t objConditions;  // 190
    uint64_t StoryManagerConditions;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t unk288;  // 288
    uint64_t ScenesA_pBuffer;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t pTextGlobalA;  // 2A8
    uint32_t uiTotalRefsAliased;  // 2B0
    uint16_t usCurrentStage;  // 2B4

    uint16_t TESQuest_GetCurrentStage();
};

uint16_t TESQuest::TESQuest_GetCurrentStage()
{
    return usCurrentStage;
}
}   // namespace ns_TESQuest_GetCurrentStage

// @f4 0x1405d7a20  shared/tesforms/character/TESQuest.cpp:7512
namespace ns_TESQuest_StartEnabledScenes {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A scene of a quest.  src: RTTI
class BGSScene {
public:
    // BGSScene::SetSceneActive  // src: modding community (Buffout 4 PDB)
    void BGSScene_SetSceneActive(bool active);

    uint8_t pad000[0xb8];
    uint32_t flags;  // src: reasoned (+0xb8; bit 0: starts with the quest)
};

// A quest.  src: RTTI
class TESQuest {
public:
    // TESQuest::StartEnabledScenes  // src: modding community (Buffout 4 PDB)
    void StartEnabledScenes();

    uint8_t pad000[0x290];  // src: reasoned (the scenes start at +0x290)
    PointerArray<BGSScene> scenes;
};

// Starts the scenes that begin with the quest.
void TESQuest::StartEnabledScenes()
{
    for (BGSScene* scene : scenes) {
        if (scene && (scene->flags & 1)) {
            scene->BGSScene_SetSceneActive(true);
        }
    }
}
}   // namespace ns_TESQuest_StartEnabledScenes

// @f4 0x1405d7a90  shared/tesforms/character/TESQuest.cpp:7520
namespace ns_TESQuest_StopAllScenes {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A scene of a quest.  src: RTTI
class BGSScene {
public:
    // BGSScene::SetSceneActive  // src: modding community (Buffout 4 PDB)
    void BGSScene_SetSceneActive(bool active);

    uint8_t pad000[0xb8];
    uint32_t flags;  // src: reasoned (+0xb8; bit 0: starts with the quest)
};

// A quest.  src: RTTI
class TESQuest {
public:
    // TESQuest::StopAllScenes  // src: modding community (Buffout 4 PDB)
    void StopAllScenes();

    uint8_t pad000[0x290];  // src: reasoned (the scenes start at +0x290)
    PointerArray<BGSScene> scenes;
};

// Stops every scene of the quest.
void TESQuest::StopAllScenes()
{
    for (BGSScene* scene : scenes) {
        if (scene) {
            scene->BGSScene_SetSceneActive(false);
        }
    }
}
}   // namespace ns_TESQuest_StopAllScenes

// @f4 0x1405d7af0  shared/tesforms/character/TESQuest.cpp:5487
namespace ns_TESQuest_UpdateQuest {
class TESQuest;
void TESQuest_StartOrEndScenes(void*);
void TESQuest_RunActiveScenes(void*);

void TESQuest_UpdateQuest(TESQuest* apArg1)
{
    TESQuest_StartOrEndScenes(apArg1);
    TESQuest_RunActiveScenes(apArg1);
}
}   // namespace ns_TESQuest_UpdateQuest

// @f4 0x1405d7b20  shared/tesforms/character/TESQuest.cpp:5480
namespace ns_TESQuest_AddQuestUpdateJob {
class TESQuest;
void UpdateQuestJob();
void BSJobs_JobList_AddJob(void*, void (*)(), void*, int);

void TESQuest_AddQuestUpdateJob(TESQuest* apArg1, void* arJobList)
{
    BSJobs_JobList_AddJob(arJobList, UpdateQuestJob, apArg1, 0);
}
}   // namespace ns_TESQuest_AddQuestUpdateJob

// @f4 0x1405d7b40  shared/tesforms/character/TESQuest.cpp:7844
void TESQuest_ForEachTopicArray_HasHellosFunctor(void* apThis, bool** appResult);

bool TESQuest_HasHellos(void* apThis)
{
	bool bResult = false;
	bool* pResult = &bResult;
	TESQuest_ForEachTopicArray_HasHellosFunctor(apThis, &pResult);
	return bResult;
}

// @f4 0x1405d7b70  shared/tesforms/character/TESQuest.cpp:7834
void TESQuest_ForEachTopicArray_HasGreetingsFunctor(void* apThis, bool** appResult);

bool TESQuest_HasGreetings(void* apThis)
{
	bool bResult = false;
	bool* pResult = &bResult;
	TESQuest_ForEachTopicArray_HasGreetingsFunctor(apThis, &pResult);
	return bResult;
}

// @f4 0x1405d7be0  shared/tesforms/character/TESQuest.cpp:7572
namespace ns_TESQuest_ResetAllSpeechChallengesFunctor_operator_call {
extern "C" uint8_t BGSScene_QPlayerDialogueScene(void* self);
extern "C" void BGSScene_ResetSpeechChallengeInfos(void* self);

extern "C" int32_t TESQuest_ResetAllSpeechChallengesFunctor_operator_call(void* self, void* apScene)
{
    if (apScene != nullptr) {
        uint8_t result;
        void* ptr = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(apScene) + 0xB0);
        if (ptr != nullptr) {
            result = BGSScene_QPlayerDialogueScene(ptr);
        } else {
            uint32_t flags = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(apScene) + 0xB8);
            result = static_cast<uint8_t>((flags >> 5) & 1);
        }
        if (result != 0) {
            BGSScene_ResetSpeechChallengeInfos(apScene);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_ResetAllSpeechChallengesFunctor_operator_call

// @f4 0x1405d7c30  shared/tesforms/character/TESQuest.cpp:7583
namespace ns_TESQuest_OnStartUpShutDownFunctor_operator_call {
// Applies the update to the object.  src: reasoned name
extern "C" void BGSScene_SetSceneActive(void* aObject, unsigned char aFlag);

// The object being updated.  src: reasoned name
struct Target
{
    char pad000[0xb8];
    unsigned char m_b8;  // 0xb8
};

// Updates the object when the flag allows it.
// src: reasoned name
int TESQuest_OnStartUpShutDownFunctor_operator_call(unsigned char* a1, Target* apScene)
{
    if (apScene != NULL && (*a1 == 0 || (apScene->m_b8 & 1) != 0))
        BGSScene_SetSceneActive(apScene, *a1);

    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_OnStartUpShutDownFunctor_operator_call

// @f4 0x1405d7c70  shared/tesforms/character/TESQuest.cpp:7597
namespace ns_TESQuest_RunActiveSceneFunctor_operator_call {
struct Form
{
    char pad00[0x28];
    uint32_t flags;             // 0x28
    char pad2c[0xb8 - 0x2c];
    uint32_t state;             // 0xb8

    bool IsBit8() const { return (state >> 8) & 1; }
};

struct Settings
{
    char pad00[0x1e0];
    uint32_t count;             // 0x1e0
};

struct Owner;

extern Settings* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

bool TESAudio_QRadioCategoryPaused(Owner* self, Form* form);
void BGSScene_RunScene(Form* form);

int TESQuest_RunActiveSceneFunctor_operator_call(Owner* self, Form* apScene)
{
    if (apScene && (apScene->flags & 1))
    {
        if (!(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->count > 0) || (apScene->IsBit8() && !TESAudio_QRadioCategoryPaused(self, apScene)))
            BGSScene_RunScene(apScene);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_RunActiveSceneFunctor_operator_call

// @f4 0x1405d7cd0  shared/tesforms/character/TESQuest.cpp:7611
namespace ns_TESQuest_CompleteREFSceneActionFunctor_operator_call {
uint64_t BGSScene_CompleteActionforRef(uint64_t, uint64_t);

uint32_t TESQuest_CompleteREFSceneActionFunctor_operator_call(uint64_t arg1, uint64_t apScene)
{
    if (apScene == 0) {
        return BSContainer::Continue;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(apScene + 0x28);
    if ((value1 & 1) == 0) {
        return BSContainer::Continue;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    BGSScene_CompleteActionforRef(apScene, value2);
    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_CompleteREFSceneActionFunctor_operator_call

// @f4 0x1405d7d00  shared/tesforms/character/TESQuest.cpp:7623
namespace ns_TESQuest_RestartSceneActionsOnForcedAliasRefFunctor_operator_call {
uint64_t BGSScene_RestartActiveActionForAlias(uint64_t, uint32_t);

uint32_t TESQuest_RestartSceneActionsOnForcedAliasRefFunctor_operator_call(uint64_t arg1, uint64_t apScene)
{
    if (apScene == 0) {
        return BSContainer::Continue;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(apScene + 0x28);
    if ((value1 & 1) == 0) {
        return BSContainer::Continue;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1);
    BGSScene_RestartActiveActionForAlias(apScene, value2);
    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_RestartSceneActionsOnForcedAliasRefFunctor_operator_call

// @f4 0x1405d7d30  shared/tesforms/character/TESQuest.cpp:7536
namespace ns_TESQuest_StartOrEndScenes {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A scene of a quest.  src: RTTI
class BGSScene {
public:
    // BGSScene::StartOrEndScene  // src: modding community (Buffout 4 PDB)
    void StartOrEndScene();

    uint8_t pad000[0x28];
    uint8_t stateFlags;  // src: reasoned (+0x28; bit 0: the scene is running)
    uint8_t pad029[0x8f];
    uint32_t flags;  // src: reasoned (+0xb8; bit 8: runs while the count below is not 0)

    bool IsRunning() const { return (stateFlags & 1) != 0; }
    bool RunsDuringActive() const { return (flags & 0x100) != 0; }
};

// The scene manager.  src: reasoned
struct SceneManager {
    uint8_t pad000[0x1e0];
    uint32_t activeCount;  // src: reasoned (+0x1e0)

    bool HasActive() const { return activeCount > 0; }
};

// The scene manager.  src: reasoned
extern SceneManager* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

// A quest.  src: RTTI
class TESQuest {
public:
    // TESQuest::StartOrEndScenes  // src: modding community (Buffout 4 PDB)
    void StartOrEndScenes();

    uint8_t pad000[0x290];  // src: reasoned (the scenes start at +0x290)
    PointerArray<BGSScene> scenes;
};

// Starts or ends every running scene that may run now.
void TESQuest::StartOrEndScenes()
{
    for (BGSScene* scene : scenes) {
        if (scene && scene->IsRunning() && (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->HasActive() || scene->RunsDuringActive())) {
            scene->StartOrEndScene();
        }
    }
}
}   // namespace ns_TESQuest_StartOrEndScenes

// @f4 0x1405d7db0  shared/tesforms/character/TESQuest.cpp:7528
namespace ns_TESQuest_RunActiveScenes {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A scene of a quest.  src: RTTI
class BGSScene {
public:
    // BGSScene::RunScene  // src: modding community (Buffout 4 PDB)
    void BGSScene_RunScene();

    bool IsRunning() const { return (stateFlags & 1) != 0; }
    bool RunsDuringActive() const { return (flags & 0x100) != 0; }

    uint8_t pad000[0x28];
    uint8_t stateFlags;  // src: reasoned (+0x28; bit 0: the scene is running)
    uint8_t pad029[0x8f];
    uint32_t flags;  // src: reasoned (+0xb8; bit 8: runs while the count below is not 0)
};

// The scene manager.  src: reasoned
struct SceneManager {
    bool HasActive() const { return activeCount > 0; }

    uint8_t pad000[0x1e0];
    uint32_t activeCount;  // src: reasoned (+0x1e0)
};

// The scene manager.  src: reasoned
extern SceneManager* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

// The game's sound.  src: modding community (Buffout 4 PDB)
namespace TESAudio {
// TESAudio::QRadioCategoryPaused  // src: modding community (Buffout 4 PDB)
bool TESAudio_QRadioCategoryPaused();
}

// A quest.  src: RTTI
class TESQuest {
public:
    // TESQuest::RunActiveScenes  // src: modding community (Buffout 4 PDB)
    void RunActiveScenes();

    uint8_t pad000[0x290];  // src: reasoned (the scenes start at +0x290)
    PointerArray<BGSScene> scenes;
};

// Runs every running scene that may run now.
void TESQuest::RunActiveScenes()
{
    for (BGSScene* scene : scenes) {
        if (scene && scene->IsRunning() &&
            (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->HasActive() || (scene->RunsDuringActive() && !TESAudio::TESAudio_QRadioCategoryPaused()))) {
            scene->BGSScene_RunScene();
        }
    }
}
}   // namespace ns_TESQuest_RunActiveScenes

// @f4 0x1405d7e40  shared/tesforms/character/TESQuest.cpp:7126
namespace ns_TESQuest_AcceptVisitor {
// Accepts a story manager visitor: the visitor visits this quest.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

class BGSStoryManagerBranchNode;
class BGSStoryManagerQuestNode;
class TESQuest;

// src: RTTI (BGSStoryManagerTreeVisitor); slots 00-03 after CommonLibF4 BGSStoryManagerTreeForm.h
class BGSStoryManagerTreeVisitor
{
public:
    virtual ~BGSStoryManagerTreeVisitor();
    virtual int32_t VisitBranchNode(BGSStoryManagerBranchNode& node) = 0;          // VisitControl
    virtual int32_t VisitQuestNode(BGSStoryManagerQuestNode& node, bool canReset) = 0;
    virtual int32_t VisitQuest(TESQuest& quest) = 0;
};

// src: RTTI (TESQuest)
class TESQuest
{
public:
    virtual ~TESQuest();
    int32_t AcceptVisitor(BGSStoryManagerTreeVisitor& visitor);
};

int32_t TESQuest::AcceptVisitor(BGSStoryManagerTreeVisitor& aVisitor)
{
    return aVisitor.VisitQuest(*this);
}
}   // namespace ns_TESQuest_AcceptVisitor

// @f4 0x1405d7e60  shared/tesforms/character/TESQuest.cpp:6407
namespace ns_TESQuest_UpdateCurrentTargets_QuestTargetArray {
struct TESQuest;

struct Member118_Object
{
	char data[0x8];
};

struct TESQuest
{
	char pad00[0x118];
	Member118_Object m_listObjectives;
    void UpdateCurrentTargets(unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3);
};

void UpdateCurrentTargetsUtil_TESQuestTarget_BSTArrayHeapAllocator(unsigned __int64, unsigned __int64, void*, TESQuest*, unsigned char);

void TESQuest::UpdateCurrentTargets(unsigned __int64 arTargetArray, unsigned __int64 arPlayerObjectives, unsigned char abRepath)
{
	UpdateCurrentTargetsUtil_TESQuestTarget_BSTArrayHeapAllocator(arTargetArray, arPlayerObjectives, &m_listObjectives, this, (unsigned char)abRepath);
}
}   // namespace ns_TESQuest_UpdateCurrentTargets_QuestTargetArray

// @f4 0x1405d7e90  shared/tesforms/character/TESQuest.cpp:6402
namespace ns_TESQuest_UpdateCurrentTargets_BSScrapArray {
struct TESQuest;

struct Member118_Object
{
	char data[0x8];
};

struct TESQuest
{
	char pad00[0x118];
	Member118_Object m_listObjectives;
    void UpdateCurrentTargets(unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3);
};

void UpdateCurrentTargetsUtil_TESQuestTarget_BSScrapArrayAllocator(unsigned __int64, unsigned __int64, void*, TESQuest*, unsigned char);

void TESQuest::UpdateCurrentTargets(unsigned __int64 arTargetArray, unsigned __int64 arPlayerObjectives, unsigned char abRepath)
{
	UpdateCurrentTargetsUtil_TESQuestTarget_BSScrapArrayAllocator(arTargetArray, arPlayerObjectives, &m_listObjectives, this, (unsigned char)abRepath);
}
}   // namespace ns_TESQuest_UpdateCurrentTargets_BSScrapArray

// @f4 0x1405d7ec0  shared/tesforms/character/TESQuest.cpp:5747
namespace ns_TESQuest_SetFormEditorID {
namespace MemoryManager {
struct AutoScrapBuffer {
    char* buffer;
    AutoScrapBuffer(unsigned __int64 size, unsigned __int64 align) throw();
    ~AutoScrapBuffer() throw();
};
} // namespace MemoryManager

template <class T, int N, class P> struct BSStringT {
    char* pString;
    bool Set(const char* str, unsigned __int64 len) throw();
};
extern char str_empty[];

struct TESQuest {
    char pad[0x2b0];
    BSStringT<char, -1, DynamicMemoryManagementPol> cFormEditorID;
    virtual bool SetFormEditorID(const char* apEditorID);
};

// src: PC_PDB_2019 0x1405d7ec0
bool TESQuest::SetFormEditorID(const char* apEditorID)
{
    int size = (int)strlen(apEditorID) + 1;
    MemoryManager::AutoScrapBuffer kbuf(size, 8);
    char* text = kbuf.buffer;
    strcpy_s(text, size, apEditorID);
    const char* current = cFormEditorID.pString ? cFormEditorID.pString : str_empty;
    bool result = false;
    if (text) {
        if (_stricmp(current, text) != 0)
            goto changed;
    } else if (cFormEditorID.pString) {
        goto changed;
    }
    return result;
changed:
    cFormEditorID.Set(text, 0);
    return true;
}
}   // namespace ns_TESQuest_SetFormEditorID

// @f4 0x1405d7f80  shared/tesforms/character/TESQuest.cpp:5774
namespace ns_TESQuest_GetStage {
class TESGlobal;

struct QUEST_STAGE_DATA
{
    unsigned short uiIndex;      // +0x00: the stage's index
    unsigned short unk02;
    unsigned int unk04;
};

class TESQuestStage
{
public:
    BSTArray<TESQuestStageItem*, BSTArrayHeapAllocator> ListStageItemsA;   // 0x00
    QUEST_STAGE_DATA m_Data;                                               // 0x18
};

// A scatter table whose slot words hold two 16-bit indices: the high half is the index into the
// array, the low half the next slot of the chain; 0xFFFF marks "none".
class BSTSmallIndexScatterTable
{
public:
    // Returns the first stage of a_stages whose index equals a_key, or null.
    template <class Array, class Key>
    __forceinline TESQuestStage* Find(const Array& a_stages, Key a_key) const
    {
        TESQuestStage* pResult = 0;
        const BSTSmallIndexScatterTable& table = *this;
        unsigned int uiSlot = table.m_pTable[a_key & table.m_uiMask];
        if ((uiSlot & 0xFFFF0000) != 0xFFFF0000) {
            TESQuestStage* const* pStages = static_cast<TESQuestStage* const*>(a_stages.data);
            if (pStages[uiSlot >> 16]->m_Data.uiIndex == a_key)
                pResult = pStages[uiSlot >> 16];
            while (!pResult) {
                if ((uiSlot & 0xFFFF) == 0xFFFF)
                    break;
                uiSlot = m_pTable[uiSlot & 0xFFFF];
                if (pStages[uiSlot >> 16]->m_Data.uiIndex == a_key)
                    pResult = pStages[uiSlot >> 16];
            }
        }
        return pResult;
    }

    unsigned __int64 unused000;      // 0x00
    unsigned int* m_pTable;          // 0x08: the slot words
    unsigned int m_uiSize;           // 0x10
    unsigned int m_uiMask;           // 0x14
    unsigned __int64 unk018;         // 0x18
};

class TESQuest
{
public:
    TESQuestStage* GetStage(unsigned short ausIndex) const;

    unsigned __int64 unused000[7];                                          // 0x00: bases BGSStoryManagerTreeForm, TESFullName
    BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator> InstanceDataA;   // 0x38
    unsigned int uiCurrentInstanceID;                                       // 0x50
    unsigned int unused054;
    unsigned __int64 unk058[3];                                             // 0x58: FileOffsetA
    BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> pAliasesA;               // 0x70
    unsigned __int64 unk088[6];                                             // 0x88: pAliasedLocMap
    unsigned __int64 unk0B8[3];                                             // 0xB8: hAliasedHandlesA
    BSReadWriteLock AliasAccessLock;                                        // 0xD0
    BGSLocation* pNonDormantLocation;                                       // 0xD8
    TESGlobal* pQuestCompleteXPGlobal;                                      // 0xE0
    BSFixedString cSWFFile;                                                 // 0xE8
    unsigned __int64 unk0F0;                                                // 0xF0: data
    unsigned int uiEventID;                                                 // 0xF8
    unsigned int unused0FC;
    BSTArray<TESQuestStage*, BSTArrayHeapAllocator> m_listStages;           // 0x100
    BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator> m_listObjectives;   // 0x118
    BSTSmallIndexScatterTable StageTable;                                   // 0x130
    BSTSmallIndexScatterTable ObjectiveTable;                               // 0x150
    BSTSmallIndexScatterTable AliasesTable;                                 // 0x170
    unsigned __int64 objConditions_pHead;                                                // 0x190: objConditions
    unsigned __int64 StoryManagerConditions_pHead;                                                // 0x198: StoryManagerConditions
    unsigned __int64 unk1A0[12];                                            // 0x1A0: BranchedDialogueA
    BSTArray<TESTopic*, BSTArrayHeapAllocator> TopicsA[6];                   // 0x200
    BSTArray<BGSScene*, BSTArrayHeapAllocator> ScenesA;                      // 0x290
    BSTArray<TESGlobal*, BSTArrayHeapAllocator>* pTextGlobalA;               // 0x2A8
    unsigned int uiTotalRefsAliased;                                        // 0x2B0
    unsigned short usCurrentStage;                                          // 0x2B4
    bool bAlreadyRun;                                                       // 0x2B6
    unsigned char unused2B7;
    unsigned __int64 unk2B8[2];                                             // 0x2B8: cFormEditorID
    const BGSStoryEvent* pStartEventData;                                   // 0x2C8
    unsigned __int64 spPromoteTask_m_pObject;                                                // 0x2D0: spPromoteTask
    unsigned __int64 unk2D8[3];                                             // 0x2D8: PromotedRefsArray
};

// src: PC_PDB_2019 0x1405d7f80
TESQuestStage* TESQuest::GetStage(unsigned short ausIndex) const
{
    return StageTable.Find(m_listStages, ausIndex);
}
}   // namespace ns_TESQuest_GetStage

// @f4 0x1405d8f80  shared/tesforms/character/TESQuest.cpp:6187
namespace ns_TESQuest_FinishLoadGame {
// src: PC_PDB_2019 0x1405d8f80

class TESQuest;

class TESForm
{
public:
    virtual ~TESForm();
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
    virtual void AddChange(unsigned int auiChangeFlags);   // +0x68
    virtual void FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};

class BGSLocation
{
public:
    char pad00[0x108];
    volatile int iLoadedCount;   // +0x108
};



template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const_iterator(T* apCurrent) : pCurrent(apCurrent) {}
        T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        T* pCurrent;
    };
    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }
};

class BGSStoryTeller
{
public:
    void AddQuestToTopicArrays(TESQuest& arQuest);
};

extern "C" BGSStoryTeller* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;

class TESQuest : public TESForm
{
public:
    void FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
    void LoadAllChildData();
    bool GetRestartFlag() const { return static_cast<bool>((usFlags >> 14) & 1); }

    char pad08[0x70 - 0x08];
    BSTArray<BGSBaseAlias*> pAliasesA;    // +0x70
    char pad88[0xd8 - 0x88];
    BGSLocation* pNonDormantLocation;     // +0xd8
    char padE0[0xf4 - 0xe0];
    union {
        unsigned short usFlags;             // +0xf4
        struct {
            unsigned char bStartGameEnabled : 1;
        };
    };
    char padF6[0x2d0 - 0xf6];
    NiPointer<QueuedPromoteQuestTask> spPromoteTask;   // +0x2d0
};

void TESQuest::FinishLoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    TESForm::FinishLoadGame(apLoadGameBuffer);
    if (GetRestartFlag() && (!pNonDormantLocation || pNonDormantLocation->iLoadedCount > 0) && GetRestartFlag()) {
        if (bStartGameEnabled) {
            LoadAllChildData();
            BSTSingletonSDMBase_pinstanceS_BGSStoryTeller->AddQuestToTopicArrays(*this);
        }
        usFlags &= ~0x4000;
        AddChange(2);
    }
    if (spPromoteTask) {
        spPromoteTask->QueueMe();
    }
    else {
        for (BSTArray<BGSBaseAlias*>::const_iterator kIter = pAliasesA.begin(), kEnd = pAliasesA.end(); kIter != kEnd; ++kIter) {
            BGSBaseAlias* pAlias = *kIter;
            if (pAlias && static_cast<bool>((pAlias->uiFlags >> 20) & 1)) {
                BGSBaseAlias* pLinked = pAlias->GetLinkedAlias();
                if (pLinked)
                    pAlias->LinkToAlias(pLinked);
            }
        }
    }
}
}   // namespace ns_TESQuest_FinishLoadGame

// @f4 0x1405d9420  shared/tesforms/character/TESQuest.cpp:6221
void TESQuest_ClearUnneededChildData();

void TESQuest_PostLoadGame(void)
{
    TESQuest_ClearUnneededChildData();
    return;
}

// @f4 0x1405d9430  shared/tesforms/character/TESQuest.cpp:6227
namespace ns_TESQuest_ClearUnneededChildData {
class Actor {
public:
    uint8_t pad0[0xf4];
    uint16_t flags;
};

class FormList {
public:
    uint8_t pad0[0x7e8];
    Actor** data;
    uint32_t capacity;
    uint32_t pad7f4;
    uint32_t size;

    Actor** begin() const { return size == 0 ? 0 : data; }
    Actor** end() const { return size == 0 ? 0 : data + size; }
};

extern FormList* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern void* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;

uint8_t BGSStoryTeller_GetIsQuestStarted(void* owner, Actor* actor);
void TESQuest_FreeAllChildData(Actor* actor, int value);

void TESQuest_ClearUnneededChildData()
{
    FormList* list = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    Actor** it = list->begin();
    Actor** last = list->end();
    for (; it != last; ++it) {
        Actor* actor = *it;
        if (actor) {
            uint16_t f = actor->flags;
            if (((uint8_t)(f >> 15) & 1)) {
                if (!(((uint8_t)(f >> 14) & 1))) {
                    if (BGSStoryTeller_GetIsQuestStarted(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller, actor)) {
                        continue;
                    }
                }
                TESQuest_FreeAllChildData(actor, 0);
            }
        }
    }
}
}   // namespace ns_TESQuest_ClearUnneededChildData

// @f4 0x1405d94d0  shared/tesforms/character/TESQuest.cpp:5797
namespace ns_TESQuest_SaveGameStaticData {
struct Local10;

struct Local10
{
	void* p0;
};

extern unsigned int TESQuest_ReservedFormMap_uiSize;
extern unsigned int TESQuest_ReservedFormMap_uiFree;
extern char TESQuest_ReservedFormMap_at_8[];
void BGSSaveGameBuffer_SaveVariableSizedValue(unsigned __int64, unsigned int);
void BSTScatterTableBase_ForEachImpl_lambda_cfce8604(void*, void*);
void BGSScene_SaveGameStaticData(unsigned __int64);

void TESQuest_SaveGameStaticData(unsigned __int64 apSaveGameBuffer)
{
	Local10 kLocal10;
	BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, TESQuest_ReservedFormMap_uiSize - TESQuest_ReservedFormMap_uiFree);
	kLocal10.p0 = &apSaveGameBuffer;
	BSTScatterTableBase_ForEachImpl_lambda_cfce8604(TESQuest_ReservedFormMap_at_8, &kLocal10);
	BGSScene_SaveGameStaticData(apSaveGameBuffer);
}
}   // namespace ns_TESQuest_SaveGameStaticData

// @f4 0x1405d9520  shared/tesforms/character/TESQuest.cpp:5808
namespace ns_TESQuest_LoadGameStaticData {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint32_t auiKey, uint32_t auiSeed);
}


// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};


// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor);
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, (uint32_t)hash, arKey, arValue, functor))
            this->Rehash();
    }
};

typedef BSTScatterTableTraits<uint32_t, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<uint32_t>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    FormIDCountTraits;

extern BSTScatterTable<FormIDCountTraits> TESQuest_ReservedFormMap_at_8;     // quest form ID -> reserve count map (static)

// src: PC_PDB_2019
class BGSScene
{
public:
    static void LoadGameStaticData(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019
class TESQuest
{
public:
    static void LoadGameStaticData(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 0x1405d9520
void TESQuest::LoadGameStaticData(BGSLoadGameBuffer* apLoadGameBuffer)
{
    const uint32_t uicount = apLoadGameBuffer->LoadVariableSizedValue();
    for (uint32_t i = 0; i < uicount; ++i) {
        uint32_t uiformID;
        apLoadGameBuffer->LoadFormID(uiformID);
        uint32_t uireservecount;
        apLoadGameBuffer->LoadDataEndian(&uireservecount, sizeof(uireservecount), sizeof(uireservecount));
        TESQuest_ReservedFormMap_at_8.SetAt(uiformID, uireservecount);
    }
    BGSScene::LoadGameStaticData(apLoadGameBuffer);
}
}   // namespace ns_TESQuest_LoadGameStaticData

// @f4 0x1405d9620  shared/tesforms/character/TESQuest.cpp:5834
namespace ns_TESQuest_RevertStaticData {
class BGSLoadGameBuffer;
void BGSScene_RevertStaticData(void*);
void TESQuest_ClearPartialQuestData(void*);
void TESQuest_ReleaseAllReservedForms();

void TESQuest_RevertStaticData(BGSLoadGameBuffer* apLoadGameBuffer)
{
    TESQuest_ClearPartialQuestData(apLoadGameBuffer);
    TESQuest_ReleaseAllReservedForms();
    BGSScene_RevertStaticData(apLoadGameBuffer);
}
}   // namespace ns_TESQuest_RevertStaticData

// @f4 0x1405d9650  shared/tesforms/character/TESQuest.cpp:5819
namespace ns_TESQuest_ClearPartialQuestData {
extern "C" void TESQuest_ClearPartialAliasFill(void* self);
extern "C" void BSTArray_ForEach_SharedConditionCache(void* self, void* out);
extern "C" void TESQuest_ClearConditionalAliasStateData();
extern "C" void BSTArrayHeapAllocator_Deallocate(void* self);
extern "C" void* TESQuest_pCurrPartialQuest;
extern "C" void* ConditionCacheA;
extern "C" uint32_t ConditionCacheA_iSize;
extern "C" uint32_t TESQuest_uiCurrPartialAliasIdx;

extern "C" void TESQuest_ClearPartialQuestData()
{
    void* ptr = TESQuest_pCurrPartialQuest;
    if (ptr != nullptr) {
        TESQuest_ClearPartialAliasFill(ptr);
        void* out;
        TESQuest_pCurrPartialQuest = nullptr;
        BSTArray_ForEach_SharedConditionCache(&ConditionCacheA, &out);
        if (ConditionCacheA != nullptr) {
            BSTArrayHeapAllocator_Deallocate(&ConditionCacheA);
            ConditionCacheA_iSize = 0;
        }
    }
    TESQuest_ClearConditionalAliasStateData();
    TESQuest_uiCurrPartialAliasIdx = 0;
}
}   // namespace ns_TESQuest_ClearPartialQuestData

// @f4 0x1405d96c0  shared/tesforms/character/TESQuest.cpp:401
namespace ns_TESQuest_UpdateCurrentInstanceGlobal {
// src: PC_PDB_2019 0x1405d96c0 (TESQuest::UpdateCurrentInstanceGlobal, apGlobal)
// src: PC_PDB_2019 0x1405ebd30 (IsInArray<TESGlobal*, BSTArrayHeapAllocator, TESGlobal*>)

class TESFile;
class TESGlobal;
template <class T, class U> struct BSTTuple;

// @f4-second-body 0x1405ebd30
template <class T, class TAllocator, class TValue>
bool IsInArray(const BSTArray<T, TAllocator>& arArray, const TValue& arValue)
{
    unsigned int uiIndex = 0xFFFFFFFF;
    for (unsigned int i = 0; i < arArray.size && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (static_cast<const T*>(arArray.data)[i] == arValue)
            uiIndex = i;
    }
    return uiIndex != 0xFFFFFFFF;
}

// src: PC_PDB_2019 0x1405752e0, 0x140574fc0 (BGSQuestInstanceText)
class BGSQuestInstanceText
{
public:
    struct StringData;
    struct GlobalValueData;

    bool UpdateValueForGlobal(const TESGlobal* apGlobal);
    void AddGlobal(const TESGlobal* apGlobal);

    unsigned int uiID;
    unsigned int pad04;
    BSTArray<StringData, BSTArrayHeapAllocator> StringDataA;
    BSTArray<GlobalValueData, BSTArrayHeapAllocator> ValueDataA;
    unsigned short usJournalStage;
    unsigned char ucJournalStageItem;
    unsigned char pad3B[5];
};

// src: PC_PDB_2019 0x1405d96c0 (TESQuest layout from PDB)
class TESQuest
{
public:
    bool UpdateCurrentInstanceGlobal(TESGlobal* apGlobal);
    void ClearCachedTextDataOnAliases();

    BGSQuestInstanceText* GetCurrentInstanceText() const
    {
        BGSQuestInstanceText* pInstance = 0;
        for (unsigned int i = 0; i < InstanceDataA.size && pInstance == 0; ++i)
        {
            BGSQuestInstanceText* pText = static_cast<BGSQuestInstanceText* const*>(InstanceDataA.data)[i];
            if (pText && pText->uiID == uiCurrentInstanceID)
                pInstance = pText;
        }
        return pInstance;
    }

    uint8_t bgsStoryManagerTreeForm[0x28];
    uint8_t tesFullName[0x10];
    BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator> InstanceDataA;
    unsigned int uiCurrentInstanceID;
    unsigned int pad54;
    BSTArray<BSTTuple<TESFile*, unsigned int>, BSTArrayHeapAllocator> FileOffsetA;
    BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> pAliasesA;
    uint8_t pAliasedLocMap[0x30];
    uint8_t hAliasedHandlesA[0x18];
    BSReadWriteLock AliasAccessLock;
    BGSLocation* pNonDormantLocation;
    TESGlobal* pQuestCompleteXPGlobal;
    BSFixedString cSWFFile;
    uint8_t data[8];
    unsigned int uiEventID;
    unsigned int padFC;
    BSTArray<TESQuestStage*, BSTArrayHeapAllocator> m_listStages;
    BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator> m_listObjectives;
    uint8_t StageTable[0x20];
    uint8_t ObjectiveTable[0x20];
    uint8_t AliasesTable[0x20];
    uint8_t objConditions[8];
    uint8_t StoryManagerConditions[8];
    uint8_t BranchedDialogueA[0x60];
    BSTArray<TESTopic*, BSTArrayHeapAllocator> TopicsA[6];
    BSTArray<BGSScene*, BSTArrayHeapAllocator> ScenesA;
    BSTArray<TESGlobal*, BSTArrayHeapAllocator>* pTextGlobalA;
    unsigned int uiTotalRefsAliased;
    unsigned short usCurrentStage;
    bool bAlreadyRun;
    uint8_t pad2B7;
    uint8_t cFormEditorID[0x10];
    const BGSStoryEvent* pStartEventData;
    uint8_t spPromoteTask[8];
    uint8_t PromotedRefsArray[0x18];
};

bool TESQuest::UpdateCurrentInstanceGlobal(TESGlobal* apGlobal)
{
    bool bResult = false;
    BGSQuestInstanceText* pInstance = GetCurrentInstanceText();
    if (pInstance && apGlobal)
    {
        bResult = pInstance->UpdateValueForGlobal(apGlobal);
        if (!bResult && pTextGlobalA && IsInArray(*pTextGlobalA, apGlobal))
            pInstance->AddGlobal(apGlobal);
        ClearCachedTextDataOnAliases();
    }
    return bResult;
}
}   // namespace ns_TESQuest_UpdateCurrentInstanceGlobal

// @f4 0x1405d97a0  shared/tesforms/character/TESQuest.cpp:422
namespace ns_TESQuest_FreeCurrentInstanceData {
// Frees the instance data of the quest's current instance and removes it from the quest's instance list.

// The engine heap.  src: PC_PDB_2019 (MemoryManager)
class MemoryManager {
public:
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* memory, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// The data one quest instance keeps.
class ArrayPair {
public:
    // src: PC_PDB_2019 0x140574810
    ~ArrayPair();

    static void operator delete(void* memory) { MemoryManager::Instance().Deallocate(memory, false); }

    uint32_t instanceID;
};

// The engine's dynamic array: the heap block followed by the element count.  src: modding community
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }

    void clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (size == 1) {
            clear();
        } else {
            MoveItems(data, index, index + 1, size - index - 1, sizeof(T));
            --size;
        }
    }
};

// src: PC_PDB_2019 (class name)
class TESQuest {
public:
    void FreeCurrentInstanceData();

    virtual ~TESQuest();
    uint64_t SourceFiles_pArray;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t strFullName_StringData_pData;
    BSTArray<ArrayPair*> instanceData;
    uint32_t currentInstanceID;
};

// src: PC_PDB_2019 0x1405d97a0
void TESQuest::FreeCurrentInstanceData()
{
    for (uint32_t i = 0; i < instanceData.size; ++i) {
        ArrayPair* instance = instanceData[i];
        if (instance && instance->instanceID == currentInstanceID) {
            delete instance;
            instanceData.RemoveAt(i);
            i = instanceData.size;
        }
    }
}
}   // namespace ns_TESQuest_FreeCurrentInstanceData

// @f4 0x1405d9880  shared/tesforms/character/TESQuest.cpp:464
namespace ns_TESQuest_ClearCachedTextDataOnAliases {
struct Item;

// What is run on every item; it returns 1 to go on.
struct Visitor {
    uint32_t TextDataClearFunc_operator_call(Item* item) throw();
};

struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    Item** begin() throw()
    {
        Item** result = 0;
        if (size) {
            result = static_cast<Item**>(data);
        }
        return result;
    }
    Item** end() throw()
    {
        Item** result = 0;
        if (size) {
            result = static_cast<Item**>(data) + size;
        }
        return result;
    }
};

struct TESQuest {
    void TESQuest_ClearCachedTextDataOnAliases() throw();

    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t strFullName;
    uint64_t InstanceDataA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t FileOffsetA_pBuffer;
    uint64_t unk60;
    uint64_t unk68;
    ItemArray items;
};

// Runs the visitor on the items in order until it asks to stop.
void TESQuest::TESQuest_ClearCachedTextDataOnAliases() throw()
{
    Visitor func;
    Item** it = items.begin();
    Item** last = items.end();
    for (; it != last; ++it) {
        if (func.TextDataClearFunc_operator_call(*it) != 1) {
            break;
        }
    }
}
}   // namespace ns_TESQuest_ClearCachedTextDataOnAliases

// @f4 0x1405d98e0  shared/tesforms/character/TESQuest.cpp:743
namespace ns_TESQuest_GetAlias_uint {
class BGSBaseAlias;
class TESQuest;
extern "C" void* TESQuest_pPlayerDefaultAlias;
extern "C" uint32_t TESQuest_GetAliasIndex_uint(void* self, int id);

extern "C" void* TESQuest_GetAlias_uint(void* self, unsigned int aiAliasID)
{
    if (aiAliasID == -2) {
        return TESQuest_pPlayerDefaultAlias;
    }
    uint32_t idx = TESQuest_GetAliasIndex_uint(self, aiAliasID);
    if (idx != 0xFFFFFFFF) {
        void** table = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(self) + 0x70);
        return table[idx];
    }
    return nullptr;
}
}   // namespace ns_TESQuest_GetAlias_uint

// @f4 0x1405d9930  shared/tesforms/character/TESQuest.cpp:777
struct SearchElement
{
    uint64_t unk00;
    uint64_t key;
};

struct SearchContext
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    SearchElement** elements;
    uint64_t unk78;
    uint32_t count;
};

SearchElement* TESQuest_GetAlias_BSFixedString(SearchContext* context, uint64_t* key)
{
    uint32_t count = context->count;
    uint32_t index = 0;
    if (count == 0)
        return 0;

    SearchElement** elements = context->elements;
    SearchElement** cursor = elements;
    do
    {
        SearchElement* element = *cursor;
        if (element != 0 && element->key == *key)
            return elements[index];
        ++index;
        ++cursor;
    } while (index < count);

    return 0;
}

// @f4 0x1405d9980  shared/tesforms/character/TESQuest.cpp:795
namespace ns_TESQuest_GetRefAlias {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) const { return static_cast<T*>(data)[auiIndex]; }
};


// The alias returned for the special alias ID -2, and the type names of reference and reference collection aliases.
extern BGSBaseAlias* TESQuest_pPlayerDefaultAlias;
extern BSFixedString BGSRefAlias_Type;
extern BSFixedString BGSRefAlias_CollType;

// src: PC_PDB_2019 (TESQuest, 752 bytes: pAliasesA at 0x70)
class TESQuest
{
public:
    BGSRefAlias* GetRefAlias(unsigned int aiAliasID) const;

private:
    unsigned int GetAliasIndex(unsigned int aiAliasID) const;
    BGSBaseAlias* LookUpAlias(unsigned int aiAliasID) const;

    char cFormData[0x70];
    BSTArray<BGSBaseAlias*> pAliasesA;
};

// The alias with this ID (the inline form of GetAlias), or null.
inline BGSBaseAlias* TESQuest::LookUpAlias(unsigned int aiAliasID) const
{
    BGSBaseAlias* pAlias = 0;
    if (aiAliasID == -2)
        pAlias = TESQuest_pPlayerDefaultAlias;
    else
    {
        unsigned int uiIndex = GetAliasIndex(aiAliasID);
        if (uiIndex != -1)
            pAlias = pAliasesA[uiIndex];
    }
    return pAlias;
}

// src: PC_PDB_2019 0x1405d9980
BGSRefAlias* TESQuest::GetRefAlias(unsigned int aiAliasID) const
{
    BGSBaseAlias* pAlias = LookUpAlias(aiAliasID);
    BGSRefAlias* pRefAlias = 0;
    if (pAlias && (pAlias->QType().pData == BGSRefAlias_Type.pData || pAlias->QType().pData == BGSRefAlias_CollType.pData))
        pRefAlias = static_cast<BGSRefAlias*>(pAlias);
    return pRefAlias;
}
}   // namespace ns_TESQuest_GetRefAlias

// @f4 0x1405d9a10  shared/tesforms/character/TESQuest.cpp:803
namespace ns_TESQuest_GetLocAlias {
typedef uint64_t (*Callback1R)(uint64_t);
extern uint64_t BGSLocAlias_Type;
extern uint64_t TESQuest_pPlayerDefaultAlias;
extern uint64_t TESQuest_GetAliasIndex_uint(void);

int64_t * TESQuest_GetLocAlias(int64_t self,unsigned int aiAliasID)
{
  uint32_t uint;
  int64_t *value2;
  int64_t *value3;
  int64_t *value4;

  value3 = (int64_t *)0x0;
  if (aiAliasID == -2) {
    value3 = (int64_t *)TESQuest_pPlayerDefaultAlias;
  }
  else {
    uint = (uint32_t)TESQuest_GetAliasIndex_uint();
    if (uint != 0xffffffff) {
      value3 = *(int64_t **)(*(int64_t *)&((fields::TESQuest *)self)->pAliasesA_pBuffer + (uint64_t)uint * 8);
    }
  }
  value4 = (int64_t *)0x0;
  if (value3 != (int64_t *)0x0) {
    value2 = (int64_t *)((Callback1R)(*(uint64_t *)(*value3 + 0x18)))((uint64_t)(value3));
    if (*value2 == BGSLocAlias_Type) {
      value4 = value3;
    }
  }
  return value4;
}
}   // namespace ns_TESQuest_GetLocAlias

// @f4 0x1405d9a80  shared/tesforms/character/TESQuest.cpp:7898
namespace ns_TESQuest_IsAliasForcedTo {
uint64_t BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_FindForceIntoFunc(uint64_t, uint64_t);

uint32_t TESQuest_IsAliasForcedTo(uint64_t self, uint64_t auiAliasID)
{
    struct LocalHelperState1 {
        uint8_t value1;
        uint32_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value2 = static_cast<uint32_t>(auiAliasID);
    localState1.value1 = 0;
    BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_FindForceIntoFunc((self + 0x70), reinterpret_cast<uintptr_t>(&localState1));
    const uint8_t value12 = localState1.value1;
    return static_cast<uint32_t>(value12);
}
}   // namespace ns_TESQuest_IsAliasForcedTo

// @f4 0x1405d9ab0  shared/tesforms/character/TESQuest.cpp:7907
namespace ns_TESQuest_UpdateAliasForcedFromFlags {
struct Item {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t id;
    uint32_t flags;
};

// What a search over the items is looking for, and whether it found it.
struct IdSearch {
    IdSearch(uint32_t id) : found(false), id(id) {}

    bool found;
    uint32_t id;
};

// An array of item pointers, laid out as the engine's dynamic array.
struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(data) + size; }

    void BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_FindForceIntoFunc(IdSearch& search);
};

struct TESQuest {
    void TESQuest_UpdateAliasForcedFromFlags();

    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t strFullName;
    uint64_t InstanceDataA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t FileOffsetA_pBuffer;
    uint64_t unk60;
    uint64_t unk68;
    ItemArray items;
};

// Sets or clears flag 0x800 on every item according to whether the search for the item's id among the items
// succeeds.
void TESQuest::TESQuest_UpdateAliasForcedFromFlags()
{
    Item** current = items.begin();
    Item** last = items.end();
    for (; current != last; ++current) {
        Item* item = *current;
        IdSearch search(item->id);
        items.BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_FindForceIntoFunc(search);
        if (search.found) {
            item->flags |= 0x800;
        } else {
            item->flags &= ~0x800;
        }
    }
}
}   // namespace ns_TESQuest_UpdateAliasForcedFromFlags

// @f4 0x1405da060  shared/tesforms/character/TESQuest.cpp:1089
namespace ns_TESQuest_ShutDown {

namespace TESObjectREFR_Events
{
    void SendQuestStartStop(unsigned int auiQuestID, bool abStart, bool abUnk);
}

template <class T> class Array
{
public:
    T* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    T* begin() const { return uiSize == 0 ? NULL : pData; }
    T* end() const { return uiSize == 0 ? NULL : pData + uiSize; }
};

class TESQuest
{
public:
    virtual void vf00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent();
    virtual void InitComponent(); virtual void vf05(); virtual void vf06(); virtual void InitializeData();
    virtual void ClearData(); virtual void Load(); virtual void LoadPartial(); virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange(unsigned int auiChangeFlags); // slot 13
    char pad008[0x14 - 0x8];
    unsigned int uiFormID;                  // +0x14
    char pad018[0xf4 - 0x18];
    unsigned short usFlags;                 // +0xf4
    char pad0f6[0x290 - 0xf6];
    Array<BGSScene*> kScenes;     // +0x290
    bool GetFlag13() const { return (usFlags >> 13) & 1; }
    void FreeCurrentInstanceData();
    void ShutDown();
};

void TESQuest::ShutDown()
{
    usFlags &= ~1;
    AddChange(2);
    for (BGSScene** it = kScenes.begin(), **last = kScenes.end(); it != last; ++it)
    {
        if (*it)
            (*it)->SetSceneActive(false);
    }
    TESObjectREFR_Events::SendQuestStartStop(uiFormID, false, false);
    if (!GetFlag13())
        FreeCurrentInstanceData();
    if (GetFlag13())
    {
        usFlags &= ~0x2000;
        AddChange(2);
    }
}
}   // namespace ns_TESQuest_ShutDown

// @f4 0x1405dafe0  shared/tesforms/character/TESQuest.cpp:1773
namespace ns_TESQuest_StoreRefHandleInAlias {
struct TypeInfo
{
    void* tag;
};

struct BGSBaseAlias
{
    virtual void unk00();
    virtual void Load();
    virtual void InitItem();
    virtual TypeInfo* QType();
};

struct Object
{
    uint32_t flags;
    uint32_t unk04;
    union
    {
        uint32_t inlineValue;
        uint32_t* target;
    };
    uint32_t unk10;
    uint32_t unk14;
};

struct TESQuest
{
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t strFullName;
    uint64_t InstanceDataA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t FileOffsetA_pBuffer;
    uint64_t unk60;
    uint64_t unk68;
    BGSBaseAlias** pAliasesA_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t pAliasedLocMap_pTerminator;
    uint64_t unka8;
    uint64_t pAliasedLocMap_pTable;
    Object* hAliasedHandlesA_pBuffer;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t AliasAccessLock;
    uint64_t pNonDormantLocation;
    uint64_t pQuestCompleteXPGlobal;
    uint64_t cSWFFile;
    uint64_t data;
    uint64_t unkf8;
    uint64_t m_listStages_pBuffer;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t m_listObjectives_pBuffer;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t StageTable_pTableA;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t ObjectiveTable_pTableA;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t AliasesTable_pTableA;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t objConditions;
    uint64_t StoryManagerConditions;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t ScenesA_pBuffer;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t pTextGlobalA;
    uint32_t uiTotalRefsAliased;
    void StoreRefHandleInAlias(void* auiAliasID, uint32_t* value);
};

extern void* BGSRefAlias_CollType;

uint32_t TESQuest_GetAliasIndex_uint(TESQuest* context, void* arg2, uint32_t* value);
void TESQuest_AddUniqueAliasedRefAt(TESQuest* context, uint32_t index, uint32_t* local);
void BSTArray_Add_BSPointerHandle_4(Object* entry, uint32_t* local);

void TESQuest::StoreRefHandleInAlias(void* auiAliasID, uint32_t* ahRef)
{
    uint32_t index = TESQuest_GetAliasIndex_uint(this, auiAliasID, ahRef);
    if (index == -1)
        return;

    BGSBaseAlias* item = pAliasesA_pBuffer[index];
    if (item != 0) {
        TypeInfo* type = item->QType();
        if (type->tag == BGSRefAlias_CollType) {
            uint32_t local = *ahRef;
            TESQuest_AddUniqueAliasedRefAt(this, index, &local);
            return;
        }
    }

    Object& entry = hAliasedHandlesA_pBuffer[index];
    if (entry.unk10 != 0) {
        uint32_t toStore = *ahRef;
        uint32_t* slot = (entry.flags & 0x80000000) ? &entry.inlineValue : entry.target;
        *slot = toStore;
    } else {
        uint32_t local = *ahRef;
        BSTArray_Add_BSPointerHandle_4(&entry, &local);
        ++uiTotalRefsAliased;
    }
}
}   // namespace ns_TESQuest_StoreRefHandleInAlias

// @f4 0x1405db0b0  shared/tesforms/character/TESQuest.cpp:1799
namespace ns_TESQuest_ForceRefIntoAlias {
class TESObjectREFR;
struct TESQuest;
struct BGSBaseAlias;
struct Object3;
struct Object4;
struct Object5;

struct TESQuest
{
    uint8_t pad0[0x70];
    void* pAliasesA_pBuffer;
    uint8_t pad78[0x40];
    void* hAliasedHandlesA_pBuffer;
    uint8_t padc0[0x10];
    unsigned char md0;
    void ForceRefIntoAlias(void* auiAliasID, TESObjectREFR* apRef);
};

struct BGSBaseAlias
{
    virtual void vf0();
    virtual void Load();
    virtual void InitItem();
    virtual Object3* QType();
};

struct Object3
{
    void* m0;
};

struct Object4
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
};

struct Object5
{
    int m0;
};

extern int BSUntypedPointerHandle_21_5_hNull;
extern void* BGSRefAlias_CollType;
void* BGSDynamicPersistenceManager_RefPromoteAutoLock_ctor(void*);
void* BGSDynamicPersistenceManager_RefPromoteAutoLock_dtor(void*);
void* TESObjectREFR_GetHandle(void*, void*);
void* TESQuest_AddAliasToRef(void*, BGSBaseAlias*, void*);
int TESQuest_GetAliasIndex_uint(void*, void*);
void* TESQuest_AddAliasedRefAt(void*, int, void*);
void* TESQuest_ClearAliasAtIndex(void*, int);
void* BGSBaseAlias_UpdateLinkedAliases(BGSBaseAlias*);
void* BSReadWriteLock_LockForRead(void*);
void* BSReadWriteLock_LockForWrite(void*);
void* BSReadWriteLock_UnlockRead(void*);
void* BSReadWriteLock_UnlockWrite(void*);

void TESQuest::ForceRefIntoAlias(void* auiAliasID, TESObjectREFR* apRef)
{
    char promotelocker;
    int href;
    int tmp3;
    Object5* value9;
    unsigned int result;
    BGSBaseAlias* value18;
    BGSBaseAlias* sub;
    Object3* result2;
    void* result3;
    void* result4;
    void* result5;
    void* result6;
    void* result7;
    void* result8;
    void* result9;
    void* result10;
    void* result11;
    void* result12;
    void* result13;
    result = TESQuest_GetAliasIndex_uint(this, auiAliasID);
    if (result != -1)
    {
        value18 = (BGSBaseAlias*)(((void**)pAliasesA_pBuffer)[(unsigned int)result]);
        if ((((void**)pAliasesA_pBuffer)[(unsigned int)result]) != 0 && apRef != 0)
        {
            sub = value18;
            result2 = sub->QType();
            if (result2->m0 != BGSRefAlias_CollType)
            {
                result3 = BGSDynamicPersistenceManager_RefPromoteAutoLock_ctor(&promotelocker);
                result4 = BSReadWriteLock_LockForWrite(&md0);
                result5 = TESObjectREFR_GetHandle(apRef, &href);
                void* value8;
                if ((*(unsigned int*)((uint8_t*)hAliasedHandlesA_pBuffer + ((unsigned __int64)result * 3) * 8 + 0x10)) > 0)
                {
                    Object4* sub2 = (Object4*)((uint8_t*)hAliasedHandlesA_pBuffer + ((unsigned __int64)result * 3) * 8);
                    if ((sub2->m0 & 0x80000000) != 0)
                    {
                        value9 = (Object5*)&sub2->m8;
                    }
                    else
                    {
                        value8 = sub2->m8;
                        value9 = (Object5*)value8;
                    }
                }
                else
                {
                    value9 = (Object5*)&BSUntypedPointerHandle_21_5_hNull;
                }
                if (value9->m0 != href)
                {
                    result6 = TESQuest_ClearAliasAtIndex(this, result);
                    tmp3 = href;
                    result7 = TESQuest_AddAliasedRefAt(this, result, &tmp3);
                    result8 = TESQuest_AddAliasToRef(this, sub, apRef);
                }
                if (&md0 != 0)
                {
                    result9 = BSReadWriteLock_UnlockWrite(&md0);
                }
                result10 = BSReadWriteLock_LockForRead(&md0);
                result11 = BGSBaseAlias_UpdateLinkedAliases(sub);
                if (&md0 != 0)
                {
                    result12 = BSReadWriteLock_UnlockRead(&md0);
                }
                result13 = BGSDynamicPersistenceManager_RefPromoteAutoLock_dtor(&promotelocker);
            }
        }
    }
}
}   // namespace ns_TESQuest_ForceRefIntoAlias

// @f4 0x1405db480  shared/tesforms/character/TESQuest.cpp:1698
namespace ns_TESQuest_RemoveRefFromCollectionAlias {
struct GlobalLock {
    void* unk00;
};


struct ArrayItem {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct TESQuest {
    uint8_t unk00[0xb8];
    ArrayItem* hAliasedHandlesA_pBuffer;
    uint8_t unkC0[0x10];
    BSReadWriteLock lock;
    uint8_t unkD8[0x1d8];
    int32_t uiTotalRefsAliased;
    void RemoveRefFromCollectionAlias(void* source, void* context);
};

extern "C" void BGSDynamicPersistenceManager_RefPromoteAutoLock_ctor(GlobalLock* lock);
extern "C" void BGSDynamicPersistenceManager_RefPromoteAutoLock_dtor(GlobalLock* lock);
extern "C" void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
extern "C" void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock);
extern "C" int32_t TESQuest_GetAliasIndex_BGSBaseAlias(TESQuest* object, void* source);
extern "C" void TESQuest_ClearAliasFromRef(TESQuest* object, void* source, void* context);
extern "C" void* TESObjectREFR_GetHandle(void* context, void* output);
extern "C" bool RemoveFirstEqual_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTSmallArrayHeapAllocator(ArrayItem* item, void* value);
extern "C" void BGSBaseAlias_UpdateLinkedAliases(void* source);

// src: PC_PDB_2019 0x1405db480
void TESQuest::RemoveRefFromCollectionAlias(void* arAlias, void* arRef)
{
    GlobalLock promotelocker;
    void* output;
    BGSDynamicPersistenceManager_RefPromoteAutoLock_ctor(&promotelocker);

    BSReadWriteLock* rwLock = &lock;
    BSReadWriteLock_LockForWrite(rwLock);

    uint32_t index = TESQuest_GetAliasIndex_BGSBaseAlias(this, arAlias);
    if (index != -1)
    {
        TESQuest_ClearAliasFromRef(this, arAlias, arRef);
        void* value = TESObjectREFR_GetHandle(arRef, &output);
        ArrayItem* base = hAliasedHandlesA_pBuffer;
        uint64_t scaled = (uint64_t)index * 3;
        bool changed = RemoveFirstEqual_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTSmallArrayHeapAllocator((ArrayItem*)((uint8_t*)base + scaled * 8), value);
        uiTotalRefsAliased -= changed;
    }

    BGSBaseAlias_UpdateLinkedAliases(arAlias);

    if (rwLock)
        BSReadWriteLock_UnlockWrite(rwLock);

    BGSDynamicPersistenceManager_RefPromoteAutoLock_dtor(&promotelocker);
}
}   // namespace ns_TESQuest_RemoveRefFromCollectionAlias

// @f4 0x1405db690  shared/tesforms/character/TESQuest.cpp:1747
namespace ns_TESQuest_FindRefInCollectionAlias {
// Reader/writer lock.
class BSReadWriteLock {
public:
    void BSReadWriteLock_LockForWrite();
    void UnlockWrite();

    uint32_t writerThread; // +0x00
    uint32_t lockValue;    // +0x04
};

// Holds the lock taken for the duration of a lookup.
struct WriteLockScope {
    BSReadWriteLock* lock;
};

struct HandleSource;

// Writes the handle of source (or the invalid handle) to handle and returns handle.
uint32_t* TESObjectREFR_GetHandle(HandleSource* source, uint32_t* handle);

// Handle list with room for two handles inline (bit 31 of the first word selects the inline buffer).
struct HandleList {
    uint32_t capacity; // +0x00
    uint32_t unk04;    // +0x04
    union {
        uint32_t* heap;    // +0x08
        uint32_t local[2]; // +0x08
    };
    uint32_t size;  // +0x10
    uint32_t unk14; // +0x14
};

// Array of handle lists.
struct HandleListArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct ListKey;

// Map from keys to handle lists, guarded by the lock at +0xD0.
class TESFileArray;
struct TESQuest {
    void* unk00;     // +0x00
    TESFileArray* SourceFiles;     // +0x08
    void* unk10;     // +0x10
    void* unk18;     // +0x18
    void* unk20;     // +0x20
    void* unk28;     // +0x28
    void* strFullName;     // +0x30
    void* InstanceDataA_pBuffer;     // +0x38
    void* unk40;     // +0x40
    void* unk48;     // +0x48
    void* unk50;     // +0x50
    void* FileOffsetA_pBuffer;     // +0x58
    void* unk60;     // +0x60
    void* unk68;     // +0x68
    void* pAliasesA_pBuffer;     // +0x70
    void* unk78;     // +0x78
    void* unk80;     // +0x80
    void* unk88;     // +0x88
    void* unk90;     // +0x90
    void* unk98;     // +0x98
    void* pAliasedLocMap_pTerminator;     // +0xA0
    void* unkA8;     // +0xA8
    void* pAliasedLocMap_pTable;     // +0xB0
    HandleListArray lists; // +0xB8
    BSReadWriteLock AliasAccessLock;  // +0xD0

    uint32_t TESQuest_GetAliasIndex_BGSBaseAlias(ListKey* key);
    uint32_t TESQuest_FindRefInCollectionAlias(ListKey* key, HandleSource* source);
};

// Returns the position of source's handle in the list stored for key, or 0xFFFFFFFF when either is missing.
uint32_t TESQuest::TESQuest_FindRefInCollectionAlias(ListKey* arAlias, HandleSource* arRef)
{
    WriteLockScope scope = { &AliasAccessLock };
    scope.lock->BSReadWriteLock_LockForWrite();
    uint32_t index = TESQuest_GetAliasIndex_BGSBaseAlias(arAlias);
    uint32_t result = 0xFFFFFFFF;
    if (index != 0xFFFFFFFF) {
        HandleList* all = static_cast<HandleList*>(lists.data);
        uint32_t storage;
        const uint32_t* handle = TESObjectREFR_GetHandle(arRef, &storage);
        HandleList& list = all[index];
        uint32_t found = 0xFFFFFFFF;
        for (uint32_t i = 0; i < list.size && found == 0xFFFFFFFF; ++i) {
            const uint32_t* data = (list.capacity & 0x80000000) ? list.local : list.heap;
            if (data[i] == *handle) {
                found = i;
            }
        }
        result = found;
    }
    if (scope.lock) {
        scope.lock->UnlockWrite();
    }
    return result;
}
}   // namespace ns_TESQuest_FindRefInCollectionAlias

// @f4 0x1405db770  shared/tesforms/character/TESQuest.cpp:1838
namespace ns_TESQuest_ClearLocAlias {

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock) throw();   // locks for writing
void BSReadWriteLock_UnlockWrite(BSReadWriteLock* lock) throw();   // unlocks for writing

// Holds a write lock while in scope.
struct B770WriteLocker {
    BSReadWriteLock* lock;

    explicit B770WriteLocker(BSReadWriteLock* lock) : lock(lock)
    {
        BSReadWriteLock_LockForWrite(lock);
    }

    ~B770WriteLocker()
    {
        if (lock) {
            BSReadWriteLock_UnlockWrite(lock);
        }
    }
};

// An entry of the owner's map (24 bytes): the id, the value and the chain link.
struct B770Entry {
    uint32_t id;          // 00
    char unk04[0x04];     // 04
    void* value;          // 08
    B770Entry* next;      // 10
};

// What is passed in: its id at +0x18.
struct BGSLocAlias {
    char unk00[0x18];     // 00
    uint32_t id;          // 18
};

// The owner: its map of ids (capacity, free count, sentinel, entries) and the map's lock.
struct TESQuest {
    char unk00[0x94];          // 00
    uint32_t pAliasedLocMap_uiSize;         // 94
    uint32_t pAliasedLocMap_uiFree;        // 98
    char unk9C[0x04];          // 9C
    B770Entry* pAliasedLocMap_pTerminator;       // A0
    char unkA8[0x08];          // A8
    B770Entry* pAliasedLocMap_pTable;        // B0
    char unkB8[0x18];          // B8
    BSReadWriteLock AliasAccessLock;             // D0
    void ClearLocAlias(BGSLocAlias* item);
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed) throw();   // hashes a key
void TESQuest_OnLocAliasRemoved(TESQuest* owner, void* value, BGSLocAlias* item) throw(); // handles the removed value

// src: reasoned name (removes an item's entry; the real name is not known yet).
// Under the map's write lock, removes the item's id from the map (keeping the chain intact) and hands the removed
// value (or NULL) and the item on.
void TESQuest::ClearLocAlias(BGSLocAlias* item)
{
    if (!item) {
        return;
    }
    B770WriteLocker locker(&AliasAccessLock);
    const uint32_t id = item->id;
    void* value = NULL;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, id, 0);
    B770Entry* entries = pAliasedLocMap_pTable;
    if (entries) {
        B770Entry* entry = &entries[hash & (pAliasedLocMap_uiSize - 1)];
        if (entry->next) {
            B770Entry* previous = NULL;
            do {
                if (entry->id == id) {
                    goto found;
                }
                previous = entry;
                entry = entry->next;
            } while (entry != pAliasedLocMap_pTerminator);
            goto notFound;
        found:
            {
                B770Entry* next = entry->next;
                value = entry->value;
                if (next == pAliasedLocMap_pTerminator) {
                    if (previous) {
                        previous->next = pAliasedLocMap_pTerminator;
                    }
                    entry->next = NULL;
                } else {
                    entry->next = NULL;
                    memcpy_s(entry, sizeof(B770Entry), next, sizeof(B770Entry));
                    next->next = NULL;
                }
                ++pAliasedLocMap_uiFree;
            }
        }
    }
notFound:
    TESQuest_OnLocAliasRemoved(this, value, item);
}
}   // namespace ns_TESQuest_ClearLocAlias

// @f4 0x1405dbba0  shared/tesforms/character/TESQuest.cpp:1903
namespace ns_TESQuest_CanLocBeAlias {
// addr: 0x1405dbba0
// src: reasoned name

struct Cal;

extern Cal* BSTSingletonSDMBase_pinstanceS_Calendar;
extern "C" bool TESQuest_IsFormReserved(uint32_t id);
extern "C" uint32_t Calendar_GetHoursPassed(Cal* cal);
extern "C" bool BGSLocation_CheckLocationCleared(BGSLocation* loc, uint32_t hours, bool force);

bool TESQuest_CanLocBeAlias(BGSLocation* apLoc, bool abAllowReserved, bool abAllowCleared)
{
    if (apLoc) {
        if ((!abAllowReserved && TESQuest_IsFormReserved(apLoc->iFormID)) || (!abAllowCleared && BGSLocation_CheckLocationCleared(apLoc, Calendar_GetHoursPassed(BSTSingletonSDMBase_pinstanceS_Calendar), false)))
            return false;
    }
    return true;
}
}   // namespace ns_TESQuest_CanLocBeAlias

// @f4 0x1405dbc10  shared/tesforms/character/TESQuest.cpp:1923
namespace ns_TESQuest_CanRefBeAlias_TESObjectREFR {
// TESQuest::CanRefBeAlias. TESObjectREFR and Actor carry the virtual list and members the shared headers do not declare.
namespace ActorValueEvents {
    struct ActorValueChangedEvent;
}
namespace BGSInventoryListEvent {
    struct Event;
}
namespace PerkValueEvents {
    struct PerkEntryUpdatedEvent;
    struct PerkValueChangedEvent;
}
struct BSActiveGraphIfInactiveEvent;
class bhkNonSupportContactEvent;
struct ActorCPMEvent;
// Base list as in the shared TESObjectREFR.h (shared/tesforms/world/tesobjectrefr.h); vtable from the exe vftable
class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>, public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder, public IKeywordFormBase, public ActorValueOwner, public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    virtual void unresolved_vfunc_74();   // slot 74 (+0x250): map name TESObjectREFR::Predestroy
    virtual void unresolved_vfunc_75();   // slot 75 (+0x258): no map name
    virtual void unresolved_vfunc_76();   // slot 76 (+0x260): map name TESObjectREFR::GetEditorLocation
    virtual void unresolved_vfunc_77();   // slot 77 (+0x268): map name TESObjectREFR::GetEditorLocation
    virtual void unresolved_vfunc_78();   // slot 78 (+0x270): no map name
    virtual void unresolved_vfunc_79();   // slot 79 (+0x278): no map name
    virtual void unresolved_vfunc_80();   // slot 80 (+0x280): map name TESObjectREFR::Update3DPosition
    virtual void unresolved_vfunc_81();   // slot 81 (+0x288): map name TESObjectREFR::UpdateSoundCallBack
    virtual void unresolved_vfunc_82();   // slot 82 (+0x290): no map name
    virtual void unresolved_vfunc_83();   // slot 83 (+0x298): no map name
    virtual void unresolved_vfunc_84();   // slot 84 (+0x2a0): no map name
    virtual void unresolved_vfunc_85();   // slot 85 (+0x2a8): no map name
    virtual void unresolved_vfunc_86();   // slot 86 (+0x2b0): no map name
    virtual void unresolved_vfunc_87();   // slot 87 (+0x2b8): map name Reference::GetExtraValue
    virtual void unresolved_vfunc_88();   // slot 88 (+0x2c0): no map name
    virtual void unresolved_vfunc_89();   // slot 89 (+0x2c8): no map name
    virtual void unresolved_vfunc_90();   // slot 90 (+0x2d0): no map name
    virtual void unresolved_vfunc_91();   // slot 91 (+0x2d8): no map name
    virtual void unresolved_vfunc_92();   // slot 92 (+0x2e0): no map name
    virtual void unresolved_vfunc_93();   // slot 93 (+0x2e8): no map name
    virtual void unresolved_vfunc_94();   // slot 94 (+0x2f0): map name TESObjectREFR::UpdateInDialogue
    virtual void unresolved_vfunc_95();   // slot 95 (+0x2f8): no map name
    virtual void unresolved_vfunc_96();   // slot 96 (+0x300): no map name
    virtual void unresolved_vfunc_97();   // slot 97 (+0x308): map name TESObjectREFR::StopCurrentDialogue
    virtual void unresolved_vfunc_98();   // slot 98 (+0x310): map name TESObjectREFR::FadeCurrentDialogue
    virtual void unresolved_vfunc_99();   // slot 99 (+0x318): no map name
    virtual void unresolved_vfunc_100();   // slot 100 (+0x320): no map name
    virtual void unresolved_vfunc_101();   // slot 101 (+0x328): map name TESObjectREFR::SetActorCause
    virtual void unresolved_vfunc_102();   // slot 102 (+0x330): no map name
    virtual void unresolved_vfunc_103();   // slot 103 (+0x338): no map name
    virtual void unresolved_vfunc_104();   // slot 104 (+0x340): map name TESObjectREFR::GetActorHeightOrRefBound
    virtual void unresolved_vfunc_105();   // slot 105 (+0x348): no map name
    virtual void unresolved_vfunc_106();   // slot 106 (+0x350): no map name
    virtual void unresolved_vfunc_107();   // slot 107 (+0x358): map name TESObjectREFR::SetStartingPosition
    virtual void unresolved_vfunc_108();   // slot 108 (+0x360): map name TESObjectREFR::UpdateRefLight
    virtual void unresolved_vfunc_109();   // slot 109 (+0x368): map name TESObjectREFR::RemoveItem
    virtual void unresolved_vfunc_110();   // slot 110 (+0x370): no map name
    virtual void unresolved_vfunc_111();   // slot 111 (+0x378): no map name
    virtual void unresolved_vfunc_112();   // slot 112 (+0x380): no map name
    virtual void unresolved_vfunc_113();   // slot 113 (+0x388): no map name
    virtual void unresolved_vfunc_114();   // slot 114 (+0x390): no map name
    virtual void unresolved_vfunc_115();   // slot 115 (+0x398): map name TESObjectREFR::SendContainerChangedEvent
    virtual void unresolved_vfunc_116();   // slot 116 (+0x3a0): no map name
    virtual void unresolved_vfunc_117();   // slot 117 (+0x3a8): map name TESObjectREFR::RemoveAllObjectsWorn
    virtual void unresolved_vfunc_118();   // slot 118 (+0x3b0): map name TESObjectREFR::PostRemoveWornObject
    virtual void unresolved_vfunc_119();   // slot 119 (+0x3b8): no map name
    virtual void unresolved_vfunc_120();   // slot 120 (+0x3c0): no map name
    virtual void unresolved_vfunc_121();   // slot 121 (+0x3c8): no map name
    virtual void unresolved_vfunc_122();   // slot 122 (+0x3d0): map name TESObjectREFR::AddObjecttoContainer
    virtual void unresolved_vfunc_123();   // slot 123 (+0x3d8): map name TESObjectREFR::GetLookingAtLocation
    virtual void unresolved_vfunc_124();   // slot 124 (+0x3e0): map name TESObjectREFR::GetMagicCaster
    virtual void unresolved_vfunc_125();   // slot 125 (+0x3e8): map name TESObjectREFR::GetMagicTarget
    virtual void unresolved_vfunc_126();   // slot 126 (+0x3f0): no map name
    virtual void unresolved_vfunc_127();   // slot 127 (+0x3f8): no map name
    virtual void unresolved_vfunc_128();   // slot 128 (+0x400): no map name
    virtual void unresolved_vfunc_129();   // slot 129 (+0x408): no map name
    virtual void unresolved_vfunc_130();   // slot 130 (+0x410): no map name
    virtual void unresolved_vfunc_131();   // slot 131 (+0x418): no map name
    virtual void unresolved_vfunc_132();   // slot 132 (+0x420): map name TESObjectREFR::DetachHavok
    virtual void unresolved_vfunc_133();   // slot 133 (+0x428): map name TESObjectREFR::InitHavok
    virtual void unresolved_vfunc_134();   // slot 134 (+0x430): map name TESObjectREFR::Load3D
    virtual void unresolved_vfunc_135();   // slot 135 (+0x438): map name TESObjectREFR::Release3DRelatedData
    virtual void unresolved_vfunc_136();   // slot 136 (+0x440): map name TESObjectREFR::Set3D
    virtual void unresolved_vfunc_137();   // slot 137 (+0x448): map name TESObjectREFR::ShouldBackgroundClone
    virtual void unresolved_vfunc_138();   // slot 138 (+0x450): no map name
    virtual void unresolved_vfunc_139();   // slot 139 (+0x458): map name TESObjectREFR::Get3D
    virtual void unresolved_vfunc_140();   // slot 140 (+0x460): map name TESObjectREFR::Get3D
    virtual void unresolved_vfunc_141();   // slot 141 (+0x468): no map name
    virtual void unresolved_vfunc_142();   // slot 142 (+0x470): no map name
    virtual void unresolved_vfunc_143();   // slot 143 (+0x478): no map name
    virtual void unresolved_vfunc_144();   // slot 144 (+0x480): map name TESObjectREFR::GetTESModel
    virtual void unresolved_vfunc_145();   // slot 145 (+0x488): no map name
    virtual void unresolved_vfunc_146();   // slot 146 (+0x490): map name TESObjectREFR::GetPhysicsTransform
    virtual void unresolved_vfunc_147();   // slot 147 (+0x498): map name TESObjectREFR::GetBoundMin
    virtual void unresolved_vfunc_148();   // slot 148 (+0x4a0): map name TESObjectREFR::GetBoundMax
    virtual void unresolved_vfunc_149();   // slot 149 (+0x4a8): no map name
    virtual void unresolved_vfunc_150();   // slot 150 (+0x4b0): no map name
    virtual void unresolved_vfunc_151();   // slot 151 (+0x4b8): map name TESObjectREFR::GetBehaviorRootData
    virtual void unresolved_vfunc_152();   // slot 152 (+0x4c0): no map name
    virtual void unresolved_vfunc_153();   // slot 153 (+0x4c8): map name TESObjectREFR::InitNonNPCAnimation
    virtual void unresolved_vfunc_154();   // slot 154 (+0x4d0): map name TESObjectREFR::CheckAndFixSkinAndBoneOrder
    virtual void unresolved_vfunc_155();   // slot 155 (+0x4d8): no map name
    virtual void unresolved_vfunc_156();   // slot 156 (+0x4e0): no map name
    virtual void unresolved_vfunc_157();   // slot 157 (+0x4e8): no map name
    virtual void unresolved_vfunc_158();   // slot 158 (+0x4f0): no map name
    virtual void unresolved_vfunc_159();   // slot 159 (+0x4f8): map name TESObjectREFR::UpdateAnimation
    virtual void unresolved_vfunc_160();   // slot 160 (+0x500): no map name
    virtual void unresolved_vfunc_161();   // slot 161 (+0x508): no map name
    virtual void unresolved_vfunc_162();   // slot 162 (+0x510): no map name
    virtual void unresolved_vfunc_163();   // slot 163 (+0x518): map name TESObjectREFR::GetCurrentBiped
    virtual void unresolved_vfunc_164();   // slot 164 (+0x520): no map name
    virtual void unresolved_vfunc_165();   // slot 165 (+0x528): map name TESObjectREFR::AttachWeapon
    virtual void unresolved_vfunc_166();   // slot 166 (+0x530): no map name
    virtual void unresolved_vfunc_167();   // slot 167 (+0x538): map name TESObjectREFR::CreateInventoryList
    virtual void unresolved_vfunc_168();   // slot 168 (+0x540): no map name
    virtual void unresolved_vfunc_169();   // slot 169 (+0x548): no map name
    virtual void unresolved_vfunc_170();   // slot 170 (+0x550): map name TESObjectREFR::SetObjectReference
    virtual void unresolved_vfunc_171();   // slot 171 (+0x558): no map name
    virtual void unresolved_vfunc_172();   // slot 172 (+0x560): map name TESObjectREFR::GetLinearVelocity
    virtual void unresolved_vfunc_173();   // slot 173 (+0x568): map name TESObjectREFR::ApplyMovementDelta
    virtual void unresolved_vfunc_174();   // slot 174 (+0x570): no map name
    virtual void unresolved_vfunc_175();   // slot 175 (+0x578): no map name
    virtual void unresolved_vfunc_176();   // slot 176 (+0x580): map name TESObjectREFR::Disable
    virtual void unresolved_vfunc_177();   // slot 177 (+0x588): map name TESObjectREFR::ResetInventory
    virtual void unresolved_vfunc_178();   // slot 178 (+0x590): map name TESObjectREFR::GetCurrent3D
    virtual void unresolved_vfunc_179();   // slot 179 (+0x598): no map name
    virtual void unresolved_vfunc_180();   // slot 180 (+0x5a0): no map name
    virtual void unresolved_vfunc_181();   // slot 181 (+0x5a8): no map name
    virtual void unresolved_vfunc_182();   // slot 182 (+0x5b0): no map name
    virtual void unresolved_vfunc_183();   // slot 183 (+0x5b8): no map name
    virtual void unresolved_vfunc_184();   // slot 184 (+0x5c0): no map name
    virtual void unresolved_vfunc_185();   // slot 185 (+0x5c8): no map name
    virtual void unresolved_vfunc_186();   // slot 186 (+0x5d0): no map name
    virtual void unresolved_vfunc_187();   // slot 187 (+0x5d8): no map name
    virtual void unresolved_vfunc_188();   // slot 188 (+0x5e0): no map name
    virtual void unresolved_vfunc_189();   // slot 189 (+0x5e8): map name TESObjectREFR::SaveGameTest
    virtual void unresolved_vfunc_190();   // slot 190 (+0x5f0): no map name
    virtual void unresolved_vfunc_191();   // slot 191 (+0x5f8): map name TESObjectREFR::SetParentCell
    virtual bool IsDead(bool abNotEssential) const;   // slot 192 (+0x600): map name TESObjectREFR::IsDead; src: reasoned parameter name
    bool GetRefRespawns() const;
    unsigned int GetFormID() const { return iFormID; }   // Q14: read through an accessor
    bool IsDeleted() const { return ((iFormFlags >> 5) & 1) != 0; }   // src: reasoned (form flag bit 5, disasm 0x1405dbc10+0x29)
    bool IsDisabled() const { return ((iFormFlags >> 11) & 1) != 0; }   // src: reasoned (form flag bit 11, disasm 0x1405dbc10+0x9c)
    bool IsDestroyed() const { return ((iFormFlags >> 23) & 1) != 0; }   // src: reasoned (form flag bit 23, disasm 0x1405dbc10+0xb5)
};
// Base list as in the shared Actor.h (game/ai/actor.h); no fields needed here
class Actor : public TESObjectREFR, public MagicTarget, public ActorState, public BSTEventSink<BSMovementDataChangedEvent>, public BSTEventSink<BSTransformDeltaEvent>, public BSTEventSink<BSSubGraphActivationUpdate>, public BSTEventSink<bhkCharacterMoveFinishEvent>, public BSTEventSink<bhkNonSupportContactEvent>, public BSTEventSink<bhkCharacterStateChangeEvent>, public IPostAnimationChannelUpdateFunctor, public BSTEventSource<MovementMessageUpdateRequestImmediate>, public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>, public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>, public BSTEventSource<ActorCPMEvent>
{
public:
    bool ShouldReset(unsigned int auiCurrent, bool abIgnoreProcess) const;   // src: reasoned parameter names
};
extern Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;
class TESQuest {
public:
    static bool IsFormReserved(unsigned int auiFormID);   // src: reasoned parameter name
    static bool CanRefBeAlias(TESObjectREFR* apRef, bool abAllowDead, bool abAllowDisabled, bool abAllowReserved, bool abAllowDestroyed);
};
// src: PC_PDB_2019 0x1405dbc10
bool TESQuest::CanRefBeAlias(TESObjectREFR* apRef, bool abAllowDead, bool abAllowDisabled, bool abAllowReserved, bool abAllowDestroyed)
{
    bool bResult = true;
    if (!apRef || apRef->IsDeleted()) {
        bResult = false;
    } else if (!abAllowReserved && IsFormReserved(apRef->GetFormID())) {
        bResult = false;
    } else {
        if (!abAllowDead) {
            Actor* pActor = apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0;   // src: reasoned (form type 0x41, actor)
            if (pActor && pActor->IsDead(false)) {
                if (!pActor->GetRefRespawns() || !pActor->ShouldReset(BSTSingletonSDMBase_pinstanceS_Calendar->GetHoursPassed(), false))
                    bResult = false;
            }
        }
        if (bResult && !abAllowDisabled)
            bResult = !apRef->IsDisabled();
        if (bResult && !abAllowDestroyed)
            bResult = !apRef->IsDestroyed();
    }
    return bResult;
}
}   // namespace ns_TESQuest_CanRefBeAlias_TESObjectREFR

// @f4 0x1405dbcf0  shared/tesforms/character/TESQuest.cpp:1966
namespace ns_TESQuest_CanRefBeAlias_SpecialRefData {
extern uint32_t BGSLocation_IsRefDisabled(uint64_t);
extern uint32_t BGSLocation_IsRefDead(uint64_t);
extern uint32_t BGSLocation_IsRefDestroyed(uint64_t);
extern uint32_t TESQuest_IsFormReserved(uint64_t);

bool TESQuest_CanRefBeAlias_SpecialRefData(int64_t aSpecialRefData,bool abAllowDead,bool abAllowDisabled,bool abAllowReserved,bool abAllowDestroyed)
{
  char value1;
  bool value2;

  value2 = true;
  if ((abAllowReserved == '\0') && (value1 = TESQuest_IsFormReserved((uint64_t)(*(uint32_t *)(aSpecialRefData + 8))), value1 != '\0')) {
    return false;
  }
  if (abAllowDead == '\0') {
    value1 = BGSLocation_IsRefDead((uint64_t)(*(uint32_t *)(aSpecialRefData + 8)));
    value2 = value1 == '\0';
  }
  if (value2) {
    if (abAllowDisabled == '\0') {
      value1 = BGSLocation_IsRefDisabled((uint64_t)(*(uint32_t *)(aSpecialRefData + 8)));
      value2 = value1 == '\0';
    }
    if (value2 && (abAllowDestroyed == '\0')) {
      value1 = BGSLocation_IsRefDestroyed((uint64_t)(*(uint32_t *)(aSpecialRefData + 8)));
      return value1 == '\0';
    }
  }
  return value2;
}
}   // namespace ns_TESQuest_CanRefBeAlias_SpecialRefData

// @f4 0x1405dbd90  shared/tesforms/character/TESQuest.cpp:1995
namespace ns_TESQuest_IsFormReserved {
struct Entry
{
    uint32_t key;                     // 0x00
    uint32_t value;                   // 0x04
    Entry* next;            // 0x08: null when the slot is empty
};

struct Settings
{
    char pad[0xd0];
    uint8_t enabled;                  // 0xd0
};

struct Key
{
    uint32_t hash;
};

extern Settings* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
extern __declspec(thread) bool TESDataHandler_bHotLoading;
extern Entry* TESQuest_ReservedFormMap_pTable;
extern uint32_t TESQuest_ReservedFormMap_uiSize;
extern Entry* TESQuest_ReservedFormMap_pTerminator;

Key* BSCRC32_GenerateCRC_2(Key* out, uint32_t id, int flag) throw();

bool TESQuest_IsFormReserved(uint32_t auiFormID)
{
    bool result = false;
    if (BSTSingletonSDMBase_pinstanceS_BGSStoryTeller->enabled != 0 && !TESDataHandler_bHotLoading && auiFormID != 0x14)
    {
        Key key;
        BSCRC32_GenerateCRC_2(&key, auiFormID, 0);
        uint32_t hash = key.hash;
        Entry* found = 0;
        Entry* entries = TESQuest_ReservedFormMap_pTable;
        if (entries)
        {
            Entry* entry = &entries[hash & (TESQuest_ReservedFormMap_uiSize - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == auiFormID)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != TESQuest_ReservedFormMap_pTerminator);
            }
        }
        bool ok = found != 0;
        uint32_t value = 0;
        if (ok)
            value = found->value;
        if (ok && value != 0)
            result = true;
    }
    return result;
}
}   // namespace ns_TESQuest_IsFormReserved

// @f4 0x1405dbe80  shared/tesforms/character/TESQuest.cpp:2014
namespace ns_TESQuest_ReleaseAllReservedForms {
// src: PC_PDB_2019 0x1405dbe80

template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};
template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K, V, S> Entry;
};

template <class Traits>
class BSTScatterTableKernel
{
public:
    static void NoOpFunctor(const unsigned int& arKey, const unsigned int& arValue);
};

typedef BSTScatterTableTraits<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, unsigned int, BSTScatterTableDefaultKVStorage> >, 8> ReservedTraits;

struct ReservedFormMap
{
    typedef ReservedTraits::Entry Entry;

    __forceinline void Clear()
    {
        if (pEntries) {
            Entry* pEntry = pEntries;
            unsigned int uiCount = uiCapacity;
            while (uiCount--) {
                if (pEntry->pNext) {
                    BSTScatterTableKernel<ReservedTraits>::NoOpFunctor(pEntry->key, pEntry->value);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }

        }
        else {
            uiCapacity = 0;
        }
        uiFree = uiCapacity;
        uiLastFree = uiCapacity;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;   // +0x04
    unsigned int uiFree;       // +0x08
    unsigned int uiLastFree;   // +0x0c
    Entry* pSentinel;          // +0x10
    void* pAllocPad;           // +0x18
    Entry* pEntries;           // +0x20
};

extern "C" ReservedFormMap TESQuest_ReservedFormMap_at_8;

class TESQuest
{
public:
    static void ReleaseAllReservedForms();
};

void TESQuest::ReleaseAllReservedForms()
{
    TESQuest_ReservedFormMap_at_8.Clear();
}
}   // namespace ns_TESQuest_ReleaseAllReservedForms

// @f4 0x1405dce70  shared/tesforms/character/TESQuest.cpp:7095
namespace ns_TESQuest_GetAliasCollectionRef {
// The handle that refers to nothing.
extern ReferenceHandle BSUntypedPointerHandle_21_5_hNull;

// A list of handles that holds two of them in place.
struct HandleList {
    const ReferenceHandle* GetData() const throw() { return local ? items : heap; }
    const ReferenceHandle& Get(uint32_t index) const throw()
    {
        return size > index ? GetData()[index] : BSUntypedPointerHandle_21_5_hNull;
    }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        ReferenceHandle* heap;
        ReferenceHandle items[2];
    };
    uint32_t size;
};

struct TESQuest;
uint32_t TESQuest_GetAliasIndex_uint(TESQuest* table, uint32_t key) throw();

struct TESQuest {
    ReferenceHandle TESQuest_GetAliasCollectionRef(uint32_t key, uint32_t index) throw();

    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t strFullName;
    uint64_t InstanceDataA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t FileOffsetA_pBuffer;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t pAliasesA_pBuffer;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t pAliasedLocMap_pTerminator;
    uint64_t unkA8;
    uint64_t pAliasedLocMap_pTable;
    HandleList* lists;
};

// The handle at the given position of the key's list; the null handle when the key or the position is not there.
ReferenceHandle TESQuest::TESQuest_GetAliasCollectionRef(uint32_t auiAliasID, uint32_t aiIndex) throw()
{
    uint32_t slot = TESQuest_GetAliasIndex_uint(this, auiAliasID);
    ReferenceHandle result = BSUntypedPointerHandle_21_5_hNull;
    if (slot != 0xFFFFFFFF) {
        result = lists[slot].Get(aiIndex);
    }
    return result;
}
}   // namespace ns_TESQuest_GetAliasCollectionRef

// @f4 0x1405dcf00  shared/tesforms/character/TESQuest.cpp:7116
namespace ns_TESQuest_SwapAliasedRefs {
// A 32-bit handle with its own copy constructor, so it travels through memory when passed by value.
struct ObjectHandle {
    ObjectHandle(const ObjectHandle& other) : value(other.value) {}

    uint32_t value;
};

struct TESQuest {
    void TESQuest_SwapAliasedRefs(void* key, const ObjectHandle& first, const ObjectHandle& second);
    int32_t TESQuest_GetAliasIndex_BGSBaseAlias(void* key);
    void TESQuest_SwapAliasedRefsAt(int32_t index, ObjectHandle first, ObjectHandle second);
};

// Looks the key up and, when it is there, passes copies of the two handles on for the entry at its index.
void TESQuest::TESQuest_SwapAliasedRefs(void* arAlias, const ObjectHandle& ahOldRef, const ObjectHandle& ahNewRef)
{
    int32_t index = TESQuest_GetAliasIndex_BGSBaseAlias(arAlias);
    if (index != -1) {
        TESQuest_SwapAliasedRefsAt(index, ahOldRef, ahNewRef);
    }
}
}   // namespace ns_TESQuest_SwapAliasedRefs

// @f4 0x1405dcfd0  shared/tesforms/character/TESQuest.cpp:4266
namespace ns_TESQuest_IsAliasedRef {
extern "C" {
void BSReadWriteLock_LockForRead(void*);
void BSReadWriteLock_UnlockRead(void*);
uint32_t TESQuest_GetAliasIndex_uint(const void*, uint32_t);
}


struct BSAutoReadLock {
    BSReadWriteLock* lock;
    BSAutoReadLock(BSReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForRead(lock); }
    ~BSAutoReadLock() {
        if (lock) {
            BSReadWriteLock_UnlockRead(lock);
        }
    }
};

struct SmallFormArray {
    uint32_t capacity;
    uint32_t pad04;
    union {
        uint32_t* heapData;
        uint32_t inlineData[2];
    };
    uint32_t size;
    uint32_t pad14;

    uint32_t* data() { return (capacity & 0x80000000u) ? inlineData : heapData; }
};

struct TESQuest {
    uint64_t m00[23];
    SmallFormArray* aliasesB8;
    uint64_t mC0[2];
    BSReadWriteLock lockD0;
};

// src: PC_PDB_2019 0x1405dcfd0
bool LocalFn(const TESQuest* self, uint32_t auiAliasID, const uint32_t* ahRef) {
    BSAutoReadLock guard((BSReadWriteLock*)&self->lockD0);
    uint32_t idx = TESQuest_GetAliasIndex_uint(self, auiAliasID);
    if (idx != 0xFFFFFFFFu) {
        SmallFormArray& arr = self->aliasesB8[idx];
        int32_t found = -1;
        uint32_t sz = arr.size;
        for (uint32_t i = 0; i < sz && found == -1; ++i) {
            const uint32_t* p = (arr.capacity & 0x80000000u) ? arr.inlineData : arr.heapData;
            if (p[i] == *ahRef) {
                found = (int32_t)i;
            }
        }
        if (found != -1) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_TESQuest_IsAliasedRef

// @f4 0x1405dd0a0  shared/tesforms/character/TESQuest.cpp:4276
namespace ns_TESQuest_GetAliasedLoc {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();   // LockForRead
    void BSReadWriteLock_UnlockRead() throw();   // UnlockRead
};

void BSCRC32_GenerateCRC_2(uint32_t& result, uint32_t data, uint32_t start) throw();   // BSCRC32::GenerateCRC

struct BSReadLocker
{
    explicit BSReadLocker(BSReadWriteLock* l) throw() : lock(l) { lock->BSReadWriteLock_LockForRead(); }
    ~BSReadLocker() throw() { if (lock) lock->BSReadWriteLock_UnlockRead(); }
    BSReadWriteLock* lock;
};

class BGSLocation;

struct LocPair { uint32_t key; BGSLocation* value; };
struct LocEntry : LocPair { LocEntry* next; };
struct LocMap
{
    char pad[0xc];
    uint32_t capacity;
    char pad98[8];
    LocEntry* sentinel;
    char pada8[8];
    LocEntry* entries;
    __forceinline LocEntry* FindEntry(uint32_t key) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(hash, key, 0);
        if (!entries) return 0;
        LocEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) return 0;
        do
        {
            if (entry->key == key) return entry;
            entry = entry->next;
        } while (entry && entry != sentinel);
        return 0;
    }
    __forceinline LocPair* Find(uint32_t key) const
    {
        LocEntry* e = FindEntry(key);
        return e ? e : 0;
    }
};


class TESQuest
{
public:
    char pad0[0x88];
    LocMap map;
    char padb8[0xd0 - 0xb8];
    BSReadWriteLock AliasAccessLock;

    BGSLocation* TESQuest_GetAliasedLoc(unsigned int aiAliasID) const;   // GetAliasedLoc
};

// addr: 0x1405dd0a0
// src: reasoned from PC_PDB_2019 0x1405dd0a0 (TESQuest::GetAliasedLoc)
BGSLocation* TESQuest::TESQuest_GetAliasedLoc(unsigned int aiAliasID) const
{
    BSReadLocker guard(const_cast<BSReadWriteLock*>(&AliasAccessLock));
    BGSLocation* result = 0;
    LocPair* found = map.Find(aiAliasID);
    if (found)
        result = found->value;
    return result;
}
}   // namespace ns_TESQuest_GetAliasedLoc

// @f4 0x1405dd160  shared/tesforms/character/TESQuest.cpp:4290
namespace ns_TESQuest_GetFormIDAliasID {
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);
extern "C" void TESObjectREFR_GetHandle(void* self, void* out);
extern "C" void TESQuest_ForEachAliasedRef_lambda_cd9b20f1(void* self, void* args);

struct TESQuest {
    uint8_t unk00[0x1a];
    uint8_t cFormType;
};

extern "C" uint32_t TESQuest_GetFormIDAliasID(TESQuest* self, uint32_t aiFormID)
{
    uint32_t uiresult = 0xFFFFFFFFU;
    void* obj = TESForm_GetFormByNumericID(aiFormID);
    if (obj != nullptr) {
        uint8_t b = *(reinterpret_cast<uint8_t*>(obj) + 0x1a);
        b -= 0x40;
        if (b <= 1) {
            uint64_t hfind;
            TESObjectREFR_GetHandle(obj, &hfind);
            void* args[2];
            args[0] = &uiresult;
            args[1] = &hfind;
            TESQuest_ForEachAliasedRef_lambda_cd9b20f1(self, args);
        }
    }
    return uiresult;
}
}   // namespace ns_TESQuest_GetFormIDAliasID

// @f4 0x1405dd1d0  shared/tesforms/character/TESQuest.cpp:2193
namespace ns_TESQuest_GetAliasTestCharacter {
class TESObjectREFR;

extern __declspec(thread) int32_t etMemContextS;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern TESObjectREFR* TESQuest_pAliasTestCharacter;
extern uint32_t TESQuest_hAliasTestCharacter;

void MemoryManager_UpdateInitState(void* manager, uint32_t* initFence);
void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
TESObjectREFR* Actor_ctor(void* memory, bool flag);
void TESForm_SetTemporary(TESObjectREFR* form);
uint32_t* TESObjectREFR_GetHandle(TESObjectREFR* ref, uint32_t* outHandle);

struct MemoryContextScope
{
    int32_t previous;

    void Enter(int32_t contextId)
    {
        previous = etMemContextS;
        etMemContextS = contextId;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

inline void* AllocateAlignedMemory(uint64_t size, uint32_t alignment)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, alignment, true);
}

class TESQuest
{
public:
    static TESObjectREFR* GetAliasTestCharacter();
};

// src: PC_PDB_2019 0x1405dd1d0
TESObjectREFR* TESQuest::GetAliasTestCharacter()
{
    MemoryContextScope context;
    context.Enter(0x57);

    if (!TESQuest_pAliasTestCharacter)
    {
        void* memory = AllocateAlignedMemory(0x490, 0x10);
        TESObjectREFR* actor = memory ? Actor_ctor(memory, false) : 0;
        TESQuest_pAliasTestCharacter = actor;
        TESForm_SetTemporary(actor);

        uint32_t handleStorage;
        TESQuest_hAliasTestCharacter = *TESObjectREFR_GetHandle(TESQuest_pAliasTestCharacter, &handleStorage);
    }

    TESObjectREFR* result = TESQuest_pAliasTestCharacter;
    context.Leave();
    return result;
}
}   // namespace ns_TESQuest_GetAliasTestCharacter

// @f4 0x1405dd3b0  shared/tesforms/character/TESQuest.cpp:2226
namespace ns_TESQuest_GetAliasTestCharacterHandle {
extern "C" uint32_t TESQuest_hAliasTestCharacter;
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" void TESQuest_GetAliasTestCharacter();

extern "C" uint32_t* TESQuest_GetAliasTestCharacterHandle(uint32_t* self)
{
    uint32_t value = TESQuest_hAliasTestCharacter;
    if (value == BSUntypedPointerHandle_21_5_hNull) {
        TESQuest_GetAliasTestCharacter();
        value = TESQuest_hAliasTestCharacter;
    }
    *self = value;
    return self;
}
}   // namespace ns_TESQuest_GetAliasTestCharacterHandle

// @f4 0x1405dd3f0  shared/tesforms/character/TESQuest.cpp:2239
namespace ns_TESQuest_DestroyAliasTestCharacter {
struct ObjectHandle
{
    uint32_t value;
};

struct NiRefObject
{
    virtual void Destroy();
    virtual void DeleteThis();

    long m_uiRefCount;
};

struct ObjectReference
{
    void* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t fileIndex;
    uint8_t formType;
    NiRefObject handle;
};

struct ReferenceTracker;

extern ReferenceTracker* TESQuest_pAliasTestCharacter;
extern ObjectHandle TESQuest_hAliasTestCharacter;
extern ObjectHandle BSUntypedPointerHandle_21_5_hNull;
extern ObjectReference* TESQuest_pLocationsTestCharacter;

void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESQuest(ObjectHandle* handle);
ObjectHandle* TESObjectREFR_GetHandle(ObjectReference* reference, ObjectHandle* result);
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESDataHandler(ObjectHandle* handle);

void TESQuest_DestroyAliasTestCharacter()
{
    if (TESQuest_pAliasTestCharacter)
    {
        TESQuest_pAliasTestCharacter = 0;
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESQuest(&TESQuest_hAliasTestCharacter);
        TESQuest_hAliasTestCharacter = BSUntypedPointerHandle_21_5_hNull;
    }

    if (TESQuest_pLocationsTestCharacter)
    {
        {
            ObjectHandle handle;
            BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESDataHandler(TESObjectREFR_GetHandle(TESQuest_pLocationsTestCharacter, &handle));
        }
        ObjectReference* reference = TESQuest_pLocationsTestCharacter;
        if (reference)
        {
            NiRefObject* counted = &reference->handle;
            TESQuest_pLocationsTestCharacter = 0;
            if (!(_InterlockedDecrement(&counted->m_uiRefCount) & 0x3ff))
                return counted->DeleteThis();
        }
    }
}
}   // namespace ns_TESQuest_DestroyAliasTestCharacter

// @f4 0x1405dd490  shared/tesforms/character/TESQuest.cpp:2746
namespace ns_TESQuest_ClearConditionalAliasStateData {
// A growable array: its data, capacity and size.
struct ResetPairArray {
    void* data;         // 00
    uint64_t capacity;  // 08
    uint32_t size;      // 10
};

// One of the two global states reset here (packed: the 16-bit field at +0xD1 is unaligned).
#pragma pack(push, 1)
struct ResetPairState {
    char base[0x70];        // 00 (reset by ConditionCheckParams_Clear)
    void* unk70;            // 70
    void* unk78;            // 78
    void* unk80;            // 80
    void* unk88;            // 88
    bool unk90;             // 90
    char unk91[0x07];       // 91
    ResetPairArray first;   // 98
    ResetPairArray second;  // B0
    void* unkC8;            // C8
    bool unkD0;             // D0
    uint16_t unkD1;         // D1
    bool unkD3;             // D3
};
#pragma pack(pop)

extern ResetPairState TimedStateData_ConditionChecker_ParamData_pActionRef;  // the first state
extern ResetPairState LocalStateData_ConditionChecker_ParamData_pActionRef;  // the second state

void ConditionCheckParams_Clear(ResetPairState* state);   // resets the base part
void BSTArrayHeapAllocator_Deallocate(ResetPairArray* array);   // frees an array's storage

// Clears a state: its base, its fields, and both arrays (freed when they hold storage).
__forceinline void ResetPairClear(ResetPairState* state)
{
    ConditionCheckParams_Clear(state);
    state->unk78 = NULL;
    state->unk70 = NULL;
    state->unk88 = NULL;
    state->unk80 = NULL;
    state->unk90 = false;
    state->unkD1 = 0;
    state->unkD0 = false;
    state->unkD3 = false;
    if (state->first.data) {
        BSTArrayHeapAllocator_Deallocate(&state->first);
        state->first.size = 0;
    }
    if (state->second.data) {
        BSTArrayHeapAllocator_Deallocate(&state->second);
        state->second.size = 0;
    }
    state->unkC8 = NULL;
}

// src: reasoned name (resets two global states; the real name is not known yet).
void TESQuest_ClearConditionalAliasStateData()
{
    ResetPairClear(&TimedStateData_ConditionChecker_ParamData_pActionRef);
    ResetPairClear(&LocalStateData_ConditionChecker_ParamData_pActionRef);
}
}   // namespace ns_TESQuest_ClearConditionalAliasStateData

// @f4 0x1405dd5a0  shared/tesforms/character/TESQuest.cpp:7717
struct TESQuest_GetInstanceData_Struct {
    uint64_t unk00[7];
    void** unk38;
    uint64_t unk40;
    uint32_t unk48;
};

extern "C" void* TESQuest_GetInstanceData(TESQuest_GetInstanceData_Struct* self, uint32_t id)
{
    void* result = nullptr;
    uint32_t count = self->unk48;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t offset = 0;
        do {
            if (result != nullptr)
                break;
            void* entry = *(void**)((uint8_t*)self->unk38 + offset);
            if (entry != nullptr && *(uint32_t*)entry == id)
                result = entry;
            ++i;
            offset += 8;
        } while (i < count);
    }
    return result;
}

// @f4 0x1405dd5f0  shared/tesforms/character/TESQuest.cpp:7732
namespace ns_TESQuest_GetInstanceData_2 {

class TESFileArray;
struct TESQuest
{
    void* vtable;
    TESFileArray* SourceFiles;
    void* unknown10;
    void* unknown18;
    void* unknown20;
    void* unknown28;
    void* strFullName;
    BGSQuestInstanceText** InstanceDataA_pBuffer;
    uint32_t InstanceDataA_iAllocSize;
    uint32_t unknown44;
    uint32_t InstanceDataA_iSize;
    BGSQuestInstanceText* GetInstanceData(uint32_t id);
};

// Returns the first entry in the table whose id equals the given one, or null.
BGSQuestInstanceText* TESQuest::GetInstanceData(uint32_t auiInstanceID)
{
    BGSQuestInstanceText* found = 0;
    for (uint32_t index = 0; index < InstanceDataA_iSize; ++index)
    {
        if (found)
        {
            break;
        }
        BGSQuestInstanceText* entry = InstanceDataA_pBuffer[index];
        if (entry && entry->uiID == auiInstanceID)
        {
            found = entry;
        }
    }
    return found;
}
}   // namespace ns_TESQuest_GetInstanceData_2

// @f4 0x1405dd640  shared/tesforms/character/TESQuest.cpp:7747
namespace ns_TESQuest_HasJournalEntry {
// addr: 0x1405dd640
// src: reasoned name, quest journal entry check

struct ObjectArray;
bool ObjectArray_AnyFlagged(ObjectArray* a);

struct TESQuest;
struct Iter
{
    ObjectArray** p;
    Iter(ObjectArray** q) : p(q) {}
    Iter(TESQuest* q);
    ~Iter() {}
    bool operator!=(const Iter& o) const { return p != o.p; }
};

struct TESQuest
{
    char pad[0x100];
    ObjectArray** m_listStages_pBuffer;   // +0x100
    char pad2[8];
    uint32_t m_listStages_iSize;       // +0x110
    bool HasJournalEntry();
};

inline Iter::Iter(TESQuest* q) : p(q->m_listStages_iSize == 0 ? 0 : q->m_listStages_pBuffer + q->m_listStages_iSize) {}

bool TESQuest::HasJournalEntry()
{
    bool found = false;
    for (Iter it(m_listStages_iSize == 0 ? 0 : m_listStages_pBuffer);
         it != Iter(this) && !found;
         ++it.p)
    {
        ObjectArray* o = *it.p;
        if (o && ObjectArray_AnyFlagged(o))
            found = true;
        else
            found = false;
    }
    return found;
}
}   // namespace ns_TESQuest_HasJournalEntry

// @f4 0x1405dd6f0  shared/tesforms/character/TESQuest.cpp:7760
namespace ns_TESQuest_SetCurrentJournalText {
struct Record
{
    uint32_t id;
};

void SetRecordValueAndFlags(Record* record, uint16_t value, uint8_t flags);

struct TESQuest
{
    char pad00[0x38];
    Record** InstanceDataA_pBuffer;     // 0x38
    char pad40[8];
    uint32_t InstanceDataA_iSize;                 // 0x48
    char pad4c[4];
    uint32_t uiCurrentInstanceID;                   // 0x50

    void TESQuest_SetCurrentJournalText(uint16_t value, uint8_t flags);
};

void TESQuest::TESQuest_SetCurrentJournalText(uint16_t ausStage, uint8_t aucStageItem)
{
    uint32_t id = uiCurrentInstanceID;
    Record* found = 0;
    for (uint32_t i = 0; i < InstanceDataA_iSize && !found; ++i)
    {
        Record* record = InstanceDataA_pBuffer[i];
        if (record && record->id == id)
            found = record;
    }
    if (found)
        SetRecordValueAndFlags(found, ausStage, aucStageItem);
}
}   // namespace ns_TESQuest_SetCurrentJournalText

// @f4 0x1405dd770  shared/tesforms/character/TESQuest.cpp:7769
namespace ns_TESQuest_GetCurrentJournalText {
// addr: 0x1405dd770
// src: reasoned journal text lookup (PC_PDB_2019 0x1405dd770)
extern "C" void BGSQuestInstanceText_GetJournalText(const void* text, const void* quest, void* out);
    struct TESQuest { char pad[0x38]; void** perks; char padx[8]; int perkCount; int pad3; int field50;
    void GetCurrentJournalText(void* out) const;
};
void TESQuest::GetCurrentJournalText(void* arOutString) const {
    int key = field50;
    void* found = 0;
    for (unsigned i = 0; i < (unsigned)perkCount; ++i) {
        if (found) break;
        int* p = (int*)perks[i];
        if (p && *p == key) found = p;
    }
    if (found) BGSQuestInstanceText_GetJournalText(found, this, arOutString);
}
}   // namespace ns_TESQuest_GetCurrentJournalText

// @f4 0x1405dd7e0  shared/tesforms/character/TESQuest.cpp:7777
namespace ns_TESQuest_GetJournalTextForInstance {
extern uint64_t BGSQuestInstanceText_GetJournalText(uint64_t, uint64_t, uint64_t);

void TESQuest_GetJournalTextForInstance(int64_t self,uint64_t arOutString,unsigned int auiInstance)
{
  int *instanceDataA_pBuffer;
  int *value2;
  uint32_t index;
  int64_t index2;

  value2 = (int *)0x0;
  index = 0;
  if (((fields::TESQuest *)self)->InstanceDataA_iSize != 0) {
    index2 = 0;
    do {
      if (value2 != (int *)0x0) goto finish;
      instanceDataA_pBuffer = *(int **)(index2 + *(int64_t *)&((fields::TESQuest *)self)->InstanceDataA_pBuffer);
      if ((instanceDataA_pBuffer != (int *)0x0) && (*instanceDataA_pBuffer == auiInstance)) {
        value2 = instanceDataA_pBuffer;
      }
      index = index + 1;
      index2 = index2 + 8;
    } while (index < ((fields::TESQuest *)self)->InstanceDataA_iSize);
    if (value2 != (int *)0x0) {
finish:
      BGSQuestInstanceText_GetJournalText((uint64_t)(value2), (uint64_t)(self), (uint64_t)(arOutString));
    }
  }
  return;
}
}   // namespace ns_TESQuest_GetJournalTextForInstance

// @f4 0x1405dd850  shared/tesforms/character/TESQuest.cpp:7788
namespace ns_TESQuest_GetJournalTextForStageItem {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// A text buffer: its characters, length and capacity.
struct DD850Text {
    char* data;          // 00
    uint16_t length;     // 08
    uint16_t capacity;   // 0A

    // Empties the text, keeping a one-character buffer when one can be had, and frees the old buffer if it moved.
    __forceinline void Clear()
    {
        char* old = data;
        size_t wanted = 1;
        if (wanted > capacity) {
            const size_t got = DynamicMemoryManagementPol_char_1_Allocate(this, wanted, this);
            capacity = static_cast<uint16_t>(got <= 0xFFFF ? got : 0xFFFF);
            if (capacity < wanted) {
                wanted = capacity;
            }
        }
        if (data) {
            if (wanted) {
                data[0] = '\0';
                length = 0;
            } else {
                data = NULL;
                *reinterpret_cast<uint32_t*>(&length) = 0;
            }
            if (old != data && old) {
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(old, false);
            }
        }
    }

    static size_t DynamicMemoryManagementPol_char_1_Allocate(DD850Text* text, size_t capacity, DD850Text* source);  // grows the buffer
};


class DD850Owner;

void* TESQuest_GetStage(DD850Owner* owner, uint16_t index);               // the owner's item at an index
TESQuestStageItem* TESQuestStage_GetStageItem(void* item, uint8_t index);                 // the item's entry
const char* TESQuestStageItem_GetLogEntry(TESQuestStageItem* entry, DD850Owner* owner);      // the entry's text
void BSStringT_char_1_DynamicMemoryManagementPol_Set(DD850Text* text, const char* source, uint32_t length);  // sets the text

// src: reasoned name (reads an entry's text; the real name is not known yet).
// Empties the text, then copies in the text of the owner's item entry when it has one.
void TESQuest_GetJournalTextForStageItem(DD850Owner* owner, DD850Text* arOutString, uint16_t ausStage, uint8_t aucStageItem)
{
    arOutString->Clear();
    void* item = TESQuest_GetStage(owner, ausStage);
    if (item) {
        TESQuestStageItem* entry = TESQuestStage_GetStageItem(item, aucStageItem);
        if (entry && entry->m_bHasLogEntry) {
            BSStringT_char_1_DynamicMemoryManagementPol_Set(arOutString, TESQuestStageItem_GetLogEntry(entry, owner), 0);
        }
    }
}
}   // namespace ns_TESQuest_GetJournalTextForStageItem

// @f4 0x1405dd970  shared/tesforms/character/TESQuest.cpp:7499
namespace ns_TESQuest_GetAllMatchingInfosFunctor_operator_call {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long count;
};

struct ObjectReference
{
    uint8_t formState[0x20];
    NiRefObject handle;
    uint16_t formFlags;
    uint16_t type;
    uint8_t referenceState[0x14];
    const void* owner;
};

struct ReferencePointer
{
    ObjectReference* object;

    void Release()
    {
        if (object)
        {
            NiRefObject& handle = object->handle;
            if (!(_InterlockedDecrement(&handle.count) & 0x3ff))
                handle.DeleteThis();
        }
    }
};

struct RequestData;
struct MatchContext
{
    RequestData* request;
    uint32_t targetHandle;
    uint32_t sourceHandle;
    uint8_t mode;
    void* options;
    uint64_t operation;
    bool processed;
    uint32_t requestFlags;
    uint32_t type;
    uint32_t flags;
    void* extraContext;
    const void* owner;
    bool result;

    uint32_t TESQuest_GetAllMatchingInfosFunctor_operator_call(ObjectReference* object);
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t& handle, ObjectReference*& reference);
bool TESTopic_GetAllMatchingInfos(ObjectReference* object, RequestData* request, bool* processed,
                  ObjectReference* target, ObjectReference* source, uint8_t mode, void* options);

uint32_t MatchContext::TESQuest_GetAllMatchingInfosFunctor_operator_call(ObjectReference* object)
{
    if (object && object->type == type && owner == object->owner)
    {
        ReferencePointer source = {nullptr};
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(sourceHandle, source.object);
        ReferencePointer target = {nullptr};
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(targetHandle, target.object);

        ReferencePointer sourceCopy = source;
        ReferencePointer targetCopy = target;
        result = TESTopic_GetAllMatchingInfos(object, request, &processed, targetCopy.object, sourceCopy.object, mode, options);
        if (targetCopy.object)
        {
            targetCopy.Release();
            sourceCopy = source;
        }
        sourceCopy.Release();
    }
    return !result;
}
}   // namespace ns_TESQuest_GetAllMatchingInfosFunctor_operator_call

// @f4 0x1405dda80  shared/tesforms/character/TESQuest.cpp:7135
namespace ns_TESQuest_GetAllMatchingInfos_DIALOGUE_TYPE {

enum DIALOGUE_TYPE {
    kDialogueKeywordOverride = 7,
    kDialogueNone = 8
};

enum DIALOGUE_SUBTYPE {
    kDialogueSubtypeFirstKeyword = 0x58,
    kDialogueSubtypeSecondKeyword = 0x68,
    kDialogueSubtypeNone = 0x7D
};

extern unsigned int BSUntypedPointerHandle_21_5_hNull;
extern BGSKeyword* HelloTopicSubtypeKeyword_DO_pForm;
extern BGSKeyword* IdleSubtypeKeyword_DO_pForm;

template <unsigned int IndexBits, unsigned int AgeShift>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(BSUntypedPointerHandle_21_5_hNull) {}

private:
    unsigned int value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
    Handle handle;
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class TESQuest {
public:
    class GetAllMatchingInfosFunctor {
    public:
        GetAllMatchingInfosFunctor()
            : topic(nullptr), selectedTopic(nullptr), matchedTopic(false), type(kDialogueNone),
              subtype(kDialogueSubtypeNone), keyword(nullptr), found(false) {}

        BSTArray<TESTopicInfo*, BSTArrayHeapAllocator>* infos;
        BSPointerHandle<TESObjectREFR> speaker;
        BSPointerHandle<TESObjectREFR> listener;
        bool checkConditions;
        TESTopic* topic;
        TESTopic* selectedTopic;
        bool matchedTopic;
        DIALOGUE_TYPE type;
        DIALOGUE_SUBTYPE subtype;
        BGSDialogueBranch* branch;
        BGSKeyword* keyword;
        bool found;
    };

    bool GetAllMatchingInfos(GetAllMatchingInfosFunctor& arFunctor);
    bool GetAllMatchingInfos(DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apSpeaker,
                             TESObjectREFR* apListener, BSTArray<TESTopicInfo*, BSTArrayHeapAllocator>* apInfos,
                             bool abCheckConditions, TESTopic* apTopic, BGSDialogueBranch* apBranch, BGSKeyword* apKeyword);
};

// src: PC_PDB_2019 0x1405dda80
bool TESQuest::GetAllMatchingInfos(DIALOGUE_TYPE aeType, DIALOGUE_SUBTYPE aeSubtype, TESObjectREFR* apActor,
                                  TESObjectREFR* apTarget, BSTArray<TESTopicInfo*, BSTArrayHeapAllocator>* apTopicInfoArray,
                                  bool abIsConversation, TESTopic* apPrevTopic, BGSDialogueBranch* apBranch,
                                  BGSKeyword* apKeyword) {
    GetAllMatchingInfosFunctor dos;
    dos.infos = apTopicInfoArray;
    dos.branch = apBranch;
    dos.checkConditions = abIsConversation;
    dos.speaker = apActor->GetHandle();
    dos.listener = apTarget->GetHandle();
    dos.topic = apPrevTopic;
    const BGSKeyword* firstKeyword = HelloTopicSubtypeKeyword_DO_pForm;
    const BGSKeyword* secondKeyword = IdleSubtypeKeyword_DO_pForm;
    if (firstKeyword && apKeyword == firstKeyword) {
        dos.subtype = kDialogueSubtypeFirstKeyword;
        dos.type = kDialogueKeywordOverride;
        dos.keyword = nullptr;
    } else if (secondKeyword && apKeyword == secondKeyword) {
        dos.subtype = kDialogueSubtypeSecondKeyword;
        dos.type = kDialogueKeywordOverride;
        dos.keyword = nullptr;
    } else {
        dos.subtype = aeSubtype;
        dos.type = aeType;
        dos.keyword = apKeyword;
    }
    return GetAllMatchingInfos(dos);
}
}   // namespace ns_TESQuest_GetAllMatchingInfos_DIALOGUE_TYPE

// @f4 0x1405ddba0  shared/tesforms/character/TESQuest.cpp:7171
namespace ns_TESQuest_GetAllMatchingInfos_GetAllMatchingInfosFunctor {
// src: PC_PDB_2019 0x1405ddba0

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

enum DIALOGUE_TYPE { };
enum DIALOGUE_SUBTYPE { };

class TESTopic
{
public:
    char pad00[0x32];
    unsigned short usSubtype;   // +0x32
    char pad34[0x3];
    unsigned char ucPriority;   // +0x37
};


template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() const { return iterator(!size ? 0 : static_cast<T*>(A::data)); }
    iterator end() const { return iterator(!size ? 0 : static_cast<T*>(A::data) + size); }
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor);
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};
template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits {};

class TESQuest;

typedef BSTArray<TESTopic*, BSTArrayHeapAllocator> TopicArray;
typedef BSTScatterTableEntry<BGSDialogueBranch*, TopicArray*, BSTScatterTableDefaultKVStorage> BranchTopicEntry;

template <class Traits>
class BSTScatterTableBase
{
    friend class TESQuest;

protected:
    template <class F>
    void ForEachImpl(const F& arFunctor) const;

public:
    BranchTopicEntry* Find(BGSDialogueBranch* const& arKey, unsigned int auiHash) const
    {
        BranchTopicEntry* pResult = 0;
        if (pEntries) {
            BranchTopicEntry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == arKey) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    bool GetAt(BGSDialogueBranch* const& arKey, TopicArray*& arValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arKey, 0);
        BranchTopicEntry* pEntry = Find(arKey, uiHash);
        bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->value;
        return bFound;
    }

    char pad00[0x4];
    unsigned int uiCapacity;        // +0x04
    char pad08[0x8];
    BranchTopicEntry* pSentinel;    // +0x10
    char pad18[0x8];
    BranchTopicEntry* pEntries;     // +0x20
};

typedef BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch*, TopicArray*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
    BSTScatterTableHeapAllocator<BranchTopicEntry>, 8> >
    BranchTopicTable;

struct BranchTopicMap
{
    void* pPad00;
    BranchTopicTable kTable;   // +0x08
};

class TESQuest
{
public:
    class GetAllMatchingInfosFunctor
    {
    public:
        BSContainer::ForEachResult operator()(TESTopic* apTopic);

        char pad00[0x2c];
        DIALOGUE_TYPE eType;            // +0x2c
        DIALOGUE_SUBTYPE eSubtype;      // +0x30
        BGSDialogueBranch* pBranch;     // +0x38
        char pad40[0x8];
        bool bDone;                     // +0x48
    };

    template <class T>
    class ForEachTopicFunctor
    {
    public:
        void operator()(TopicArray* apTopics) const
        {
            if (apTopics)
                apTopics->ForEach(rFunctor);
        }
        T& rFunctor;
    };

    bool GetAllMatchingInfos(GetAllMatchingInfosFunctor& arMatcher);

    char pad000[0xf4];
    unsigned short usFlags;               // +0xf4
    char pad0f6[0x1a0 - 0xf6];
    BranchTopicMap BranchedDialogueA[2];  // +0x1a0
    TopicArray TopicsA[6];                // +0x200
};

bool TESQuest::GetAllMatchingInfos(GetAllMatchingInfosFunctor& arMatcher)
{
    if (arMatcher.pBranch && arMatcher.eType < DT_SCENEDIALOGUE) {
        TopicArray* pTopics = 0;
        if (BranchedDialogueA[arMatcher.eType].kTable.GetAt(arMatcher.pBranch, pTopics) && pTopics)
            pTopics->ForEach(arMatcher);
    }
    else if (arMatcher.eType < DT_SCENEDIALOGUE) {
        ForEachTopicFunctor<GetAllMatchingInfosFunctor> kFunctor = { arMatcher };
        BranchedDialogueA[arMatcher.eType].kTable.ForEachImpl(kFunctor);
    }
    else {
        const unsigned int uiIndex = arMatcher.eType - 2;
        if (static_cast<bool>((usFlags >> 2) & 1) && arMatcher.eSubtype == DST_MISC_HELLO) {
            TESTopic* pHello = 0;
            TESTopic* pGreeting = 0;
            for (TopicArray::iterator kIter = TopicsA[uiIndex].begin(), kEnd = TopicsA[uiIndex].end(); kIter != kEnd; ++kIter) {
                TESTopic* pTopic = *kIter;
                if (pTopic->usSubtype == 0x58) {
                    pHello = pTopic;
                    if (pGreeting)
                        break;
                }
                else if (pTopic->usSubtype == 0x68) {
                    pGreeting = pTopic;
                    if (pHello)
                        break;
                }
            }
            TESTopic* pFirst = pHello;
            TESTopic* pSecond = pGreeting;
            if (pGreeting && (!pHello || (float)pGreeting->ucPriority > (float)pHello->ucPriority)) {
                pFirst = pGreeting;
                pSecond = pHello;
            }
            if (pFirst) {
                arMatcher.eSubtype = (DIALOGUE_SUBTYPE)pFirst->usSubtype;
                if (arMatcher(pFirst) == BSContainer::kContinue && pSecond) {
                    arMatcher.eSubtype = (DIALOGUE_SUBTYPE)pSecond->usSubtype;
                    arMatcher(pSecond);
                }
                arMatcher.eSubtype = (DIALOGUE_SUBTYPE)0x58;
            }
        }
        else
            TopicsA[uiIndex].ForEach(arMatcher);
    }
    return arMatcher.bDone;
}
}   // namespace ns_TESQuest_GetAllMatchingInfos_GetAllMatchingInfosFunctor

// @f4 0x1405de450  shared/tesforms/character/TESQuest.cpp:6608
namespace ns_TESQuest_LoadAllChildDataFromFile {
class TESFile;
class TESFileArray;
class TESForm;
template <class T> class BSScrapArray;

extern unsigned int TESFileArray_IndexInArray(const TESFileArray* self, TESFile* apFile) throw();
extern TESFile* TESFile_GetThreadSafeFile(TESFile* self, unsigned int auiBufferSize) throw();
extern bool TESFile_IsOpen(TESFile* self) throw();
extern bool TESFile_OpenTES(TESFile* self, int accessmode, bool lock) throw();
extern bool TESFile_FindForm(TESFile* self, TESForm* apForm) throw();
extern bool TESFile_NextForm(TESFile* self, bool abSkipIgnored) throw();
extern bool TESFile_GetOptimizedFile(const TESFile* self) throw();
extern bool TESFile_SetOffset(TESFile* self, unsigned int newoffset) throw();
extern bool TESFile_GetTempIDCanLoadFromFile(unsigned int aiID, TESFile* apFile) throw();
extern bool TESDataHandler_ConstructObject(TESDataHandler* self, TESFile* pFile, bool abNoExistingForms, TESForm* apOldForm, bool abIgnoreMissingLastLoadedCell) throw();
extern TESForm* TESForm_GetFormByNumericID(unsigned int aiSearchID) throw();
extern unsigned int AddUnique_TESForm_BSScrapArrayAllocator(BSScrapArray<TESForm*>& arArray, TESForm* const& arValue) throw();

// Record type signatures read at startup.
extern unsigned formEnumString_2_iFormString;
extern unsigned formEnumString_78_iFormString;
extern unsigned formEnumString_79_iFormString;
extern unsigned formEnumString_89_iFormString;
extern unsigned formEnumString_119_iFormString;
extern unsigned formEnumString_126_iFormString;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

class TESFileArray {
public:
    unsigned IndexInArray(TESFile* apFile) const throw() { return TESFileArray_IndexInArray(this, apFile); }
    TESFile** data;
    unsigned size;
};

class TESFile {
public:
    TESFile* GetThreadSafeFile(unsigned auiBufferSize) throw() { return TESFile_GetThreadSafeFile(this, auiBufferSize); }
    bool IsOpen() throw() { return TESFile_IsOpen(this); }
    bool OpenTES(int accessmode, bool lock) throw() { return TESFile_OpenTES(this, accessmode, lock); }
    bool FindForm(TESForm* apForm) throw() { return TESFile_FindForm(this, apForm); }
    bool NextForm(bool abSkipIgnored) throw() { return TESFile_NextForm(this, abSkipIgnored); }
    bool GetOptimizedFile() const throw() { return TESFile_GetOptimizedFile(this); }
    bool SetOffset(unsigned newoffset) throw() { return TESFile_SetOffset(this, newoffset); }

    char pad000[0x29c];
    unsigned uiFormType;
    char pad2a0[8];
    unsigned uiFormID;
};

class TESForm {
public:
    virtual ~TESForm();
    TESFileArray* pSourceFiles;
    char pad10[0x0a];
    unsigned char formType;
};

class TESQuest : public TESForm {
public:
    void LoadAllChildDataFromFile(TESFile* apFile, BSScrapArray<TESForm*>& arLoadedFormsA);
};

// src: PC_PDB_2019 0x1405de450
void TESQuest::LoadAllChildDataFromFile(TESFile* apFile, BSScrapArray<TESForm*>& arLoadedFormsA)
{
    TESFileArray* files = pSourceFiles;
    if (!files)
        return;
    unsigned count = files->size;
    if (files->IndexInArray(apFile) == count)
        return;
    TESFile* file = apFile->GetThreadSafeFile(0x4000);
    if (!file)
        return;
    if (!file->IsOpen() && !file->OpenTES(0, false))
        return;
    if (!file->FindForm(this) || !file->NextForm(true))
        return;
    if (file->GetOptimizedFile() && file->uiFormType == formEnumString_89_iFormString)
        file->SetOffset(file->uiFormID);
    if (file->uiFormType != formEnumString_2_iFormString || file->uiFormID != 10 || !file->NextForm(true))
        return;
    for (;;) {
        unsigned type = file->uiFormType;
        if (type == formEnumString_79_iFormString || type == formEnumString_78_iFormString || type == formEnumString_119_iFormString || type == formEnumString_126_iFormString) {
            if (TESFile_GetTempIDCanLoadFromFile(file->uiFormID, file) || file->uiFormType == formEnumString_78_iFormString) {
                if (TESDataHandler_ConstructObject(BSTSingletonSDMBase_pinstanceS_TESDataHandler, file, false, 0, false)) {
                    TESForm* plastloaded = TESForm_GetFormByNumericID(file->uiFormID);
                    if (plastloaded && plastloaded->formType != 0x4f)
                        AddUnique_TESForm_BSScrapArrayAllocator(arLoadedFormsA, plastloaded);
                }
            }
            file->NextForm(true);
        } else if ((type == formEnumString_2_iFormString && file->uiFormID == 7) || (type != formEnumString_2_iFormString && type == formEnumString_89_iFormString)) {
            file->NextForm(true);
        } else {
            return;
        }
    }
}
}   // namespace ns_TESQuest_LoadAllChildDataFromFile

// @f4 0x1405df8a0  shared/tesforms/character/TESQuest.cpp:7240
namespace ns_TESQuest_AddTopic {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

class TESTopic;
class TESQuest;

extern __declspec(thread) uint32_t etMemContextS;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(etMemContextS) { etMemContextS = type; }
    void Restore() { etMemContextS = m_saved; }
    uint32_t m_saved;
};

void* AllocateDefaultAlignedBytes(size_t auiSize);
// BSTArrayHeapAllocator constructor.  src: symbol map
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apThis);
// BSTArrayBase constructor.  src: symbol map
void BSTArrayBase_ctor(BSTArrayBase* apThis);


// src: symbol map (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(this->data)[index]; }

    // Constructs an empty array in raw memory.  src: reasoned name
    static __forceinline BSTArray* Construct(void* apMemory)
    {
        BSTArray* parray = static_cast<BSTArray*>(apMemory);
        BSTArrayHeapAllocator_ctor(parray);
        BSTArrayBase_ctor(parray);
        return parray;
    }
};

// src: symbol map (body reconstructed from its out-of-line copy)
template <class T, class Allocator>
uint32_t AddUnique(BSTArray<T, Allocator>& arArray, const T& arItem)
{
    uint32_t uiindex = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && uiindex == (uint32_t)-1; ++i) {
        if (arArray[i] == arItem)
            uiindex = i;
    }
    if (uiindex != (uint32_t)-1)
        return uiindex;
    BSTArrayAllocatorFunctor<Allocator> functor(&arArray);
    const uint32_t uinew = arArray.AddUninitialized(functor, arArray.capacity, sizeof(T));
    if (uinew != (uint32_t)-1) {
        T* pitem = &arArray[uinew];
        if (pitem)
            *pitem = arItem;
    }
    return uinew;
}

typedef BSTScatterTableTraits<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch*,
                                                                                BSTArray<TESTopic*, BSTArrayHeapAllocator>*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BranchTopicsTraits;

// src: PC_PDB_2019 (BSTHashMap<BGSDialogueBranch*, BSTArray<TESTopic*>*, BSTDefaultScatterTable>; layout from the code)
struct BranchTopicsHashMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BranchTopicsTraits> m_table;    // 08
};

// src: PC_PDB_2019
enum DIALOGUE_TYPE
{
};

// src: PC_PDB_2019
struct DIALOGUE_DATA
{
    uint8_t cFlags;             // 00
    uint8_t cType;              // 01
    uint16_t sSubtype;          // 02
};

// One entry of the dialogue subtype table.  src: reasoned name
struct DialogueSubtypeInfo
{
    uint8_t pad00[0x08];
    DIALOGUE_TYPE eType;        // 08
    uint8_t pad0c[0x28 - 0x0c];
};

extern DialogueSubtypeInfo pTopicSubtypeData[];     // the dialogue subtype table

// src: PC_PDB_2019
class TESTopic
{
public:
    DIALOGUE_TYPE GetDialogueType() const { return pTopicSubtypeData[m_Data.sSubtype].eType; }
    uint8_t pad00[0x30];
    DIALOGUE_DATA m_Data;                       // 30
    uint32_t m_uiPriorityAndJournalIndex;       // 34
    BGSDialogueBranch* pOwnerBranch;            // 38
    TESQuest* pOwnerQuest;                      // 40
};

// src: PC_PDB_2019
struct QUEST_DATA
{
    float fQuestDelayTime;      // 00
    uint16_t sFlags;            // 04
    uint8_t cPriority;          // 06
    uint8_t cQuestType;         // 07
};

// src: PC_PDB_2019
class TESQuest
{
public:
    void AddTopic(TESTopic* apTopic);
    BSTArray<TESTopic*, BSTArrayHeapAllocator>* GetTopicArray(DIALOGUE_TYPE aeType, BGSDialogueBranch* apBranch);

    uint8_t pad00[0xf0];
    QUEST_DATA data;                                    // 0f0
    uint32_t uiEventID;                                 // 0f8
    uint8_t padfc[0x1a0 - 0xfc];
    BranchTopicsHashMap BranchedDialogueA[2];           // 1a0
};

// src: PC_PDB_2019 0x1405df8a0
void TESQuest::AddTopic(TESTopic* apTopic)
{
    FormTypeScope scope(0x6c);
    if (apTopic) {
        const DIALOGUE_TYPE etype = apTopic->GetDialogueType();
        BSTArray<TESTopic*, BSTArrayHeapAllocator>* ptopics = GetTopicArray(etype, apTopic->pOwnerBranch);
        if (etype < 2 && !ptopics && apTopic->pOwnerBranch) {
            void* pmemory = AllocateDefaultAlignedBytes(sizeof(BSTArray<TESTopic*, BSTArrayHeapAllocator>));
            ptopics = pmemory ? BSTArray<TESTopic*, BSTArrayHeapAllocator>::Construct(pmemory) : 0;
            BranchedDialogueA[etype].m_table.SetAt(apTopic->pOwnerBranch, ptopics);
        }
        if (ptopics) {
            AddUnique(*ptopics, apTopic);
            apTopic->pOwnerQuest = this;
            data.sFlags |= 0x8000;
        } else if (apTopic->GetDialogueType() != 2) {
            apTopic->pOwnerQuest = 0;
        }
    }
    scope.Restore();
}
}   // namespace ns_TESQuest_AddTopic

// @f4 0x1405dfa80  shared/tesforms/character/TESQuest.cpp:7323
namespace ns_TESQuest_RemoveTopic {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

class TESTopic;
class TESQuest;

// src: symbol map (BSTArray<T, Allocator>)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(this->data)[index]; }

    void Remove(uint32_t auiIndex, uint32_t auiCount);
    // The scalar deleting destructor.  src: symbol map (BSTArray<TESTopic*>::`scalar deleting destructor')
    void* BSTArray_TESTopic_BSTArrayHeapAllocator_scalar_deleting_dtor(uint32_t auiFlags);

    // Index of the first element equal to the item, or -1.  src: reasoned name
    int32_t GetItemIndex(const T& arItem) const
    {
        uint32_t uiindex = (uint32_t)-1;
        for (uint32_t i = 0; i < this->size && uiindex == (uint32_t)-1; ++i) {
            if ((*this)[i] == arItem)
                uiindex = i;
        }
        return uiindex;
    }
};

typedef BSTScatterTableTraits<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch*,
                                                                                BSTArray<TESTopic*, BSTArrayHeapAllocator>*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BranchTopicsTraits;

// src: PC_PDB_2019 (BSTHashMap<BGSDialogueBranch*, BSTArray<TESTopic*>*, BSTDefaultScatterTable>; layout from the code)
struct BranchTopicsHashMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BranchTopicsTraits> m_table;    // 08
};

// src: PC_PDB_2019
enum DIALOGUE_TYPE
{
};

// src: PC_PDB_2019
struct DIALOGUE_DATA
{
    uint8_t cFlags;             // 00
    uint8_t cType;              // 01
    uint16_t sSubtype;          // 02
};

// src: PC_PDB_2019
class TESTopic
{
public:
    uint8_t pad00[0x30];
    DIALOGUE_DATA m_Data;                       // 30
    uint32_t m_uiPriorityAndJournalIndex;       // 34
    BGSDialogueBranch* pOwnerBranch;            // 38
    TESQuest* pOwnerQuest;                      // 40
};

// One entry of the dialogue subtype table.  src: reasoned name
struct DialogueSubtypeInfo
{
    DIALOGUE_TYPE eType;        // 00
    uint8_t pad04[0x28 - 0x04];
};

extern DialogueSubtypeInfo pTopicSubtypeData_0_eType[];     // the dialogue subtype table


// src: PC_PDB_2019
class TESQuest
{
public:
    void RemoveTopic(TESTopic* apTopic);
    BSTArray<TESTopic*, BSTArrayHeapAllocator>* GetTopicArray(DIALOGUE_TYPE aeType, BGSDialogueBranch* apBranch);

    uint8_t pad00[0xf0];
    QUEST_DATA data;                                    // 0f0
    uint32_t uiEventID;                                 // 0f8
    uint8_t padfc[0x1a0 - 0xfc];
    BranchTopicsHashMap BranchedDialogueA[2];           // 1a0
};

// src: PC_PDB_2019 0x1405dfa80
void TESQuest::RemoveTopic(TESTopic* apTopic)
{
    if (apTopic) {
        const DIALOGUE_TYPE etype = pTopicSubtypeData_0_eType[apTopic->m_Data.sSubtype].eType;
        BSTArray<TESTopic*, BSTArrayHeapAllocator>* ptopics = GetTopicArray(etype, apTopic->pOwnerBranch);
        if (ptopics) {
            const int32_t iindex = ptopics->GetItemIndex(apTopic);
            if (iindex > -1)
                ptopics->Remove(iindex, 1);
            if (ptopics->size == 0 && etype < 2) {
                BranchedDialogueA[etype].m_table.SetAt(apTopic->pOwnerBranch, 0);
                ptopics->BSTArray_TESTopic_BSTArrayHeapAllocator_scalar_deleting_dtor(1);
            }
        }
    }
}
}   // namespace ns_TESQuest_RemoveTopic

// @f4 0x1405dfbe0  shared/tesforms/character/TESQuest.cpp:7355
namespace ns_TESQuest_AddBranch {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};


// src: symbol map

typedef BSTScatterTableTraits<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch*,
                                                                                BSTArray<TESTopic*, BSTArrayHeapAllocator>*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BranchTopicsTraits;

// src: PC_PDB_2019 (BSTHashMap<BGSDialogueBranch*, BSTArray<TESTopic*>*, BSTDefaultScatterTable>; layout from the code)
struct BranchTopicsHashMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BranchTopicsTraits> m_table;    // 08
};

// src: PC_PDB_2019
enum DIALOGUE_TYPE
{
};

// src: PC_PDB_2019
struct QUEST_DATA
{
    float fQuestDelayTime;      // 00
    uint16_t sFlags;            // 04
    uint8_t cPriority;          // 06
    uint8_t cQuestType;         // 07
};

// src: PC_PDB_2019
class TESQuest
{
public:
    void AddBranch(DIALOGUE_TYPE aeType, BGSDialogueBranch* apBranch);

    uint8_t pad00[0xf0];
    QUEST_DATA data;                                    // 0f0
    uint32_t uiEventID;                                 // 0f8
    uint8_t padfc[0x1a0 - 0xfc];
    BranchTopicsHashMap BranchedDialogueA[2];           // 1a0
};

// src: PC_PDB_2019 0x1405dfbe0
void TESQuest::AddBranch(DIALOGUE_TYPE aeType, BGSDialogueBranch* apBranch)
{
    if (apBranch) {
        BranchTopicsHashMap& map = BranchedDialogueA[aeType];
        if (!map.m_table.Find(apBranch))
            map.m_table.SetAt(apBranch, 0);
        data.sFlags |= 0x8000;
    }
}
}   // namespace ns_TESQuest_AddBranch

// @f4 0x1405dfd10  shared/tesforms/character/TESQuest.cpp:7371
namespace ns_TESQuest_RemoveBranch {
class BGSDialogueBranch;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTArrayHeapAllocator_Deallocate(void* allocator) throw();   // frees an array's heap buffer
void BSTArrayBase_dtor(uint32_t* size) throw();    // the array base's destructor
void BSTArrayHeapAllocator_dtor(void* allocator) throw();   // the heap allocator's destructor
void BSCRC32_GenerateCRC_uint64(uint32_t* result, const void* key, uint32_t seed);  // hashes a key

// A list filed in a map.
struct DFD10List {
    void* data;           // 00
    uint32_t capacity;    // 08
    char unk0C[0x04];     // 0C
    uint32_t size;        // 10
    char unk14[0x04];     // 14

    ~DFD10List()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(&size);
        BSTArrayHeapAllocator_dtor(this);
    }
};

// One entry of a map (24 bytes): its key, list and chain link.
struct DFD10Entry {
    const void* key;        // 00
    DFD10List* list;        // 08
    DFD10Entry* next;       // 10
};

// A map of keys to lists (0x30 bytes).
struct DFD10Map {
    uint32_t unk00;          // 00
    uint32_t capacity;       // 04
    uint32_t freeCount;      // 08
    char unk0C[0x04];        // 0C
    DFD10Entry* sentinel;    // 10
    char unk18[0x08];        // 18
    DFD10Entry* entries;     // 20
    char unk28[0x08];        // 28
};

// The owner of the maps: one per kind at +0x1A8.
struct TESQuest {
    char unk000[0x1A8];      // 000
    DFD10Map maps[1];        // 1A8
    void RemoveBranch(int32_t kind, BGSDialogueBranch* key);
};

// src: reasoned name (removes a key from one of the owner's maps; the real name is not known yet).
// Removes the key from the map of the given kind (keeping the chain intact) and destroys and frees its list.
void TESQuest::RemoveBranch(int32_t aeType, BGSDialogueBranch* key)
{
    if (!key) {
        return;
    }
    DFD10Map* map = &maps[aeType];
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    DFD10Entry* entries = map->entries;
    if (!entries) {
        return;
    }
    DFD10Entry* entry = &entries[hash & (map->capacity - 1)];
    if (!entry->next) {
        return;
    }
    DFD10Entry* previous = NULL;
    do {
        if (entry->key == key) {
            goto found;
        }
        previous = entry;
        entry = entry->next;
    } while (entry != map->sentinel);
    return;
found:
    DFD10List* list = entry->list;
    DFD10Entry* next = entry->next;
    if (next == map->sentinel) {
        if (previous) {
            previous->next = map->sentinel;
        }
        entry->next = NULL;
    } else {
        entry->next = NULL;
        memcpy_s(entry, sizeof(DFD10Entry), next, sizeof(DFD10Entry));
        next->next = NULL;
    }
    ++map->freeCount;
    if (list) {
        list->~DFD10List();
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(list, false);
    }
}
}   // namespace ns_TESQuest_RemoveBranch

// @f4 0x1405dfe60  shared/tesforms/character/TESQuest.cpp:7385
namespace ns_TESQuest_GetTopicArray {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};


typedef BSTScatterTableTraits<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch*,
                                                                                BSTArray<TESTopic*, BSTArrayHeapAllocator>*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BranchTopicsTraits;

// src: PC_PDB_2019 (BSTHashMap<BGSDialogueBranch*, BSTArray<TESTopic*>*, BSTDefaultScatterTable>; layout from the code)
struct BranchTopicsHashMap
{
    typedef BSTScatterTable<BranchTopicsTraits>::Entry Entry;

    uint8_t pad00[0x08];
    BSTScatterTable<BranchTopicsTraits> m_table;    // 08
};

// src: PC_PDB_2019
enum DIALOGUE_TYPE
{
};


// src: PC_PDB_2019
class TESQuest
{
public:
    BSTArray<TESTopic*, BSTArrayHeapAllocator>* GetTopicArray(DIALOGUE_TYPE aeType, BGSDialogueBranch* apBranch);

    uint8_t pad00[0xf0];
    QUEST_DATA data;                                    // 0f0
    uint32_t uiEventID;                                 // 0f8
    uint8_t padfc[0x1a0 - 0xfc];
    BranchTopicsHashMap BranchedDialogueA[2];           // 1a0
    BSTArray<TESTopic*, BSTArrayHeapAllocator> TopicsA[6];     // 200
};

// src: PC_PDB_2019 0x1405dfe60
BSTArray<TESTopic*, BSTArrayHeapAllocator>* TESQuest::GetTopicArray(DIALOGUE_TYPE aeType, BGSDialogueBranch* apBranch)
{
    BSTArray<TESTopic*, BSTArrayHeapAllocator>* ptopics = 0;
    if (aeType < DT_SCENEDIALOGUE) {
        const BranchTopicsHashMap::Entry* pentry = BranchedDialogueA[aeType].m_table.Find(apBranch);
        if (pentry)
            ptopics = pentry->value;
    } else {
        ptopics = &TopicsA[aeType - 2];
    }
    return ptopics;
}
}   // namespace ns_TESQuest_GetTopicArray

// @f4 0x1405dff20  shared/tesforms/character/TESQuest.cpp:7404
struct FormLookupCapture {
  void *result;
  void *context;
  uint32_t index;
};
extern void TESQuest_ForEachTopicArray_ContainsDialogueOfSubtypeFunctor(void *owner, FormLookupCapture *const *capture);
// src: reasoned — returns a lookup result collected through an indexed context.
void *FindFormWithIndexedContext(void *owner, uint32_t index, void *context) {
  FormLookupCapture capture = {0, context, index};
  FormLookupCapture *argument = &capture;
  TESQuest_ForEachTopicArray_ContainsDialogueOfSubtypeFunctor(owner, &argument);
  return capture.result;
}

// @f4 0x1405dff60  shared/tesforms/character/TESQuest.cpp:7462
namespace ns_TESQuest_GetContainsKeywordDialogue {
class BGSDialogueBranch;
class BGSKeyword;
struct FoundItem;
struct ItemContainer;

// What the search visitor fills in.
struct FindContext {
    FoundItem* result;
    void* key;
    void* filter;
};

// The visitor handed to the container walk.
struct FindVisitor {
    FindContext* context;
};

void TESQuest_ForEachTopicArray_ContainsKeywordDialogueFunctor(ItemContainer* container, FindVisitor& visitor);

// Walks container for the item matching key and filter; null when none does.
FoundItem* TESQuest_GetContainsKeywordDialogue(ItemContainer* container, BGSKeyword* key, BGSDialogueBranch* apBranch) {
    FindContext ckdf;
    ckdf.result = 0;
    ckdf.key = key;
    ckdf.filter = apBranch;
    FindVisitor visitor = { &ckdf };
    TESQuest_ForEachTopicArray_ContainsKeywordDialogueFunctor(container, visitor);
    return ckdf.result;
}
}   // namespace ns_TESQuest_GetContainsKeywordDialogue

// @f4 0x1405dffa0  shared/tesforms/character/TESQuest.cpp:7825
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAtE0Offset30(const float* const* pointers) {
    const float* values = pointers[28];
    if (values) {
        return values[12];
    }
    return 0.0f;
}

// @f4 0x1405dffc0  shared/tesforms/character/TESQuest.cpp:1550
namespace ns_TESQuest_ClearAliasFromRef {
template <unsigned, unsigned> class BSUntypedPointerHandle {};
template <class T, class H> class BSPointerHandle {
public:
  unsigned value;
  BSPointerHandle(const BSPointerHandle &other) : value(other.value) {}
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class BGSScene;
class TESObjectREFR : public TESForm {
public:
  RefHandle GetHandle();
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
  virtual void SetCurrentScene(BGSScene *scene) throw();
};

class BGSRefAlias : public BGSBaseAlias {
public:
  void RemoveFromRef(RefHandle) const;
};
class TESQuest;
class BGSScene {
public:
  char sceneData[0xa8];
  TESQuest *pParentQuest;
  unsigned GetReferencesSceneID(const TESObjectREFR *) const;
};
class BGSDynamicPersistenceManager;
template <class T> struct QuestArray : BSTArrayHeapAllocator, BSTArrayBase {
  unsigned Find(const T &value) const {
    unsigned found = ~0u;
    for (unsigned i = 0; i < size && found == ~0u; ++i)
      if (items()[i].value == value.value)
        found = i;
    return found;
  }
  T *items() const { return static_cast<T *>(data); }
};
struct IsRefInOtherAliasFunctor {
  bool &bfound;
  RefHandle href;
  const BGSRefAlias &alias;
};
class TESQuest : public TESForm {
public:
  char questData[0x2d8 - sizeof(TESForm)];
  QuestArray<RefHandle> PromotedRefsArray;

public:
  template <class F> void ForEachAliasedRef(const F &) const;

protected:
  void ClearAliasFromRef(const BGSRefAlias &, TESObjectREFR &);
};
extern BGSDynamicPersistenceManager *BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;
struct AliasCountMap {
  struct Entry {
    unsigned key, value;
    Entry *next;
  };
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *Lookup(unsigned hash, unsigned id) const {
    Entry *match = 0;
    if (entries) {
      AliasCountMap::Entry *entry = &entries[(capacity - 1) & hash];
      if (entry && entry->next) {

        do {
          if (entry->key == id) {
            match = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    return match;
  }
};
extern AliasCountMap TESQuest_ReservedFormMap_at_8;
extern void BSCRC32_GenerateCRC_2(unsigned &, unsigned, unsigned);
extern bool BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(AliasCountMap *, AliasCountMap::Entry *, unsigned,
                          const unsigned &, const unsigned &, void *);
extern void BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(AliasCountMap *);
extern void BSTArray_Remove_BGSProcedureStayAway(QuestArray<RefHandle> *, unsigned, unsigned);
class BGSDynamicPersistenceManager {
public:
  bool DemoteReference(TESObjectREFR *, TESForm *, bool);
};
// src: PC_PDB_2019 0x1405dffc0
void TESQuest::ClearAliasFromRef(const BGSRefAlias &arAlias,
                                 TESObjectREFR &arRef) {
  BGSScene *scene = arRef.GetCurrentScene();
  if (scene && scene->pParentQuest == this) {
    unsigned aliasID = arAlias.uiAliasID;
    if (scene->GetReferencesSceneID(&arRef) == aliasID)
      arRef.SetCurrentScene(0);
  }
  RefHandle href = arRef.GetHandle();
  arAlias.RemoveFromRef(href);
  if (arAlias.uiFlags & 1) {
    AliasCountMap &map = TESQuest_ReservedFormMap_at_8;
    AliasCountMap::Entry *entry;
    {
      unsigned key = arRef.iFormID, hash;
      BSCRC32_GenerateCRC_2(hash, key, 0);
      entry = map.Lookup(hash, key);
    }
    bool found = entry != 0;
    unsigned uicount;
    if (found)
      uicount = entry->value;
    if (found && uicount) {
      if (--uicount) {
        unsigned insertKey = arRef.iFormID, insertHash;
        BSCRC32_GenerateCRC_2(insertHash, insertKey, 0);
        unsigned hashValue = insertHash;
        struct NoOpPreviousValueFunctor {
        } previous;
        while (!BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(&map, map.entries, hashValue, insertKey, uicount,
                              &previous))
          BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton(&map);
      } else {
        unsigned removeKey = arRef.iFormID, removeHash;
        BSCRC32_GenerateCRC_2(removeHash, removeKey, 0);
        if (map.entries) {
          AliasCountMap::Entry *current =
              &map.entries[(map.capacity - 1) & removeHash];
          if (current->next) {
            AliasCountMap::Entry *previous = 0;
            do {
              if (current->key == removeKey) {
                AliasCountMap::Entry *next = current->next;
                if (next == map.sentinel) {
                  if (previous)
                    previous->next = map.sentinel;
                  current->next = 0;
                } else {
                  current->next = 0;
                  memcpy_s(current, sizeof(*current), next, sizeof(*next));
                  next->next = 0;
                }
                ++map.freeCount;
                break;
              }
              previous = current;
              current = current->next;
            } while (current != map.sentinel);
          }
        }
      }
    }
  }
  bool bfound = false;
  IsRefInOtherAliasFunctor check = {bfound, href, arAlias};
  ForEachAliasedRef(check);
  if (!bfound) {
    unsigned index = PromotedRefsArray.Find(href);
    if (index != ~0u)
      BSTArray_Remove_BGSProcedureStayAway(&PromotedRefsArray, index, 1);
    BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager->DemoteReference(&arRef, this, false);
  }
}
}   // namespace ns_TESQuest_ClearAliasFromRef

// @f4 0x1405e0280  shared/tesforms/character/TESQuest.cpp:1603
namespace ns_TESQuest_AddAliasToRef {
template <uint32_t uiBits, uint32_t uiAgeBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    bool operator==(const BSUntypedPointerHandle& arOther) const
    {
        return uiHandle == arOther.uiHandle;
    }

    uint32_t uiHandle;
};


template <class T, class AllocatorT = BSTArrayHeapAllocator>
class BSTArray : public AllocatorT, public BSTArrayBase
{
public:
    struct Iterator
    {
        T* pCur;
        Iterator(T* apCur) : pCur(apCur) {}
        bool operator!=(const Iterator& arOther) const { return pCur != arOther.pCur; }
        Iterator& operator++() { ++pCur; return *this; }
        T& operator*() const { return *pCur; }
    };

    Iterator begin()
    {
        return Iterator(this->size == 0 ? 0 : static_cast<T*>(this->data));
    }

    Iterator end()
    {
        return Iterator(this->size == 0 ? 0 : static_cast<T*>(this->data) + this->size);
    }

    T& operator[](uint32_t auiIndex)
    {
        return static_cast<T*>(this->data)[auiIndex];
    }

    uint32_t Find(const T& arVal) const
    {
        uint32_t uiResult = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < this->size && uiResult == 0xFFFFFFFFu; ++i)
        {
            if (static_cast<const T*>(this->data)[i] == arVal)
            {
                uiResult = i;
            }
        }
        return uiResult;
    }

    uint32_t AddUninitialized()
    {
        BSTArrayAllocatorFunctor<AllocatorT> functor(this);
        return BSTArrayBase::AddUninitialized(functor, this->capacity, sizeof(T));
    }

    template <class FunctorT>
    void ForEach(FunctorT& arFunctor)
    {
        Iterator it = begin();
        Iterator endIt = end();
        for (; it != endIt; ++it)
        {
            arFunctor(*it);
        }
    }

    uint32_t Add(const T& arVal)
    {
        uint32_t uiIndex = AddUninitialized();
        if (uiIndex != 0xFFFFFFFFu)
        {
            T* pElem = static_cast<T*>(this->data) + uiIndex;
            if (pElem)
            {
                new (pElem) T(arVal);
            }
        }
        return uiIndex;
    }
};

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        if (entry) {
            value = entry->second;
            return true;
        }
        return false;
    }

    Entry* GetNewEntry(Entry* table);

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x1400345a0
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry(table);
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(typename Kernel::Key key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAtVal(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    __forceinline void SetAtVal(const K& key, const V& value) { table.SetAtVal(key, value); }
    __forceinline bool GetAt(K key, V& value) const { return table.GetAtImpl(key, value); }

    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

extern BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> TESQuest_ReservedFormMap_at_8;

class TESObjectREFR : public TESForm
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetHandle();

    uint32_t GetFormID() const
    {
        return iFormID;
    }
};

class BGSDynamicPersistenceManager
{
public:
    bool PromoteReference(TESObjectREFR* apRef, TESForm* apOwner);
};

extern BGSDynamicPersistenceManager* BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;

class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();

    bool IsReserved() const
    {
        return (uiFlags & 1) != 0;
    }

    bool UsesStoredText() const
    {
        return ((uiFlags >> 8) & 1) != 0;
    }

    uint8_t aAliasHeader[0x10];
    uint32_t uiAliasID;
    uint32_t uiFlags;
};

class BGSRefAlias : public BGSBaseAlias
{
public:
    void ApplyToRef(
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef,
        bool abApply) const;
};

class TESQuest;

class BGSQuestInstanceText
{
public:
    void UpdateValueForAlias(const BGSBaseAlias* apAlias, const TESQuest* apQuest);

    uint32_t uiInstanceID;
};

class BGSScene
{
public:
    void RestartActiveActionForAlias(uint32_t auiAliasID);

    bool IsPlaying() const
    {
        return (uiSceneFlags & 1) != 0;
    }

    uint8_t aSceneHeader[0x28];
    uint32_t uiSceneFlags;
};

struct RestartSceneFunctor
{
    uint32_t uiAliasID;
    RestartSceneFunctor(uint32_t auiAliasID) : uiAliasID(auiAliasID) {}
    void operator()(BGSScene* apScene) const
    {
        if (apScene && apScene->IsPlaying())
        {
            apScene->RestartActiveActionForAlias(uiAliasID);
        }
    }
};

class TESQuest : public TESForm
{
public:
    void ClearCachedTextDataOnAliases();

protected:
    void AddAliasToRef(const BGSRefAlias& arAlias, TESObjectREFR& arRef);

public:
    uint8_t aQuestHeader[0x18];
    BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator> InstanceDataA;
    uint32_t uiCurrentInstanceID;
    uint8_t aQuestMidData[0x23c];
    BSTArray<BGSScene*, BSTArrayHeapAllocator> ScenesA;
    uint8_t aQuestTailData[0x30];
    BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> PromotedRefsArray;
};

// src: PC_PDB_2019 0x1405e0280
void TESQuest::AddAliasToRef(const BGSRefAlias& arAlias, TESObjectREFR& arRef)
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > href = arRef.GetHandle();
    if (PromotedRefsArray.Find(href) == 0xFFFFFFFFu)
    {
        PromotedRefsArray.Add(href);
        BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager->PromoteReference(&arRef, this);
    }

    arAlias.ApplyToRef(href, true);

    if (arAlias.IsReserved())
    {
        uint32_t uicount = 0;
        TESQuest_ReservedFormMap_at_8.GetAt(arRef.GetFormID(), uicount);
        ++uicount;
        TESQuest_ReservedFormMap_at_8.SetAtVal(arRef.GetFormID(), uicount);
    }

    if (arAlias.UsesStoredText())
    {
        BGSQuestInstanceText* pInstance = 0;
        for (uint32_t i = 0; i < InstanceDataA.size && !pInstance; ++i)
        {
            BGSQuestInstanceText* pCur = InstanceDataA[i];
            if (pCur && pCur->uiInstanceID == uiCurrentInstanceID)
            {
                pInstance = pCur;
            }
        }
        if (pInstance)
        {
            pInstance->UpdateValueForAlias(&arAlias, this);
            ClearCachedTextDataOnAliases();
        }
    }

    RestartSceneFunctor kFunctor(arAlias.uiAliasID);
    ScenesA.ForEach(kFunctor);
}
}   // namespace ns_TESQuest_AddAliasToRef

// @f4 0x1405e0540  shared/tesforms/character/TESQuest.cpp:338
namespace ns_TESQuest_ClearStageList {
extern "C" void ClearArray_TESQuestStage_BSTArrayHeapAllocator(void* self, bool flag);
extern "C" void BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(void* self, uint32_t count);
extern "C" void* BSTSmallIndexScatterTableUtil_uiInvalidTableA;

struct TESQuest {
    uint8_t unk00[0x100];
    uint8_t unk100[0x38];
    void* StageTable_pTableA;
    uint32_t StageTable_uiSize;
    uint32_t StageTable_uiMask;
    uint32_t StageTable_uiAvail;
    uint32_t StageTable_uiLastFree;
};

extern "C" void TESQuest_ClearStageList(TESQuest* self)
{
    ClearArray_TESQuestStage_BSTArrayHeapAllocator(&self->unk100[0], true);
    if (self->StageTable_pTableA != &BSTSmallIndexScatterTableUtil_uiInvalidTableA) {
        BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(self->StageTable_pTableA, self->StageTable_uiSize);
        uint32_t n = self->StageTable_uiSize;
        self->StageTable_uiAvail = n;
        self->StageTable_uiLastFree = n - 1;
    }
}
}   // namespace ns_TESQuest_ClearStageList

// @f4 0x1405e05a0  shared/tesforms/character/TESQuest.cpp:347
namespace ns_TESQuest_ClearObjectiveList {
struct HashSlotStorage {
  void *slots;
  uint32_t capacity;
  uint32_t size;
  uint32_t freeCount;
  uint32_t freeIndex;
};
extern uint8_t BSTSmallIndexScatterTableUtil_uiInvalidTableA;
extern void ClearArray_BGSQuestObjective_BSTArrayHeapAllocator(void *collection, bool release);
extern void BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(void *slots, uint32_t capacity);
// src: reasoned — resets the object's collection and its allocated hash slots.
void ResetObjectHashSlots(void *object) {
  uint8_t *data = static_cast<uint8_t *>(object);
  ClearArray_BGSQuestObjective_BSTArrayHeapAllocator(data + 0x118, true);
  HashSlotStorage *storage = reinterpret_cast<HashSlotStorage *>(data + 0x158);
  if (storage->slots != &BSTSmallIndexScatterTableUtil_uiInvalidTableA) {
    BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(storage->slots, storage->capacity);
    storage->freeCount = storage->capacity;
    storage->freeIndex = storage->capacity - 1;
  }
}
}   // namespace ns_TESQuest_ClearObjectiveList

// @f4 0x1405e0600  shared/tesforms/character/TESQuest.cpp:356
namespace ns_TESQuest_ClearAliasArray {
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);              // frees a small array's heap buffer
void BSTArrayBase_dtor(uint32_t* size);               // the array base's destructor
void BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(void* buffer, uint32_t size);  // resets a buffer

// An item of the pending list: slot 5 (vtable offset 0x28) shuts it down.
class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();
    virtual void Load();
    virtual void InitItem();
    virtual void QType();
    virtual void QExternalQuest();
    virtual void Shutdown();  // 5
};

// One element of the small-array list (24 bytes): its storage is inline when bit 31 of the capacity word is set.
struct E0600Element {
    uint32_t capacityFlags;   // 00
    char unk04[0x04];         // 04
    void* data;               // 08 (or the inline storage)
    uint32_t size;            // 10
    char unk14[0x04];         // 14

    ~E0600Element()
    {
        void* storage = (capacityFlags & 0x80000000) ? &data : data;
        if (storage) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(&size);
    }
};

extern char BSTSmallIndexScatterTableUtil_uiInvalidTableA;  // the empty buffer

// The pending item list.
struct E0600Pending {
    BSTArrayHeapAllocator allocator;   // 00
    BSTArrayBase base;                 // 10

    // Takes the first item off the list, moving the last one into its place.
    __forceinline void RemoveFirst()
    {
        const uint32_t size = base.size;
        uint32_t moved = 1;
        if (size - 1 < moved) {
            moved = size - 1;
        }
        base.MoveItems(allocator.data, 0, size - moved, moved, sizeof(void*));
        --base.size;
    }
};

// The object being cleared.
struct TESQuest {
    char unk000[0x10];                   // 000
    uint32_t iFormFlags;                      // 010 (bit 3: shutting down)
    char unk014[0x5C];                   // 014
    E0600Pending pAliasesA;                // 070
    char unk088[0x30];                   // 088
    E0600Element* hAliasedHandlesA_pBuffer;              // 0B8
    char unk0C0[0x08];                   // 0C0
    uint32_t hAliasedHandlesA_iSize;               // 0C8
    char unk0CC[0xAC];                   // 0CC
    char* AliasesTable_pTableA;                        // 178
    uint32_t AliasesTable_uiSize;                 // 180
    char unk184[0x04];                   // 184
    uint32_t AliasesTable_uiAvail;                 // 188
    uint32_t AliasesTable_uiLastFree;                 // 18C
    void ClearAliasArray();
};

inline bool E0600Bit(uint32_t flags, int bit)
{
    return (flags >> bit) & 1;
}

// src: reasoned name (clears an object's pending work; the real name is not known yet).
// Takes every pending item off the front of the list (the last one takes its place), shuts it down unless the
// object is shutting down and deletes it; resets the buffer unless it is the empty one; destroys every element.
void TESQuest::ClearAliasArray()
{
    while (pAliasesA.base.size) {
        BGSBaseAlias* item = static_cast<BGSBaseAlias**>(pAliasesA.allocator.data)[0];
        pAliasesA.RemoveFirst();
        if (item) {
            if (!E0600Bit(iFormFlags, 3)) {
                item->Shutdown();
            }
            delete item;
        }
    }
    if (AliasesTable_pTableA != &BSTSmallIndexScatterTableUtil_uiInvalidTableA) {
        BSTSmallIndexScatterTableUtil_InitializeToUnoccupied(AliasesTable_pTableA, AliasesTable_uiSize);
        AliasesTable_uiAvail = AliasesTable_uiSize;
        AliasesTable_uiLastFree = AliasesTable_uiSize - 1;
    }
    E0600Element* element = hAliasedHandlesA_pBuffer;
    if (element) {
        const uint32_t count = hAliasedHandlesA_iSize;
        if (count) {
            uint64_t i = count;
            do {
                element->~E0600Element();
                ++element;
            } while (--i);
        }
        hAliasedHandlesA_iSize = 0;
    }
}
}   // namespace ns_TESQuest_ClearAliasArray

// @f4 0x1405e0740  shared/tesforms/character/TESQuest.cpp:7703
namespace ns_TESQuest_CollectInstanceData {
class TESQuest;
class BGSQuestInstanceText
{
public:
    static BGSQuestInstanceText* CreateInstanceData(const class TESQuest* apQuest, uint32_t auiInstanceID);
};

struct InstanceTextArray
{
    BSTArrayHeapAllocator allocator;    // 0x00
    BSTArrayBase base;                  // 0x10

    void Add(BGSQuestInstanceText* item)
    {
        uint32_t cap = allocator.capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, cap, sizeof(void*));
        if (index != 0xffffffff)
            new ((BGSQuestInstanceText**)allocator.data + index) BGSQuestInstanceText*(item);
    }
};

class TESQuest
{
public:
    virtual ~TESQuest();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v5();
    virtual void v6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void SetFormFlags(uint32_t flags);      // slot 13

    void CollectInstanceData();

    char pad08[0x30];
    InstanceTextArray InstanceDataA;                // 0x38
    uint32_t uiCurrentInstanceID;                   // 0x50
};

// src: PC_PDB_2019 0x1405e0740
void TESQuest::CollectInstanceData()
{
    BGSQuestInstanceText* pInstance = BGSQuestInstanceText::CreateInstanceData(this, uiCurrentInstanceID + 1);
    if (pInstance)
    {
        uiCurrentInstanceID++;
        InstanceDataA.Add(pInstance);
        SetFormFlags(0x8000000);
    }
}
}   // namespace ns_TESQuest_CollectInstanceData

// @f4 0x1405e07d0  shared/tesforms/character/TESQuest.cpp:713
namespace ns_TESQuest_InitSearchTables {
void BSTSmallIndexScatterTable_InitFrom_TESQuestStage(void* dest, void* source, uint16_t count);
void BSTSmallIndexScatterTable_InitFrom_BGSQuestObjective(void* dest, void* source, uint16_t count);
void BSTSmallIndexScatterTable_InitFrom_BGSBaseAlias(void* dest, void* source, uint16_t count);
void BSTArray_SetSize_BSTSmallArray(void* dest, uint32_t count);

// src: reasoned
struct TESQuest
{
    void TESQuest_InitSearchTables();

    uint8_t  unk000[0x70];
    uint8_t  list070[0x10]; // 0x70
    uint32_t pAliasesA_iSize;      // 0x80
    uint8_t  unk084[0x34];
    uint8_t  buffer0B8[0x48]; // 0xB8
    uint8_t  list100[0x10]; // 0x100
    uint32_t m_listStages_iSize;      // 0x110
    uint32_t unk114;
    uint8_t  list118[0x10]; // 0x118
    uint32_t m_listObjectives_iSize;      // 0x128
    uint32_t unk12C;
    uint8_t  out130[0x20];  // 0x130
    uint8_t  out150[0x20];  // 0x150
    uint8_t  out170[0x10];  // 0x170
};

// Rebuilds the derived tables from the three source lists.
void TESQuest::TESQuest_InitSearchTables()
{
    BSTSmallIndexScatterTable_InitFrom_TESQuestStage(out130, list100, (uint16_t)m_listStages_iSize);
    BSTSmallIndexScatterTable_InitFrom_BGSQuestObjective(out150, list118, (uint16_t)m_listObjectives_iSize);
    BSTSmallIndexScatterTable_InitFrom_BGSBaseAlias(out170, list070, (uint16_t)pAliasesA_iSize);
    BSTArray_SetSize_BSTSmallArray(buffer0B8, pAliasesA_iSize);
}
}   // namespace ns_TESQuest_InitSearchTables

// @f4 0x1405e0850  shared/tesforms/character/TESQuest.cpp:4316
namespace ns_TESQuest_AddObjectiveSorted {
struct TESQuest;

struct BGSQuestObjective {
    uint8_t field_00[8];
    TESQuest* pOwnerQuest;
    uint8_t field_10[0x0c];
    uint16_t usIndex;
};

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct TESQuest {
    uint8_t field_00[0x118];
    EntryArray m_listObjectives;
    void AddObjectiveSorted(BGSQuestObjective* entry);
};

// Orders two entries by sort key; a missing entry compares equal.
inline int CompareEntries(const BGSQuestObjective* left, const BGSQuestObjective* right)
{
    if (left == 0 || right == 0) {
        return 0;
    }
    if (left->usIndex < right->usIndex) {
        return -1;
    }
    if (left->usIndex > right->usIndex) {
        return 1;
    }
    return 0;
}

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

// Inserts an entry into the owner's entries array, kept ordered by sort key, and points the entry back at the owner.
void TESQuest::AddObjectiveSorted(BGSQuestObjective* apObjective)
{
    EntryArray& entries = m_listObjectives;
    uint32_t index = -1;
    if (entries.size == 0) {
        index = 0;
    } else {
        int low = 0;
        int high = entries.size - 1;
        while (low <= high && index == -1) {
            int middle = low + ((high - low) >> 1);
            uint32_t position = middle;
            BGSQuestObjective* other = static_cast<BGSQuestObjective**>(entries.data)[position];
            int order = CompareEntries(apObjective, other);
            if (order == 0) {
                index = position;
            } else if (order < 0) {
                high = middle - 1;
            } else {
                low = middle + 1;
            }
        }
        if (index == -1) {
            index = low;
        }
    }
    if (index != -1) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&entries);
        if (BSTArrayBase_InsertUninitialized(&entries, functor, entries.data, entries.capacity, index, 8)) {
            BGSQuestObjective** slot = &static_cast<BGSQuestObjective**>(entries.data)[index];
            if (slot) {
                *slot = apObjective;
            }
        }
    }
    apObjective->pOwnerQuest = this;
}
}   // namespace ns_TESQuest_AddObjectiveSorted

// @f4 0x1405e2ab0  shared/tesforms/character/TESQuest.cpp:2152
namespace ns_TESQuest_CheckIsRefAlreadyAliased {
struct Object;

// Captures by reference.  src: reasoned name
struct Pack {
    bool* result;
    uint32_t value;
};

void TESQuest_ForEachAliasedRef_lambda_2c176e51(Object* object, Pack* pack);

// Runs the worker and returns what it found.
bool TESQuest_CheckIsRefAlreadyAliased(Object* object, uint32_t value)
{
    bool result = false;
    Pack pack = { &result, value };
    TESQuest_ForEachAliasedRef_lambda_2c176e51(object, &pack);
    return result;
}
}   // namespace ns_TESQuest_CheckIsRefAlreadyAliased

// @f4 0x1405e2af0  shared/tesforms/character/TESQuest.cpp:2172
namespace ns_TESQuest_CheckIsLocAlreadyAliased {
// src: PC_PDB_2019 0x1405e2af0


template <class K, class V>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V> Entry;

    class const_iterator
    {
    public:
        explicit const_iterator(const BSTHashMap& arMap) : pCurrent(0), pLimit(0)
        {
            if (arMap.pEntries) {
                pLimit = arMap.pEntries + arMap.uiCapacity;
                pCurrent = arMap.pEntries;
                bool bDone = false;
                do {
                    if (pCurrent < pLimit && !pCurrent->pNext)
                        ++pCurrent;
                    else
                        bDone = true;
                } while (!bDone);
            }
        }
        explicit const_iterator(Entry* apEnd) : pCurrent(apEnd), pLimit(apEnd) {}
        V GetValue() const
        {
            V value = 0;
            if (pCurrent)
                value = pCurrent->value;
            return value;
        }
        const_iterator& operator++()
        {
            do {
                ++pCurrent;
            } while (pCurrent < pLimit && !pCurrent->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }

        Entry* pCurrent;
        Entry* pLimit;
    };

    const_iterator begin() const { return const_iterator(*this); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }

    char pad00[0x0c];
    unsigned int uiCapacity;   // +0x0c
    char pad10[0x18];
    Entry* pEntries;           // +0x28
};

class TESQuest
{
public:
    bool CheckIsLocAlreadyAliased(BGSLocation* apLocation) const;

    char pad00[0x88];
    BSTHashMap<unsigned int, BGSLocation*> pAliasedLocMap;   // +0x88
};

bool TESQuest::CheckIsLocAlreadyAliased(BGSLocation* apLoc) const
{
    bool bFound = false;
    BSTHashMap<unsigned int, BGSLocation*>::const_iterator kIter = pAliasedLocMap.begin();
    const BSTHashMap<unsigned int, BGSLocation*>::const_iterator kEnd = pAliasedLocMap.end();
    while (kIter != kEnd && !bFound) {
        BGSLocation* pLocation = kIter.GetValue();
        ++kIter;
        if (pLocation && pLocation == apLoc)
            bFound = true;
    }
    return bFound;
}
}   // namespace ns_TESQuest_CheckIsLocAlreadyAliased

// @f4 0x1405e2ba0  shared/tesforms/character/TESQuest.cpp:473
namespace ns_TESQuest_GetAliasIndex_uint {

// src: PC_PDB_2019 (BSTSmallIndexScatterTable<...BGSBaseAlias...>, 32 bytes: the quest's aliases by id; a slot per id
// hash, each holding the alias's index in its high half and the next slot of the chain in its low half, 0xffff ending
// either; field names assumed)
struct AliasScatterTable
{
    unsigned int QFirstSlot(unsigned int auiAliasID) const { return pSlots[auiAliasID & uiMask]; }
    unsigned int QNextSlot(unsigned int auiSlot) const { return pSlots[auiSlot & 0xffff]; }

    void* pArray;           // 0x00
    unsigned int* pSlots;   // 0x08
    unsigned int uiSize;    // 0x10
    unsigned int uiMask;    // 0x14
    char cData18[0x20 - 0x18];
};

// src: PC_PDB_2019 (TESQuest, 752 bytes: pAliasesA at 0x70, AliasesTable at 0x170)
class TESQuest
{
private:
    unsigned int GetAliasIndex(unsigned int auiAliasID) const;

    // One slot of the alias-id index: the alias's index in the high half, the next slot of the chain in the low half
    // (0xffff ends either).
    static unsigned int QAliasOfSlot(unsigned int auiSlot) { return auiSlot >> 16; }
    static unsigned int QNextOfSlot(unsigned int auiSlot) { return auiSlot & 0xffff; }

public:
    char cData00[0x70];
    BGSBaseAlias** pAliasesA;          // 0x70 (the buffer of the BSTArray<BGSBaseAlias*>)
    char cData78[0x170 - 0x78];
    AliasScatterTable AliasesTable;    // 0x170
};

// The index in the alias array of the alias with this id, or -1.
// src: PC_PDB_2019 0x1405e2ba0
unsigned int TESQuest::GetAliasIndex(unsigned int auiAliasID) const
{
    unsigned int uiIndex = 0xffffffff;
    if (auiAliasID != 0xffffffff)
    {
        unsigned int uiSlot = AliasesTable.QFirstSlot(auiAliasID);
        if ((uiSlot & 0xffff0000) != 0xffff0000)
        {
            if (pAliasesA[QAliasOfSlot(uiSlot)]->uiAliasID == auiAliasID)
                uiIndex = QAliasOfSlot(uiSlot);
            else if (QNextOfSlot(uiSlot) != 0xffff)
            {
                const AliasScatterTable& rIndex = AliasesTable;
                do
                {
                    uiSlot = rIndex.QNextSlot(uiSlot);
                    if (pAliasesA[QAliasOfSlot(uiSlot)]->uiAliasID == auiAliasID)
                        uiIndex = QAliasOfSlot(uiSlot);
                } while (uiIndex == 0xffffffff && QNextOfSlot(uiSlot) != 0xffff);
            }
        }
    }
    return uiIndex;
}
}   // namespace ns_TESQuest_GetAliasIndex_uint

// @f4 0x1405e2c50  shared/tesforms/character/TESQuest.cpp:505
namespace ns_TESQuest_GetAliasIndex_BGSBaseAlias {
class TESQuest;
class TESFile;
class TESGlobal;

// src: reasoned name for the quest form's inherited form data
class TESFileArray;


// src: PC_PDB_2019 0x1405e2c50
class BGSBaseAlias {
    virtual ~BGSBaseAlias();

    BSFixedString AliasName;
    TESQuest* pOwningQuest;

public:
    unsigned int uiAliasID;

private:
    unsigned int uiFlags;
    unsigned short eFillType;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : private Allocator, private BSTArrayBase {
public:
    const T& operator[](size_t index) const
    {
        return static_cast<const T*>(this->data)[index];
    }
};

template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

// src: reasoned names for the scatter table's allocation and bucket state
template <class Key, class Value>
struct BSTHashMap {
    struct Entry {
        BSTTuple<Key, Value> value;
        Entry* next;
    };

    uintptr_t tableState;
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFreeIndex;
    Entry* sentinel;
    uintptr_t heapState;
    Entry* entries;
};


template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
    uint32_t value;
};

template <class T, unsigned int InlineCapacity>
class BSTSmallArray;


// src: reasoned names for the packed index table's bucket storage and mask
template <class Array, class Access>
struct BSTSmallIndexScatterTable {
    const Array* source;
    uint32_t* entries;
    uint32_t capacity;
    uint32_t mask;
    uint32_t freeCount;
    uint32_t nextFreeIndex;

    // src: reasoned name for the first entry in a key's bucket
    uint32_t GetBucket(unsigned int key) const
    {
        return entries[mask & key];
    }
};

// src: PC_PDB_2019 0x1405e2c50
class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
    struct ListStagesAccess;
    struct ListObjectivesAccess;
    struct AliasesAccess;

    BSTArray<BGSQuestInstanceText*> InstanceDataA;
    unsigned int uiCurrentInstanceID;
    BSTArray<BSTTuple<TESFile*, unsigned int> > FileOffsetA;
    BSTArray<BGSBaseAlias*> pAliasesA;
    BSTHashMap<unsigned int, BGSLocation*> pAliasedLocMap;
    BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 1> > hAliasedHandlesA;
    BSReadWriteLock AliasAccessLock;
    BGSLocation* pNonDormantLocation;
    TESGlobal* pQuestCompleteXPGlobal;
    BSFixedString cSWFFile;
    QUEST_DATA data;
    unsigned int uiEventID;
    BSTArray<TESQuestStage*> m_listStages;
    BSTArray<BGSQuestObjective*> m_listObjectives;
    BSTSmallIndexScatterTable<BSTArray<TESQuestStage*>, ListStagesAccess> StageTable;
    BSTSmallIndexScatterTable<BSTArray<BGSQuestObjective*>, ListObjectivesAccess> ObjectiveTable;
    BSTSmallIndexScatterTable<BSTArray<BGSBaseAlias*>, AliasesAccess> AliasesTable;

    unsigned int GetAliasIndex(const BGSBaseAlias& arAlias) const;
};

// src: PC_PDB_2019 0x1405e2c50
unsigned int TESQuest::GetAliasIndex(const BGSBaseAlias& arAlias) const
{
    const unsigned int aliasID = arAlias.uiAliasID;
    const unsigned int invalidIndex = static_cast<unsigned int>(-1);
    const unsigned int indexMask = 0xffff0000u;
    const uint16_t endOfChain = 0xffffu;
    unsigned int index = invalidIndex;
    if (aliasID != invalidIndex) {
        const uint32_t bucket = AliasesTable.GetBucket(aliasID);
        if ((bucket & indexMask) != indexMask) {
            if (pAliasesA[bucket >> 16]->uiAliasID == aliasID) {
                index = bucket >> 16;
            } else if ((bucket & endOfChain) != endOfChain) {
                size_t entry = bucket;
                const uint32_t* entries = AliasesTable.entries;
                for (;;) {
                    const uint32_t nextEntry = entries[static_cast<uint16_t>(entry)];
                    entry = nextEntry;
                    if (pAliasesA[nextEntry >> 16]->uiAliasID == aliasID) {
                        index = nextEntry >> 16;
                    }
                    if (index != invalidIndex || (nextEntry & endOfChain) == endOfChain) {
                        break;
                    }
                }
            }
        }
    }
    return index;
}
}   // namespace ns_TESQuest_GetAliasIndex_BGSBaseAlias

// @f4 0x1405e2d10  shared/tesforms/character/TESQuest.cpp:7490
namespace ns_TESQuest_ClearAllSaidOnceInfosFunctor_operator_call {
void TESTopic_ClearSaidOnceInfos(void*, void*);

int TESQuest_ClearAllSaidOnceInfosFunctor_operator_call(void* apArg1, void* apTopic)
{
    TESTopic_ClearSaidOnceInfos(apTopic, apTopic);
    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_ClearAllSaidOnceInfosFunctor_operator_call

// @f4 0x1405e2d30  shared/tesforms/character/TESQuest.cpp:7671
namespace ns_TESQuest_ClearArraysFunctor_operator_call {

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTArrayHeapAllocator_Deallocate(void* allocator) throw();   // frees an array's heap buffer
void BSTArrayBase_dtor(uint32_t* size) throw();    // the array base's destructor
void BSTArrayHeapAllocator_dtor(void* allocator) throw();   // the heap allocator's destructor

// An item of the list: its owner link at +0x40.
class TESTopic {
public:
    virtual ~TESTopic();

    char unk08[0x38];    // 08
    void* pOwnerQuest;         // 40
};

// The holder of the list: its link at +0x28 and its state at +0x38.
class BGSDialogueBranch {
public:
    virtual ~BGSDialogueBranch();

    char unk08[0x20];    // 08
    void* pQuest;         // 28
    char unk30[0x08];    // 30
    int32_t eType;       // 38
};

// A list of items.
struct E2D30List {
    TESTopic** data;     // 00
    uint32_t capacity;    // 08
    char unk0C[0x04];     // 0C
    uint32_t size;        // 10
    char unk14[0x04];     // 14

    ~E2D30List()
    {
        if (data) {
            BSTArrayHeapAllocator_Deallocate(this);
            size = 0;
        }
        BSTArrayBase_dtor(&size);
        BSTArrayHeapAllocator_dtor(this);
    }
};

extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;  // the manager that unregisters items

void TESDataHandler_ReleaseForm(void* manager, void* item);  // unregisters an item

// src: reasoned name (deletes a holder's items; the real name is not known yet).
// Unregisters and deletes every item of the list and empties it; for a holder in a state below 2, also unregisters
// and deletes the holder and destroys and frees the list. Returns 1.
uint32_t TESQuest_ClearArraysFunctor_operator_call(void* unused, BGSDialogueBranch* apBranch, E2D30List* apArray)
{
    if (apArray) {
        TESTopic** it = apArray->size == 0 ? 0 : apArray->data;
        TESTopic** end = apArray->size == 0 ? 0 : apArray->data + apArray->size;
        for (; it != end; ++it) {
            TESTopic* item = *it;
            if (item) {
                TESDataHandler_ReleaseForm(BSTSingletonSDMBase_pinstanceS_TESDataHandler, item);
                item->pOwnerQuest = NULL;
                delete item;
            }
        }
        if (apArray->data) {
            BSTArrayHeapAllocator_Deallocate(apArray);
            apArray->size = 0;
        }
    }
    if (apBranch && apBranch->eType < 2) {
        TESDataHandler_ReleaseForm(BSTSingletonSDMBase_pinstanceS_TESDataHandler, apBranch);
        apBranch->pQuest = NULL;
        delete apBranch;
        if (apArray) {
            apArray->~E2D30List();
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(apArray, false);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_ClearArraysFunctor_operator_call

// @f4 0x1405e2ee0  game/ai/AIProcess.h:1380
namespace ns_TESQuest_lambda_6cb16139_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESQuest_lambda_6cb16139_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_6cb16139_operator_call

// @f4 0x1405e2f10  game/ai/AIProcess.h:1395
namespace ns_TESQuest_lambda_8a185714_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESQuest_lambda_8a185714_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_8a185714_operator_call

// @f4 0x1405e2f30  shared/tesforms/character/TESQuest.cpp:127
namespace ns_QuestStatus_QEventSource {
struct QueueLock
{
    union
    {
        struct
        {
            volatile uint32_t owner;
            uint32_t depth;
        };
        volatile uint64_t state;
    };

    void Initialize()
    {
        owner = 0;
        depth = 0;
        (void)state;
    }
};

struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};

struct ArraySize
{
    uint32_t count;
};

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
ArraySize* BSTArrayBase_ctor(ArraySize* size);
int atexit_atonexit(void (*cleanup)());
void atexit_QuestStatus_anonymous_namespace_QEventSource_evtSource();

struct WorkArray
{
    ArrayStorage storage;
    ArraySize size;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&storage);
        BSTArrayBase_ctor(&size);
    }
};

struct WorkQueues
{
    QueueLock lock;
    WorkArray pending;
    WorkArray running;
    WorkArray completed;
    bool stopped;
};

extern WorkQueues evtSource_TESQuest;
extern uint32_t S3_TESQuest;

WorkQueues* QuestStatus_QEventSource()
{
    if (!(S3_TESQuest & 1))
    {
        S3_TESQuest |= 1;
        evtSource_TESQuest.lock.Initialize();
        evtSource_TESQuest.pending.Initialize();
        evtSource_TESQuest.running.Initialize();
        evtSource_TESQuest.completed.Initialize();
        evtSource_TESQuest.stopped = false;
        atexit_atonexit(atexit_QuestStatus_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_TESQuest;
}
}   // namespace ns_QuestStatus_QEventSource

// @f4 0x1405e2fd0  shared/tesforms/character/TESQuest.cpp:154
namespace ns_TESQuestEvent_QEventSource {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class LocalBSTEventSource {
public:
    LocalBSTEventSource() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t S4_TESQuest;
extern LocalBSTEventSource evtSource_TESQuest_2;
void atexit_TESQuestEvent_anonymous_namespace_QEventSource_evtSource();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
LocalBSTEventSource* GetEventSource()
{
    if (!(S4_TESQuest & 1)) {
        S4_TESQuest |= 1;
        evtSource_TESQuest_2.LocalBSTEventSource::LocalBSTEventSource();
        atexit_atonexit(atexit_TESQuestEvent_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_TESQuest_2;
}
}   // namespace ns_TESQuestEvent_QEventSource

// @f4 0x1405e3070  shared/tesforms/character/TESQuest.cpp:205
namespace ns_UpdateQuestJob {
void TESQuest_StartOrEndScenes(void*);
void TESQuest_RunActiveScenes(void*);

void UpdateQuestJob(void* apData)
{
    if (apData != 0) {
        TESQuest_StartOrEndScenes(apData);
        TESQuest_RunActiveScenes(apData);
    }
}
}   // namespace ns_UpdateQuestJob

// @f4 0x1405e30a0  shared/tesforms/character/TESQuest.cpp:1112
namespace ns_ClearConditionsCache {
struct Array { BSTArrayHeapAllocator allocator; BSTArrayBase base; };
extern Array ConditionCacheA;
void BSTArray_ForEach_SharedConditionCache(Array*, void**);
void ClearConditionsCache()
{
    void* input;
    BSTArray_ForEach_SharedConditionCache(&ConditionCacheA, &input);
    if (ConditionCacheA.allocator.data) {
        ConditionCacheA.allocator.Deallocate();
        ConditionCacheA.base.size = 0;
    }
}
}   // namespace ns_ClearConditionsCache

// @f4 0x1405e30e0  shared/tesforms/character/TESQuest.cpp:1494
namespace ns_TESQuest_lambda_cb75554c_operator_call {
class BGSBaseAlias;

class BGSBaseAlias
{

public:
	virtual void V0();
	virtual void Load();
	virtual void InitItem();
	virtual void QType();
	virtual void QExternalQuest();
	virtual void ClearExternalQuest();
	virtual void UpdateFromExternalAlias();
	virtual unsigned __int64 GetLinkedAlias();
	char pad08[0x14];
	unsigned int uiFlags;
};

void BGSBaseAlias_DetachFromAlias(BGSBaseAlias*, unsigned __int64);
void BGSBaseAlias_UpdateLinkedAliases(BGSBaseAlias*);

unsigned int TESQuest_lambda_cb75554c_operator_call(void*, BGSBaseAlias* apAlias)
{
	if (apAlias)
	{
	if (((unsigned char)(apAlias->uiFlags >> 0x14) & 1))
	{
	unsigned __int64 r0 = apAlias->GetLinkedAlias();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	BGSBaseAlias_DetachFromAlias(apAlias, v0);
	}
	}
	BGSBaseAlias_UpdateLinkedAliases(apAlias);
	}
	return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_cb75554c_operator_call

// @f4 0x1405e3130  shared/tesforms/character/TESQuest.cpp:1509
namespace ns_TESQuest_lambda_cb75554c_helper_func_cdecl {
class BGSBaseAlias;

class BGSBaseAlias
{

public:
	virtual void V0();
	virtual void Load();
	virtual void InitItem();
	virtual void QType();
	virtual void QExternalQuest();
	virtual void ClearExternalQuest();
	virtual void UpdateFromExternalAlias();
	virtual unsigned __int64 GetLinkedAlias();
	char pad08[0x14];
	unsigned int uiFlags;
};

void BGSBaseAlias_DetachFromAlias(BGSBaseAlias*, unsigned __int64);
void BGSBaseAlias_UpdateLinkedAliases(BGSBaseAlias*);

unsigned int TESQuest_lambda_cb75554c_helper_func_cdecl(BGSBaseAlias* apAlias)
{
	if (apAlias)
	{
	if (((unsigned char)(apAlias->uiFlags >> 0x14) & 1))
	{
	unsigned __int64 r0 = apAlias->GetLinkedAlias();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	BGSBaseAlias_DetachFromAlias(apAlias, v0);
	}
	}
	BGSBaseAlias_UpdateLinkedAliases(apAlias);
	}
	return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_cb75554c_helper_func_cdecl

// @f4 0x1405e3190  shared/tesforms/character/TESQuest.cpp:1519
namespace ns_TESQuest_lambda_70f841fb_operator_call {
// Resolves the object referenced by a3.  src: reasoned name
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* source, void** out);
// Applies the queued id to the object.  src: reasoned name
extern "C" void TESObjectCELL_RemoveReference_BSPointerHandle(void* owner, uint32_t* id);
// Runs the flush/notify work.  src: reasoned name
extern "C" void TESObjectREFR_SetLinkedRef(void* object, int a, int b);
// Finishes the operation on a3.  src: reasoned name
extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESQuest(void* source);

// Reference-counted header at object + 0x20.  src: reasoned name
struct RefHeader {
    void** vtbl;        // +0
    volatile long refs; // +8
};

// Resolved object.  src: reasoned name
struct Obj {
    char pad000[0x10];
    uint32_t flags;     // +0x10
    char pad014[0xa4];
    void* fieldb8;      // +0xb8
};

// Flushes the queued reference and releases it.  src: reasoned name
int TESQuest_lambda_70f841fb_operator_call(void* self, void* parameter0, void* ahRef)
{
    void* spref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahRef, &spref);
    if (!spref)
        return BSContainer::Continue;

    Obj* obj = (Obj*)spref;
    uint8_t bit = (uint8_t)(obj->flags >> 14) & 1;
    if (bit != 0) {
        if (obj->fieldb8) {
            uint32_t id = *(uint32_t*)ahRef;
            TESObjectCELL_RemoveReference_BSPointerHandle(obj->fieldb8, &id);
        }
        TESObjectREFR_SetLinkedRef(obj, 0, 0);
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESQuest(ahRef);
    }

    RefHeader* header = (RefHeader*)((char*)obj + 0x20);
    if ((_InterlockedDecrement(&header->refs) & 0x3ff) == 0) {
        void** vtbl = header->vtbl;
        ((void (*)(RefHeader*))vtbl[1])(header);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_70f841fb_operator_call

// @f4 0x1405e3230  shared/tesforms/character/TESQuest.cpp:1532
extern "C" {
    void TESQuest_lambda_70f841fb_operator_call(void* param_rcx, uint32_t param_rdx, void* param_r8);
}

void TESQuest_lambda_70f841fb_helper_func_cdecl(uint32_t parameter0, uint32_t* ahRef)
{
    uint32_t param_eax = *ahRef;
    uint32_t param_ecx_zero = 0;
    uint32_t param_r8_val = param_eax;

    TESQuest_lambda_70f841fb_operator_call((void*)(uintptr_t)param_ecx_zero, parameter0, &param_r8_val);
}

// @f4 0x1405e32d0  shared/tesforms/character/TESQuest.cpp:2030
namespace ns_TESQuest_lambda_eee2d8e3_operator_call {
namespace BSCRC32 {
void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

struct ReserveEntry {
    unsigned int uiKey;
    unsigned int uiValue;
    ReserveEntry* pNext;
};


class ReserveTable {
public:
    __declspec(noalias) bool BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(ReserveEntry* apEntries, unsigned int auiHash, const unsigned int& auiKey, const unsigned int& auiValue, NoOpPreviousValueFunctor& arFunctor);
    void BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton();

    static unsigned int CalcHash(unsigned int auiKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        return uiHash;
    }

    ReserveEntry* Find(unsigned int auiKey)
    {
        unsigned int uiHash = CalcHash(auiKey);
        ReserveEntry* pResult = 0;
        if (pEntries) {
            ReserveEntry* pProbe = &pEntries[uiHash & (uiSize - 1)];
            if (pProbe && pProbe->pNext) {
                do {
                    if (pProbe->uiKey == auiKey) {
                        pResult = pProbe;
                        break;
                    }
                    pProbe = pProbe->pNext;
                } while (pProbe && pProbe != pSentinel);
            }
        }
        return pResult;
    }

    bool GetAt(unsigned int auiKey, unsigned int& auiValue)
    {
        ReserveEntry* pEntry = Find(auiKey);
        if (pEntry) {
            auiValue = pEntry->uiValue;
            return true;
        }
        return false;
    }

    __forceinline void SetAt(const unsigned int& auiKey, const unsigned int& auiValue)
    {
        NoOpPreviousValueFunctor kFunctor;
        unsigned int uiHash = CalcHash(auiKey);
        while (!BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(pEntries, uiHash, auiKey, auiValue, kFunctor))
            BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton();
    }

    __forceinline void Remove(unsigned int auiKey)
    {
        unsigned int uiHash = CalcHash(auiKey);
        if (!pEntries)
            return;
        ReserveEntry* pEntry = &pEntries[uiHash & (uiSize - 1)];
        if (!pEntry->pNext)
            return;
        ReserveEntry* pPrev = 0;
        do {
            if (pEntry->uiKey == auiKey) {
                ReserveEntry* pNext = pEntry->pNext;
                if (pNext == pSentinel) {
                    if (pPrev)
                        pPrev->pNext = pSentinel;
                    pEntry->pNext = 0;
                } else {
                    pEntry->pNext = 0;
                    memcpy_s(pEntry, sizeof(ReserveEntry), pNext, sizeof(ReserveEntry));
                    pNext->pNext = 0;
                }
                ++uiFree;
                return;
            }
            pPrev = pEntry;
            pEntry = pEntry->pNext;
        } while (pEntry != pSentinel);
    }

    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int unk0c;
    ReserveEntry* pSentinel;
    void* unk18;
    ReserveEntry* pEntries;
};

extern ReserveTable TESQuest_ReservedFormMap_at_8;

struct ReserveLambda {
    bool* pbAdd;
    void TESQuest_lambda_eee2d8e3_operator_call(unsigned int auiReserveID);
};

// src: PC_PDB_2019 0x1405e32d0
void ReserveLambda::TESQuest_lambda_eee2d8e3_operator_call(unsigned int auiReserveID)
{
    if (auiReserveID) {
        if (*pbAdd) {
            unsigned int uireservecount = 0;
            TESQuest_ReservedFormMap_at_8.GetAt(auiReserveID, uireservecount);
            ++uireservecount;
            TESQuest_ReservedFormMap_at_8.SetAt(auiReserveID, uireservecount);
        } else {
            unsigned int uireservecount;
            if (TESQuest_ReservedFormMap_at_8.GetAt(auiReserveID, uireservecount) && uireservecount && --uireservecount)
                TESQuest_ReservedFormMap_at_8.SetAt(auiReserveID, uireservecount);
            else
                TESQuest_ReservedFormMap_at_8.Remove(auiReserveID);
        }
    }
}
}   // namespace ns_TESQuest_lambda_eee2d8e3_operator_call

// @f4 0x1405e35c0  shared/tesforms/character/TESQuest.cpp:2067
namespace ns_TESQuest_lambda_efb4f767_operator_call {
extern "C" void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void* self, void** out);
extern "C" void TESQuest_lambda_eee2d8e3_operator_call(void* self, uint32_t id);

struct Cls {
    void* unk00;
};

struct RefCountBase {
    void* vtable;
    volatile long refCount;
};

extern "C" int TESQuest_lambda_efb4f767_operator_call(Cls* self, void* ahRef)
{
    void* spref = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahRef, &spref);
    void* ptr = spref;
    if (ptr != nullptr) {
        uint32_t id = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(ptr) + 0x14);
        TESQuest_lambda_eee2d8e3_operator_call(self->unk00, id);
        RefCountBase* rc = reinterpret_cast<RefCountBase*>(reinterpret_cast<uint8_t*>(ptr) + 0x20);
        long old = _InterlockedExchangeAdd(&rc->refCount, -1);
        long val = old - 1;
        if ((val & 0x3ff) == 0) {
            void** vtbl = reinterpret_cast<void**>(rc->vtable);
            reinterpret_cast<void(*)(void*)>(vtbl[1])(rc);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_efb4f767_operator_call

// @f4 0x1405e36d0  shared/tesforms/character/TESQuest.cpp:2591
namespace ns_FindCacheForConditions {
struct Object
{
    void* unk00;
};

extern Object** ConditionCacheA;
extern uint32_t ConditionCacheA_iSize;

extern bool TESCondition_Compare(void* object, void* value);

Object* FindCacheForConditions(void* apConditions)
{
    Object* result = 0;
    if (apConditions != 0) {
        uint32_t count = ConditionCacheA_iSize;
        for (uint32_t index = 0; index < count; ++index) {
            if (result != 0)
                break;
            if (!TESCondition_Compare(apConditions, ConditionCacheA[index]->unk00))
                result = ConditionCacheA[index];
        }
    }
    return result;
}
}   // namespace ns_FindCacheForConditions

// @f4 0x1405e3890  shared/tesforms/character/TESQuest.cpp:2834
namespace ns_MaxInitialHelper {
// src: PC_PDB_2019 0x1405e3890
// `anonymous namespace'::MaxInitialHelper (Shared/TESForms/Character/TESQuest.cpp): how many references a
// ref-collection alias takes when the quest starts (its max initial fill, or every valid one), with room made
// for them in the output array.

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    bool operator==(const BSFixedString& arRHS) const { return pData == arRHS.pData; }
    bool operator!=(const BSFixedString& arRHS) const { return pData != arRHS.pData; }

    const char* pData;
};

// src: PC_PDB_2019 (BGSBaseAlias, reduced)
class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();
    virtual bool Load(void* apFile);
    virtual void InitItem(void* apOwner);
    virtual const BSFixedString& QType() const;
};

// src: PC_PDB_2019 (BGSRefAlias, reduced)
class BGSRefAlias : public BGSBaseAlias
{
public:
    char unk08[0x48 - 0x08];
};

// src: PC_PDB_2019 (BGSRefCollectionAlias, reduced)
class BGSRefCollectionAlias : public BGSRefAlias
{
public:
    unsigned char ucMaxInitialFillCount;
};

// BGSRefCollectionAlias type name
extern const BSFixedString BGSRefAlias_CollType;


// src: PC_PDB_2019 (BSTSmallArray<ObjectRefHandle, 1>)
class ObjectRefHandleSmallArray;

// AllocateSufficient<ObjectRefHandle, BSTSmallArrayHeapAllocator<4> >
void AllocateSufficient_TESObjectREFR(ObjectRefHandleSmallArray& arArray, unsigned int auiCount);

namespace
{
    unsigned int MaxInitialHelper(BGSRefAlias* apAlias, unsigned int auiValidCount, ObjectRefHandleSmallArray* apOutRefA)
    {
        unsigned int uiMaxInitial = 1;
        if (auiValidCount && apAlias)
        {
            const BSFixedString& kType = apAlias->QType();
            if (kType == BGSRefAlias_CollType && apOutRefA)
            {
                uiMaxInitial = static_cast<BGSRefCollectionAlias*>(apAlias)->ucMaxInitialFillCount;
                if (!uiMaxInitial)
                    uiMaxInitial = auiValidCount;
                AllocateSufficient_TESObjectREFR(*apOutRefA, uiMaxInitial < auiValidCount ? uiMaxInitial : auiValidCount);
            }
        }
        return uiMaxInitial;
    }
}
}   // namespace ns_MaxInitialHelper

// @f4 0x1405e3930  shared/tesforms/character/TESQuest.cpp:3073
namespace ns_TESQuest_lambda_41724be0_operator_call {
struct HandleArray : BSScrapArrayAllocator, BSTArrayBase {
    void push_back(const uint32_t& item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, currentCapacity, sizeof(uint32_t));
        if (index != 0xFFFFFFFF)
            new (static_cast<uint32_t*>(data) + index) uint32_t(item);
    }
};

struct RefPointer {
    TESObjectREFR* object;
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t& handle, RefPointer& out);

struct FilterContext {
    TESObjectREFR* ref;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    uint8_t unk64;

    FilterContext* ConditionCheckParams_ctor_TESCondition();
    void ConditionCheckParams_InitFromForm(TESForm* form);
};

struct FilterList {
    void* first;

    bool TESCondition_IsTrue_ConditionCheckParams(FilterContext& context);
};

struct FilterOwner {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    FilterList* filters;
};

struct CollectHandlesFunctor {
    FilterOwner** owner;
    TESForm* form;
    HandleArray* handles;

    int TESQuest_lambda_41724be0_operator_call(const uint32_t& handle);
};

int CollectHandlesFunctor::TESQuest_lambda_41724be0_operator_call(const uint32_t& ahRef)
{
    bool add = true;
    FilterList* filters = (*owner)->filters;
    if (filters && filters->first) {
        FilterContext paramdata;
        paramdata.ConditionCheckParams_ctor_TESCondition();
        RefPointer sptempref = { 0 };
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ahRef, sptempref);
        paramdata.ref = sptempref.object;
        RefPointer held = sptempref;
        paramdata.ConditionCheckParams_InitFromForm(form);
        if (!(*owner)->filters->TESCondition_IsTrue_ConditionCheckParams(paramdata))
            add = false;
        if (held.object)
            held.object->DecRefCount();
    }
    if (add)
        handles->push_back(ahRef);
    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_41724be0_operator_call

// @f4 0x1405e3ee0  shared/tesforms/character/TESQuest.cpp:5801
uint64_t BGSSaveGameBuffer_SaveFormID(uint64_t, uint32_t, uint32_t);
uint64_t BGSSaveGameBuffer_ExpandBuffer(uint64_t, uint32_t);

uint32_t TESQuest_lambda_cfce8604_operator_call(uint64_t self, uint64_t uiformID, uint64_t uireservecount)
{
    const uint32_t value151 = *reinterpret_cast<const uint32_t*>(uiformID);
    const uint64_t value201 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(value201);
    BGSSaveGameBuffer_SaveFormID(value231, value151, 0);
    const uint32_t value371 = *reinterpret_cast<const uint32_t*>(uireservecount);
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value421 = *reinterpret_cast<const uint64_t*>(value391);
    const uint32_t value451 = *reinterpret_cast<const uint32_t*>(value421 + 0x14);
    const uint32_t value511 = *reinterpret_cast<const uint32_t*>(value421 + 0x10);
    if (!((value451 + 4) <= value511)) {
        BGSSaveGameBuffer_ExpandBuffer(value421, (value451 + 4));
    }
    const uint32_t value661 = *reinterpret_cast<const uint32_t*>(value421 + 0x14);
    const uint64_t value691 = *reinterpret_cast<const uint64_t*>(value421 + 0x8);
    *reinterpret_cast<uint32_t*>(static_cast<uint64_t>(value661) + value691) = value371;
    *reinterpret_cast<uint32_t*>(value421 + 0x14) = (value451 + 4);
    return 1;
}

// @f4 0x1405e40d0  shared/tesforms/character/TESQuest.cpp:5929
namespace ns_TESQuest_lambda_5b4d7653_operator_call {

// src: PC_PDB_2019 (BGSLocation, a form)
class BGSLocation;

// src: PC_PDB_2019 (BGSSaveGameBuffer, 24 bytes: the buffer at 0x8, its size at 0x10, the write position at 0x14)
class BGSSaveGameBuffer
{
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags) throw();

    // Appends a value straight into the buffer, growing it first when the value would not fit (values larger than
    // 8 bytes go through the endian-aware copy).
    template <class T>
    void SaveData(const T& arValue)
    {
        if (sizeof(T) > 8)
        {
            SaveDataEndian(&arValue, sizeof(T), 1, sizeof(T));
            return;
        }
        const T kValue = arValue;
        const unsigned int uiNewPosition = iBufferPosition + sizeof(T);
        if (uiNewPosition > iBufferSize)
            ExpandBuffer(uiNewPosition);
        *reinterpret_cast<T*>(&Buffer[iBufferPosition]) = kValue;
        iBufferPosition = uiNewPosition;
    }

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiCount, unsigned int auiElementSize) throw();

protected:
    void ExpandBuffer(unsigned int auiSize) throw();

public:
    void* pVTable;              // 0x00
    char* Buffer;                      // 0x08 (BGSSaveLoadBuffer)
    unsigned int iBufferSize;          // 0x10
    unsigned int iBufferPosition;      // 0x14
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// The captures of the quest's lambda that saves each id and location pair: the save buffer.
struct SaveIDLocationClosure
{
    BGSSaveGameBuffer* pSaveGameBuffer;
};

// Saves one entry: its id, then the location's form id (the lambda's body; the closure is its first parameter).
// src: PC_PDB_2019 0x1405e40d0
BSContainer::ForEachResult TESQuest_lambda_5b4d7653_operator_call(const SaveIDLocationClosure* apClosure, unsigned int auiID, BGSLocation* apLoc)
{
    apClosure->pSaveGameBuffer->SaveData(auiID);
    apClosure->pSaveGameBuffer->SaveFormID(reinterpret_cast<const TESForm*>(apLoc), 0);
    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_5b4d7653_operator_call

// @f4 0x1405e4150  shared/tesforms/character/TESQuest.cpp:6203
namespace ns_TESQuest_lambda_8ecbb0c9_operator_call {
class BGSBaseAlias {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t GetLinkedAlias() = 0;
};
uint64_t BGSBaseAlias_LinkToAlias(uint64_t, uint64_t);

uint32_t TESQuest_lambda_8ecbb0c9_operator_call(uint64_t self, uint64_t apAlias)
{
    if (apAlias == 0) {
        return BSContainer::Continue;
    }
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(apAlias + 0x1c);
    if ((static_cast<uint8_t>((value1 >> 0x14)) & 1) == 0) {
        return BSContainer::Continue;
    }
    const uint64_t callResult1 = reinterpret_cast<BGSBaseAlias*>(apAlias)->GetLinkedAlias();
    if (callResult1 == 0) {
        return BSContainer::Continue;
    }
    BGSBaseAlias_LinkToAlias(apAlias, callResult1);
    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_8ecbb0c9_operator_call

// @f4 0x1405e41a0  shared/tesforms/character/TESQuest.cpp:6215
namespace ns_TESQuest_lambda_8ecbb0c9_helper_func_cdecl {
class BGSBaseAlias {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual uint64_t GetLinkedAlias() = 0;
};
uint64_t BGSBaseAlias_LinkToAlias(uint64_t, uint64_t);

uint32_t TESQuest_lambda_8ecbb0c9_helper_func_cdecl(uint64_t apAlias)
{
    if (apAlias == 0) {
        return BSContainer::Continue;
    }
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(apAlias + 0x1c);
    if ((static_cast<uint8_t>((value1 >> 0x14)) & 1) == 0) {
        return BSContainer::Continue;
    }
    const uint64_t callResult1 = reinterpret_cast<BGSBaseAlias*>(apAlias)->GetLinkedAlias();
    if (callResult1 == 0) {
        return BSContainer::Continue;
    }
    BGSBaseAlias_LinkToAlias(apAlias, callResult1);
    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_8ecbb0c9_helper_func_cdecl

// @f4 0x1405e41f0  shared/tesforms/character/TESQuest.cpp:6229
namespace ns_TESQuest_lambda_2c04837f_operator_call {
uint64_t TESQuest_FreeAllChildData(uint64_t, uint32_t);
uint64_t BGSStoryTeller_GetIsQuestStarted(uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;

uint32_t TESQuest_lambda_2c04837f_operator_call(uint64_t self, uint64_t apForm)
{
    const uint16_t value1 = *reinterpret_cast<const uint16_t*>(apForm + 0xf4);
    if ((static_cast<uint8_t>((static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(static_cast<uint32_t>(value1)))) >> 15)) & 1) == 0) {
        return BSContainer::Continue;
    }
    if ((static_cast<uint8_t>((static_cast<uint16_t>(static_cast<uint32_t>(value1)) >> 14)) & 1) != 0) {
        const uint64_t callResult1 = TESQuest_FreeAllChildData(apForm, 0);
        return BSContainer::Continue;
    }
    const uint64_t value2 = BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;
    const uint64_t callResult1 = BGSStoryTeller_GetIsQuestStarted(value2);
    if (static_cast<uint8_t>(callResult1) != 0) {
        return BSContainer::Continue;
    }
    TESQuest_FreeAllChildData(apForm, 0);
    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_2c04837f_operator_call

// @f4 0x1405e4240  shared/tesforms/character/TESQuest.cpp:6236
namespace ns_TESQuest_lambda_2c04837f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;

bool BGSStoryTeller_GetIsQuestStarted(void* manager, void* object);
void TESQuest_FreeAllChildData(void* object, int flag);

struct FlaggedObject {
    char unk00[0xf4];
    uint16_t flags;
};

int TESQuest_lambda_2c04837f_helper_func_cdecl(FlaggedObject* apForm)
{
    uint16_t flags = apForm->flags;

    if ((uint8_t)(flags >> 15) & 1) {
        if (!((uint8_t)(flags >> 14) & 1)) {
            if (BGSStoryTeller_GetIsQuestStarted(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller, apForm))
                return BSContainer::Continue;
        }
        TESQuest_FreeAllChildData(apForm, 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_2c04837f_helper_func_cdecl

// @f4 0x1405e42c0  shared/tesforms/character/TESQuest.cpp:6459
namespace ns_TESQuest_lambda_9b9616e6_operator_call {
struct TESForm
{
    uint8_t unk00[0x1a];
    uint8_t formType;   // 0x1a
    uint8_t unk1b[0xf4 - 0x1b];
    uint16_t flagsF4;   // 0xf4, bit 15: excluded

    bool IsExcluded() const { return (flagsF4 >> 15) & 1; }
};

// BSScrapArray<TESForm*>.
struct FormScrapArray : BSScrapArrayAllocator, BSTArrayBase
{
    TESForm** items() const { return static_cast<TESForm**>(data); }
};

struct FormFilter;

extern FormFilter* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;

bool BGSStoryTeller_GetIsQuestStarted(FormFilter* filter, TESForm* form);

// Collector callback state.
struct FormCollector
{
    FormScrapArray* forms;

    uint32_t TESQuest_lambda_9b9616e6_operator_call(TESForm* form);
};

// Collects forms of type 0x50 that pass the filter and are not excluded; always continues the walk.
uint32_t FormCollector::TESQuest_lambda_9b9616e6_operator_call(TESForm* apForm)
{
    if (apForm && apForm->formType == 0x50 && BGSStoryTeller_GetIsQuestStarted(BSTSingletonSDMBase_pinstanceS_BGSStoryTeller, apForm) && !apForm->IsExcluded())
    {
        FormScrapArray* array = forms;
        uint32_t capacity = array->capacity;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
        uint32_t index = array->AddUninitialized(functor, capacity, sizeof(TESForm*));
        if (index != (uint32_t)-1)
            new (&array->items()[index]) TESForm*(apForm);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_9b9616e6_operator_call

// @f4 0x1405e4390  shared/tesforms/character/TESQuest.cpp:6484
namespace ns_TESQuest_lambda_f9d9086a_operator_call {
// 120 B: flagged iteration over a header-indirect pointer array: the header and
// its count/items are re-read every iteration (the callee may modify them).
struct TESQuest {
    unsigned char pad[0xF4];
    unsigned short data_usFlags;
};

struct H {
    unsigned char pad0[8];
    TESQuest** items;
    unsigned char pad10[8];
    unsigned int count18;
};

struct S {
    H* hdr;
    void* field8;
};

extern void TESQuest_LoadAllChildDataFromFile(TESQuest* e, void* arg2, void* field8);

// src: reasoned name (flagged per-element dispatch)
int TESQuest_lambda_f9d9086a_operator_call(S* self, void* apFile)
{
    for (unsigned i = 0; i < self->hdr->count18; ++i) {
        TESQuest* e = self->hdr->items[i];
        TESQuest_LoadAllChildDataFromFile(e, apFile, self->field8);
        e->data_usFlags |= 0x8000;
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_f9d9086a_operator_call

// @f4 0x1405e4410  shared/tesforms/character/TESQuest.cpp:6516
namespace ns_TESQuest_lambda_7d47fbdd_operator_call {
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

extern unsigned __int64 pSaveLoadGame;
void BGSSaveLoadGame_LoadForm(unsigned __int64);

unsigned int TESQuest_lambda_7d47fbdd_operator_call(void*, Arg1* apInfo)
{
	BGSSaveLoadGame_LoadForm(pSaveLoadGame);
	apInfo->u10 = apInfo->u10 & 0xffdfffff;
	return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_7d47fbdd_operator_call

// @f4 0x1405e4440  shared/tesforms/character/TESQuest.cpp:6516
namespace ns_TESQuest_lambda_7d47fbdd_helper_func_cdecl {


extern unsigned __int64 pSaveLoadGame;
void BGSSaveLoadGame_LoadForm(unsigned __int64, TESTopicInfo*);

unsigned int TESQuest_lambda_7d47fbdd_helper_func_cdecl(TESTopicInfo* apInfo)
{
	BGSSaveLoadGame_LoadForm(pSaveLoadGame, apInfo);
	apInfo->iFormFlags = apInfo->iFormFlags & 0xffdfffff;
	return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_7d47fbdd_helper_func_cdecl

// @f4 0x1405e4480  shared/tesforms/character/TESQuest.cpp:6523
namespace ns_TESQuest_lambda_47d8dd0d_operator_call {
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

extern unsigned __int64 pSaveLoadGame;
void BGSSaveLoadGame_LoadForm(unsigned __int64);

unsigned int TESQuest_lambda_47d8dd0d_operator_call(void*, Arg1* apScene)
{
	BGSSaveLoadGame_LoadForm(pSaveLoadGame);
	apScene->u10 = apScene->u10 & 0xffdfffff;
	return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_47d8dd0d_operator_call

// @f4 0x1405e44b0  shared/tesforms/character/TESQuest.cpp:6523
namespace ns_TESQuest_lambda_47d8dd0d_helper_func_cdecl {


extern unsigned __int64 pSaveLoadGame;
void BGSSaveLoadGame_LoadForm(unsigned __int64, BGSScene*);

unsigned int TESQuest_lambda_47d8dd0d_helper_func_cdecl(BGSScene* apScene)
{
	BGSSaveLoadGame_LoadForm(pSaveLoadGame, apScene);
	apScene->iFormFlags = apScene->iFormFlags & 0xffdfffff;
	return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_47d8dd0d_helper_func_cdecl

// @f4 0x1405e44f0  shared/tesforms/character/TESQuest.cpp:6575
namespace ns_TESQuest_lambda_58211eaf_operator_call {
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

extern unsigned __int64 pSaveLoadGame;
void BGSSaveLoadGame_LoadForm(unsigned __int64);

unsigned int TESQuest_lambda_58211eaf_operator_call(void*, Arg1* apInfo)
{
	BGSSaveLoadGame_LoadForm(pSaveLoadGame);
	apInfo->u10 = apInfo->u10 & 0xffdfffff;
	return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_58211eaf_operator_call

// @f4 0x1405e4520  shared/tesforms/character/TESQuest.cpp:6580
namespace ns_TESQuest_lambda_58211eaf_helper_func_cdecl {


extern unsigned __int64 pSaveLoadGame;
void BGSSaveLoadGame_LoadForm(unsigned __int64, TESTopicInfo*);

unsigned int TESQuest_lambda_58211eaf_helper_func_cdecl(TESTopicInfo* apInfo)
{
	BGSSaveLoadGame_LoadForm(pSaveLoadGame, apInfo);
	apInfo->iFormFlags = apInfo->iFormFlags & 0xffdfffff;
	return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_58211eaf_helper_func_cdecl

// @f4 0x1405e4560  shared/tesforms/character/TESQuest.cpp:6582
namespace ns_TESQuest_lambda_64fa20a5_operator_call {
struct Arg1;

struct Arg1
{
	char pad00[0x10];
	unsigned int u10;
};

extern unsigned __int64 pSaveLoadGame;
void BGSSaveLoadGame_LoadForm(unsigned __int64);

unsigned int TESQuest_lambda_64fa20a5_operator_call(void*, Arg1* apScene)
{
	BGSSaveLoadGame_LoadForm(pSaveLoadGame);
	apScene->u10 = apScene->u10 & 0xffdfffff;
	return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_64fa20a5_operator_call

// @f4 0x1405e4590  shared/tesforms/character/TESQuest.cpp:6587
namespace ns_TESQuest_lambda_64fa20a5_helper_func_cdecl {


extern unsigned __int64 pSaveLoadGame;
void BGSSaveLoadGame_LoadForm(unsigned __int64, BGSScene*);

unsigned int TESQuest_lambda_64fa20a5_helper_func_cdecl(BGSScene* apScene)
{
	BGSSaveLoadGame_LoadForm(pSaveLoadGame, apScene);
	apScene->iFormFlags = apScene->iFormFlags & 0xffdfffff;
	return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_64fa20a5_helper_func_cdecl

// @f4 0x1405e45d0  shared/tesforms/character/TESQuest.cpp:6700
extern void* pSaveLoadGame;
void BGSSaveLoadGame_UnloadForm(void*, void*, int);

int TESQuest_lambda_b1cbd501_operator_call(void* apArg1, void* apArg2)
{
    BGSSaveLoadGame_UnloadForm(pSaveLoadGame, apArg2, 0);
    return 1;
}

// @f4 0x1405e4600  shared/tesforms/character/TESQuest.cpp:6704
namespace ns_TESQuest_lambda_b1cbd501_helper_func_cdecl {
extern void* pSaveLoadGame;
void BGSSaveLoadGame_UnloadForm(void*, void*, int);

int TESQuest_lambda_b1cbd501_helper_func_cdecl(void* apInfo)
{
    BGSSaveLoadGame_UnloadForm(pSaveLoadGame, apInfo, 0);
    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_b1cbd501_helper_func_cdecl

// @f4 0x1405e4640  shared/tesforms/character/TESQuest.cpp:6706
namespace ns_TESQuest_lambda_4b461259_operator_call {
extern void* pSaveLoadGame;
void BGSSaveLoadGame_UnloadForm(void*, void*, int);

int TESQuest_lambda_4b461259_operator_call(void* apArg1, void* apScene)
{
    BGSSaveLoadGame_UnloadForm(pSaveLoadGame, apScene, 0);
    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_4b461259_operator_call

// @f4 0x1405e4670  shared/tesforms/character/TESQuest.cpp:6710
namespace ns_TESQuest_lambda_4b461259_helper_func_cdecl {
extern void* pSaveLoadGame;

void BGSSaveLoadGame_UnloadForm(void*, void*, int);

uint32_t TESQuest_lambda_4b461259_helper_func_cdecl(void* apScene)
{
    BGSSaveLoadGame_UnloadForm(pSaveLoadGame, apScene, 0);
    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_4b461259_helper_func_cdecl

// @f4 0x1405e46c0  shared/tesforms/character/TESQuest.cpp:6729
namespace ns_TESQuest_lambda_d90fba81_operator_call {
extern "C" void TESDataHandler_ReleaseForm(void* self);
extern "C" void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern "C" void* pPlayer_2;

struct Cls {
    void** vtable;
    uint8_t unk08[0xa0];
    void* unk_a8;
    void* unk_b0;
};

extern "C" int TESQuest_lambda_d90fba81_operator_call(void* self, Cls* apScene, uint8_t* abRemove)
{
    if (apScene != nullptr && apScene->unk_b0 != nullptr) {
        TESDataHandler_ReleaseForm(BSTSingletonSDMBase_pinstanceS_TESDataHandler);
        apScene->unk_a8 = nullptr;
        void* rax = pPlayer_2;
        if (rax != nullptr && *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0xd70) == apScene) {
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rax) + 0xd70) = nullptr;
        }
        delete reinterpret_cast<BGSScene*>(apScene);
        *abRemove = 1;
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_d90fba81_operator_call

// @f4 0x1405e4780  shared/tesforms/character/TESQuest.cpp:7070
namespace ns_TESQuest_lambda_b4b4c465_operator_call {
class BGSBaseAlias;

class BGSBaseAlias
{

public:
	virtual void V0();
	virtual void Load();
	virtual void InitItem();
	virtual void QType();
	virtual void QExternalQuest();
	virtual void ClearExternalQuest();
	virtual void UpdateFromExternalAlias();
	virtual unsigned __int64 GetLinkedAlias();
	char pad08[0x14];
	unsigned int uiFlags;
};

void BGSBaseAlias_LinkToAlias(BGSBaseAlias*, unsigned __int64);
void BGSBaseAlias_UpdateLinkedAliases(BGSBaseAlias*);

unsigned int TESQuest_lambda_b4b4c465_operator_call(void*, BGSBaseAlias* apAlias)
{
	if (apAlias)
	{
	if (((unsigned char)(apAlias->uiFlags >> 0x14) & 1))
	{
	unsigned __int64 r0 = apAlias->GetLinkedAlias();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	BGSBaseAlias_LinkToAlias(apAlias, v0);
	}
	}
	BGSBaseAlias_UpdateLinkedAliases(apAlias);
	}
	return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_b4b4c465_operator_call

// @f4 0x1405e47d0  shared/tesforms/character/TESQuest.cpp:7085
namespace ns_TESQuest_lambda_b4b4c465_helper_func_cdecl {
class BGSBaseAlias;

class BGSBaseAlias
{

public:
	virtual void V0();
	virtual void Load();
	virtual void InitItem();
	virtual void QType();
	virtual void QExternalQuest();
	virtual void ClearExternalQuest();
	virtual void UpdateFromExternalAlias();
	virtual unsigned __int64 GetLinkedAlias();
	char pad08[0x14];
	unsigned int uiFlags;
};

void BGSBaseAlias_LinkToAlias(BGSBaseAlias*, unsigned __int64);
void BGSBaseAlias_UpdateLinkedAliases(BGSBaseAlias*);

unsigned int TESQuest_lambda_b4b4c465_helper_func_cdecl(BGSBaseAlias* apAlias)
{
	if (apAlias)
	{
	if (((unsigned char)(apAlias->uiFlags >> 0x14) & 1))
	{
	unsigned __int64 r0 = apAlias->GetLinkedAlias();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	BGSBaseAlias_LinkToAlias(apAlias, v0);
	}
	}
	BGSBaseAlias_UpdateLinkedAliases(apAlias);
	}
	return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_b4b4c465_helper_func_cdecl

// @f4 0x1405e4830  shared/tesforms/character/TESQuest.cpp:7538
namespace ns_TESQuest_lambda_f52152e5_operator_call {
uint64_t BGSScene_StartOrEndScene(uint64_t);

extern uint64_t BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

uint32_t TESQuest_lambda_f52152e5_operator_call(uint64_t self, uint64_t apScene)
{
    if (apScene == 0) {
        return BSContainer::Continue;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(apScene + 0x28);
    if ((value1 & 1) == 0) {
        return BSContainer::Continue;
    }
    const uint64_t value2 = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value2 + 0x1e0);
    if (value3 <= 0) {
        const uint64_t callResult1 = BGSScene_StartOrEndScene(apScene);
        return BSContainer::Continue;
    }
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(apScene + 0xb8);
    if ((static_cast<uint8_t>((value4 >> 8)) & 1) == 0) {
        return BSContainer::Continue;
    }
    const uint64_t callResult1 = BGSScene_StartOrEndScene(apScene);
    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_f52152e5_operator_call

// @f4 0x1405e4880  shared/tesforms/character/TESQuest.cpp:7547
namespace ns_TESQuest_lambda_f52152e5_helper_func_cdecl {
uint64_t BGSScene_StartOrEndScene();

extern uint64_t BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

uint32_t TESQuest_lambda_f52152e5_helper_func_cdecl(uint64_t apScene)
{
    if (apScene == 0) {
        return BSContainer::Continue;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(apScene + 0x28);
    if ((value1 & 1) == 0) {
        return BSContainer::Continue;
    }
    const uint64_t value2 = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value2 + 0x1e0);
    if (value3 <= 0) {
        const uint64_t callResult1 = BGSScene_StartOrEndScene();
        return BSContainer::Continue;
    }
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(apScene + 0xb8);
    if ((static_cast<uint8_t>((value4 >> 8)) & 1) == 0) {
        return BSContainer::Continue;
    }
    const uint64_t callResult1 = BGSScene_StartOrEndScene();
    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_f52152e5_helper_func_cdecl

// @f4 0x1405e48e0  shared/tesforms/character/TESQuest.cpp:7676
namespace ns_TESQuest_lambda_fc6c46d6_operator_call {
// The manager pointer.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// The object handler.  src: traced callee
extern "C" void TESDataHandler_ReleaseForm(void* pManager, void* pObject);

// The object's vtable; slot 0 releases the object.  src: reasoned name
struct ObjectVtbl {
    void (*Delete)(void* pSelf, uint32_t uFlags);   // +0x00
};

// The object being released.  src: reasoned name
struct Object {
    ObjectVtbl* m_pVTable;   // +0x00
    uint8_t m_pad08[0x38];
    void* m_pField40;        // +0x40
};

// Notifies the manager and releases the object.  src: reasoned name
uint32_t TESQuest_lambda_fc6c46d6_operator_call(void* self, Object* apTopic)
{
    if (apTopic) {
        TESDataHandler_ReleaseForm(BSTSingletonSDMBase_pinstanceS_TESDataHandler, apTopic);

        void** pField40 = &apTopic->m_pField40;
        *pField40 = 0;

        apTopic->m_pVTable->Delete(apTopic, 1);
    }

    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_fc6c46d6_operator_call

// @f4 0x1405e4930  shared/tesforms/character/TESQuest.cpp:7684
namespace ns_TESQuest_lambda_fc6c46d6_helper_func_cdecl {
struct TESForm
{
  virtual ~TESForm();

  uint8_t pad[0x38];
  uint64_t pOwnerQuest;
};

extern uint64_t BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern void TESDataHandler_ReleaseForm(uint64_t, uint64_t);

uint64_t TESQuest_lambda_fc6c46d6_helper_func_cdecl(TESForm *apTopic)
{
  if (apTopic) {
    TESDataHandler_ReleaseForm(BSTSingletonSDMBase_pinstanceS_TESDataHandler, (uint64_t)(apTopic));
    apTopic->pOwnerQuest = 0;
    delete apTopic;
  }
  return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_fc6c46d6_helper_func_cdecl

// @f4 0x1405e49a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESQuest_lambda_aeacf5cd_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESQuest_lambda_aeacf5cd_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESQuest_lambda_aeacf5cd_operator_call

// @f4 0x1405e4a20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESQuest_lambda_2969ffcb_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool TESQuest_lambda_2969ffcb_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_TESQuest_lambda_2969ffcb_operator_call

// @f4 0x1405e4ab0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESQuest_lambda_a43c9fcf_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x1405e4ad0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESQuest_lambda_a43c9fcf_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool TESQuest_lambda_a43c9fcf_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESQuest_lambda_a43c9fcf_helper_func_cdecl

// @f4 0x1405e4b20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESQuest_lambda_24378ab7_operator_call {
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

bool TESQuest_lambda_24378ab7_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESQuest_lambda_24378ab7_operator_call

// @f4 0x1405e4b70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESQuest_lambda_24378ab7_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESQuest_lambda_24378ab7_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESQuest_lambda_24378ab7_helper_func_cdecl

// @f4 0x1405e4c50  game/ai/AIProcess.h:1441
namespace ns_TESQuest_lambda_d04e885f_operator_call {
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& arEquippedItem)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(arEquippedItem.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_d04e885f_operator_call

// @f4 0x1405e4c90  game/ai/AIProcess.h:1453
namespace ns_TESQuest_lambda_43fb9fa4_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int TESQuest_lambda_43fb9fa4_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_43fb9fa4_operator_call

// @f4 0x1405e4d50  shared/tesforms/world/BGSLocation.h:376
namespace ns_TESQuest_lambda_2b5bf754_operator_call {
uint64_t TESQuest_CanRefBeAlias_SpecialRefData(uint64_t, uint32_t, uint32_t, uint32_t, uint8_t);
uint64_t BSTArray_SpecialRefData_BSTArrayHeapAllocator_Add(uint64_t, uint64_t);

uint32_t TESQuest_lambda_2b5bf754_operator_call(uint64_t self, uint64_t arNewData)
{
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arNewData);
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(self);
    *reinterpret_cast<uint64_t*>(value181) = value151;
    const uint32_t value271 = *reinterpret_cast<const uint32_t*>(arNewData + 0x8);
    const uint64_t value301 = *reinterpret_cast<const uint64_t*>(self);
    *reinterpret_cast<uint32_t*>(value301 + 0x8) = value271;
    const uint64_t value371 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    const uint64_t value411 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value371 + 0x8);
    const uint64_t value481 = *reinterpret_cast<const uint64_t*>(value411);
    if (!(value481 != value441)) {
        const uint8_t value531 = *reinterpret_cast<const uint8_t*>(value371 + 0x1b);
        const uint8_t value571 = *reinterpret_cast<const uint8_t*>(value371 + 0x1a);
        const uint8_t value621 = *reinterpret_cast<const uint8_t*>(value371 + 0x19);
        const uint8_t value671 = *reinterpret_cast<const uint8_t*>(value371 + 0x18);
        const uint64_t callResult781 = TESQuest_CanRefBeAlias_SpecialRefData(value411, static_cast<uint32_t>(value671), static_cast<uint32_t>(value621), static_cast<uint32_t>(value571), static_cast<uint8_t>(static_cast<uint32_t>(value531)));
        if (!(static_cast<uint8_t>(callResult781) == 0)) {
            const uint64_t value871 = *reinterpret_cast<const uint64_t*>(value371);
            BSTArray_SpecialRefData_BSTArrayHeapAllocator_Add(value871, value411);
        }
    }
    const uint64_t value981 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    *reinterpret_cast<uint32_t*>(value981) = 1;
    const uint64_t value1131 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint32_t value1221 = *reinterpret_cast<const uint32_t*>(value1131);
    return value1221;
}
}   // namespace ns_TESQuest_lambda_2b5bf754_operator_call

// @f4 0x1405e4e00  shared/tesforms/character/TESQuest.h:1016
namespace ns_TESQuest_lambda_bc51f26d_operator_call {
struct Node
{
    uint32_t* value;
    void* unknown008;
};

void BSTArray_TESTopic_BSTArrayHeapAllocator_ForEach_lambda_2c8a76c0(void* visitor, Node* node);

uint32_t TESQuest_lambda_bc51f26d_operator_call(Node* object, void* context, void* apArray)
{
    if (apArray != NULL)
    {
        Node snapshot;
        snapshot.value = object->value;
        snapshot.unknown008 = object->unknown008;
        BSTArray_TESTopic_BSTArrayHeapAllocator_ForEach_lambda_2c8a76c0(apArray, &snapshot);
    }
    return *object->value;
}
}   // namespace ns_TESQuest_lambda_bc51f26d_operator_call

// @f4 0x1405e4e60  shared/tesforms/character/TESQuest.h:1030
namespace ns_TESQuest_lambda_f5e8f026_operator_call {


extern BGSSaveLoadGame* pSaveLoadGame;

struct Topic
{
    uint8_t pad[0x50];
    TESForm** forms;       // 0x50
    uint32_t pad58;
    uint32_t pad5c;
    uint32_t count;        // 0x60
};

struct Lambda
{
    int& result;

    int TESQuest_lambda_f5e8f026_operator_call(Topic* apTopic);
};

// src: PC_PDB_2019 0x1405e50e0
int Lambda::TESQuest_lambda_f5e8f026_operator_call(Topic* apTopic)
{
    uint32_t i = 0;
    bool done = false;
    while (!done) {
        if (i >= apTopic->count) {
            done = true;
        } else {
            TESForm* form = apTopic->forms[i];
            pSaveLoadGame->LoadForm(form);
            form->iFormFlags &= ~0x200000u;
            i++;
        }
    }
    result = 1;
    return result;
}
}   // namespace ns_TESQuest_lambda_f5e8f026_operator_call

// @f4 0x1405e4f00  shared/tesforms/character/TESQuest.h:1016
namespace ns_TESQuest_lambda_2506c8c6_operator_call {
struct Node
{
    uint32_t* value;
    void* unknown008;
};

void BSTArray_TESTopic_BSTArrayHeapAllocator_ForEach_lambda_72ddcbe0(void* visitor, Node* node);

uint32_t TESQuest_lambda_2506c8c6_operator_call(Node* object, void* context, void* apArray)
{
    if (apArray != NULL)
    {
        Node snapshot;
        snapshot.value = object->value;
        snapshot.unknown008 = object->unknown008;
        BSTArray_TESTopic_BSTArrayHeapAllocator_ForEach_lambda_72ddcbe0(apArray, &snapshot);
    }
    return *object->value;
}
}   // namespace ns_TESQuest_lambda_2506c8c6_operator_call

// @f4 0x1405e4f60  shared/tesforms/character/TESQuest.h:1030
namespace ns_TESQuest_lambda_fe8e86d2_operator_call {


extern BGSSaveLoadGame* pSaveLoadGame;

struct Topic
{
    uint8_t pad[0x50];
    TESForm** forms;       // 0x50
    uint32_t pad58;
    uint32_t pad5c;
    uint32_t count;        // 0x60
};

struct Lambda
{
    int& result;

    int TESQuest_lambda_fe8e86d2_operator_call(Topic* apTopic);
};

// src: PC_PDB_2019 0x1405e50e0
int Lambda::TESQuest_lambda_fe8e86d2_operator_call(Topic* apTopic)
{
    uint32_t i = 0;
    bool done = false;
    while (!done) {
        if (i >= apTopic->count) {
            done = true;
        } else {
            TESForm* form = apTopic->forms[i];
            pSaveLoadGame->LoadForm(form);
            form->iFormFlags &= ~0x200000u;
            i++;
        }
    }
    result = 1;
    return result;
}
}   // namespace ns_TESQuest_lambda_fe8e86d2_operator_call

// @f4 0x1405e5000  shared/tesforms/character/TESQuest.h:1016
namespace ns_TESQuest_lambda_58603c1d_operator_call {
struct Node
{
    uint32_t* value;
    void* unknown008;
};

void BSTArray_TESTopic_BSTArrayHeapAllocator_ForEach_lambda_32645187(void* visitor, Node* node);

uint32_t TESQuest_lambda_58603c1d_operator_call(Node* object, void* context, void* apArray)
{
    if (apArray != NULL)
    {
        Node snapshot;
        snapshot.value = object->value;
        snapshot.unknown008 = object->unknown008;
        BSTArray_TESTopic_BSTArrayHeapAllocator_ForEach_lambda_32645187(apArray, &snapshot);
    }
    return *object->value;
}
}   // namespace ns_TESQuest_lambda_58603c1d_operator_call

// @f4 0x1405e5060  shared/tesforms/character/TESQuest.h:1030
namespace ns_TESQuest_lambda_c61225d1_operator_call {
extern void* pSaveLoadGame;
extern void BGSSaveLoadGame_UnloadForm(void* manager, void* item, uint32_t flags);

struct ItemContainer {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    BSTArrayHeapAllocator itemsAlloc;
    BSTArrayBase items;
};

uint32_t TESQuest_lambda_c61225d1_operator_call(uint32_t** resultPtr, ItemContainer* apTopic) {
    uint32_t i = 0;
    bool done = false;
    while (!done) {
        if (i < apTopic->items.size) {
            BGSSaveLoadGame_UnloadForm(pSaveLoadGame, static_cast<void**>(apTopic->itemsAlloc.data)[i], 0);
            ++i;
        } else {
            done = true;
        }
    }
    **resultPtr = 1;
    return **resultPtr;
}
}   // namespace ns_TESQuest_lambda_c61225d1_operator_call

// @f4 0x1405e50e0  shared/tesforms/character/TESQuest.h:1019
namespace ns_TESQuest_lambda_2c8a76c0_operator_call {


extern BGSSaveLoadGame* pSaveLoadGame;

struct Topic
{
    uint8_t pad[0x50];
    TESForm** forms;       // 0x50
    uint32_t pad58;
    uint32_t pad5c;
    uint32_t count;        // 0x60
};

struct Lambda
{
    int& result;

    int TESQuest_lambda_2c8a76c0_operator_call(Topic* apTopic);
};

// src: PC_PDB_2019 0x1405e50e0
int Lambda::TESQuest_lambda_2c8a76c0_operator_call(Topic* apTopic)
{
    uint32_t i = 0;
    bool done = false;
    while (!done) {
        if (i >= apTopic->count) {
            done = true;
        } else {
            TESForm* form = apTopic->forms[i];
            pSaveLoadGame->LoadForm(form);
            form->iFormFlags &= ~0x200000u;
            i++;
        }
    }
    result = 1;
    return result;
}
}   // namespace ns_TESQuest_lambda_2c8a76c0_operator_call

// @f4 0x1405e5180  shared/tesforms/character/TESQuest.h:1019
namespace ns_TESQuest_lambda_72ddcbe0_operator_call {
struct Item
{
    char pad00[0x10];
    uint32_t flags;             // 0x10
};

struct Group
{
    char pad00[0x50];
    Item** items;     // 0x50
    char pad58[8];
    uint32_t count;             // 0x60
};

struct State
{
    volatile int value;
};

extern void* pSaveLoadGame;
void BGSSaveLoadGame_LoadForm(void* manager, Item* item) throw();

struct Owner
{
    State* state;     // 0x00

    int TESQuest_lambda_72ddcbe0_operator_call(Group* group);
};

int Owner::TESQuest_lambda_72ddcbe0_operator_call(Group* apTopic)
{
    uint32_t i = 0;
    bool done = false;
    while (!done)
    {
        if (i >= apTopic->count)
            done = true;
        else
        {
            Item* item = apTopic->items[i];
            BGSSaveLoadGame_LoadForm(pSaveLoadGame, item);
            item->flags &= 0xffdfffff;
            ++i;
        }
    }
    state->value = 1;
    return state->value;
}
}   // namespace ns_TESQuest_lambda_72ddcbe0_operator_call

// @f4 0x1405e5220  shared/tesforms/character/TESQuest.h:1019
namespace ns_TESQuest_lambda_32645187_operator_call {
struct Item;

struct Source
{
    char pad00[0x50];
    Item** items;         // 0x50
    char pad58[8];
    uint32_t count;                 // 0x60
};

struct Result
{
    int value;
};

struct Context;
extern Context* pSaveLoadGame;

void BGSSaveLoadGame_UnloadForm(Context* ctx, Item* item, int flag);

struct Owner
{
    Result* result;       // 0x00

    int TESQuest_lambda_32645187_operator_call(Source* source);
};

int Owner::TESQuest_lambda_32645187_operator_call(Source* apTopic)
{
    uint32_t i = 0;
    bool done = false;
    while (!done)
    {
        if (i >= apTopic->count)
            done = true;
        else
        {
            BGSSaveLoadGame_UnloadForm(pSaveLoadGame, apTopic->items[i], 0);
            ++i;
        }
    }
    result->value = 1;
    return result->value;
}
}   // namespace ns_TESQuest_lambda_32645187_operator_call

// @f4 0x1405e52a0  game/ai/AIProcess.h:1441
namespace ns_TESQuest_lambda_47dff08e_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int TESQuest_lambda_47dff08e_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_TESQuest_lambda_47dff08e_operator_call

// @f4 0x1405e5300  shared/extradata/ExtraDataObjects.h:1304
namespace ns_TESQuest_lambda_662347f5_operator_call {
uint64_t ExtraLinkedRef_GetReferenceFromData(uint64_t, uint64_t, uint32_t);
typedef uint64_t (*HelperCallback_48)(uint64_t, uint64_t, uint64_t);

void TESQuest_lambda_662347f5_operator_call(uint64_t self, uint64_t arData)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>(value3);
    const uint64_t callResult1 = ExtraLinkedRef_GetReferenceFromData(value4, arData, static_cast<uint32_t>(value5));
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arData);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(self);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value2 + 0x8);
    reinterpret_cast<HelperCallback_48>(value9)(value8, value7, callResult1);
    return;
}
}   // namespace ns_TESQuest_lambda_662347f5_operator_call

// @f4 0x1405e5380  bscore/BSTArray.inl:629
namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_Add_BGSLocAlias {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_Add_BGSLocAlias(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_Add_BGSLocAlias

// @f4 0x1405e53e0  bscore/BSTArray.inl:629
namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_Add_BGSRefAlias {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_Add_BGSRefAlias(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_Add_BGSRefAlias

// @f4 0x1405e5440  bscore/BSTArray.inl:629
namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_Add_BGSRefCollectionAlias {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_Add_BGSRefCollectionAlias(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_Add_BGSRefCollectionAlias

// @f4 0x1405e54a0  bscore/BSTArray.inl:629
namespace ns_BSTArray_TESCondition_BSScrapArrayAllocator_Add_TESCondition {
// BSTArray<T*, BSScrapArrayAllocator>::push_back: appends one pointer to a scrap-heap array, returns its index.

template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t push_back(T value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

uint32_t BSTArray_TESCondition_BSScrapArrayAllocator_Add_TESCondition(ScrapArray<void*>* array, void* aP0)
{
    return array->push_back(aP0);
}
}   // namespace ns_BSTArray_TESCondition_BSScrapArrayAllocator_Add_TESCondition

// @f4 0x1405e5500  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_TESFile_uint {
struct Entry {
    void* field_00;
    uint32_t field_08;
};

struct ArrayWrapper {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_TESFile_uint(ArrayWrapper* array, void* aP0, uint32_t aP1)
{
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Entry));
    if (index != -1) {
        Entry* entry = &static_cast<Entry*>(array->allocator.data)[index];
        if (entry != 0) {
            entry->field_00 = aP0;
            entry->field_08 = aP1;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_TESFile_uint

// @f4 0x1405e5580  bscore/bstarrayalg.h:351
namespace ns_AddUnique_BGSBaseAlias_BSTArrayHeapAllocator {
struct Element;

// An engine array of pointers laid out as the engine's arrays are.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends the element unless an equal pointer is already present; returns its index.
uint32_t AddUnique_BGSBaseAlias_BSTArrayHeapAllocator(ElementArray* arArray, Element* const& arValue)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < arArray->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Element**>(arArray->allocator.data)[i] == arValue) {
            index = i;
        }
    }
    uint32_t result = index;
    if (index == 0xFFFFFFFF) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&arArray->allocator);
        uint32_t slot = arArray->base.AddUninitialized(functor, arArray->allocator.capacity, sizeof(Element*));
        if (slot != 0xFFFFFFFF) {
            Element** entry = &static_cast<Element**>(arArray->allocator.data)[slot];
            if (entry) {
                *entry = arValue;
            }
        }
        result = slot;
    }
    return result;
}
}   // namespace ns_AddUnique_BGSBaseAlias_BSTArrayHeapAllocator

// @f4 0x1405e5630  bscore/bstarrayalg.h:351
namespace ns_AddUnique_BGSScene_BSTArrayHeapAllocator {
struct Element;

// An engine array of pointers laid out as the engine's arrays are.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends the element unless an equal pointer is already present; returns its index.
uint32_t AddUnique_BGSScene_BSTArrayHeapAllocator(ElementArray* arArray, Element* const& arValue)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < arArray->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Element**>(arArray->allocator.data)[i] == arValue) {
            index = i;
        }
    }
    uint32_t result = index;
    if (index == 0xFFFFFFFF) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&arArray->allocator);
        uint32_t slot = arArray->base.AddUninitialized(functor, arArray->allocator.capacity, sizeof(Element*));
        if (slot != 0xFFFFFFFF) {
            Element** entry = &static_cast<Element**>(arArray->allocator.data)[slot];
            if (entry) {
                *entry = arValue;
            }
        }
        result = slot;
    }
    return result;
}
}   // namespace ns_AddUnique_BGSScene_BSTArrayHeapAllocator

// @f4 0x1405e56e0  bscore/bstarrayalg.h:351
namespace ns_AddUnique_TESTopic_BSTArrayHeapAllocator {
struct Element;

// An engine array of pointers laid out as the engine's arrays are.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends the element unless an equal pointer is already present; returns its index.
uint32_t AddUnique_TESTopic_BSTArrayHeapAllocator(ElementArray* arArray, Element* const& arValue)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < arArray->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Element**>(arArray->allocator.data)[i] == arValue) {
            index = i;
        }
    }
    uint32_t result = index;
    if (index == 0xFFFFFFFF) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&arArray->allocator);
        uint32_t slot = arArray->base.AddUninitialized(functor, arArray->allocator.capacity, sizeof(Element*));
        if (slot != 0xFFFFFFFF) {
            Element** entry = &static_cast<Element**>(arArray->allocator.data)[slot];
            if (entry) {
                *entry = arValue;
            }
        }
        result = slot;
    }
    return result;
}
}   // namespace ns_AddUnique_TESTopic_BSTArrayHeapAllocator

// @f4 0x1405e5790  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_TESObjectREFR {
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;          // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

struct SmallArray : public BSTSmallArrayHeapAllocator<4>
{
    BSTArrayBase base;          // 0x10
};

void AllocateSufficient_TESObjectREFR(SmallArray* arArray, uint32_t auiNumToAdd)
{
    uint32_t newSize = arArray->base.size + auiNumToAdd;
    uint32_t capacity = arArray->capacity & ~0x80000000;
    if (newSize > capacity)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4> > functor(arArray);
        BSTArrayBase_SetAllocSize(&arArray->base, functor, capacity, newSize, 4);
    }
}
}   // namespace ns_AllocateSufficient_TESObjectREFR

// @f4 0x1405e57e0  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_BGSLocation {
class BGSLocation;

namespace {
struct ItemEntrySorter {};
}

extern int TESQuest_lambda_650bd8fc_operator_call(const void* self, BGSLocation* apP0, BGSLocation* apP1);

template <class T, class A>
class BSTArray : public A {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

typedef BGSLocation* ItemPtr;
typedef ItemEntrySorter ItemOrder;

template <>
// src: PC_PDB_2019 0x1405e57e0
unsigned ArrayPartitionRecursive<ItemPtr, ItemOrder, BSScrapArrayAllocator>(
    BSTArray<ItemPtr,BSScrapArrayAllocator>& arArray, const ItemOrder& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && TESQuest_lambda_650bd8fc_operator_call(&arFunctor, arArray[last], pivot) > 0)
            --last;
        while (left < last && TESQuest_lambda_650bd8fc_operator_call(&arFunctor, arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            ItemPtr temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    ItemPtr temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace ns_ArrayPartitionRecursive_BGSLocation

// @f4 0x1405e58d0  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_TESQuest_QuestSorter_BSScrapArrayAllocator {
// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    // Exchanges two elements.
    void SwapItems(uint32_t auiA, uint32_t auiB)
    {
        T& rA = (*this)[auiA];
        T& rB = (*this)[auiB];
        T kTemp = rA;
        rA = rB;
        rB = kTemp;
    }
};

// src: PC_PDB_2019 (TESQuest)
class TESQuest : public TESForm
{
};

namespace
{
    // Orders quests by form id.
    // src: PC_PDB_2019 (anonymous QuestSorter)
    struct QuestSorter
    {
        int operator()(const TESQuest* apA, const TESQuest* apB) const
        {
            if (apA->iFormID > apB->iFormID)
                return 1;
            if (apA->iFormID < apB->iFormID)
                return -1;
            return 0;
        }
    };
}

// Partitions [low, high] around the element at low: smaller or equal ones before it, greater ones after; returns
// the pivot's final index.
// src: PC_PDB_2019 0x1405e58d0
template <class T, class Compare, class Allocator>
uint32_t ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Compare& arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    uint32_t uiLeft = aiLowIndex;
    T& rPivot = arArray[aiLowIndex];
    uint32_t uiRight = aiHighIndex;
    while (uiLeft < uiRight)
    {
        while (uiLeft < uiRight && arFunctor(arArray[uiRight], rPivot) > 0)
            --uiRight;
        while (uiLeft < uiRight && arFunctor(arArray[uiLeft], rPivot) <= 0)
            ++uiLeft;
        if (uiLeft < uiRight)
            arArray.SwapItems(uiLeft, uiRight);
    }
    arArray.SwapItems(aiLowIndex, uiRight);
    return uiRight;
}

template uint32_t ArrayPartitionRecursive<TESQuest*, QuestSorter, BSScrapArrayAllocator>(BSTArray<TESQuest*, BSScrapArrayAllocator>& arArray,
    const QuestSorter& arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex);
}   // namespace ns_ArrayPartitionRecursive_TESQuest_QuestSorter_BSScrapArrayAllocator

// @f4 0x1405e59a0  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_lambda_f1dca098 {
// src: PC_PDB_2019 0x1405e59a0 (ArrayPartitionRecursive on a BSTArray of pointer handles)
//
// Partition of the handle array between the two indices around the element at the low
// index: the predicate decides which of the two elements has to move, the low element is
// swapped with the high one when neither loop finds a stop, and the pivot is swapped into
// the gap at the end.  The pivot is read through a reference, so its address is taken once.

// One handle of the array: a single 32-bit handle with a user-written copy.
struct Handle {
    unsigned int value;
    Handle(const Handle& rhs) : value(rhs.value) {}
    Handle(unsigned int v) : value(v) {}
};

// The element block of the array.
struct HandleArray {
    Handle* data;
};

int TESQuest_lambda_f1dca098_operator_call(void* context, Handle a, Handle b);

void SwapHandles(Handle& left, Handle& right)
{
    unsigned int tmp = right.value;
    right.value = left.value;
    left.value = tmp;
}

unsigned int ArrayPartitionRecursive_lambda_f1dca098(HandleArray* arArray, void* arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    unsigned int i = aiLowIndex;
    Handle& pivot = arArray->data[aiLowIndex];
    if (i < aiHighIndex) {
        for (;;) {
            while (i < aiHighIndex) {
                Handle high(arArray->data[aiHighIndex]);
                Handle low(pivot);
                if (TESQuest_lambda_f1dca098_operator_call(arFunctor, high, low) <= 0) {
                    break;
                }
                --aiHighIndex;
            }
            while (i < aiHighIndex) {
                Handle element(arArray->data[i]);
                Handle low(pivot);
                if (TESQuest_lambda_f1dca098_operator_call(arFunctor, element, low) > 0) {
                    break;
                }
                ++i;
            }
            if (i >= aiHighIndex) {
                break;
            }
            SwapHandles(arArray->data[aiHighIndex], arArray->data[i]);
        }
    }
    SwapHandles(arArray->data[aiHighIndex], arArray->data[aiLowIndex]);
    return aiHighIndex;
}
}   // namespace ns_ArrayPartitionRecursive_lambda_f1dca098

// @f4 0x1405e5aa0  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_BGSLocation {
uint32_t ArrayPartitionRecursive_BGSLocation(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_BGSLocation(Sorter* arArray, void* arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    if (aiLowIndex < aiHighIndex) {
        do {
            uint32_t pivot = ArrayPartitionRecursive_BGSLocation(arArray, arFunctor, aiLowIndex, aiHighIndex);
            if (pivot != 0)
                ArrayQuickSortRecursive_BGSLocation(arArray, arFunctor, aiLowIndex, pivot - 1);
            if (pivot >= arArray->count - 1)
                break;
            aiLowIndex = pivot + 1;
        } while (aiLowIndex < aiHighIndex);
    }
}
}   // namespace ns_ArrayQuickSortRecursive_BGSLocation

// @f4 0x1405e5b30  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_TESQuest_QuestSorter_BSScrapArrayAllocator {
uint32_t ArrayPartitionRecursive_TESQuest_QuestSorter_BSScrapArrayAllocator(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_TESQuest_QuestSorter_BSScrapArrayAllocator(Sorter* arArray, void* arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    if (aiLowIndex < aiHighIndex) {
        do {
            uint32_t pivot = ArrayPartitionRecursive_TESQuest_QuestSorter_BSScrapArrayAllocator(arArray, arFunctor, aiLowIndex, aiHighIndex);
            if (pivot != 0)
                ArrayQuickSortRecursive_TESQuest_QuestSorter_BSScrapArrayAllocator(arArray, arFunctor, aiLowIndex, pivot - 1);
            if (pivot >= arArray->count - 1)
                break;
            aiLowIndex = pivot + 1;
        } while (aiLowIndex < aiHighIndex);
    }
}
}   // namespace ns_ArrayQuickSortRecursive_TESQuest_QuestSorter_BSScrapArrayAllocator

// @f4 0x1405e5bc0  bscore/bstarrayalg.inl:75
unsigned int ArrayPartitionRecursive_lambda_f1dca098(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_lambda_f1dca098(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_lambda_f1dca098(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_lambda_f1dca098(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}

// @f4 0x1405e5c50  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BGSDialogueBranch_TESQuest: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BGSDialogueBranch_TESQuest(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x1405e5c70  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BGSDialogueBranch_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_BGSDialogueBranch_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_BGSDialogueBranch_BSIntToType

// @f4 0x1405e5c90  bscore/bstarrayalg.h:137
namespace ns_ClearArray_SharedConditionCache_BSTArrayHeapAllocator {

namespace BSContainer {
// src: PDB 1.10.155
template <class T>
class ArrayElementDeleter {
};
}  // namespace BSContainer

// src: PDB 1.10.155 (anonymous namespace in TESQuest.obj)
struct SharedConditionCache;

// BSTArray<SharedConditionCache *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<SharedConditionCache>>  // src: PDB 1.10.155
void BSTArray_ForEach_SharedConditionCache(BSTArray<SharedConditionCache*, BSTArrayHeapAllocator>* arArray,
                   BSContainer::ArrayElementDeleter<SharedConditionCache>* deleter);

// ClearArray<SharedConditionCache,BSTArrayHeapAllocator>  // src: PDB 1.10.155
void ClearArray_SharedConditionCache_BSTArrayHeapAllocator(BSTArray<SharedConditionCache*, BSTArrayHeapAllocator>* arArray, bool abFreeMemory)
{
    BSContainer::ArrayElementDeleter<SharedConditionCache> deleter;
    BSTArray_ForEach_SharedConditionCache(arArray, &deleter);
    if (arArray->data != nullptr) {
        if (abFreeMemory) {
            arArray->Deallocate();
        }
        arArray->size = 0;
    }
}
}   // namespace ns_ClearArray_SharedConditionCache_BSTArrayHeapAllocator

// @f4 0x1405e5cd0  bscore/bstarrayalg.h:137
namespace ns_ClearArray_BGSQuestInstanceText_BSTArrayHeapAllocator {
struct Element;

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element** begin() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data); }
    Element** end() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data) + base.size; }
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BGSQuestInstanceText_dtor(Element* element);
void MemoryManager_UpdateInitState(char* heap, int* state);
void MemoryManager_Deallocate(char* heap, void* memory, bool aligned);

// Destroys and frees every element, then optionally releases the array's storage.
void ClearArray_BGSQuestInstanceText_BSTArrayHeapAllocator(ElementList* arArray, bool abFreeMemory)
{
    for (Element* element : *arArray) {
        if (element) {
            BGSQuestInstanceText_dtor(element);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, element, false);
        }
    }
    if (arArray->allocator.data) {
        if (abFreeMemory)
            arArray->allocator.Deallocate();
        arArray->base.size = 0;
    }
}
}   // namespace ns_ClearArray_BGSQuestInstanceText_BSTArrayHeapAllocator

// @f4 0x1405e5da0  bscore/bstarrayalg.h:137
namespace ns_ClearArray_BGSQuestObjective_BSTArrayHeapAllocator {
struct Element;

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element** begin() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data); }
    Element** end() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data) + base.size; }
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BGSQuestObjective_dtor(Element* element);
void MemoryManager_UpdateInitState(char* heap, int* state);
void MemoryManager_Deallocate(char* heap, void* memory, bool aligned);

// Destroys and frees every element, then optionally releases the array's storage.
void ClearArray_BGSQuestObjective_BSTArrayHeapAllocator(ElementList* arArray, bool abFreeMemory)
{
    for (Element* element : *arArray) {
        if (element) {
            BGSQuestObjective_dtor(element);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, element, false);
        }
    }
    if (arArray->allocator.data) {
        if (abFreeMemory)
            arArray->allocator.Deallocate();
        arArray->base.size = 0;
    }
}
}   // namespace ns_ClearArray_BGSQuestObjective_BSTArrayHeapAllocator

// @f4 0x1405e5e70  bscore/bstarrayalg.h:137
namespace ns_ClearArray_TESQuestStage_BSTArrayHeapAllocator {
struct Element;

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element** begin() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data); }
    Element** end() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data) + base.size; }
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void TESQuestStage_dtor(Element* element);
void MemoryManager_UpdateInitState(char* heap, int* state);
void MemoryManager_Deallocate(char* heap, void* memory, bool aligned);

// Destroys and frees every element, then optionally releases the array's storage.
void ClearArray_TESQuestStage_BSTArrayHeapAllocator(ElementList* arArray, bool abFreeMemory)
{
    for (Element* element : *arArray) {
        if (element) {
            TESQuestStage_dtor(element);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, element, false);
        }
    }
    if (arArray->allocator.data) {
        if (abFreeMemory)
            arArray->allocator.Deallocate();
        arArray->base.size = 0;
    }
}
}   // namespace ns_ClearArray_TESQuestStage_BSTArrayHeapAllocator

// @f4 0x1405e5f40  bscore/bstbtree.h:359
namespace ns_BSTBTreePolicy_ClearEachImpl_TESQuest {
// The allocator whose heap is the first pointer of the table.  src: reasoned name
struct EntryAllocator
{
    void* m_pHeap;  // +0x00
};

// One node of the table's overflow list.  src: reasoned name
struct EntryNode
{
    uint8_t m_auGap00[0x30];
    EntryNode* m_pNext;  // +0x30
};

// The inline array holder handed to the sub-object release.  src: reasoned name
struct EntryBlock
{
    void* m_pData;  // +0x00
};

// A counted table of entries: allocator, count, inline block, overflow list.
// src: reasoned name
struct EntryTable
{
    EntryAllocator m_allocator;  // +0x00
    int32_t m_iCount;            // +0x08
    uint8_t m_auGap0c[0x04];
    EntryBlock m_block;          // +0x10
    EntryNode* m_pHead;          // +0x18
};

extern "C" void BSTBTreePolicy_ClearNode_TESQuest(EntryTable* self, EntryBlock* apBlock, void* apArg, bool aFlag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(EntryTable* self, EntryNode* apNode);

// Releases the block contents and, when asked, frees every overflow node,
// then resets the entry count.  src: reasoned name
void EntryTable_Release(EntryTable* self, void* arFunctor, bool abFreeMemory)
{
    BSTBTreePolicy_ClearNode_TESQuest(self, &self->m_block, arFunctor, abFreeMemory);
    if (abFreeMemory)
    {
        EntryNode* pNode = self->m_pHead;
        while (pNode)
        {
            // Take the node out of the list before the free call can touch it.
            EntryNode* pCur = pNode;
            pNode = pNode->m_pNext;
            BSTObjectArenaScrapAlloc_Deallocate(self, pCur);
        }
    }
    self->m_iCount = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_TESQuest

// @f4 0x1405e5fa0  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_TESQuest {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void BSTBTreePolicy_ClearNode_TESQuest(TreeOwner* owner, TreeNode** appNode, void* arFunctor, bool abFreeMemory)
{
    TreeNode* node = *appNode;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode_TESQuest(owner, child, arFunctor, abFreeMemory);
                ++child;
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode_TESQuest(owner, child, arFunctor, abFreeMemory);
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *appNode = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_TESQuest

// @f4 0x1405e6080  bscore/BSTArray.h:614
namespace ns_BSTArray_ConditionalRemove_BGSScene {
struct BGSScene {
    virtual void DeleteThis(uint32_t flags);
    uint8_t pad08[0xa0];
    void* pParentQuest;
    void* pTemplateScene;
};

struct GlobalObj {
    uint8_t pad00[0xd70];
    BGSScene* pFieldD70;
};

extern "C" {
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
extern GlobalObj* pPlayer_2;
void TESDataHandler_ReleaseForm(void* handler, BGSScene* form);
}

struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
    BGSScene** Data() const { return static_cast<BGSScene**>(data); }

    BGSScene** RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = size - idx - 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(BGSScene*));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    BGSScene** RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(BGSScene*));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct EndIter {
    BGSScene** ptr;
    EndIter(const Array* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~EndIter() {}
};

// Iterates forms and releases and deletes entries with an active sub-object.
// src: PC_PDB_2019 0x1405e6080
void Array::ForEachRemovable(void* aFunctor, bool abRemoveFast) {
    (void)aFunctor;
    BGSScene** it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != EndIter(this).ptr && result == 1) {
        BGSScene* p = *it;
        if (p && p->pTemplateScene) {
            TESDataHandler_ReleaseForm(BSTSingletonSDMBase_pinstanceS_TESDataHandler, p);
            p->pParentQuest = 0;
            GlobalObj* g = pPlayer_2;
            if (g && g->pFieldD70 == p) {
                g->pFieldD70 = 0;
            }
            p->DeleteThis(1);
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (abRemoveFast) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_BGSScene

// @f4 0x1405e6210  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSLocation_AlwaysMatchExtractValueFunctor {
struct ScatterTableEntry
{
    uint32_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey, uint64_t** arFunctor)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    **arFunctor = entry->value;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSLocation_AlwaysMatchExtractValueFunctor

// @f4 0x1405e62e0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSDialogueBranch {

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint64_t* arKey, uint64_t** arFunctor)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    **arFunctor = entry->value;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSDialogueBranch

// @f4 0x1405e63c0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTScatterTableDefaultKVStorage_AlwaysMatchFunctor {
struct ScatterTableEntry
{
    uint32_t key;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        ScatterTableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *arKey) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTScatterTableDefaultKVStorage_AlwaysMatchFunctor

// @f4 0x1405e6480  bscore/BSTScatterTable.h:606
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}

// @f4 0x1405e6760  bscore/BSTArray.inl:1352
// Copy constructor of the 24-byte tail member (placeholder, callee of this function).
void BSTArray_unsigned_int_BSTArrayHeapAllocator_ctor_BGSCombinedCellGeometryDB(void* dst, const void* src);

// Stand-in for the 24-byte tail object (layout not modelled yet).
struct FillTail24 {
    uint8_t bytes[24];
};

// One 32-byte element: an 8-byte head copied by value, then the tail copy-constructed.
struct FillElem32 {
    uint64_t head;
    FillTail24 tail;
};

// Owner whose first member is the element buffer pointer.
struct FillOwner {
    FillElem32* data;
};

// Fills `count` consecutive elements starting at `index` with copies of `*value`.
void BSTArray_ConstructItems_BGSLocationReferenceIDArray(FillOwner* self, uint32_t index, uint32_t count, const FillElem32* value)
{
    FillElem32* p = self->data + index;
    if (count == 0) {
        return;
    }
    uint64_t n = count;
    do {
        if (p != NULL) {
            p->head = value->head;
            BSTArray_unsigned_int_BSTArrayHeapAllocator_ctor_BGSCombinedCellGeometryDB(&p->tail, &value->tail);
        }
        ++p;
    } while (--n != 0);
}

// @f4 0x1405e6930  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_UNLOADED_NPC_DATA {
namespace {
struct UNLOADED_NPC_DATA
{
    void* pData[4];
};
}

struct Anonymous_namespace_UNLOADED_NPC_DATA;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(Allocator::data)[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

class Anonymous_namespace_UNLOADED_NPC_DATAArray
{
public:
    uint32_t Add(const Anonymous_namespace_UNLOADED_NPC_DATA& arItem);
    bool SetSize(uint32_t auiSize);
};

template <>
inline uint32_t BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>::Add(const UNLOADED_NPC_DATA& arItem)
{
    return reinterpret_cast<Anonymous_namespace_UNLOADED_NPC_DATAArray*>(this)->Add(
        reinterpret_cast<const Anonymous_namespace_UNLOADED_NPC_DATA&>(arItem));
}

template <>
inline bool BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>::SetSize(uint32_t auiSize)
{
    return reinterpret_cast<Anonymous_namespace_UNLOADED_NPC_DATAArray*>(this)->SetSize(auiSize);
}

// src: PC_PDB_2019 0x1405e6930
template <>
template <>
bool BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>::CopyTo<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>(BSTArray<UNLOADED_NPC_DATA, BSTArrayHeapAllocator>& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.capacity;
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&arDestArray), uiCapacity, size, sizeof(UNLOADED_NPC_DATA)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace ns_BSTArray_CopyTo_UNLOADED_NPC_DATA

// @f4 0x1405e6aa0  bscore/bstarrayalg.h:197
namespace ns_Find_QuestStatus_Event_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_QuestStatus_Event_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_QuestStatus_Event_ArrayEqualFunctor

// @f4 0x1405e6af0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_QuestStatus_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_QuestStatus_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_QuestStatus_Event

// @f4 0x1405e6b40  bscore/bstarrayalg.h:197
namespace ns_Find_TESQuestEvent_Event_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_TESQuestEvent_Event_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESQuestEvent_Event_ArrayEqualFunctor

// @f4 0x1405e6b90  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESQuestEvent_Event {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_TESQuestEvent_Event(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESQuestEvent_Event

// @f4 0x1405e6be0  bscore/bstarrayalg.h:220
namespace ns_Find_BGSBaseAlias_BSTArrayHeapAllocator_BGSBaseAlias {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BGSBaseAlias_BSTArrayHeapAllocator_BGSBaseAlias(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSBaseAlias_BSTArrayHeapAllocator_BGSBaseAlias

// @f4 0x1405e6c30  bscore/bstarrayalg.h:197
namespace ns_Find_BGSScene {
struct CollectionEntry;

struct EntryArray
{
    CollectionEntry** entries;
    size_t capacity;
    uint32_t count;

    uint32_t Find_BGSScene(CollectionEntry* const& entry, uint32_t start) const;
};

uint32_t EntryArray::Find_BGSScene(CollectionEntry* const& arValue, uint32_t aiStartIndex) const
{
    const uint32_t missing = uint32_t(-1);
    uint32_t found = missing;
    for (uint32_t index = aiStartIndex; index < count && found == missing; ++index)
    {
        if (entries[index] == arValue)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_BGSScene

// @f4 0x1405e6c80  bscore/bstarrayalg.h:220
namespace ns_Find_BGSScene_BSTArrayHeapAllocator_BGSScene {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BGSScene_BSTArrayHeapAllocator_BGSScene(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSScene_BSTArrayHeapAllocator_BGSScene

// @f4 0x1405e6cd0  bscore/bstarrayalg.h:197
namespace ns_Find_TESGlobal {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_TESGlobal(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESGlobal

// @f4 0x1405e6d20  bscore/bstarrayalg.h:220
namespace ns_Find_TESQuestTarget_BSScrapArrayAllocator_TESQuestTarget {
struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int Find_TESQuestTarget_BSScrapArrayAllocator_TESQuestTarget(PointerArray* arArray, LookupKey* arValue)
{
    int found = -1;
    for (unsigned int index = 0; index < arArray->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = arArray->items + index;
        if (*slot == arValue->object)
            found = index;
    }
    return found;
}
}   // namespace ns_Find_TESQuestTarget_BSScrapArrayAllocator_TESQuestTarget

// @f4 0x1405e6d70  bscore/bstarrayalg.h:220
namespace ns_Find_TESQuestTarget_BSTArrayHeapAllocator_TESQuestTarget {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_TESQuestTarget_BSTArrayHeapAllocator_TESQuestTarget(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESQuestTarget_BSTArrayHeapAllocator_TESQuestTarget

// @f4 0x1405e6dc0  bscore/bstarrayalg.h:197
namespace ns_Find_TESTopic {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_TESTopic(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESTopic

// @f4 0x1405e6e10  bscore/bstarrayalg.h:220
namespace ns_Find_TESTopic_BSTArrayHeapAllocator_TESTopic {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_TESTopic_BSTArrayHeapAllocator_TESTopic(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESTopic_BSTArrayHeapAllocator_TESTopic

// @f4 0x1405e6e60  bscore/bstarrayalg.h:197
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride4InlineOrHeapFromIndex(const uint32_t* fields, const uint32_t* key, uint32_t start) {
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < fields[4] && result == UINT32_MAX; ++i) {
        const uint32_t* data = (fields[0] & 0x80000000u) ? (fields + 2) : *reinterpret_cast<const uint32_t* const*>(fields + 2);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result;
}

// @f4 0x1405e6ec0  bscore/bstarrayalg.h:220
namespace ns_Find_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTSmallArrayHeapAllocator_4 {
struct SearchArray
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    union
    {
        uint32_t* heapEntries;
        uint32_t localEntries[2];
    };
    uint32_t count;
};

int Find_BSPointerHandle_4(SearchArray* arArray, const uint32_t& arValue)
{
    uint32_t count = arArray->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        uint32_t* entries;
        if (arArray->flags & 0x80000000u)
            entries = arArray->localEntries;
        else
            entries = arArray->heapEntries;
        if (entries[i] == arValue)
            found = (int)i;
    }
    return found;
}
}   // namespace ns_Find_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTSmallArrayHeapAllocator_4

// @f4 0x1405e6f20  bscore/bstarrayalg.h:197
namespace ns_Find_BGSInstancedQuestObjective_ArrayEqualFunctor {
extern "C" bool BGSInstancedQuestObjective_operator_eq(void* self, void* key);

struct Cls {
    void* data;
    uint64_t unk08;
    uint32_t count;
};

extern "C" uint32_t Find_BGSInstancedQuestObjective_ArrayEqualFunctor(Cls* arArray, void* arValue, uint32_t aiStartIndex)
{
    uint32_t count = arArray->count;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = aiStartIndex;
    while (i < count && idx == 0xFFFFFFFF) {
        if (BGSInstancedQuestObjective_operator_eq(static_cast<uint8_t*>(arArray->data) + (static_cast<uint64_t>(i) << 4), arValue)) {
            idx = i;
        }
        ++i;
    }
    return idx;
}
}   // namespace ns_Find_BGSInstancedQuestObjective_ArrayEqualFunctor

// @f4 0x1405e6f90  bscore/bstarrayalg.h:220
namespace ns_Find_BGSInstancedQuestObjective_BSTArray {
struct Elem {
	uint64_t a;
	uint64_t b;
};

bool BGSInstancedQuestObjective_operator_eq(Elem* elem, void* key);

struct Array {
	Elem* data;
	uint32_t pad8;
	uint32_t padc;
	uint32_t size;

	int Find_BGSInstancedQuestObjective_BSTArray(void* key);
};

int Array::Find_BGSInstancedQuestObjective_BSTArray(void* arValue)
{
	int found = -1;
	uint32_t n = size;
	for (uint32_t i = 0; i < n && found == -1; ++i) {
		if (BGSInstancedQuestObjective_operator_eq(&data[i], arValue))
			found = i;
	}
	return found;
}
}   // namespace ns_Find_BGSInstancedQuestObjective_BSTArray

// @f4 0x1405e7000  bscore/bstarrayalg.inl:262
// BGSQuestObjective  // src: PDB 1.10.155
struct QuestObjective
{
    char padding[0x1c];
    uint16_t usIndex;   // 0x1c
};

// Compares two objectives by their sort index.  A missing side sorts equal.
static inline int CompareQuestObjective(const QuestObjective* a, const QuestObjective* b)
{
    if (!a || !b) return 0;
    if (a->usIndex < b->usIndex) return -1;
    if (a->usIndex > b->usIndex) return 1;
    return 0;
}

// BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>  // src: PDB 1.10.155
class QuestObjectiveArray
{
public:
    // FindFirstGreaterEqualSorted  // src: PDB 1.10.155
    int FindFirstGreaterEqual(const QuestObjective* const* value);

    QuestObjective** data;      // 0x00
    uint32_t capacity;                    // 0x08
    uint32_t padding0C;
    BSTArrayBase base;                    // 0x10
};

int QuestObjectiveArray::FindFirstGreaterEqual(const QuestObjective* const* value)
{
    uint32_t iSize = base.size;
    int found = -1;
    int low = 0;
    if (iSize != 0)
    {
        int high = (int)iSize - 1;
        if (high < 0)
            goto return_low;
        bool done = false;
        while (!done)
        {
            if (found != -1)
                return found;
            uint32_t mid = low + ((high - low) >> 1);
            int c = CompareQuestObjective(*value, data[mid]);
            if (c < 0)
                high = mid - 1;
            else if (c > 0)
                low = mid + 1;
            else
                found = mid;
            if (low > high)
                done = true;
        }
    }
    if (found != -1)
        return found;
return_low:
    return low;
}

// @f4 0x1405e70a0  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_BGSQuestObjective_lambda_c44eb92c_bool {
// src: PC_PDB_2019 0x1405e70a0
// FindFirstGreaterEqualSorted<BGSQuestObjective*, lambda, BSTArrayHeapAllocator, BGSQuestObjective*>
// (Shared/TESForms/Character/TESQuest.cpp): binary search of a quest's objectives sorted by index; returns the index
// of an equal item (and sets arbFoundExact) or the index the value would be inserted at.

// src: PC_PDB_2019 (BGSQuestObjective, reduced)
class TESQuest;

// src: PC_PDB_2019 (BSTArray<T, Allocator>, reduced)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

// The shared binary-search core, inlined into every FindFirstGreaterEqualSorted instance.
template <class T, class Func, class Allocator, class V>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const V& arValue, const Func& arFunctor,
    bool& arbFoundExact)
{
    arbFoundExact = false;
    int iCount = arArray.size;
    int iFound = -1;
    int iLow = 0;
    if (iCount == 0)
        return iLow;

    int iHigh = iCount - 1;
    while (iLow <= iHigh && iFound == -1) {
        int iMid = iLow + ((iHigh - iLow) >> 1);
        int iResult = arFunctor(arValue, arArray[iMid]);
        if (iResult > 0) {
            iLow = iMid + 1;
        } else if (iResult < 0) {
            iHigh = iMid - 1;
        } else {
            iFound = iMid;
            arbFoundExact = true;
        }
    }
    if (iFound != -1)
        return iFound;
    return iLow;
}

// The sorting lambda of TESQuest's objective list: orders objectives by their index.
struct QuestObjectiveIndexCompare
{
    int operator()(BGSQuestObjective* apLeft, BGSQuestObjective* apRight) const
    {
        if (apLeft && apRight) {
            if (apLeft->usIndex < apRight->usIndex)
                return -1;
            if (apLeft->usIndex > apRight->usIndex)
                return 1;
        }
        return 0;
    }
};

template <class T, class Func, class Allocator, class V>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const V& arValue, const Func& arFunctor,
    bool& arbFoundExact)
{
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}

template unsigned int FindFirstGreaterEqualSorted<BGSQuestObjective*, QuestObjectiveIndexCompare, BSTArrayHeapAllocator,
    BGSQuestObjective*>(const BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>& arArray,
    BGSQuestObjective* const& arValue, const QuestObjectiveIndexCompare& arFunctor, bool& arbFoundExact);
}   // namespace ns_FindFirstGreaterEqualSorted_BGSQuestObjective_lambda_c44eb92c_bool

// @f4 0x1405e7280  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_SharedConditionCache {
class MemoryManager {
public:
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* manager, uint32_t* state);

    template <class T>
    friend struct HeapObject;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Class operator delete through the game's memory manager.
template <class T>
struct HeapObject {
    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(memory, false);
    }
};

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };

    template <class T>
    struct ArrayElementDeleter {
        ForEachResult operator()(T*& element) const
        {
            delete element;
            return kContinue;
        }
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin()
    {
        T* first = 0;
        if (size)
            first = static_cast<T*>(this->data);
        return first;
    }
    T* end() { return size == 0 ? 0 : static_cast<T*>(this->data) + size; }

    void Destroy()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace {
    class SharedConditionCache : public HeapObject<SharedConditionCache> {
    public:
        ~SharedConditionCache()
        {
            conditions.Destroy();
            forms.Destroy();
        }

        void* owner;
        BSTArray<void*, BSTArrayHeapAllocator> forms;
        BSTArray<void*, BSTArrayHeapAllocator> conditions;
    };
}

// src: PC_PDB_2019 0x1405e7280
template <>
template <>
BSContainer::ForEachResult BSTArray<SharedConditionCache*, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<SharedConditionCache> >(BSContainer::ArrayElementDeleter<SharedConditionCache>& functor)
{
    for (SharedConditionCache*& element : *this) {
        if (functor(element) != BSContainer::kContinue)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_ForEach_SharedConditionCache

// @f4 0x1405e7380  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_BGSQuestInstanceText_ArrayElementDeleter {
// BSTArray_ForEach_BGSQuestInstanceText_ArrayElementDeleter: destroys every item an array points to with BGSQuestInstanceText_dtor and returns its memory to the heap;
// empty slots are passed over. Returns 1. The array and its items are private stand-ins; MemoryManager::Deallocate is
// bound by name.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class Item;

void BGSQuestInstanceText_dtor(Item* item);

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_ForEach_BGSQuestInstanceText_ArrayElementDeleter(ItemArray* items)
{
    for (Item* item : *items)
    {
        if (item)
        {
            BGSQuestInstanceText_dtor(item);
            GetMemoryManager().Deallocate(item, false);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_BGSQuestInstanceText_ArrayElementDeleter

// @f4 0x1405e7410  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_BGSQuestObjective {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

// Stand-in for the element type; its destructor is BGSQuestObjective_dtor.
class Element_BGSQuestObjective_dtor
{
public:
    ~Element_BGSQuestObjective_dtor() throw();

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
    }

    char data[8];
};

struct List
{
    Element_BGSQuestObjective_dtor** data;   // 0x00
    uint32_t capacity;              // 0x08
    uint32_t pad0c;
    uint32_t size;                  // 0x10

    Element_BGSQuestObjective_dtor** begin() { return size == 0 ? 0 : data; }
    Element_BGSQuestObjective_dtor** end() { return size == 0 ? 0 : data + size; }
};

int BSTArray_ForEach_BGSQuestObjective(List* list)
{
    Element_BGSQuestObjective_dtor** it = list->begin();
    Element_BGSQuestObjective_dtor** last = list->end();
    for (; it != last; ++it)
    {
        Element_BGSQuestObjective_dtor* e = *it;
        if (e)
            delete e;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_BGSQuestObjective

// @f4 0x1405e74a0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_TESQuestStage {
// BSTArray_ForEach_TESQuestStage: destroys every item an array points to with TESQuestStage_dtor and returns its memory to the heap;
// empty slots are passed over. Returns 1. The array and its items are private stand-ins; MemoryManager::Deallocate is
// bound by name.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class Item;

void TESQuestStage_dtor(Item* item);

struct ItemArray
{
    bool empty() const { return base.size == 0; }
    Item** begin() { return empty() ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return empty() ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_ForEach_TESQuestStage(ItemArray* items)
{
    for (Item* item : *items)
    {
        if (item)
        {
            TESQuestStage_dtor(item);
            GetMemoryManager().Deallocate(item, false);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_TESQuestStage

// @f4 0x1405e7530  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_ActorDialogueChecker {
// A 32-bit object handle (copied by value).
class Handle
{
public:
    Handle(const Handle& other) : value(other.value) {}

    uint32_t value;
};

int ActorDialogueChecker_operator_call(void* visitor, Handle handle);

struct HandleArray
{
    Handle* data;     // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0C;
    uint32_t size;              // 0x10

    Handle* begin() { return size == 0 ? 0 : data; }
    Handle* end() { return size == 0 ? 0 : data + size; }
};

// Visits every handle; stops at the first result other than 1 and returns it.
int BSTArray_ForEach_ActorDialogueChecker(HandleArray* handles, void* functor)
{
    Handle* it = handles->begin();
    Handle* last = handles->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = ActorDialogueChecker_operator_call(functor, *it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_ActorDialogueChecker

// @f4 0x1405e75b0  bscore/BSTArray.h:688
namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_FindForceIntoFunc {
namespace BSContainer {
enum ForEachResult {
    Stop = 0,
    Continue = 1
};
}

namespace BSCRC32 {
void GenerateCRC(uint32_t& aOutCrc, uint64_t aKey, uint32_t aSeed);
}

class BGSBaseAlias;

struct AliasIdEntry {
    BGSBaseAlias* pKey;
    int32_t iValue;
    uint32_t uiPad0C;
    AliasIdEntry* pNext;
};

struct AliasIdMap {
    uint32_t uiPad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    AliasIdEntry* pSentinel;
    uint64_t uiPad18;
    AliasIdEntry* pEntries;

    AliasIdEntry* FindEntryInChain(AliasIdEntry* apEntry, BGSBaseAlias* aKey) const {
        AliasIdEntry* pResult = 0;
        AliasIdEntry* pEnd = pSentinel;
        do {
            if (apEntry->pKey == aKey) {
                pResult = apEntry;
                break;
            }
            apEntry = apEntry->pNext;
        } while (apEntry != 0 && apEntry != pEnd);
        return pResult;
    }

    bool GetAt(BGSBaseAlias* aKey, int32_t& arValue) const {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<uint64_t>(aKey), 0);
        AliasIdEntry* pBucket = pEntries ? &pEntries[uiHash & (uiSize - 1)] : 0;
        AliasIdEntry* pFound = 0;
        if (pBucket && pBucket->pNext != 0) {
            pFound = FindEntryInChain(pBucket, aKey);
        }
        if (pFound) {
            arValue = pFound->iValue;
            return true;
        }
        return false;
    }
};

extern AliasIdMap BGSBaseAlias_AllForceIntoMap_at_8;

namespace {
class FindForceIntoFunc {
public:
    bool bFound;
    int32_t iTargetValue;
};
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct const_iterator {
        const T* pCurrent;

        explicit const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}

        const T& operator*() const {
            return *pCurrent;
        }

        const_iterator& operator++() {
            ++pCurrent;
            return *this;
        }

        bool operator!=(const const_iterator& arOther) const {
            return pCurrent != arOther.pCurrent;
        }
    };

    const_iterator begin() const {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(data));
    }

    const_iterator end() const {
        return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size);
    }

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor) const;
};

// src: PC_PDB_2019 0x1405e75b0
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>::ForEach<FindForceIntoFunc>(FindForceIntoFunc& functor) const {
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    const_iterator it = begin();
    const_iterator itEnd = end();
    while (it != itEnd) {
        BGSBaseAlias* pAlias = *it;
        if (pAlias) {
            int32_t iAliasId = -1;
            BGSBaseAlias_AllForceIntoMap_at_8.GetAt(pAlias, iAliasId);
            if (iAliasId == functor.iTargetValue) {
                functor.bFound = true;
            }
        }
        eResult = functor.bFound ? BSContainer::Stop : BSContainer::Continue;
        if (eResult != BSContainer::Continue) {
            break;
        }
        ++it;
    }
    return eResult;
}
}   // namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_FindForceIntoFunc

// @f4 0x1405e76a0  bscore/BSTArray.h:676
namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_SetForcedIntoFunc {
// addr: 0x1405e76a0

// BSTArray<BGSBaseAlias*,BSTArrayHeapAllocator>::ForEach<`anonymous namespace'::SetForcedIntoFunc>
// src: public symbol PC_PDB_2019 0x1405e76a0
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }


struct LocalFindForceIntoFunc
{
    bool bFound;
    unsigned int uiAliasID;
};

struct AliasArray
{
    BGSBaseAlias** pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
    unsigned int pad14;

    BGSBaseAlias* const* begin() const { return uiSize == 0 ? NULL : pData; }
    BGSBaseAlias* const* end() const { return uiSize == 0 ? NULL : pData + uiSize; }

    BSContainer::ForEachResult BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_FindForceIntoFunc(LocalFindForceIntoFunc& functor); // ForEach<FindForceIntoFunc>
};

struct TESQuest
{
    char pad[0x70];
    AliasArray pAliasesA; // +0x70
};

struct SetForcedIntoFunc
{
    TESQuest* pQuest;
    BSContainer::ForEachResult operator()(BGSBaseAlias* apAlias)
    {
        LocalFindForceIntoFunc kFind = { false, apAlias->uiAliasID };
        pQuest->pAliasesA.BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_FindForceIntoFunc(kFind);
        if (kFind.bFound)
            apAlias->uiFlags |= 0x800;
        else
            apAlias->uiFlags &= ~0x800u;
        return BSContainer::kContinue;
    }
};

struct AliasArrayOwner : AliasArray
{
    struct iterator
    {
        BGSBaseAlias** p;
        BGSBaseAlias*& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(BGSBaseAlias** o) const { return p != o; }
    };
    iterator begin() { iterator r; r.p = uiSize == 0 ? 0 : pData; return r; }
    BGSBaseAlias** end() { return uiSize == 0 ? 0 : pData + uiSize; }
    BSContainer::ForEachResult BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_SetForcedIntoFunc(SetForcedIntoFunc& functor);
};

BSContainer::ForEachResult AliasArrayOwner::BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_SetForcedIntoFunc(SetForcedIntoFunc& functor)
{
    iterator it = begin();
    BGSBaseAlias** itEnd = end();
    for (; it != itEnd; ++it)
        functor(*it);
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_SetForcedIntoFunc

// @f4 0x1405e7740  bscore/BSTArray.h:676
namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_TextDataClearFunc {
struct Item;
struct Context;

uint32_t TextDataClearFunc_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_TextDataClearFunc(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = TextDataClearFunc_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_TextDataClearFunc

// @f4 0x1405e77c0  bscore/BSTArray.h:700
namespace ns_BSTArray_TESTopic_BSTArrayHeapAllocator_ForEach_lambda_2c8a76c0 {
// addr: 0x1405e77c0
// src: public symbol PC_PDB_2019 0x1405e77c0
// BSTArray<TESTopic*>::ForEach with the lambda that reloads every info of a topic


class TESFileArray;

// BGSSaveLoadGame::LoadForm
bool BGSSaveLoadGame_LoadForm(BGSSaveLoadGame* apSaveLoad, TESTopicInfo* apForm);

extern BGSSaveLoadGame* pSaveLoadGame;

struct LocalTESTopic
{
    char pad00[0x50];
    TESTopicInfo** ppTopicInfos;     // 0x50
    char pad58[0x8];
    uint32_t uiInfoCount;       // 0x60
};

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

// captures of the lambda: the result of the enclosing iteration
struct ReloadInfosLambda
{
    ForEachResult* pResult;

    // reloads one info and clears its changed flag; always asks to continue
    static ForEachResult Reload(TESTopicInfo* pInfo)
    {
        BGSSaveLoadGame_LoadForm(pSaveLoadGame, pInfo);
        pInfo->iFormFlags &= 0xffdfffff;
        return kContinue;
    }
    ForEachResult operator()(LocalTESTopic* apTopic) const
    {
        ForEachResult e = kContinue;
        for (uint32_t i = 0; e == kContinue && i < apTopic->uiInfoCount; ++i)
        {
            TESTopicInfo* pInfo = apTopic->ppTopicInfos[i];
            e = Reload(pInfo);
        }
        *pResult = kContinue;
        return *pResult;
    }
};

struct TopicArray : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator
    {
        LocalTESTopic** p;
        LocalTESTopic*& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(LocalTESTopic** o) const { return p != o; }
    };
    iterator begin() { iterator r; r.p = size == 0 ? 0 : static_cast<LocalTESTopic**>(data); return r; }
    LocalTESTopic** end() { return size == 0 ? 0 : static_cast<LocalTESTopic**>(data) + size; }

    ForEachResult BSTArray_TESTopic_BSTArrayHeapAllocator_ForEach_lambda_2c8a76c0(ReloadInfosLambda& arFunctor);
};

ForEachResult TopicArray::BSTArray_TESTopic_BSTArrayHeapAllocator_ForEach_lambda_2c8a76c0(ReloadInfosLambda& functor)
{
    ForEachResult eResult = kContinue;
    iterator it = begin();
    LocalTESTopic** itEnd = end();
    for (; it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_TESTopic_BSTArrayHeapAllocator_ForEach_lambda_2c8a76c0

// @f4 0x1405e7940  bscore/BSTArray.h:700
namespace ns_BSTArray_BGSScene_BSTArrayHeapAllocator_ForEach_lambda_47d8dd0d {
// An element of the list: a flags word at +0x10.
struct FlaggedItem5e7940
{
	void*     unk00;    // 00
	void*     unk08;    // 08
	uint32_t  m_flags;  // 10
};

extern void* pSaveLoadGame;

// Hands one element to the manager held in pSaveLoadGame.
void BGSSaveLoadGame_LoadForm(void* a_manager, FlaggedItem5e7940* a_item);

// An array of element pointers (data +0, capacity +8, count +0x10).
struct FlaggedList5e7940
{
	FlaggedItem5e7940** m_data;      // 00
	uint32_t            m_capacity;  // 08
	uint32_t            unk0C;       // 0C
	uint32_t            m_size;      // 10

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	struct iterator
	{
		FlaggedItem5e7940** m_pos;

		iterator(FlaggedItem5e7940** a_pos) : m_pos(a_pos) {}
		FlaggedItem5e7940*& operator*() const { return *m_pos; }
		iterator& operator++() { ++m_pos; return *this; }
		bool operator!=(const iterator& a_other) const { return m_pos != a_other.m_pos; }
	};

	iterator begin() { return iterator(empty() ? 0 : m_data); }
	iterator end() { return iterator(empty() ? 0 : m_data + m_size); }

	int BSTArray_BGSScene_BSTArrayHeapAllocator_ForEach_lambda_47d8dd0d();
};

// Hands every element to the manager, then clears flag bit 21 on it; always returns 1.
int FlaggedList5e7940::BSTArray_BGSScene_BSTArrayHeapAllocator_ForEach_lambda_47d8dd0d()
{
	for (FlaggedItem5e7940* item : *this) {
		BGSSaveLoadGame_LoadForm(pSaveLoadGame, item);
		item->m_flags &= ~0x200000u;
	}
	return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BGSScene_BSTArrayHeapAllocator_ForEach_lambda_47d8dd0d

// @f4 0x1405e79b0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_4914e3c5 {
struct Entry
{
    void* object;
    uint32_t id;
    uint32_t unk0C;
};

struct SpecialRefData
{
    void* pType;
    uint32_t id;
    uint32_t RefData_iParentSpaceID;
    uint32_t RefData_uiCellKey;
};

struct UnloadedRefData
{
    uint32_t id;
    uint32_t iParentSpaceID;
    uint32_t uiCellKey;
};

struct FindUnloadedDataForSpecialRefVisitor
{
    UnloadedRefData* pFoundData;
    uint32_t id;
};

struct FindVisitor
{
    SpecialRefData* state;
    int* result;
    FindUnloadedDataForSpecialRefVisitor* target;

    int operator()(Entry& entry) const
    {
        state->pType = entry.object;
        state->id = entry.id;
        SpecialRefData* current = state;
        FindUnloadedDataForSpecialRefVisitor* wanted = target;
        int visit = 1;
        if (current->id == wanted->id)
        {
            UnloadedRefData* found = wanted->pFoundData;
            found->id = current->id;
            found->iParentSpaceID = current->RefData_iParentSpaceID;
            found->uiCellKey = current->RefData_uiCellKey;
            visit = 0;
        }
        *result = visit;
        return *result;
    }
};

struct EntryArray
{
    Entry* data;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;

    Entry* begin() { return size == 0 ? 0 : data; }
    Entry* end() { return size == 0 ? 0 : data + size; }

    int BSTArray_ForEach_lambda_4914e3c5(FindVisitor& visitor);
};

int EntryArray::BSTArray_ForEach_lambda_4914e3c5(FindVisitor& functor)
{
    int result = 1;
    for (Entry& entry : *this)
    {
        result = functor(entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_4914e3c5

// @f4 0x1405e7a50  bscore/BSTArray.h:700
namespace ns_BSTArray_BGSScene_BSTArrayHeapAllocator_ForEach_lambda_4b461259 {
extern "C" void BGSSaveLoadGame_UnloadForm(void* object, void* element, uint32_t flags);

extern void* pSaveLoadGame;

class ItemArray
{
public:
    void** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t BSTArray_BGSScene_BSTArrayHeapAllocator_ForEach_lambda_4b461259(ItemArray* array)
{
    void** current = array->count == 0 ? 0 : array->items;
    void** end = array->count == 0 ? 0 : array->items + array->count;
    for (; current != end; ++current)
        BGSSaveLoadGame_UnloadForm(pSaveLoadGame, *current, 0);
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BGSScene_BSTArrayHeapAllocator_ForEach_lambda_4b461259

// @f4 0x1405e7ad0  bscore/BSTArray.h:700
namespace ns_BSTArray_BGSScene_BSTArrayHeapAllocator_ForEach_lambda_64fa20a5 {
// An element of the list: a flags word at +0x10.
struct FlaggedItem5e7ad0
{
	void*     unk00;    // 00
	void*     unk08;    // 08
	uint32_t  m_flags;  // 10
};

extern void* pSaveLoadGame;

// Hands one element to the manager held in pSaveLoadGame.
void BGSSaveLoadGame_LoadForm(void* a_manager, FlaggedItem5e7ad0* a_item);

// An array of element pointers (data +0, capacity +8, count +0x10).
struct FlaggedList5e7ad0
{
	FlaggedItem5e7ad0** m_data;      // 00
	uint32_t            m_capacity;  // 08
	uint32_t            unk0C;       // 0C
	uint32_t            m_size;      // 10

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	struct iterator
	{
		FlaggedItem5e7ad0** m_pos;

		iterator(FlaggedItem5e7ad0** a_pos) : m_pos(a_pos) {}
		FlaggedItem5e7ad0*& operator*() const { return *m_pos; }
		iterator& operator++() { ++m_pos; return *this; }
		bool operator!=(const iterator& a_other) const { return m_pos != a_other.m_pos; }
	};

	iterator begin() { return iterator(empty() ? 0 : m_data); }
	iterator end() { return iterator(empty() ? 0 : m_data + m_size); }

	int BSTArray_BGSScene_BSTArrayHeapAllocator_ForEach_lambda_64fa20a5();
};

// Hands every element to the manager, then clears flag bit 21 on it; always returns 1.
int FlaggedList5e7ad0::BSTArray_BGSScene_BSTArrayHeapAllocator_ForEach_lambda_64fa20a5()
{
	for (FlaggedItem5e7ad0* item : *this) {
		BGSSaveLoadGame_LoadForm(pSaveLoadGame, item);
		item->m_flags &= ~0x200000u;
	}
	return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BGSScene_BSTArrayHeapAllocator_ForEach_lambda_64fa20a5

// @f4 0x1405e7b40  bscore/BSTArray.h:700
namespace ns_BSTArray_TESTopic_BSTArrayHeapAllocator_ForEach_lambda_72ddcbe0 {
// addr: 0x1405e77c0
// src: public symbol PC_PDB_2019 0x1405e77c0
// BSTArray<TESTopic*>::ForEach with the lambda that reloads every info of a topic


class TESFileArray;

// BGSSaveLoadGame::LoadForm
bool BGSSaveLoadGame_LoadForm(BGSSaveLoadGame* apSaveLoad, TESTopicInfo* apForm);

extern BGSSaveLoadGame* pSaveLoadGame;

struct LocalTESTopic
{
    char pad00[0x50];
    TESTopicInfo** ppTopicInfos;     // 0x50
    char pad58[0x8];
    uint32_t uiInfoCount;       // 0x60
};

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

// captures of the lambda: the result of the enclosing iteration
struct ReloadInfosLambda
{
    ForEachResult* pResult;

    // reloads one info and clears its changed flag; always asks to continue
    static ForEachResult Reload(TESTopicInfo* pInfo)
    {
        BGSSaveLoadGame_LoadForm(pSaveLoadGame, pInfo);
        pInfo->iFormFlags &= 0xffdfffff;
        return kContinue;
    }
    ForEachResult operator()(LocalTESTopic* apTopic) const
    {
        ForEachResult e = kContinue;
        for (uint32_t i = 0; e == kContinue && i < apTopic->uiInfoCount; ++i)
        {
            TESTopicInfo* pInfo = apTopic->ppTopicInfos[i];
            e = Reload(pInfo);
        }
        *pResult = kContinue;
        return *pResult;
    }
};

struct TopicArray : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator
    {
        LocalTESTopic** p;
        LocalTESTopic*& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(LocalTESTopic** o) const { return p != o; }
    };
    iterator begin() { iterator r; r.p = size == 0 ? 0 : static_cast<LocalTESTopic**>(data); return r; }
    LocalTESTopic** end() { return size == 0 ? 0 : static_cast<LocalTESTopic**>(data) + size; }

    ForEachResult BSTArray_TESTopic_BSTArrayHeapAllocator_ForEach_lambda_72ddcbe0(ReloadInfosLambda& arFunctor);
};

ForEachResult TopicArray::BSTArray_TESTopic_BSTArrayHeapAllocator_ForEach_lambda_72ddcbe0(ReloadInfosLambda& functor)
{
    ForEachResult eResult = kContinue;
    iterator it = begin();
    LocalTESTopic** itEnd = end();
    for (; it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_TESTopic_BSTArrayHeapAllocator_ForEach_lambda_72ddcbe0

// @f4 0x1405e7c00  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_7f5663dd {
// BSTArray_ForEach_lambda_7f5663dd: hands each 32-bit value of a small array to TESQuest_lambda_7f5663dd_operator_call with the visitor, in order, and stops at
// the first answer other than 1 (go on), returning it; returns 1 when all are visited. The array keeps up to two
// values in place (the local flag in the top bit of its capacity) and more on the heap. The array uses include/
// BSTArray.h for its size; the allocator follows CommonLibF4's BSTSmallArrayHeapAllocator (BSTArray.h) and is a private
// stand-in until include/ has it; the visitor is in own words.

class IdVisitor;

uint32_t TESQuest_lambda_7f5663dd_operator_call(IdVisitor& visitor, const uint32_t& id);

// src: CommonLibF4 BSTArray.h (BSTSmallArrayHeapAllocator)
class BSTSmallArrayHeapAllocator
{
public:
    void* data() { return _local ? _stack : _heap; }

    uint32_t _capacity : 31;
    uint32_t _local : 1;
    union
    {
        void* _heap;
        uint8_t _stack[8];
    };
};

struct SmallIdArray
{
    uint32_t BSTArray_ForEach_lambda_7f5663dd(IdVisitor& visitor);

    bool empty() const { return base.size == 0; }
    uint32_t* begin() { return empty() ? 0 : static_cast<uint32_t*>(allocator.data()); }
    uint32_t* end() { return empty() ? 0 : static_cast<uint32_t*>(allocator.data()) + base.size; }

    BSTSmallArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t SmallIdArray::BSTArray_ForEach_lambda_7f5663dd(IdVisitor& functor)
{
    uint32_t result = 1;
    for (uint32_t id : *this)
    {
        result = TESQuest_lambda_7f5663dd_operator_call(functor, id);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_7f5663dd

// @f4 0x1405e7ca0  bscore/BSTArray.h:700
namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_lambda_8ecbb0c9 {
// The virtual slots the walk uses.  src: reasoned name
struct ItemVtable
{
    char pad0[0x38];
    void* (*m_pGetTarget)(void* aSelf);  // +0x38
};

// One item in the list.  src: reasoned name
struct Item
{
    ItemVtable* m_pVtable;      // +0x00
    char pad8[0x1C - 0x08];
    unsigned int m_uiFlags1C;   // +0x1C
};

// The list of items.  src: reasoned name
struct ItemList
{
    Item** m_pItems;           // +0x00
    char pad8[0x10 - 0x08];
    unsigned int m_uiCount;    // +0x10
};

// Applies the item's target to it.  src: reasoned name
extern "C" void BGSBaseAlias_LinkToAlias(Item* aItem, void* aTarget);

// A half-open range of item slots.  src: reasoned name
struct ItemRange
{
    Item** m_pFirst;  // +0x00
    Item** m_pLast;   // +0x08
};

// Builds the range, empty when the count is zero.  src: reasoned name
static __forceinline ItemRange GetRange(Item** aData, unsigned int aCount)
{
    ItemRange range;
    range.m_pFirst = NULL;
    range.m_pLast = NULL;
    if (aCount != 0)
    {
        range.m_pFirst = aData;
        range.m_pLast = aData + aCount;
    }
    return range;
}

// Updates every active item.
// src: reasoned name
int BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_lambda_8ecbb0c9(ItemList* self)
{
    Item** end = NULL;
    Item** it = NULL;
    if (self->m_uiCount)
        it = self->m_pItems;
    if (self->m_uiCount)
        end = self->m_pItems + self->m_uiCount;

    for (; it != end; ++it)
    {
        Item* item = *it;
        if (item == NULL)
            continue;
        unsigned char active = (unsigned char)(item->m_uiFlags1C >> 20);
        if ((active & 1) == 0)
            continue;
        void* target = item->m_pVtable->m_pGetTarget(item);
        if (target != NULL)
            BGSBaseAlias_LinkToAlias(item, target);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_lambda_8ecbb0c9

// @f4 0x1405e7d90  bscore/BSTArray.h:700
namespace ns_BSTArray_ForEach_lambda_662347f5 {
struct Entry {
    void* key;
    void* value;
};

struct Converter;
void* ExtraLinkedRef_GetReferenceFromData(Converter* converter, const Entry* entry, bool flag);

class CheckRefAgainstConditionsFunc {
public:
    virtual void v00();
    virtual uint32_t Visit(void* key, void* converted);
};

struct VisitContext {
    CheckRefAgainstConditionsFunc* visitor;
    Converter* converter;
    const bool* flag;
};

struct EntryArray {
    __forceinline Entry* Data() {
        return (capacityFlags & 0x80000000) ? reinterpret_cast<Entry*>(&storage) : storage.heap;
    }
    __forceinline Entry* begin() {
        return size == 0 ? 0 : Data();
    }
    __forceinline Entry* end() {
        return size == 0 ? 0 : Data() + size;
    }

    uint32_t BSTArray_ForEach_lambda_662347f5(VisitContext& context);

    uint32_t capacityFlags;
    uint32_t pad04;
    union {
        Entry* heap;
        uint8_t local[0x10];
    } storage;
    uint32_t size;
};

// Visits every entry until the visitor stops.
uint32_t EntryArray::BSTArray_ForEach_lambda_662347f5(VisitContext& functor) {
    Entry* it = begin();
    Entry* last = end();
    uint32_t result = 1;
    for (; it != last; ++it) {
        result = functor.visitor->Visit(it->key, ExtraLinkedRef_GetReferenceFromData(functor.converter, it, *functor.flag));
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_662347f5

// @f4 0x1405e7eb0  bscore/BSTArray.h:700
namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_lambda_b4b4c465 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BGSBaseAlias
{
public:
    virtual void Unk00();
    virtual void Load();
    virtual void InitItem();
    virtual void QType();
    virtual void QExternalQuest();
    virtual void ClearExternalQuest();
    virtual void UpdateFromExternalAlias();
    virtual BGSBaseAlias* GetLinkedAlias();

    bool LinksToAlias() const { return ((flags >> 20) & 1) != 0; }
    void LinkToAlias(BGSBaseAlias* alias);
    void UpdateLinkedAliases() const;

    void* owner;
    uint32_t aliasID;
    uint32_t pad14;
    uint32_t pad18;
    uint32_t flags;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* ptr) : current(ptr) {}
        T& operator*() const { return *current; }
        iterator& operator++()
        {
            ++current;
            return *this;
        }
        bool operator!=(const iterator& other) const { return current != other.current; }

        T* current;
    };

    iterator begin() { return iterator(size == 0 ? 0 : (T*)data); }
    iterator end() { return iterator(size == 0 ? 0 : (T*)data + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor);
};

// The per-alias step of TESQuest's alias linking: link each alias that wants it, then refresh its linked aliases.
struct LinkQuestAliasesFunctor
{
    BSContainer::ForEachResult operator()(BGSBaseAlias* alias) const
    {
        if (alias)
        {
            if (alias->LinksToAlias())
            {
                BGSBaseAlias* linked = alias->GetLinkedAlias();
                if (linked)
                    alias->LinkToAlias(linked);
            }
            alias->UpdateLinkedAliases();
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x1405e7eb0
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>::ForEach<LinkQuestAliasesFunctor>(const LinkQuestAliasesFunctor& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_lambda_b4b4c465

// @f4 0x1405e7f40  bscore/BSTArray.h:700
namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_lambda_b4f449ec {
class BGSBaseAlias
{
public:
    virtual void unknown000();
    virtual void Load();
    virtual void InitItem();
    virtual void QType();
    virtual void QExternalQuest();
    virtual void ClearExternalQuest();
    virtual void UpdateFromExternalAlias();
};

class ElementArray
{
public:
    uint32_t BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_lambda_b4f449ec();

    BGSBaseAlias** elements;
    uint8_t Load[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_lambda_b4f449ec()
{
    BGSBaseAlias** begin = count == 0 ? 0 : elements;
    BGSBaseAlias** end = count == 0 ? 0 : elements + count;
    for (BGSBaseAlias** element = begin; element != end; ++element)
    {
        BGSBaseAlias* item = *element;
        if (item)
            item->UpdateFromExternalAlias();
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_lambda_b4f449ec

// @f4 0x1405e7fa0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_2b5bf754 {
struct SpecialRefData
{
    uint64_t key;               // 0x00
    uint32_t value;             // 0x08
    uint32_t pad0c;
};

class SpecialRefDataArray
{
public:
    uint32_t Add(const SpecialRefData& data);
};

struct FindUnloadedSpecialRefsForRefTypeVisitor
{
    SpecialRefDataArray* pGoodDataArray; // 0x00
    uint64_t key;               // 0x08
    char pad10[8];
    uint8_t b0;                 // 0x18
    uint8_t b1;                 // 0x19
    uint8_t b2;                 // 0x1a
    uint8_t b3;                 // 0x1b
};

struct Visitor
{
    SpecialRefData* current;    // 0x00
    int* result;                // 0x08
    FindUnloadedSpecialRefsForRefTypeVisitor* filter;   // 0x10
};

bool TESQuest_CanRefBeAlias_SpecialRefData(SpecialRefData* data, uint8_t a, uint8_t b, uint8_t c, uint8_t d);

struct ElemArray
{
    SpecialRefData* data;       // 0x00
    uint32_t pad08[2];
    uint32_t size;              // 0x10

    SpecialRefData* begin() { return size == 0 ? 0 : data; }
    SpecialRefData* end() { return size == 0 ? 0 : data + size; }
};

int BSTArray_ForEach_lambda_2b5bf754(ElemArray* list, Visitor* functor)
{
    SpecialRefData* it = list->begin();
    SpecialRefData* last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        functor->current->key = it->key;
        functor->current->value = it->value;
        FindUnloadedSpecialRefsForRefTypeVisitor* f = functor->filter;
        SpecialRefData* cur = functor->current;
        if (cur->key == f->key && TESQuest_CanRefBeAlias_SpecialRefData(cur, f->b0, f->b1, f->b2, f->b3))
            f->pGoodDataArray->Add(*cur);
        *functor->result = 1;
        result = *functor->result;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_2b5bf754

// @f4 0x1405e8140  bscore/BSTArray.h:700
namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_lambda_cb75554c {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BGSBaseAlias;
void BGSBaseAlias_DetachFromAlias(BGSBaseAlias* self, BGSBaseAlias* alias);

class BGSBaseAlias
{
public:
    virtual void Unk00();
    virtual void Load();
    virtual void InitItem();
    virtual void QType();
    virtual void QExternalQuest();
    virtual void ClearExternalQuest();
    virtual void UpdateFromExternalAlias();
    virtual BGSBaseAlias* GetLinkedAlias();

    bool LinksToAlias() const { return ((flags >> 20) & 1) != 0; }
    void LinkToAlias(BGSBaseAlias* alias);
    void UpdateLinkedAliases() const;

    void* owner;
    uint32_t aliasID;
    uint32_t pad14;
    uint32_t pad18;
    uint32_t flags;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* ptr) : current(ptr) {}
        T& operator*() const { return *current; }
        iterator& operator++()
        {
            ++current;
            return *this;
        }
        bool operator!=(const iterator& other) const { return current != other.current; }

        T* current;
    };

    iterator begin() { return iterator(size == 0 ? 0 : (T*)data); }
    iterator end() { return iterator(size == 0 ? 0 : (T*)data + size); }

    template <class Functor>
    BSContainer::ForEachResult ForEach(const Functor& functor);
};

// The per-alias step of TESQuest's alias linking: link each alias that wants it, then refresh its linked aliases.
struct LinkQuestAliasesFunctor
{
    BSContainer::ForEachResult operator()(BGSBaseAlias* alias) const
    {
        if (alias)
        {
            if (alias->LinksToAlias())
            {
                BGSBaseAlias* linked = alias->GetLinkedAlias();
                if (linked)
                    BGSBaseAlias_DetachFromAlias(alias, linked);
            }
            alias->UpdateLinkedAliases();
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x1405e7eb0
template <>
template <>
BSContainer::ForEachResult BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>::ForEach<LinkQuestAliasesFunctor>(const LinkQuestAliasesFunctor& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ForEach_lambda_cb75554c

// @f4 0x1405e81e0  bscore/BSTArray.h:712
namespace ns_BSTArray_ForEach_lambda_efb4f767 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct NiRefObject;

struct Object
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
    int m10;
};

struct Object2
{
    int m0;
};

struct Object3
{
    uint8_t pad0[0x14];
    int m14;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
void* TESQuest_lambda_eee2d8e3_operator_call(void*, int);

int BSTArray_ForEach_lambda_efb4f767(Object* apArg1, Object4* functor)
{
    Object3* tmp;
    int tmp2;
    void* value2;
    if (apArg1->m10 == 0)
    {
        value2 = 0;
    }
    else
    {
        if ((apArg1->m0 & 0x80000000) != 0)
        {
            value2 = &apArg1->m8;
        }
        else
        {
            value2 = apArg1->m8;
        }
    }
    void* value4;
    if (apArg1->m10 == 0)
    {
        value4 = 0;
    }
    else
    {
        void* value3;
        if ((apArg1->m0 & 0x80000000) != 0)
        {
            value3 = &apArg1->m8;
        }
        else
        {
            value3 = apArg1->m8;
        }
        value4 = (uint8_t*)value3 + ((unsigned __int64)(unsigned int)apArg1->m10) * 4;
    }
    Object2* value15 = (Object2*)value2;
    if (value2 != value4)
    {
        Object2* cur = (Object2*)value2;
        void* value14;
        do
        {
            tmp2 = cur->m0;
            tmp = 0;
            BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&tmp2, &tmp);
            value14 = tmp;
            if (tmp != 0)
            {
                Object5* value9 = (Object5*)tmp;
                TESQuest_lambda_eee2d8e3_operator_call(functor->m0, tmp->m14);
                NiRefObject* sub = (NiRefObject*)&value9->m20;
                long result3 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
                if (((result3 - 1) & 0x3ff) == 0)
                {
                    sub->DeleteThis();
                }
                value14 = value9;
            }
            cur = (Object2*)((uint8_t*)cur + 0x4);
        } while (((void*)(cur)) != value4);
        value15 = cur;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_lambda_efb4f767

// @f4 0x1405e82b0  bscore/BSTArray.h:700
namespace ns_BSTArray_BGSScene_BSTArrayHeapAllocator_ForEach_lambda_f52152e5 {
struct Item {
    uint8_t pad0[0x28];
    uint8_t flags;
    uint8_t pad29[0x8f];
    uint32_t value;
};

struct Context {
    uint8_t pad0[0x1e0];
    uint32_t count;
};

struct Group {
    Item** items;
    uint32_t pad8;
    uint32_t padc;
    uint32_t count;
};

extern Context* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;

void BGSScene_StartOrEndScene(Item* item);

int BSTArray_BGSScene_BSTArrayHeapAllocator_ForEach_lambda_f52152e5(Group* self)
{
    Item** it = 0;
    if (self->count != 0) {
        it = self->items;
    }
    Item** end = 0;
    if (self->count != 0) {
        end = self->items + self->count;
    }
    for (; it != end; ++it) {
        Item* item = *it;
        if (item && (item->flags & 1)) {
            Context* ctx = BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
            if (ctx->count <= 0 || ((uint8_t)(item->value >> 8) & 1)) {
                BGSScene_StartOrEndScene(item);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BGSScene_BSTArrayHeapAllocator_ForEach_lambda_f52152e5

// @f4 0x1405e8320  bscore/BSTArray.h:712
namespace ns_BSTArray_TESTopic_BSTArrayHeapAllocator_ForEach_lambda_f5e8f026 {
// addr: 0x1405e77c0
// src: public symbol PC_PDB_2019 0x1405e77c0
// BSTArray<TESTopic*>::ForEach with the lambda that reloads every info of a topic


class TESFileArray;

// BGSSaveLoadGame::LoadForm
bool BGSSaveLoadGame_LoadForm(BGSSaveLoadGame* apSaveLoad, TESTopicInfo* apForm);

extern BGSSaveLoadGame* pSaveLoadGame;

struct LocalTESTopic
{
    char pad00[0x50];
    TESTopicInfo** ppTopicInfos;     // 0x50
    char pad58[0x8];
    uint32_t uiInfoCount;       // 0x60
};

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

// captures of the lambda: the result of the enclosing iteration
struct ReloadInfosLambda
{
    ForEachResult* pResult;

    // reloads one info and clears its changed flag; always asks to continue
    static ForEachResult Reload(TESTopicInfo* pInfo)
    {
        BGSSaveLoadGame_LoadForm(pSaveLoadGame, pInfo);
        pInfo->iFormFlags &= 0xffdfffff;
        return kContinue;
    }
    ForEachResult operator()(LocalTESTopic* apTopic) const
    {
        ForEachResult e = kContinue;
        for (uint32_t i = 0; e == kContinue && i < apTopic->uiInfoCount; ++i)
        {
            TESTopicInfo* pInfo = apTopic->ppTopicInfos[i];
            e = Reload(pInfo);
        }
        *pResult = kContinue;
        return *pResult;
    }
};

struct TopicArray : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator
    {
        LocalTESTopic** p;
        LocalTESTopic*& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(LocalTESTopic** o) const { return p != o; }
    };
    iterator begin() { iterator r; r.p = size == 0 ? 0 : static_cast<LocalTESTopic**>(data); return r; }
    LocalTESTopic** end() { return size == 0 ? 0 : static_cast<LocalTESTopic**>(data) + size; }

    ForEachResult BSTArray_TESTopic_BSTArrayHeapAllocator_ForEach_lambda_f5e8f026(ReloadInfosLambda& arFunctor);
};

ForEachResult TopicArray::BSTArray_TESTopic_BSTArrayHeapAllocator_ForEach_lambda_f5e8f026(ReloadInfosLambda& functor)
{
    ForEachResult eResult = kContinue;
    iterator it = begin();
    LocalTESTopic** itEnd = end();
    for (; it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_TESTopic_BSTArrayHeapAllocator_ForEach_lambda_f5e8f026

// @f4 0x1405e83e0  bscore/BSTArray.h:700
namespace ns_BSTArray_TESTopic_BSTArrayHeapAllocator_ForEach_lambda_fc6c46d6 {
// src: PC_PDB_2019 0x1405e83e0
// Shared/TESForms/Character/TESQuest.cpp
//
// BSTArray<TESTopic*,BSTArrayHeapAllocator>::ForEach<lambda>: walks the
// quest's topic array and releases and deletes every topic.

namespace BSContainer
{
    enum ForEachResult : int
    {
        kStop = 0,
        kContinue = 1
    };
}



class TESDataHandler
{
public:
    void ReleaseForm(TESForm* form);
};


class TESQuest;

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

struct Releaser
{
    BSContainer::ForEachResult operator()(TESTopic* pTopic) const
    {
        if (pTopic)
        {
            BSTSingletonSDMBase_pinstanceS_TESDataHandler->ReleaseForm(pTopic);
            pTopic->pOwnerQuest = 0;
            delete pTopic;
        }
        return BSContainer::kContinue;
    }
};

template <class T>
class TopicArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool empty() const { return size == 0; }
    T** begin() const { return empty() ? 0 : (T**)data; }
    T** end() const { return empty() ? 0 : (T**)data + size; }
};

BSContainer::ForEachResult BSTArray_TESTopic_BSTArrayHeapAllocator_ForEach_lambda_fc6c46d6(TopicArray<TESTopic> const* apArray, Releaser const& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    TESTopic** pBegin = apArray->begin();
    TESTopic** pEnd = apArray->end();
    for (; pBegin != pEnd; ++pBegin)
    {
        eResult = functor(*pBegin);
        if (eResult != BSContainer::kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_TESTopic_BSTArrayHeapAllocator_ForEach_lambda_fc6c46d6

// @f4 0x1405e8470  bscore/BSTArray.h:712
namespace ns_BSTArray_TESTopic_BSTArrayHeapAllocator_ForEach_lambda_fe8e86d2 {
// addr: 0x1405e77c0
// src: public symbol PC_PDB_2019 0x1405e77c0
// BSTArray<TESTopic*>::ForEach with the lambda that reloads every info of a topic


class TESFileArray;

// BGSSaveLoadGame::LoadForm
bool BGSSaveLoadGame_LoadForm(BGSSaveLoadGame* apSaveLoad, TESTopicInfo* apForm);

extern BGSSaveLoadGame* pSaveLoadGame;

struct LocalTESTopic
{
    char pad00[0x50];
    TESTopicInfo** ppTopicInfos;     // 0x50
    char pad58[0x8];
    uint32_t uiInfoCount;       // 0x60
};

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

// captures of the lambda: the result of the enclosing iteration
struct ReloadInfosLambda
{
    ForEachResult* pResult;

    // reloads one info and clears its changed flag; always asks to continue
    static ForEachResult Reload(TESTopicInfo* pInfo)
    {
        BGSSaveLoadGame_LoadForm(pSaveLoadGame, pInfo);
        pInfo->iFormFlags &= 0xffdfffff;
        return kContinue;
    }
    ForEachResult operator()(LocalTESTopic* apTopic) const
    {
        ForEachResult e = kContinue;
        for (uint32_t i = 0; e == kContinue && i < apTopic->uiInfoCount; ++i)
        {
            TESTopicInfo* pInfo = apTopic->ppTopicInfos[i];
            e = Reload(pInfo);
        }
        *pResult = kContinue;
        return *pResult;
    }
};

struct TopicArray : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator
    {
        LocalTESTopic** p;
        LocalTESTopic*& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(LocalTESTopic** o) const { return p != o; }
    };
    iterator begin() { iterator r; r.p = size == 0 ? 0 : static_cast<LocalTESTopic**>(data); return r; }
    LocalTESTopic** end() { return size == 0 ? 0 : static_cast<LocalTESTopic**>(data) + size; }

    ForEachResult BSTArray_TESTopic_BSTArrayHeapAllocator_ForEach_lambda_fe8e86d2(ReloadInfosLambda& arFunctor);
};

ForEachResult TopicArray::BSTArray_TESTopic_BSTArrayHeapAllocator_ForEach_lambda_fe8e86d2(ReloadInfosLambda& functor)
{
    ForEachResult eResult = kContinue;
    iterator it = begin();
    LocalTESTopic** itEnd = end();
    for (; it != itEnd; ++it)
    {
        eResult = functor(*it);
        if (eResult != kContinue)
            break;
    }
    return eResult;
}
}   // namespace ns_BSTArray_TESTopic_BSTArrayHeapAllocator_ForEach_lambda_fe8e86d2

// @f4 0x1405e8670  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_TESObjectREFR_CheckRefAgainstConditionsFunc {
struct Item;
struct Context;

uint32_t CheckRefAgainstConditionsFunc_operator_call_TESQuest(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_TESObjectREFR_CheckRefAgainstConditionsFunc(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = CheckRefAgainstConditionsFunc_operator_call_TESQuest(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_TESObjectREFR_CheckRefAgainstConditionsFunc

// @f4 0x1405e86e0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_ClearAllSaidOnceInfosFunctor {
extern "C" void TESTopic_ClearSaidOnceInfos(void* item);

class ItemArray
{
public:
    uint32_t BSTArray_ForEach_ClearAllSaidOnceInfosFunctor();

    void** items;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach_ClearAllSaidOnceInfosFunctor()
{
    void** begin = count == 0 ? 0 : items;
    void** end = count == 0 ? 0 : items + count;
    for (void** element = begin; element != end; ++element)
        TESTopic_ClearSaidOnceInfos(*element);
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_ClearAllSaidOnceInfosFunctor

// @f4 0x1405e8740  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_CompleteREFSceneActionFunctor {
struct ListedItem
{
    uint8_t unk00[0x28];
    uint8_t flags;

    void BGSScene_CompleteActionforRef(void* target);
};

struct CompleteREFSceneActionFunctor
{
    void* pQuest;
    void* pRef;
};

struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    ListedItem** begin()
    {
        ListedItem** first = 0;
        if (size)
            first = static_cast<ListedItem**>(data);
        return first;
    }
    ListedItem** end()
    {
        ListedItem** last = 0;
        if (size)
            last = static_cast<ListedItem**>(data) + size;
        return last;
    }

    int BSTArray_ForEach_CompleteREFSceneActionFunctor(const CompleteREFSceneActionFunctor& visitor);
};

int ItemArray::BSTArray_ForEach_CompleteREFSceneActionFunctor(const CompleteREFSceneActionFunctor& functor)
{
    for (ListedItem* item : *this)
    {
        if (item && (item->flags & 1))
            item->BGSScene_CompleteActionforRef(functor.pRef);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_CompleteREFSceneActionFunctor

// @f4 0x1405e87b0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_ContainsDialogueOfSubtypeFunctor {
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

struct DIALOGUE_DATA {
    uint8_t flags;
    uint8_t type;
    uint16_t subtype;
};
class TESTopic {
public:
    uint8_t storage[0x30];
    DIALOGUE_DATA data;
    uint32_t priorityAndJournalIndex;
    BGSDialogueBranch* ownerBranch;
};

enum DIALOGUE_SUBTYPE : int;
class TESQuest {
public:
    class ContainsDialogueOfSubtypeFunctor {
    public:
        TESTopic* pResult;
        BGSDialogueBranch* pBranch;
        DIALOGUE_SUBTYPE eSubtype;

        BSContainer::ForEachResult operator()(TESTopic* topic)
        {
            if ((!pBranch || topic->ownerBranch == pBranch) && topic->data.subtype == eSubtype)
                pResult = topic;
            return pResult ? BSContainer::Stop : BSContainer::Continue;
        }
    };
};


template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
    template<class F> BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 0x1405e87b0
template<class T, class Allocator> template<class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue)
            break;
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<TESTopic*, BSTArrayHeapAllocator>::ForEach(TESQuest::ContainsDialogueOfSubtypeFunctor&);
}   // namespace ns_BSTArray_ForEach_ContainsDialogueOfSubtypeFunctor

// @f4 0x1405e8820  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_ContainsKeywordDialogueFunctor {
class TESTopic
{
public:
    uint64_t unknown00, unknown08, unknown10, unknown18, unknown20, unknown28;
    uint16_t unknown30;
    uint16_t usKeywordMode;
    uint32_t m_uiPriorityAndJournalIndex;
    BGSDialogueBranch* pOwnerQuest;
    uint64_t unknown40;
    BGSKeyword* pKeyword;
};

enum ForEachResult { kStop, kContinue };

struct ContainsKeywordDialogueFunctor
{
    TESTopic* found;
    void* keyword;
    void* quest;

    ForEachResult operator()(TESTopic* const& apTopic)
    {
        TESTopic* topic = apTopic;
        if (!quest || topic->pOwnerQuest == quest) {
            switch (topic->usKeywordMode) {
            case 0:
                if (keyword == topic->pKeyword)
                    found = topic;
                break;
            case 2:
                if (keyword == nullptr)
                    found = topic;
                break;
            }
        }
        return found ? kStop : kContinue;
    }
};

class TESTopicArray
{
public:
    class iterator
    {
    public:
        iterator(TESTopic** apEntry) : entry(apEntry) {}
        TESTopic*& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        TESTopic** entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : data);
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : data + size);
    }

    ForEachResult BSTArray_ForEach_ContainsKeywordDialogueFunctor(ContainsKeywordDialogueFunctor& functor) const;

    TESTopic** data;
    uint32_t capacity;
    uint32_t unknown0C;
    uint32_t size;
};

// src: PC_PDB_2019 0x1405e8820 (BSTArray<TESTopic*>::ForEach<ContainsKeywordDialogueFunctor>; placeholder name)
ForEachResult TESTopicArray::BSTArray_ForEach_ContainsKeywordDialogueFunctor(ContainsKeywordDialogueFunctor& functor) const
{
    ForEachResult result = kContinue;
    for (iterator it = begin(), last = end(); it != last; ++it) {
        result = functor(*it);
        if (result != kContinue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_ContainsKeywordDialogueFunctor

// @f4 0x1405e88a0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_GetAllMatchingInfosFunctor {
struct Item;
struct Context;

uint32_t TESQuest_GetAllMatchingInfosFunctor_operator_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_GetAllMatchingInfosFunctor(ItemArray* items, Context* functor)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = TESQuest_GetAllMatchingInfosFunctor_operator_call(functor, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_GetAllMatchingInfosFunctor

// @f4 0x1405e8990  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_OnStartUpShutDownFunctor {
struct Item {
    uint8_t pad[0xb8];
    uint8_t flags;
};

struct List {
    Item** data;
    uint64_t capacity;
    uint32_t size;

    Item** begin() const
    {
        Item** p = 0;
        if (size)
            p = data;
        return p;
    }
    Item** end() const
    {
        Item** p = 0;
        if (size)
            p = data + size;
        return p;
    }
};

void BGSScene_SetSceneActive(Item* item, uint8_t flag);

int BSTArray_ForEach_OnStartUpShutDownFunctor(List* list, const uint8_t* functor)
{
    Item** it = list->begin();
    Item** last = list->end();
    for (; it != last; ++it) {
        Item* item = *it;
        if (item) {
            uint8_t f = *functor;
            if (!f || (item->flags & 1))
                BGSScene_SetSceneActive(item, f);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_OnStartUpShutDownFunctor

// @f4 0x1405e8a00  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_ResetAllSpeechChallengesFunctor {
struct Node {
    uint8_t unk00[0xb0];
    Node* parent;    // +0xb0
    uint32_t flags;  // +0xb8

    bool BGSScene_QPlayerDialogueScene();
    void BGSScene_ResetSpeechChallengeInfos();

    // One level of the recursive flag lookup: ask the parent, else read bit 5.
    bool IsFlagSet() {
        if (parent)
            return parent->BGSScene_QPlayerDialogueScene();
        return (flags >> 5) & 1;
    }
};

struct NodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    Node** begin() {
        Node** first = 0;
        if (size)
            first = static_cast<Node**>(data);
        return first;
    }
    Node** end() {
        Node** last = 0;
        if (size)
            last = static_cast<Node**>(data) + size;
        return last;
    }

    int BSTArray_ForEach_ResetAllSpeechChallengesFunctor();
};

int NodeArray::BSTArray_ForEach_ResetAllSpeechChallengesFunctor() {
    for (Node* node : *this) {
        if (node && node->IsFlagSet())
            node->BGSScene_ResetSpeechChallengeInfos();
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_ResetAllSpeechChallengesFunctor

// @f4 0x1405e8a80  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_RestartSceneActionsOnForcedAliasRefFunctor {
namespace BSContainer
{
    enum ForEachResult : int
    {
        kStop = 0,
        kContinue = 1
    };
}

class BGSScene
{
public:
    void RestartActiveActionForAlias(unsigned int aiAliasID);

    uint8_t  unk00[0x28];   // 0x00
    uint8_t  ucFlags28;     // 0x28
};

class TESQuest
{
public:
    class RestartSceneActionsOnForcedAliasRefFunctor
    {
    public:
        unsigned int iAliasID;  // 0x00
    };
};

template <class T, class Allocator>
class BSTArray
{
public:
    Allocator allocator;
    uint32_t  size;

    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor);
};

template <class T, class Allocator>
template <class Functor>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(Functor& functor)
{
    T* iter = 0;
    if (size)
        iter = static_cast<T*>(allocator.data);
    T* end = 0;
    if (size)
        end = static_cast<T*>(allocator.data) + size;
    while (iter != end)
    {
        T pScene = *iter;
        if (pScene && (pScene->ucFlags28 & 1))
            pScene->RestartActiveActionForAlias(functor.iAliasID);
        ++iter;
    }
    return BSContainer::kContinue;
}

template BSContainer::ForEachResult
BSTArray<BGSScene*, BSTArrayHeapAllocator>::ForEach<TESQuest::RestartSceneActionsOnForcedAliasRefFunctor>(
    TESQuest::RestartSceneActionsOnForcedAliasRefFunctor& functor);
}   // namespace ns_BSTArray_ForEach_RestartSceneActionsOnForcedAliasRefFunctor

// @f4 0x1405e8af0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_RunActiveSceneFunctor {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}


// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: PC_PDB_2019 (class name).  Reasoned field: how many menus hold the game in menu mode.
class UI {
public:
    bool GameIsPaused() const { return uiMenuModeCounter > 0; }

    uint8_t unk00[0x1e0];
    unsigned int uiMenuModeCounter;
};

extern UI* BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;   // UI::pinstanceS

namespace TESAudio {
    bool QRadioCategoryPaused();
}

// src: PC_PDB_2019 (class and member names).  Reasoned flags.
class BGSScene {
public:
    enum {
        kFlag_RunInMenuMode = 1 << 8
    };

    void RunScene();

    bool IsActive() const { return (cActiveFlags & 1) != 0; }
    bool RunsInMenuMode() const { return ((uiFlags >> 8) & 1) != 0; }

    uint8_t unk00[0x28];
    uint8_t cActiveFlags;
    uint8_t unk29[0xb8 - 0x29];
    unsigned int uiFlags;
};

class TESQuest {
public:
    // src: PC_PDB_2019 (class and field names)
    class RunActiveSceneFunctor {
    public:
        BSContainer::ForEachResult operator()(BGSScene* apScene)
        {
            if (apScene && apScene->IsActive()) {
                if (!BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer->GameIsPaused() ||
                    (apScene->RunsInMenuMode() && !TESAudio::QRadioCategoryPaused())) {
                    apScene->RunScene();
                }
            }
            return BSContainer::Continue;
        }

        TESQuest* pQuest;
    };
};

// src: PC_PDB_2019 0x1405e8af0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BGSScene*, BSTArrayHeapAllocator>::ForEach(TESQuest::RunActiveSceneFunctor&);
}   // namespace ns_BSTArray_ForEach_RunActiveSceneFunctor

// @f4 0x1405e8be0  shared/tesforms/character/TESQuest.h:859
namespace ns_TESQuest_ForEachAliasedRef_lambda_2c176e51 {
// src: modding community (form header and reference counting)
struct TESFileArray;
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRef()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(nullptr) {}

    T* get() const { return object; }

private:
    T* object;
};


// src: reasoned name for the owner of a resolved reference
class ScopedAliasedRef {
public:
    explicit ScopedAliasedRef(TESObjectREFR* ref) : object(ref) {}
    ~ScopedAliasedRef()
    {
        if (object)
            object->DecRef();
    }

    TESObjectREFR* get() const { return object; }

private:
    TESObjectREFR* object;
};

// src: PC_PDB_2019 0x14000ab60
template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t bits;
};


typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(ObjectRefHandle& handle, NiPointer<T>& ref) throw();
};

// src: PC_PDB_2019 0x1405e8be0 (quest fields and handle array types)
template <class T>
struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
    T* GetData() const { return static_cast<T*>(data); }
};

template <class T, unsigned InlineCount>
struct BSTSmallArray {
    uint32_t capacity;
    union {
        T* heapData;
        uint32_t inlineData[InlineCount];
    };
    BSTArrayBase elements;

    const T* GetData() const
    {
        return (capacity & 0x80000000u) ? reinterpret_cast<const T*>(inlineData) : heapData;
    }
};


struct AliasedLocationMap {
    void* allocator;
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    const void* sentinel;
    void* allocation;
    void* entries;
};

struct FindAliasedRef;
class TESFile;

struct QuestFileOffset {
    TESFile* file;
    uint32_t offset;
};

class TESQuest : public BGSStoryManagerTreeForm, public TESFullName {
public:
    BSTArray<BGSQuestInstanceText*> InstanceDataA;
    uint32_t uiCurrentInstanceID;
    BSTArray<QuestFileOffset> FileOffsetA;
    BSTArray<BGSBaseAlias*> pAliasesA;
    AliasedLocationMap pAliasedLocMap;
    BSTArray<BSTSmallArray<ObjectRefHandle, 1> > hAliasedHandlesA;

    template <class Callback>
    void ForEachAliasedRef(const Callback& arFunc) const;
};

// src: reasoned name for the predicate that records a matching form ID
struct FindAliasedRef {
    bool* found;
    uint32_t formID;

    bool operator()(const TESObjectREFR* ref) const
    {
        if (ref && ref->iFormID == formID)
            *found = true;
        return !*found;
    }
};

// src: PC_PDB_2019 0x1405e8be0
template <>
void TESQuest::ForEachAliasedRef(const FindAliasedRef& arFunc) const
{
    uint32_t handleIndex = 0;
    int keepGoing = 1;
    for (uint32_t aliasIndex = 0; aliasIndex < pAliasesA.size && keepGoing == 1; ++aliasIndex) {
        const BSTSmallArray<ObjectRefHandle, 1>* handles = &hAliasedHandlesA.GetData()[aliasIndex];
        handleIndex = 0;
        for (; handleIndex < handles->elements.size && keepGoing == 1; ++handleIndex) {
            const ObjectRefHandle* data = (handles->capacity & 0x80000000u)
                                              ? reinterpret_cast<const ObjectRefHandle*>(handles->inlineData)
                                              : handles->heapData;
            TESObjectREFR* object;
            {
                NiPointer<TESObjectREFR> lookup;
                ObjectRefHandle handle = data[handleIndex];
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, lookup);
                object = lookup.get();
            }
            ScopedAliasedRef ref(object);
            keepGoing = arFunc(ref.get());
        }
    }
}
}   // namespace ns_TESQuest_ForEachAliasedRef_lambda_2c176e51

// @f4 0x1405e8e30  shared/tesforms/character/TESQuest.h:859
namespace ns_TESQuest_ForEachAliasedRef_lambda_9dd4943c {
// src: PC_PDB_2019 0x1405e8e30
// void TESQuest::ForEachAliasedRef<lambda>(const lambda& arFunc) const (Shared/TESForms/Character/TESQuest.cpp): hands
// every reference filled into every alias of the quest to the functor until it asks to stop. This instance's lambda
// looks whether a reference also fills some alias other than a given one. Alias IDs are handed over by value.

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR>, reduced)
struct ObjectRefHandle
{
    ObjectRefHandle(const ObjectRefHandle& aRhs) : uiHandle(aRhs.uiHandle) {}
    bool operator==(const ObjectRefHandle& aRhs) const { return uiHandle == aRhs.uiHandle; }

    uint32_t uiHandle;   // 00
};

// src: PC_PDB_2019 (BGSBaseAlias, reduced)
class BGSBaseAlias
{
public:
    void* pVTable;            // 00
    void* pAliasNamePad;      // 08
    TESQuest* pOwningQuest;       // 10
    uint32_t uiAliasID;       // 18
};

// src: PC_PDB_2019 (BSTArray<T*, BSTArrayHeapAllocator>, reduced)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
    T* const& operator[](uint32_t i) const { return ((T**)data)[i]; }
};

// src: PC_PDB_2019 (BSTSmallArray<ObjectRefHandle,1>)
struct HandleSmallArray
{
    const ObjectRefHandle* GetData() const { return bLocal ? (const ObjectRefHandle*)Local : pHeap; }
    const ObjectRefHandle& operator[](uint32_t i) const { return GetData()[i]; }

    uint32_t uiCapacity : 31;   // 00
    uint32_t bLocal : 1;
    union
    {
        ObjectRefHandle* pHeap;
        char Local[sizeof(ObjectRefHandle)];
    };                          // 08
    uint32_t uiSize;            // 10
};

// src: PC_PDB_2019 (BSTArray<BSTSmallArray<ObjectRefHandle,1>, BSTArrayHeapAllocator>, reduced)
struct HandleArrayArray : BSTArrayHeapAllocator, BSTArrayBase
{
    const HandleSmallArray& operator[](uint32_t i) const { return ((HandleSmallArray*)data)[i]; }
};

// src: PC_PDB_2019 (TESQuest, reduced to the alias arrays)
class TESQuest
{
public:
    template <class F>
    void ForEachAliasedRef(const F& arFunc) const;

    char unk00[0x70];
    PointerArray<BGSBaseAlias> pAliasesA;   // 70
    char unk88[0xb8 - 0x88];
    HandleArrayArray hAliasedHandlesA;      // b8
};

template <class F>
void TESQuest::ForEachAliasedRef(const F& arFunc) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; i < pAliasesA.size && eResult == BSContainer::kContinue; ++i)
    {
        uint32_t uiAliasID = pAliasesA[i]->uiAliasID;
        const HandleSmallArray& rHandles = hAliasedHandlesA[i];
        for (uint32_t j = 0; j < rHandles.uiSize && eResult == BSContainer::kContinue; ++j)
            eResult = arFunc(uiAliasID, rHandles[j]);
    }
}

// The lambda: is the reference also in an alias other than the given one?
struct IsRefInOtherAliasFunctor
{
    BSContainer::ForEachResult operator()(uint32_t auiAliasID, ObjectRefHandle ahRef) const
    {
        if (auiAliasID != pAlias->uiAliasID)
            rbFound = (hRef == ahRef);
        return rbFound ? BSContainer::kStop : BSContainer::kContinue;
    }

    bool& rbFound;                  // 00
    ObjectRefHandle hRef;           // 08
    const BGSBaseAlias* pAlias;     // 10
};

template void TESQuest::ForEachAliasedRef<IsRefInOtherAliasFunctor>(const IsRefInOtherAliasFunctor& arFunc) const;
}   // namespace ns_TESQuest_ForEachAliasedRef_lambda_9dd4943c

// @f4 0x1405e8ef0  shared/tesforms/character/TESQuest.h:859
namespace ns_TESQuest_ForEachAliasedRef_lambda_aef0cb91 {
// Walks a list of entries and, for each entry, every handle in its matching handle list, until the visitor stops.

namespace BSContainer
{
    // src: PC_PDB_2019 (enum name)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (class name)
class BSTSmallArrayHeapAllocatorCore
{
public:
    // src: PC_PDB_2019 0x141b11be0
    void Deallocate();

    uint32_t capacity : 31;
    uint32_t local : 1;
};

// src: PC_PDB_2019 (class name)
template <uint32_t LOCAL_SIZE>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetData() { return local ? static_cast<void*>(localData) : heapData; }

    union {
        void* heapData;
        char localData[LOCAL_SIZE];
    };
};

// src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->GetData())[index]; }
};

// src: PC_PDB_2019 (class name)
template <class T, uint32_t LOCAL_COUNT>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * LOCAL_COUNT> > {
};

struct UnkEntry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t id;
};

struct TESQuest
{
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t strFullName;
    uint64_t InstanceDataA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t FileOffsetA_pBuffer;
    uint64_t unk60;
    uint64_t unk68;
    BSTArray<UnkEntry*, BSTArrayHeapAllocator> entries;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t pAliasedLocMap_pTerminator;
    uint64_t unkA8;
    uint64_t pAliasedLocMap_pTable;
    BSTArray<BSTSmallArray<uint32_t, 2>, BSTArrayHeapAllocator> handleLists;
};

struct UnkVisitor;

BSContainer::ForEachResult TESQuest_lambda_aef0cb91_operator_call(UnkVisitor* visitor, uint32_t id, uint32_t* handle);

void TESQuest_ForEachAliasedRef_lambda_aef0cb91(TESQuest* owner, UnkVisitor* arFunc)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t i = 0; i < owner->entries.size && result == BSContainer::kContinue; ++i) {
        uint32_t id = static_cast<UnkEntry**>(owner->entries.data)[i]->id;
        BSTSmallArray<uint32_t, 2>& handles = static_cast<BSTSmallArray<uint32_t, 2>*>(owner->handleLists.data)[i];
        for (uint32_t j = 0; j < handles.size && result == BSContainer::kContinue; ++j) {
            uint32_t handle = handles[j];
            result = TESQuest_lambda_aef0cb91_operator_call(arFunc, id, &handle);
        }
    }
}
}   // namespace ns_TESQuest_ForEachAliasedRef_lambda_aef0cb91

// @f4 0x1405e8fc0  shared/tesforms/character/TESQuest.h:859
namespace ns_TESQuest_ForEachAliasedRef_lambda_cd9b20f1 {
class TESFile;

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// BSUntypedPointerHandle<21, 5>: BSUntypedPointerHandle_21_5.h has the layout only. The game's handle has a user-declared
// copy constructor: a copy of it stays a load of its own (the layout alone would let the copy fold into its use), which
// is what the by-value handle of the functor below is in the game's code. It compares with operator==.
template <int V0, int V1> class BSUntypedPointerHandle;

template <> class BSUntypedPointerHandle<21, 5>
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& a_rhs) : iBits(a_rhs.iBits) {}
    bool operator==(const BSUntypedPointerHandle& a_rhs) const { return iBits == a_rhs.iBits; }

    unsigned int iBits;   // 0x0
};


// BSTArray<T, Allocator>: BSTArray_inst.h has the layout only; these are the two accessors this unit inlines
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) const { return ((T*)this->data)[auiIndex]; }
    uint32_t GetSize() const { return this->size; }
};

// BSTSmallArrayHeapAllocator<Size>: BSTSmallArrayHeapAllocator_4.h has the bytes only. The top bit of the first word is
// set while the elements live in the buffer behind it, and clear while they live in a heap block.
template <uint32_t Size>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t unk00 : 31;
    uint32_t bUsingBuffer : 1;
    union
    {
        void* pHeapData;
        char Buffer[Size];
    };
};

// BSTSmallArray<T, N> (not in include/ yet): a BSTArray whose first N elements need no heap block
template <class T, uint32_t N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
public:
    T* Data() const { return this->bUsingBuffer ? (T*)this->Buffer : (T*)this->pHeapData; }
    T& operator[](uint32_t auiIndex) const { return Data()[auiIndex]; }
    uint32_t GetSize() const { return this->size; }
};

// BSTTuple<T0, T1> (not in include/ yet): a pair
template <class T0, class T1>
struct BSTTuple
{
    T0 first;
    T1 second;
};

// BSTDefaultScatterTable<T0, T1> (TESForm.h declares it; not defined in include/ yet): no state of its own so far
template <class T0, class T1>
struct BSTDefaultScatterTable
{
};

// BSTHashMap<T0, T1, T2> (TESForm.h declares it; not defined in include/ yet): 0x30 bytes, layout not known yet
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap
{
public:
    void* unk00;
    void* unk08;
    void* pOwningQuest;
    void* unk18;
    void* unk20;
    void* unk28;
};

class TESQuest;

// BGSBaseAlias (not in include/ yet): BGSRefAlias::BGSRefAlias(TESQuest*, uint32_t) builds on its constructor
// 0x14056b810, which stores the string at 0x8, the quest at 0x10 and the alias ID at 0x18
class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();

    BSFixedString unk08;   // 0x8
    TESQuest* pOwningQuest;       // 0x10
    unsigned int uiAliasID;   // 0x18
};


class TESQuest : public BGSStoryManagerTreeForm, public TESFullName
{
public:
    BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator> InstanceDataA;                                               // 0x38
    unsigned int uiCurrentInstanceID;                                                                                  // 0x50
    BSTArray<BSTTuple<TESFile*, unsigned int>, BSTArrayHeapAllocator> FileOffsetA;                                     // 0x58
    BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> pAliasesA;                                                          // 0x70
    BSTHashMap<unsigned int, BGSLocation*, BSTDefaultScatterTable> pAliasedLocMap;                                     // 0x88
    BSTArray<BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 1>, BSTArrayHeapAllocator> hAliasedHandlesA;   // 0xB8

    template <class F>
    void ForEachAliasedRef(const F& arFunc) const;
};

// The lambda TESQuest::GetFormIDAliasID (0x1405dd160) hands over: the alias ID to fill in, and the handle to find
struct lambda_cd9b20f196e5f2c63879ee1fb0f985d7
{
    unsigned int* puiAliasID;
    const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* phRef;

    BSContainer::ForEachResult operator()(uint32_t auiAliasID, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) const;
};

inline BSContainer::ForEachResult lambda_cd9b20f196e5f2c63879ee1fb0f985d7::operator()(uint32_t auiAliasID, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) const
{
    if (ahRef == *phRef) {
        *puiAliasID = auiAliasID;
        return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}

// src: PC_PDB_2019 0x1405e8fc0
template <class F>
void TESQuest::ForEachAliasedRef(const F& arFunc) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t uiAlias = 0; uiAlias < pAliasesA.GetSize() && eResult == BSContainer::kContinue; uiAlias++) {
        // Q14: the alias ID is read before the handles of the alias are bound, as the compiled order shows
        uint32_t uiAliasID = pAliasesA[uiAlias]->uiAliasID;
        const BSTSmallArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, 1>& handles = hAliasedHandlesA[uiAlias];
        for (uint32_t uiRef = 0; uiRef < handles.GetSize() && eResult == BSContainer::kContinue; uiRef++)
            eResult = arFunc(uiAliasID, handles[uiRef]);
    }
}

template void TESQuest::ForEachAliasedRef<lambda_cd9b20f196e5f2c63879ee1fb0f985d7>(const lambda_cd9b20f196e5f2c63879ee1fb0f985d7&) const;
}   // namespace ns_TESQuest_ForEachAliasedRef_lambda_cd9b20f1

// @f4 0x1405e9070  shared/misc/GridCell.h:118
namespace ns_GridCellArray_ForEachAttachedCell_CheckRefAgainstConditionsFunc {
class TESFileArray;

struct GridCellArray
{
    void* field_00;
    void* field_08;
    unsigned int iDimension;
};

TESObjectCELL** GridCellArray_Get(GridCellArray* grid, unsigned int x, unsigned int y);
int TESObjectCELL_ForEachReference_CheckRefAgainstConditionsFunc(TESObjectCELL* entry, void* target);

int GridCellArray_ForEachAttachedCell_CheckRefAgainstConditionsFunc(GridCellArray* grid, void** arFunctor, TESObjectCELL* apStartCell)
{
    int ok = 1;
    for (unsigned int x = 0; x < grid->iDimension && ok == 1; ++x)
    {
        for (unsigned int y = 0; y < grid->iDimension && ok == 1; ++y)
        {
            TESObjectCELL* entry = *GridCellArray_Get(grid, x, y);
            if (entry && entry->cCellState == 8)
            {
                if (apStartCell)
                {
                    if (apStartCell != entry)
                        continue;
                    apStartCell = 0;
                }
                ok = TESObjectCELL_ForEachReference_CheckRefAgainstConditionsFunc(entry, *arFunctor);
            }
        }
    }
    return ok;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_CheckRefAgainstConditionsFunc

// @f4 0x1405e9120  shared/fileio/TESDataHandler.h:570
namespace ns_TESDataHandler_ForEachCompiledFileInLoadOrder_lambda_f9d9086a {
// TESDataHandler_ForEachCompiledFileInLoadOrder_lambda_f9d9086a

// src: PC_PDB_2019 (BSScrapArray<T> = BSTArray<T, BSScrapArrayAllocator>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    T& operator[](uint32_t auiIndex)
    {
        return static_cast<T*>(data)[auiIndex];
    }
};

// src: PC_PDB_2019 (0x140130540 ?IsCompiledFile@TESFile@@QEBA_NXZ)
class TESFile {
public:
    bool IsCompiledFile() const;
};

// src: PC_PDB_2019 (0x1405de450 ?LoadAllChildDataFromFile@TESQuest@@QEAAXPEAVTESFile@@AEAV?$BSScrapArray@PEAVTESForm@@@@@Z)
class TESQuest {
public:
    uint8_t pad_00[0xF4];
    uint16_t flags;

    void LoadAllChildDataFromFile(TESFile* apFile, BSScrapArray<TESForm*>& arForms);
};

// src: reasoned name (TESDataHandler compiled file list slice)
class TESDataHandler {
public:
    uint8_t pad_00[0xFA8];
    TESFile* activeFile;
    BSSimpleList<TESFile*> files;
};

// src: reasoned name (functor holding quest and form scrap arrays)
struct QuestChildLoadFunctor {
    BSScrapArray<TESQuest*>* quests;
    BSScrapArray<TESForm*>* forms;
};

extern "C" int TESQuest_lambda_f9d9086a_operator_call(QuestChildLoadFunctor* apFunctor, TESFile* apFile);

// Iterate compiled files in TESDataHandler, loading quest child data for each non-active compiled file,
// then dispatch the active file through TESQuest_lambda_f9d9086a_operator_call if present.
// src: reasoned name
int LoadQuestChildDataFromCompiledFiles(TESDataHandler* apDataHandler, QuestChildLoadFunctor* arFunc)
{
    int iResult = 1;
    BSSimpleList<TESFile*>* pNode = &apDataHandler->files;
    while (pNode && (pNode->m_pkNext || pNode->m_item))
    {
        TESFile* pFile = pNode->m_item;
        pNode = pNode->m_pkNext;
        if (pFile->IsCompiledFile() && pFile != apDataHandler->activeFile)
        {
            for (uint32_t i = 0; i < arFunc->quests->size; ++i)
            {
                TESQuest* pQuest = (*arFunc->quests)[i];
                pQuest->LoadAllChildDataFromFile(pFile, *arFunc->forms);
                pQuest->flags |= 0x8000;
            }
            iResult = 1;
        }
    }

    if (apDataHandler->activeFile)
    {
        iResult = TESQuest_lambda_f9d9086a_operator_call(arFunc, apDataHandler->activeFile);
    }
    return iResult;
}
}   // namespace ns_TESDataHandler_ForEachCompiledFileInLoadOrder_lambda_f9d9086a

// @f4 0x1405e9220  shared/tesforms/world/TESWorldSpace.h:469
namespace ns_TESWorldSpace_ForEachFixedPersistentRef_CheckRefAgainstConditionsFunc {
template <class T> struct BSTArrayIterator {
  T *ptr;
  template <class A> BSTArrayIterator(const A &array, unsigned index) {
    if (array.size == 0)
      ptr = 0;
    else
      ptr = static_cast<T *>(array.data) + index;
  }
  T &operator*() const { return *ptr; }
  bool operator!=(const BSTArrayIterator &other) const {
    return ptr != other.ptr;
  }
  BSTArrayIterator &operator++() {
    ++ptr;
    return *this;
  }
};
struct RefArray : BSTArrayHeapAllocator, BSTArrayBase {
  BSTArrayIterator<TESObjectREFR *> begin() const {
    return BSTArrayIterator<TESObjectREFR *>(*this, 0);
  }
  BSTArrayIterator<TESObjectREFR *> end() const {
    return BSTArrayIterator<TESObjectREFR *>(*this, size);
  }
};
extern void BSCRC32_GenerateCRC_2(unsigned &, unsigned, unsigned);
struct PersistentRefMap {
  struct Entry {
    unsigned key;
    RefArray *refs;
    Entry *next;
  };
  void *policy;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  bool Get(unsigned key, RefArray *&out) const {
    unsigned hash;
    BSCRC32_GenerateCRC_2(hash, key, 0);
    Entry *found = 0;
    if (entries) {
      Entry *slot = entries + (size_t(hash) & (capacity - 1));
      if (slot && slot->next)
        do {
          if (slot->key == key) {
            found = slot;
            break;
          }
          slot = slot->next;
        } while (slot && slot != sentinel);
    }
    bool exists = found != 0;
    if (exists)
      out = found->refs;
    return exists;
  }
};
extern BSSpinLock TESWorldSpace_PersistentDataLock;
namespace BSContainer {
enum ForEachResult { Stop, Continue };
}
namespace {
class CheckRefAgainstConditionsFunc {
public:
  BSContainer::ForEachResult CheckRefAgainstConditionsFunc_operator_call_TESQuest(TESObjectREFR *);
};
} // namespace
class TESWorldSpace {
  char worldData[0x98];
  PersistentRefMap fixedPersistentRefMap;

public:
  void GetMinimumCellCoord(int &, int &);
  void GetMaximumCellCoord(int &, int &);
  template <class F>
  BSContainer::ForEachResult ForEachFixedPersistentRef(F &aFunc,
                                                       unsigned auiStartKey);
};
// src: PC_PDB_2019 0x1405e9220
template <>
BSContainer::ForEachResult
TESWorldSpace::ForEachFixedPersistentRef(CheckRefAgainstConditionsFunc &aFunc,
                                         unsigned auiStartKey) {
  using namespace BSContainer;
  TESWorldSpace_PersistentDataLock.Lock();
  int istartx, istarty, iendx, iendy;
  GetMinimumCellCoord(istartx, istarty);
  GetMaximumCellCoord(iendx, iendy);
  int y;
  if (auiStartKey != 0x7fff7fff) {
    istartx = static_cast<short>(auiStartKey >> 16);
    y = static_cast<short>(auiStartKey);
  } else
    y = istarty;
  ForEachResult result = Continue;
  for (int x = istartx; x < iendx && result == Continue; ++x, y = istarty) {
    for (; y < iendy && result == Continue; ++y) {
      unsigned key = (unsigned(x) << 16) | static_cast<unsigned short>(y);
      RefArray *refs = 0;
      if (fixedPersistentRefMap.Get(key, refs) && refs) {
        result = Continue;
        auto &&it = refs->begin();
        auto end = refs->end();
        if (it != end) {
          do {
            result = aFunc.CheckRefAgainstConditionsFunc_operator_call_TESQuest(*it);
            if (result != Continue)
              goto nextCell;
          } while (++it != end);
        }
      }
    nextCell:
      continue;
    }
  }
  TESWorldSpace_PersistentDataLock.Unlock();
  return result;
}
}   // namespace ns_TESWorldSpace_ForEachFixedPersistentRef_CheckRefAgainstConditionsFunc

// @f4 0x1405e9440  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_ForEachWorldSpaceFunctor {
namespace BSContainer {enum ForEachResult { Stop,Continue };}
namespace {class CheckRefAgainstConditionsFunc;}
class TESWorldSpace:public TESForm {
public:
 BSContainer::ForEachResult ForEachFixedPersistentRef(CheckRefAgainstConditionsFunc&,unsigned int);
 BSContainer::ForEachResult ForEachMobilePersistentRef(CheckRefAgainstConditionsFunc&);
};
template <class T>
class BSTArrayConstIterator {
public:
    BSTArrayConstIterator() : item(nullptr) {}
    explicit BSTArrayConstIterator(const T* item) : item(item) {}
    const T& operator*() const { return *item; }
    bool operator!=(const T* end) const { return item != end; }
    BSTArrayConstIterator& operator++() {
        ++item;
        return *this;
    }

private:
    const T* item;
};

// src: PC_PDB_2019, array bases and iteration over occupied elements
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const {
        if (size == 0)
            return BSTArrayConstIterator<T>();
        return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));
    }

    const T* EndPointer() const {
        if (size == 0)
            return nullptr;
        return static_cast<const T*>(this->data) + size;
    }
    T operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }

};


namespace {
// Field meanings inferred from the current packet's continuation protocol.
template<class F>class ForEachWorldSpaceFunctor {
public:
 unsigned int currentKey,resumeKey;BSContainer::ForEachResult result;F& function;
 TESWorldSpace* startingWorld;bool started;
 BSContainer::ForEachResult operator()(TESForm* form) {
  TESWorldSpace* world=static_cast<TESWorldSpace*>(form);
  if(!started) {if(!startingWorld||startingWorld==world)started=true;}
  if(started) {
   if(currentKey==resumeKey)result=world->ForEachMobilePersistentRef(function);
   if(result==BSContainer::Continue) {result=world->ForEachFixedPersistentRef(function,currentKey);currentKey=resumeKey;}
  }
  return result;
 }
};
}
class TESDataHandler {
public:
 unsigned char precedingFields[104];BSTArray<TESForm*> pFormArrayA[159];
 template<class F>void ForEachFormOfType(ENUM_FORM_ID aeType,F& arFunc);
};
// src: PC_PDB_2019 0x1405e9440
template<>void TESDataHandler::ForEachFormOfType<ForEachWorldSpaceFunctor<CheckRefAgainstConditionsFunc> >(ENUM_FORM_ID aeType,ForEachWorldSpaceFunctor<CheckRefAgainstConditionsFunc>& arFunc) {
 const BSTArray<TESForm*>& forms=pFormArrayA[aeType];
 BSTArrayConstIterator<TESForm*> it=forms.begin();
 TESForm* const* last=forms.EndPointer();
 for(;it!=last;++it) {
  if(*it && arFunc(*it)==BSContainer::Stop)break;
 }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_ForEachWorldSpaceFunctor

// @f4 0x1405e9500  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_CheckUnloadedRefsFunctor {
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

int CheckUnloadedRefsFunctor_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* item : list) {
        if (item != nullptr && CheckUnloadedRefsFunctor_operator_call(arFunc, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_CheckUnloadedRefsFunctor

// @f4 0x1405e9570  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_GetAllGoodLocationsFunctor {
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

int GetAllGoodLocationsFunctor_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* item : list) {
        if (item != nullptr && GetAllGoodLocationsFunctor_operator_call(arFunc, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_GetAllGoodLocationsFunctor

// @f4 0x1405e95e0  shared/fileio/TESDataHandler.h:384
struct FormRecord;
struct FormVisitor;
int32_t LocationUnloadedUniqueActorFunctor_operator_call(FormVisitor* visitor, FormRecord* record);

struct FormArray
{
    FormRecord** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

};

struct FormRegistry
{
    unsigned char registryState[0x68];
    FormArray groups[1];

    void TESDataHandler_ForEachFormOfType_LocationUnloadedUniqueActorFunctor(int32_t group, FormVisitor* visitor);
};

void FormRegistry::TESDataHandler_ForEachFormOfType_LocationUnloadedUniqueActorFunctor(int32_t group, FormVisitor* visitor)
{
    const FormArray& forms = groups[group];
    FormRecord** cursor = 0;
    if (forms.count)
        cursor = forms.entries;
    FormRecord** end = 0;
    if (forms.count)
        end = forms.entries + forms.count;
    for (; cursor != end; ++cursor)
    {
        FormRecord* record = *cursor;
        if (record && LocationUnloadedUniqueActorFunctor_operator_call(visitor, record) == 0)
            break;
    }
}

// @f4 0x1405e9650  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_2c04837f {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};


// A quest.  src: RTTI; layout src: reasoned (flags at +0xf4)
class TESQuest : public TESForm {
public:
    // TESQuest::FreeAllChildData  // src: modding community (Buffout 4 PDB)
    void FreeAllChildData(bool force);

    bool IsFlag8000() const { return (flags & 0x8000) != 0; }
    bool IsFlag4000() const { return (flags & 0x4000) != 0; }

    uint8_t pad20[0xd4];
    uint16_t flags;
};

// The story manager.  src: RTTI
class BGSStoryTeller {
public:
    // BGSStoryTeller::GetIsQuestStarted  // src: modding community (Buffout 4 PDB)
    bool GetIsQuestStarted(TESQuest* quest);
};

// The story manager.  src: reasoned
extern BGSStoryTeller* BSTSingletonSDMBase_pinstanceS_BGSStoryTeller;

// _lambda_2c04837f51d7f4466d1e8aeddc1a2de5_: frees the child data of the quests that are not running (its type has no
// name in C++).
struct FreeQuestData2c04837f {
    BSContainer::ForEachResult operator()(TESForm* form)
    {
        TESQuest* quest = static_cast<TESQuest*>(form);
        if (quest->IsFlag8000() && (quest->IsFlag4000() || !BSTSingletonSDMBase_pinstanceS_BGSStoryTeller->GetIsQuestStarted(quest))) {
            quest->FreeAllChildData(false);
        }
        return BSContainer::kContinue;
    }
};

// The game's form tables.  src: RTTI; layout src: reasoned (one array of forms per form type at +0x68)
class TESDataHandler {
public:
    // TESDataHandler::ForEachFormOfType<_lambda_2c04837f51d7f4466d1e8aeddc1a2de5_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void TESDataHandler_ForEachFormOfType_lambda_2c04837f(ENUM_FORM_ID type, F& functor);

    uint8_t pad00[0x68];
    BSTArray<TESForm*, BSTArrayHeapAllocator> formArrays[0x9f];
};

// Calls the functor on each form of one type until it says to stop.
template <>
void TESDataHandler::TESDataHandler_ForEachFormOfType_lambda_2c04837f<FreeQuestData2c04837f>(ENUM_FORM_ID type, FreeQuestData2c04837f& functor)
{
    for (TESForm*& form : formArrays[type]) {
        if (form && functor(form) == BSContainer::kStop) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_2c04837f

// @f4 0x1405e96e0  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_9b9616e6 {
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

int TESQuest_lambda_9b9616e6_operator_call(void* context, void* item);

void TESDataHandler::ForEachFormOfType(int aeType, void* arFunc)
{    PointerArray& list = lists[aeType];
    for (void* item : list) {
        if (item != nullptr && TESQuest_lambda_9b9616e6_operator_call(arFunc, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_9b9616e6

// @f4 0x1405e98a0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_58603c1d {

class TESQuest;


// src: RTTI for the form and its bases, reasoned names for the dialogue fields.
class TESTopic : public TESForm, public TESFullName {
public:
    uint32_t GetTopicInfoCount() const { return topicInfos.size; }
    TESTopicInfo* GetTopicInfo(uint32_t index) const
    {
        return static_cast<TESTopicInfo* const*>(topicInfos.data)[index];
    }

    uint32_t dialogueData;
    float priority;
    BGSDialogueBranch* ownerBranch;
    TESQuest* ownerQuest;
    BSFixedString formEditorID;
    BSTArray<TESTopicInfo*, BSTArrayHeapAllocator> topicInfos;
};


// src: reasoned name for the save/load manager singleton.
extern BGSSaveLoadGame* pSaveLoadGame;

namespace BSContainer {
    // src: PC_PDB_2019 for the enum, reasoned name for the continue value.
    enum ForEachResult : int { kContinue = 1 };
}

// src: reasoned names for the map's occupied entries and its allocator state.
typedef BSTArray<TESTopic*, BSTArrayHeapAllocator> DialogueTopics;

struct TopicIter {
    explicit TopicIter(TESTopic* const* position) : ptr(position) {}
    TESTopic* const* ptr;
};

struct DialogueBranchEntry {
    BGSDialogueBranch* branch;
    DialogueTopics* topics;
    DialogueBranchEntry* next;
};

struct UnloadTopicInfos;

struct DialogueBranchTable {
    void ForEachImpl(const UnloadTopicInfos& aFunctor) const;

    uint32_t firstFree;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const DialogueBranchEntry* sentinel;
    void* allocatorContext;
    const DialogueBranchEntry* entries;
};

// src: reasoned name for the closure that unloads each topic's info forms.
struct UnloadTopicInfos {
    BSContainer::ForEachResult& result;
};

// src: PC_PDB_2019 0x1405e98a0
void DialogueBranchTable::ForEachImpl(const UnloadTopicInfos& aFunctor) const
{
    const DialogueBranchEntry* bucketStorage = entries;
    const DialogueBranchEntry* current = nullptr;
    const DialogueBranchEntry* limit = nullptr;
    // Q14: Keep the initial scan and the end lookup in traversal order.
    if (bucketStorage != nullptr) {
        current = bucketStorage;
        limit = bucketStorage + capacity;
        while (current < limit ? current->next == nullptr : false) {
            ++current;
        }
    }
    const DialogueBranchEntry* end = entries ? entries + capacity : nullptr;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (; current != end && result == BSContainer::kContinue;) {
        const DialogueTopics* topics = current->topics;
        if (topics) {
            BSContainer::ForEachResult& topicResult = aFunctor.result;
            TopicIter start(topics->size == 0 ? nullptr :
                static_cast<TESTopic* const*>(topics->data));
            TopicIter finish(topics->size == 0 ? nullptr :
                static_cast<TESTopic* const*>(topics->data) + topics->size);

            const auto unloadTopic = [&topicResult](const TESTopic* topic) {
                uint32_t index = 0;
                const uint32_t& infoCount = topic->topicInfos.size;
                // Q14: Preserve the bounds check at the start of each iteration.
                while (index < infoCount ? index != infoCount : false) {
                    TESTopicInfo* info = topic->GetTopicInfo(index);
                    pSaveLoadGame->UnloadForm(info, false);
                    ++index;
                }
                topicResult = BSContainer::kContinue;
            };

            for (; start.ptr != finish.ptr; ++start.ptr) {
                unloadTopic(*start.ptr);
            }
        }
        result = aFunctor.result;
        do {
            ++current;
        } while (current < limit && !current->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_58603c1d

// @f4 0x1405e99e0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5b4d7653 {

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    void SaveFormID(const TESForm* apForm, unsigned auiVersion);
    void SaveDataEndian(const void* apData, unsigned auiLength, unsigned auiSize, unsigned auiVersion);
    void SaveData(const unsigned* apValues, unsigned auiLength, unsigned auiVersion)
    {
        if (auiLength == 1) {
            unsigned uiValue = *apValues;
            unsigned uiEnd = uiPosition + sizeof(uiValue);
            if (uiEnd > uiCapacity)
                ExpandBuffer(uiEnd);
            *reinterpret_cast<unsigned*>(pBuffer + uiPosition) = uiValue;
            uiPosition = uiEnd;
        } else {
            SaveDataEndian(apValues, auiLength, sizeof(unsigned), auiVersion);
        }
    }

protected:
    void ExpandBuffer(unsigned auiSize);
    // Field names inferred from the buffer operations.
    unsigned char* pBuffer;
    unsigned uiCapacity;
    unsigned uiPosition;
};

struct lambda_5b4d7653ebb31ef07cbd58b968724462
{
    BGSSaveGameBuffer* pBuffer; // name inferred

    void operator()(unsigned key, BGSLocation* location) const
    {
        pBuffer->SaveData(&key, 1, 0);
        pBuffer->SaveFormID(location, 0);
    }
};

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};
template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K,V> { BSTScatterTableEntry* pNext; };
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K,V,S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};
template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    typename Traits::entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    typedef typename Traits::entry_type Entry;
    Entry* pTable;

    struct Iterator
    {
        const Entry* current;
        const Entry* limit;

        bool IsFree() const
        {
            return current < limit ? current->pNext == 0 : false;
        }

        void operator++()
        {
            do { ++current; } while (IsFree());
        }

        Iterator(const Entry* end) : current(end), limit(end) {}
        bool operator!=(const Iterator& other) const { return current != other.current; }

        Iterator(const BSTScatterTableBase& table) : current(0), limit(0)
        {
            if (table.pTable)
            {
                limit = table.pTable + table.uiSize;
                current = table.pTable;
                while (IsFree())
                    ++current;
            }
        }
    };

    Iterator begin() const { return Iterator(*this); }
    Iterator end() const { return Iterator(pTable ? pTable + this->uiSize : 0); }

    // src: PC_PDB_2019 0x1405e99e0
    template <class F> void ForEachImpl(const F& aFunctor) const
    {
        Iterator it = begin();
        Iterator last = end();
        for (; it != last; ++it)
            aFunctor(it.current->key, it.current->value);
    }

};

typedef BSTScatterTableEntry<unsigned, BGSLocation*, BSTScatterTableDefaultKVStorage> LocationEntry;
typedef BSTScatterTableTraits<unsigned, BGSLocation*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<unsigned>, BSTScatterTableHeapAllocator<LocationEntry>, 8> LocationTraits;
template void BSTScatterTableBase<LocationTraits>::ForEachImpl(const lambda_5b4d7653ebb31ef07cbd58b968724462&) const;
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5b4d7653

// @f4 0x1405e9c20  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_cfce8604 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// The buffer a save game is written to.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (the
// data at +8, its capacity at +0x10, the bytes written at +0x14)
class BGSSaveGameBuffer {
public:
    // BGSSaveGameBuffer::SaveFormID  // src: modding community (Buffout 4 PDB)
    void SaveFormID(uint32_t formID, uint32_t flags);
    // BGSSaveGameBuffer::SaveFormID  // src: modding community (Buffout 4 PDB)
    void BGSSaveGameBuffer_SaveFormID_TESForm(TESForm* form, uint32_t flags);
    // BGSSaveGameBuffer::ExpandBuffer  // src: modding community (Buffout 4 PDB)
    void ExpandBuffer(uint32_t size);

    // Writes one value.  src: modding community (Buffout 4 PDB, name)
    template <class T>
    void SaveSimpleData(T value)
    {
        uint32_t newSize = size + sizeof(T);
        if (newSize > capacity) {
            ExpandBuffer(newSize);
        }
        *reinterpret_cast<T*>(data + size) = value;
        size = newSize;
    }

    uint64_t pad00;
    char* data;
    uint32_t capacity;
    uint32_t size;
};

// A hash table: form ids to counts.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class CountTable {
public:
    struct Entry {
        uint32_t key;
        uint32_t value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_cfce860408249e45e758144a5a413bba_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_cfce8604(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_cfce860408249e45e758144a5a413bba_: saves each key with its count (its type has no name in C++).
struct SaveCounts {
    BSContainer::ForEachResult operator()(uint32_t& key, uint32_t& count)
    {
        buffer->SaveFormID(key, 0);
        buffer->SaveSimpleData(count);
        return BSContainer::kContinue;
    }

    BGSSaveGameBuffer*& buffer;
};

// Calls the functor on each used entry until it says to stop.
template <>
void CountTable::BSTScatterTableBase_ForEachImpl_lambda_cfce8604<SaveCounts>(SaveCounts& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_cfce8604

// @f4 0x1405e9d10  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_ClearAllSaidOnceInfosFunctor {


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        T* p;
        const_iterator(T* ap) : p(ap) {}
        T& operator*() const { return *p; }
        const_iterator& operator++() { ++p; return *this; }
        bool operator!=(const const_iterator& o) const { return p != o.p; }
    };

    const_iterator begin() const
    {
        return const_iterator(!size ? 0 : static_cast<T*>(data));
    }

    const_iterator end() const
    {
        return const_iterator(!size ? 0 : static_cast<T*>(data) + size);
    }
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    uint64_t uiHeader;
    Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value mapped_type;
    typedef Allocator allocator_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

class TESQuest
{
public:
    class ClearAllSaidOnceInfosFunctor
    {
    public:
        void operator()(TESTopic* apTopic) const
        {
            apTopic->ClearSaidOnceInfos();
        }
    };

    template <class Functor>
    class ForEachTopicFunctor
    {
    public:
        const Functor& rFunctor;

        void operator()(const BSTScatterTableEntry<BGSDialogueBranch*, BSTArray<TESTopic*>*, BSTScatterTableDefaultKVStorage>& arEntry) const
        {
            BSTArray<TESTopic*>* pTopics = arEntry.value;
            if (pTopics)
            {
                for (BSTArray<TESTopic*>::const_iterator pIt = pTopics->begin(), pEnd = pTopics->end(); pIt != pEnd; ++pIt)
                {
                    rFunctor(*pIt);
                }
            }
        }
    };
};

template <class Traits>
struct BSTScatterTableBase
{
    typedef typename Traits::entry_type entry_type;
    typedef typename Traits::allocator_type allocator_type;

    struct const_iterator
    {
        const entry_type* pCur;
        const entry_type* pEnd;

        const_iterator() : pCur(0), pEnd(0) {}

        const_iterator(const entry_type* apStart, const entry_type* apEnd) : pCur(apStart), pEnd(apEnd) {}

        void AdvanceToValid()
        {
            while (pCur < pEnd ? pCur->pNext == 0 : false)
                ++pCur;
        }

        const entry_type& operator*() const { return *pCur; }

        const_iterator& operator++()
        {
            do
            {
                ++pCur;
            } while (pCur < pEnd && !pCur->pNext);
            return *this;
        }

        bool operator!=(const const_iterator& arOther) const { return pCur != arOther.pCur; }
    };

    uint32_t uiFlags;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    entry_type* pSentinel;
    allocator_type kAllocator;

    const_iterator begin() const
    {
        const_iterator it;
        const entry_type* pEntries = kAllocator.pEntries;
        if (pEntries)
        {
            it.pCur = pEntries;
            it.pEnd = pEntries + uiSize;
            it.AdvanceToValid();
        }
        return it;
    }

    const_iterator end() const
    {
        const entry_type* pEntries = kAllocator.pEntries;
        const entry_type* pEnd = pEntries ? (pEntries + uiSize) : 0;
        return const_iterator(pEnd, pEnd);
    }

protected:
    template <class Functor>
    void ForEachImpl(const Functor& aFunctor) const;
};

typedef BSTScatterTableTraits<
    BGSDialogueBranch*,
    BSTArray<TESTopic*, BSTArrayHeapAllocator>*,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage> >,
    8>
    BranchTopicTableTraits;

// src: PC_PDB_2019 0x1405e9d10
template <>
template <>
void BSTScatterTableBase<BranchTopicTableTraits>::ForEachImpl<TESQuest::ForEachTopicFunctor<TESQuest::ClearAllSaidOnceInfosFunctor> >(
    const TESQuest::ForEachTopicFunctor<TESQuest::ClearAllSaidOnceInfosFunctor>& aFunctor) const
{
    const_iterator it = begin();
    const_iterator endIt = end();
    for (; it != endIt; ++it)
    {
        aFunctor(*it);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_ClearAllSaidOnceInfosFunctor

// @f4 0x1405e9df0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_ContainsDialogueOfSubtypeFunctor {

// src: RTTI
class TESFullName {
public:
    virtual ~TESFullName();

    const char* fullName;  // src: reasoned name
};

// src: RTTI. Field names describe dialogue topic data.
class TESTopic : public TESForm, public TESFullName {
public:
    uint8_t topicFlags;
    uint8_t dialogueType;
    uint16_t subtype;
    uint32_t subtypeName;
    BGSDialogueBranch* ownerBranch;
};

// src: modding community
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* begin() { return size == 0 ? 0 : static_cast<T*>(this->data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(this->data) + size; }

    template <class Functor>
    void ForEach(Functor& aFunctor)
    {
        T* current = begin();
        T* last = end();
        for (; current != last; ++current) {
            if (!aFunctor(*current))
                break;
        }
    }
};

// src: PC_PDB_2019
class TESQuest {
public:
    class ContainsDialogueOfSubtypeFunctor {
    public:
        TESTopic* topic;  // src: reasoned name
        BGSDialogueBranch* branch;  // src: reasoned name
        uint32_t subtype;  // src: reasoned name

        bool operator()(TESTopic* aTopic)
        {
            if ((!branch || aTopic->ownerBranch == branch) && aTopic->subtype == subtype)
                topic = aTopic;
            return topic == 0;
        }
    };

    template <class Functor>
    class ForEachTopicFunctor {
    public:
        Functor& rFunctor;

        void operator()(BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>* aTopics) const
        {
            if (aTopics)
                aTopics->ForEach(rFunctor);
        }
    };
};

// src: PC_PDB_2019

template <class Key>
struct BSTScatterTableDefaultHashPolicy;

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
    uint64_t allocationState;  // src: reasoned name
    Entry* entries;  // src: reasoned name
};

template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned Alignment>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
    typedef Allocator EntryAllocator;
};

template <class Traits>
class BSTScatterTableBase {
    typedef typename Traits::Entry Entry;

    // src: reasoned names for the hash table state
    uint32_t hashShift;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;
    typename Traits::EntryAllocator allocator;

    // src: reasoned name
    class ConstIterator {
    public:
        ConstIterator() : current(0), last(0) {}
        explicit ConstIterator(const Entry* aLast) : current(aLast), last(aLast) {}

        void Reset(const Entry* aCurrent, const Entry* aLast)
        {
            last = aLast;
            current = aCurrent;
            const Entry*& entry = current;
            while (entry < aLast ? entry->next == 0 : false)
                ++entry;
        }

        void operator++()
        {
            do {
                ++current;
            } while (current < last && !current->next);
        }

        bool operator!=(const ConstIterator& other) const { return current != other.current; }

        const Entry* operator->() const { return current; }

    private:
        const Entry* current;
        const Entry* last;
    };

    ConstIterator begin() const
    {
        const Entry* entries = allocator.entries;
        ConstIterator iter;
        if (entries)
            iter.Reset(entries, entries + capacity);
        return iter;
    }

    ConstIterator end() const
    {
        const Entry* entries = allocator.entries;
        if (entries)
            return ConstIterator(entries + capacity);
        return ConstIterator();
    }

protected:
    template <class Functor>
    void ForEachImpl(const Functor& aFunctor) const;
};

typedef BSTArray<TESTopic*, BSTArrayHeapAllocator>* TopicArrayPtr;  // src: reasoned name
typedef BSTScatterTableTraits<
    BGSDialogueBranch*, TopicArrayPtr, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
    BSTScatterTableHeapAllocator<
        BSTScatterTableEntry<BGSDialogueBranch*, TopicArrayPtr, BSTScatterTableDefaultKVStorage> >,
    8> BranchTopicTraits;  // src: reasoned name

// src: PC_PDB_2019 0x1405e9df0
template <>
template <>
void BSTScatterTableBase<BranchTopicTraits>::ForEachImpl(
    const TESQuest::ForEachTopicFunctor<TESQuest::ContainsDialogueOfSubtypeFunctor>& aFunctor) const
{
    ConstIterator current = begin();
    ConstIterator last = end();
    for (; current != last; ++current)
        aFunctor(current->key, current->value);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_ContainsDialogueOfSubtypeFunctor

// @f4 0x1405e9ee0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_ContainsKeywordDialogueFunctor {
namespace BSContainer
{
    enum ForEachResult
    {
        kContinue = 0,
        kStop = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    // Calls the functor on every element until it asks to stop.
    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& arFunctor)
    {
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            if (arFunctor(*it) == BSContainer::kStop)
                return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }
};


// src: PC_PDB_2019 (TESTopic: the subtype at 0x32, the owning branch at 0x38, the keyword at 0x48)
class TESTopic : public TESForm
{
public:
    char cData20[0x32 - 0x20];
    unsigned short usSubtype;            // 0x32
    char cData34[0x38 - 0x34];
    BGSDialogueBranch* pOwnerBranch;     // 0x38
    char cData40[0x48 - 0x40];
    BGSKeyword* pKeyword;                // 0x48
};

template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize> struct BSTScatterTableTraits;

// src: PC_PDB_2019 (TESQuest: walks its topics branch by branch)
class TESQuest : public TESForm
{
public:
    // Hands every topic of a branch's topic array to a topic functor.
    template <class Functor>
    class ForEachTopicFunctor
    {
    public:
        BSContainer::ForEachResult operator()(BGSDialogueBranch* const& arpBranch, BSTArray<TESTopic*>* const& arpTopics) const
        {
            if (arpTopics)
                arpTopics->ForEach(rFunctor);
            return BSContainer::kContinue;
        }

        Functor& rFunctor;
    };
};

namespace
{
    // Finds the first topic of a branch (any branch when none is set) with the keyword (subtype 0) or, without a
    // keyword, any subtype 2 topic.
    // src: PC_PDB_2019 (anonymous ContainsKeywordDialogueFunctor)
    class ContainsKeywordDialogueFunctor
    {
    public:
        BSContainer::ForEachResult operator()(TESTopic* apTopic)
        {
            if (!pBranch || apTopic->pOwnerBranch == pBranch)
            {
                switch (apTopic->usSubtype)
                {
                case 0:
                    if (pKeyword == apTopic->pKeyword)
                        pFound = apTopic;
                    break;
                case 2:
                    if (!pKeyword)
                        pFound = apTopic;
                    break;
                }
            }
            return pFound ? BSContainer::kStop : BSContainer::kContinue;
        }

        TESTopic* pFound;                // 0x00
        BGSKeyword* pKeyword;            // 0x08
        BGSDialogueBranch* pBranch;      // 0x10
    };
}

// src: PC_PDB_2019 (BSTScatterTableBase: the capacity at 0x04, the entries at 0x20; entry = key, value, next)
template <class Traits>
class BSTScatterTableBase;

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
class BSTScatterTableBase<BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, MinSize> >
{
public:
    struct Entry
    {
        Key kKey;          // 0x00
        Value kValue;      // 0x08
        Entry* pNext;      // 0x10
    };

    class iterator
    {
    public:
        iterator() : pEntry(0), pEnd(0) {}
        void SkipEmpty()
        {
            while (!IsValid())
                ++pEntry;
        }
        bool IsValid() const { return pEntry >= pEnd || pEntry->pNext; }
        bool operator!=(const iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        iterator& operator++()
        {
            ++pEntry;
            while (!IsValid())
                ++pEntry;
            return *this;
        }
        Entry* operator->() const { return pEntry; }

        Entry* pEntry;
        Entry* pEnd;
    };

    iterator begin() const
    {
        iterator it;
        if (pEntries)
        {
            it.pEnd = pEntries + uiCapacity;
            it.pEntry = pEntries;
            it.SkipEmpty();
        }
        return it;
    }
    iterator end() const
    {
        iterator it;
        it.pEntry = pEntries ? pEntries + uiCapacity : 0;
        return it;
    }

protected:
    template <class Functor>
    void ForEachImpl(const Functor& aFunctor) const;

    uint32_t uiPad00;
    uint32_t uiCapacity;    // 0x04
    char cTableData[0x18];
    Entry* pEntries;        // 0x20
};

// Calls the functor on every entry until it asks to stop.
// src: PC_PDB_2019 0x1405e9ee0
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
template <class Functor>
void BSTScatterTableBase<BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, MinSize> >::ForEachImpl(const Functor& aFunctor) const
{
    for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        if (aFunctor(it->kKey, it->kValue) == BSContainer::kStop)
            break;
    }
}

template void BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch*, BSTArray<TESTopic*>*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch*, BSTArray<TESTopic*>*, BSTScatterTableDefaultKVStorage> >, 8> >::ForEachImpl<TESQuest::ForEachTopicFunctor<ContainsKeywordDialogueFunctor> >(
    const TESQuest::ForEachTopicFunctor<ContainsKeywordDialogueFunctor>& aFunctor) const;
}   // namespace ns_BSTScatterTableBase_ForEachImpl_ContainsKeywordDialogueFunctor

// @f4 0x1405e9fe0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_GetAllMatchingInfosFunctor {
// BSTScatterTableBase<..BGSDialogueBranch*, BSTArray<TESTopic*>*..>::ForEachImpl<TESQuest::ForEachTopicFunctor<TESQuest::GetAllMatchingInfosFunctor>>
// src: PC_PDB_2019 0x1405e9fe0

namespace BSContainer
{
	enum ForEachResult
	{
		kStop = 0,
		kContinue = 1
	};
}

template <class T, class Allocator>
class BSTArray;

namespace BSContainer
{
	template <class Container, class Functor>
	ForEachResult ForEach(Container& arContainer, Functor& arFunctor)
	{
		ForEachResult eResult = kContinue;
		for (typename Container::iterator it = arContainer.begin(), itEnd = arContainer.end(); it != itEnd; ++it)
		{
			eResult = arFunctor(*it);
			if (eResult != kContinue)
				break;
		}
		return eResult;
	}
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	class iterator
	{
	public:
		iterator(T* apItem) : pItem(apItem) {}
		T& operator*() const { return *pItem; }
		iterator& operator++() { ++pItem; return *this; }
		bool operator!=(const iterator& aRHS) const { return pItem != aRHS.pItem; }
		T* pItem;
	};
	bool empty() const { return size == 0; }
	iterator begin() const { return iterator(empty() ? 0 : static_cast<T*>(Allocator::data)); }
	iterator end() const { return iterator(empty() ? 0 : static_cast<T*>(Allocator::data) + size); }
};


template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableBase
{
public:
	typedef typename Traits::EntryType Entry;

	static bool IsEndOrValid(const Entry* p, const Entry* e) { return p >= e || p->pNext != 0; }

protected:
	template <class Functor>
	void ForEachImpl(const Functor& aFunctor) const;

public:
	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

class TESQuest
{
public:
	class GetAllMatchingInfosFunctor
	{
	public:
		BSContainer::ForEachResult operator()(TESTopic* apTopic);
	};

	template <class F>
	class ForEachTopicFunctor
	{
	public:
		template <class Entry>
		BSContainer::ForEachResult operator()(const Entry& arEntry) const
		{
			if (arEntry.value)
				BSContainer::ForEach(*arEntry.value, rFunctor);
			return BSContainer::kContinue;
		}

		F& rFunctor;
	};
};

typedef BSTScatterTableEntry<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage> TopicEntry;
typedef BSTScatterTableTraits<BGSDialogueBranch*, BSTArray<TESTopic*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>, BSTScatterTableHeapAllocator<TopicEntry>, 8> TopicTraits;

template <>
template <>
void BSTScatterTableBase<TopicTraits>::ForEachImpl<TESQuest::ForEachTopicFunctor<TESQuest::GetAllMatchingInfosFunctor> >(
	const TESQuest::ForEachTopicFunctor<TESQuest::GetAllMatchingInfosFunctor>& aFunctor) const
{
	const Entry* pCurrent = 0;
	const Entry* pEnd = 0;
	if (kAllocator.pEntries)
	{
		pCurrent = kAllocator.pEntries;
		pEnd = kAllocator.pEntries + uiCapacity;
		while (!IsEndOrValid(pCurrent, pEnd))
			++pCurrent;
	}
	const Entry* pStop = kAllocator.pEntries ? kAllocator.pEntries + uiCapacity : 0;
	while (pCurrent != pStop)
	{
		if (aFunctor(*pCurrent) != BSContainer::kContinue)
			break;
		do
		{
			++pCurrent;
		} while (pCurrent < pEnd && !pCurrent->pNext);
	}
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_GetAllMatchingInfosFunctor

// @f4 0x1405ea0e0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_HasGreetingsFunctor {
// addr: 0x1405ea1a0
// src: public symbol PC_PDB_2019 0x1405ea1a0


struct TESTopic
{
    uint8_t pad00[0x32];
    uint16_t eSubtype; // +0x32
};

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

struct TopicArray : BSTArrayHeapAllocator, BSTArrayBase
{
    struct TopicIterator
    {
        TESTopic** p;
        TESTopic*& operator*() const { return *p; }
        TopicIterator& operator++() { ++p; return *this; }
        bool operator!=(TESTopic** o) const { return p != o; }
    };
    TopicIterator begin() { TopicIterator r; r.p = size == 0 ? 0 : static_cast<TESTopic**>(data); return r; }
    TESTopic** end() { return size == 0 ? 0 : static_cast<TESTopic**>(data) + size; }

    template <class Functor>
    ForEachResult ForEach(Functor& aFunctor)
    {
        ForEachResult eResult = kContinue;
        TopicIterator it = begin();
        TESTopic** itEnd = end();
        for (; it != itEnd; ++it)
        {
            eResult = aFunctor(*it);
            if (eResult != kContinue)
                break;
        }
        return eResult;
    }
};

struct HasGreetingsFunctor
{
    bool bHasHellos;

    ForEachResult operator()(TESTopic* apTopic)
    {
        if (apTopic->eSubtype == 0x76)
            bHasHellos = true;
        return kContinue;
    }
};

struct ForEachTopicFunctor
{
    HasGreetingsFunctor& rFunctor;

    ForEachResult operator()(BGSDialogueBranch* /*apBranch*/, TopicArray* apTopics) const
    {
        if (apTopics)
            return apTopics->ForEach(rFunctor);
        return kContinue;
    }
};

struct BranchTopicEntry
{
    static bool IsSlotUnused(const BranchTopicEntry* apEntry, const BranchTopicEntry* apEnd)
    {
        return apEntry < apEnd && apEntry->pNext == 0;
    }

    BGSDialogueBranch* pKey;      // +0x00
    TopicArray* pValue;           // +0x08
    BranchTopicEntry* pNext;      // +0x10
};

struct BranchTopicTable
{
    uint32_t uiPad00;                       // +0x00
    uint32_t uiSize;                        // +0x04
    uint32_t uiFree;                        // +0x08
    uint32_t uiGood;                        // +0x0C
    void* pEOL;                             // +0x10
    void* pAllocPad;                        // +0x18
    const BranchTopicEntry* pTable; // +0x20

    struct BranchTopicIterator
    {
        const BranchTopicEntry* pEntry;
        const BranchTopicEntry* pEnd;

        BranchTopicIterator(const BranchTopicEntry* apEntry, const BranchTopicEntry* apEnd)
            : pEntry(apEntry), pEnd(apEnd) {}

        BranchTopicIterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }

        bool operator!=(const BranchTopicEntry* apOther) const
        {
            return pEntry != apOther;
        }

        const BranchTopicEntry& operator*() const { return *pEntry; }
    };

    BranchTopicIterator begin() const
    {
        const BranchTopicEntry* pEntry = 0;
        const BranchTopicEntry* pEnd = 0;
        if (pTable)
        {
            pEnd = pTable + uiSize;
            pEntry = pTable;
            while (BranchTopicEntry::IsSlotUnused(pEntry, pEnd))
                ++pEntry;
        }
        return BranchTopicIterator(pEntry, pEnd);
    }

    const BranchTopicEntry* end() const
    {
        return pTable ? pTable + uiSize : 0;
    }

    void BSTScatterTableBase_ForEachImpl_HasGreetingsFunctor(const ForEachTopicFunctor& aFunctor) const;
};

void BranchTopicTable::BSTScatterTableBase_ForEachImpl_HasGreetingsFunctor(const ForEachTopicFunctor& aFunctor) const
{
    BranchTopicIterator it = begin();
    const BranchTopicEntry* pLast = end();
    while (it != pLast)
    {
        aFunctor((*it).pKey, (*it).pValue);
        ++it;
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_HasGreetingsFunctor

// @f4 0x1405ea1a0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_HasHellosFunctor {
// addr: 0x1405ea1a0
// src: public symbol PC_PDB_2019 0x1405ea1a0


struct TESTopic
{
    uint8_t pad00[0x32];
    uint16_t eSubtype; // +0x32
};

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

struct TopicArray : BSTArrayHeapAllocator, BSTArrayBase
{
    struct TopicIterator
    {
        TESTopic** p;
        TESTopic*& operator*() const { return *p; }
        TopicIterator& operator++() { ++p; return *this; }
        bool operator!=(TESTopic** o) const { return p != o; }
    };
    TopicIterator begin() { TopicIterator r; r.p = size == 0 ? 0 : static_cast<TESTopic**>(data); return r; }
    TESTopic** end() { return size == 0 ? 0 : static_cast<TESTopic**>(data) + size; }

    template <class Functor>
    ForEachResult ForEach(Functor& aFunctor)
    {
        ForEachResult eResult = kContinue;
        TopicIterator it = begin();
        TESTopic** itEnd = end();
        for (; it != itEnd; ++it)
        {
            eResult = aFunctor(*it);
            if (eResult != kContinue)
                break;
        }
        return eResult;
    }
};

struct HasHellosFunctor
{
    bool bHasHellos;

    ForEachResult operator()(TESTopic* apTopic)
    {
        if (apTopic->eSubtype == 0x58)
            bHasHellos = true;
        return kContinue;
    }
};

struct ForEachTopicFunctor
{
    HasHellosFunctor& rFunctor;

    ForEachResult operator()(BGSDialogueBranch* /*apBranch*/, TopicArray* apTopics) const
    {
        if (apTopics)
            return apTopics->ForEach(rFunctor);
        return kContinue;
    }
};

struct BranchTopicEntry
{
    static bool IsSlotUnused(const BranchTopicEntry* apEntry, const BranchTopicEntry* apEnd)
    {
        return apEntry < apEnd && apEntry->pNext == 0;
    }

    BGSDialogueBranch* pKey;      // +0x00
    TopicArray* pValue;           // +0x08
    BranchTopicEntry* pNext;      // +0x10
};

struct BranchTopicTable
{
    uint32_t uiPad00;                       // +0x00
    uint32_t uiSize;                        // +0x04
    uint32_t uiFree;                        // +0x08
    uint32_t uiGood;                        // +0x0C
    void* pEOL;                             // +0x10
    void* pAllocPad;                        // +0x18
    const BranchTopicEntry* pTable; // +0x20

    struct BranchTopicIterator
    {
        const BranchTopicEntry* pEntry;
        const BranchTopicEntry* pEnd;

        BranchTopicIterator(const BranchTopicEntry* apEntry, const BranchTopicEntry* apEnd)
            : pEntry(apEntry), pEnd(apEnd) {}

        BranchTopicIterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }

        bool operator!=(const BranchTopicEntry* apOther) const
        {
            return pEntry != apOther;
        }

        const BranchTopicEntry& operator*() const { return *pEntry; }
    };

    BranchTopicIterator begin() const
    {
        const BranchTopicEntry* pEntry = 0;
        const BranchTopicEntry* pEnd = 0;
        if (pTable)
        {
            pEnd = pTable + uiSize;
            pEntry = pTable;
            while (BranchTopicEntry::IsSlotUnused(pEntry, pEnd))
                ++pEntry;
        }
        return BranchTopicIterator(pEntry, pEnd);
    }

    const BranchTopicEntry* end() const
    {
        return pTable ? pTable + uiSize : 0;
    }

    void BSTScatterTableBase_ForEachImpl_HasHellosFunctor(const ForEachTopicFunctor& aFunctor) const;
};

void BranchTopicTable::BSTScatterTableBase_ForEachImpl_HasHellosFunctor(const ForEachTopicFunctor& aFunctor) const
{
    BranchTopicIterator it = begin();
    const BranchTopicEntry* pLast = end();
    while (it != pLast)
    {
        aFunctor((*it).pKey, (*it).pValue);
        ++it;
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_HasHellosFunctor

// @f4 0x1405ea260  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_ClearArraysFunctor {
extern "C" uint32_t TESQuest_ClearArraysFunctor_operator_call(void* visitor, uint64_t key, uint64_t val);

struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied key/value hash-table entries until visitor returns 0.
// src: reasoned name
void TraverseEntries(Table* table, void* aFunctor) {
    Iter it = table->Begin();
    Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = TESQuest_ClearArraysFunctor_operator_call(aFunctor, it.cur->key, it.cur->val);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_ClearArraysFunctor

// @f4 0x1405ea310  shared/fileio/TESDataHandler.h:719
namespace ns_TESDataHandler_ForEachInteriorCell_CheckRefAgainstConditionsFunc {
// TESDataHandler::ForEachInteriorCell<ForEachReferenceFunc<`anonymous namespace'::CheckRefAgainstConditionsFunc> >
// src: PC_PDB_2019 0x1405ea310
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

namespace { struct CheckRefAgainstConditionsFunc { void* p; }; }

BSContainer::ForEachResult TESObjectCELL_ForEachReference_CheckRefAgainstConditionsFunc(TESObjectCELL* apCell, CheckRefAgainstConditionsFunc& arFunc); // TESObjectCELL::ForEachReference<...>

template <class F> struct ForEachReferenceFunc
{
    F& rFunc;
    BSContainer::ForEachResult operator()(TESObjectCELL* apCell) const { return TESObjectCELL_ForEachReference_CheckRefAgainstConditionsFunc(apCell, rFunc); }
};

template <class T> struct NiTPrimitiveArray
{
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
};

class TESDataHandler
{
public:
    char pad[0xf60];
    NiTPrimitiveArray<TESObjectCELL*> interiorCells; // +0xf60
    template <class F> BSContainer::ForEachResult ForEachInteriorCell(const F& arFunc, TESObjectCELL* apStartInt);
};

template <class F> BSContainer::ForEachResult TESDataHandler::ForEachInteriorCell(const F& arFunc, TESObjectCELL* apStartInt)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    unsigned int uiCount = interiorCells.m_usSize;
    unsigned int i = 0;
    if (apStartInt)
    {
        for (; i < uiCount; i++)
        {
            if (apStartInt == interiorCells.m_pBase[i])
                break;
        }
    }
    for (; i < uiCount && result == BSContainer::kContinue; i++)
    {
        TESObjectCELL* pCell = interiorCells.m_pBase[i];
        if (pCell)
            result = arFunc(pCell);
    }
    return result;
}

template BSContainer::ForEachResult TESDataHandler::ForEachInteriorCell<ForEachReferenceFunc<CheckRefAgainstConditionsFunc> >(const ForEachReferenceFunc<CheckRefAgainstConditionsFunc>&, TESObjectCELL*);
}   // namespace ns_TESDataHandler_ForEachInteriorCell_CheckRefAgainstConditionsFunc

// @f4 0x1405ea3c0  shared/extradata/ExtraDataList.h:1178
namespace ns_ExtraDataList_ForEachLinkedRef_CheckRefAgainstConditionsFunc {
struct Inner_ExtraDataList_ForEachLinkedRef_CheckRefAgainstConditionsFunc { void* a; };
struct Node_ExtraDataList_ForEachLinkedRef_CheckRefAgainstConditionsFunc { void* f00; void* f08; void* f10; Inner_ExtraDataList_ForEachLinkedRef_CheckRefAgainstConditionsFunc inner; };
struct Args_ExtraDataList_ForEachLinkedRef_CheckRefAgainstConditionsFunc { void* value; Node_ExtraDataList_ForEachLinkedRef_CheckRefAgainstConditionsFunc* node; uint8_t* flag; };

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();
Node_ExtraDataList_ForEachLinkedRef_CheckRefAgainstConditionsFunc* BaseExtraList_GetExtraData(BaseExtraList* pool, uint8_t size) throw();
void BSTArray_ForEach_lambda_662347f5(Inner_ExtraDataList_ForEachLinkedRef_CheckRefAgainstConditionsFunc* inner, Args_ExtraDataList_ForEachLinkedRef_CheckRefAgainstConditionsFunc* args) throw();

struct Guard_ExtraDataList_ForEachLinkedRef_CheckRefAgainstConditionsFunc {
    explicit Guard_ExtraDataList_ForEachLinkedRef_CheckRefAgainstConditionsFunc(BSReadWriteLock* l) throw() : lock(l) { BSReadWriteLock_LockForRead(l); }
    void Release() throw() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    BSReadWriteLock* lock;
};

class ExtraDataList {
public:
    void ExtraDataList_ForEachLinkedRef_CheckRefAgainstConditionsFunc(void* value) throw();

    void* f00;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraRWLock;
};

void ExtraDataList::ExtraDataList_ForEachLinkedRef_CheckRefAgainstConditionsFunc(void* arFunc) throw()
{
    Guard_ExtraDataList_ForEachLinkedRef_CheckRefAgainstConditionsFunc guard(&ExtraRWLock);
    Node_ExtraDataList_ForEachLinkedRef_CheckRefAgainstConditionsFunc* node = BaseExtraList_GetExtraData(&ExtraData, 0x50);
    guard.Release();
    if (node) {
        uint8_t flag = 1;
        Args_ExtraDataList_ForEachLinkedRef_CheckRefAgainstConditionsFunc args = { arFunc, node, &flag };
        BSTArray_ForEach_lambda_662347f5(&node->inner, &args);
    }
}
}   // namespace ns_ExtraDataList_ForEachLinkedRef_CheckRefAgainstConditionsFunc

// @f4 0x1405ea440  shared/fileio/TES.h:522
namespace ns_TES_ForEachLoadedCell_ForEachReferenceFunc_CheckRefAgainstConditionsFunc {
// addr: 0x14053fd70
// src: Fallout4 PC_PDB_2019 0x14053fd70 TES::ForEachLoadedCell


struct ForEachReferenceFunc {
    void* pLambda;
};

struct TES {
    char pad[0x18];
    GridCellArray* pGridCellA;
    int ForEachLoadedCell(ForEachReferenceFunc& arFunc);
};

extern "C" void* tes_2;
extern "C" int GridCellArray_ForEachAttachedCell_CheckRefAgainstConditionsFunc(void* apGrid, ForEachReferenceFunc& arFunc);
extern "C" TESObjectCELL* TES_GetSkyCell(const TES* apTES);
extern "C" int TESObjectCELL_ForEachReference_CheckRefAgainstConditionsFunc(TESObjectCELL* apCell, ForEachReferenceFunc aFunc);

int TES::ForEachLoadedCell(ForEachReferenceFunc& arFunc) {
    int iResult;
    TESObjectCELL* pInterior = *(TESObjectCELL**)((char*)tes_2 + 0x58);
    if (pInterior) {
        iResult = TESObjectCELL_ForEachReference_CheckRefAgainstConditionsFunc(pInterior, arFunc);
    } else {
        iResult = GridCellArray_ForEachAttachedCell_CheckRefAgainstConditionsFunc(pGridCellA, arFunc);
        if (iResult == 1) {
            TESObjectCELL* pSky = TES_GetSkyCell(this);
            if (pSky && pSky->cCellState == 8)
                iResult = TESObjectCELL_ForEachReference_CheckRefAgainstConditionsFunc(pSky, arFunc);
        }
    }
    return iResult;
}
}   // namespace ns_TES_ForEachLoadedCell_ForEachReferenceFunc_CheckRefAgainstConditionsFunc

// @f4 0x1405ea4d0  shared/fileio/TES.h:728
namespace ns_TES_ForEachLoadedReference_CheckRefAgainstConditionsFunc {
struct GridDistantArray;
struct NiDirectionalLight;
class CheckRefAgainstConditionsFunc;
typedef CheckRefAgainstConditionsFunc LoadedRefFunc;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
using BSContainer::ForEachResult;
class TESObjectCELL;
class GridCellArray {
public:
    ForEachResult GridCellArray_ForEachAttachedCell_CheckRefAgainstConditionsFunc(const ForEachReferenceFunc<LoadedRefFunc>& func);
};


class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    ForEachResult TESObjectCELL_ForEachReference_CheckRefAgainstConditionsFunc(const CheckRefAgainstConditionsFunc& func);
};

namespace BSResource { namespace Archive2 { class StreamOpenedEvent; } }

class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent> {
public:
    GridDistantArray* pGridDistantA;
    GridCellArray* pGridCellA;
    NiNode* pObjRoot;
    NiNode* pLODLandRoot;
    NiNode* pObjLODWaterRoot;
    NiDirectionalLight* pObjLight;
    NiFogProperty* pObjFog;
    int iCurrentGridX;
    int iCurrentGridY;
    int iCurrentQueuedX;
    int iCurrentQueuedY;
    TESObjectCELL* pInteriorCell;

    TESObjectCELL* GetSkyCell() const;
    template<class F> ForEachResult ForEachLoadedReference(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* tes_2;

// src: PC_PDB_2019 0x1405ea4d0
template<> ForEachResult TES::ForEachLoadedReference(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    TESObjectCELL* interior = tes_2->pInteriorCell;
    {
        ForEachReferenceFunc<LoadedRefFunc> func(arFunc);
        if (interior)
            goto visitInterior;
        result = pGridCellA->GridCellArray_ForEachAttachedCell_CheckRefAgainstConditionsFunc(func);
    }
    if (result == BSContainer::kContinue) {
        TESObjectCELL* sky = GetSkyCell();
        if (sky && sky->cCellState == 8)
            result = sky->TESObjectCELL_ForEachReference_CheckRefAgainstConditionsFunc(arFunc);
    }
    goto done;

visitInterior:
    result = interior->TESObjectCELL_ForEachReference_CheckRefAgainstConditionsFunc(arFunc);
done:
    return result;
}
}   // namespace ns_TES_ForEachLoadedReference_CheckRefAgainstConditionsFunc

// @f4 0x1405ea560  shared/tesforms/world/TESWorldSpace.h:462
namespace ns_TESWorldSpace_ForEachMobilePersistentRef_CheckRefAgainstConditionsFunc {
extern BSSpinLock TESWorldSpace_PersistentDataLock;
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseAttempts);

uint32_t BSTArray_ForEach_TESObjectREFR_CheckRefAgainstConditionsFunc(Part* part, void* argument);

struct TESWorldSpace
{
    char pad000[0xc8];
    Part part;    // 0xc8
    uint32_t ForEachMobilePersistentRef(void* argument);
};

// Calls the part at +0xc8 while holding the global lock, and returns its result.
uint32_t TESWorldSpace::ForEachMobilePersistentRef(void* aFunc)
{
    BSSpinLock_Lock(&TESWorldSpace_PersistentDataLock, 0);
    uint32_t result = BSTArray_ForEach_TESObjectREFR_CheckRefAgainstConditionsFunc(&part, aFunc);
    uint32_t lockCount = TESWorldSpace_PersistentDataLock.lockCount;
    if (lockCount - 1 == 0)
    {
        TESWorldSpace_PersistentDataLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&TESWorldSpace_PersistentDataLock.lockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&TESWorldSpace_PersistentDataLock.lockCount);
    }
    return result;
}
}   // namespace ns_TESWorldSpace_ForEachMobilePersistentRef_CheckRefAgainstConditionsFunc

// @f4 0x1405ea5f0  shared/extradata/ExtraDataObjects.h:1302
namespace ns_ExtraLinkedRef_ForEachPair_CheckRefAgainstConditionsFunc {
struct ExtraLinkedRef
{
    uint8_t unknown000[0x18];
    uint8_t unknown018;
    void ForEachPair(void* source, uint8_t flag);
};

struct CallArgs
{
    void* unknown000;
    void* unknown008;
    uint8_t* flagPtr;
};

void BSTArray_ForEach_lambda_662347f5(void* object, CallArgs* args);

void ExtraLinkedRef::ForEachPair(void* arFunc, uint8_t abWarn)
{
    CallArgs args;
    args.unknown000 = arFunc;
    args.unknown008 = this;
    args.flagPtr = &abWarn;
    BSTArray_ForEach_lambda_662347f5(&unknown018, &args);
}
}   // namespace ns_ExtraLinkedRef_ForEachPair_CheckRefAgainstConditionsFunc

// @f4 0x1405ea620  shared/tesforms/character/TESQuest.cpp:2718
namespace ns_ForEachPersistentCellReference_CheckRefAgainstConditionsFunc {
// src: PC_PDB_2019 0x1405ea620
struct TESObjectCELL;
struct TESWorldSpace;
struct TESObjectList;
struct CheckRefAgainstConditionsFunc;

struct ForEachWorldSpaceFunctor {
    unsigned int uiStartKey;
    unsigned int uiCursor;
    int eResult;
    CheckRefAgainstConditionsFunc* pFunc;
    TESWorldSpace* pStartWorld;
    bool bStarted;
};

struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct HotloadEventSource {
    BSSpinLock mLock;
    PointerArray pSinksA;
    PointerArray pPendingRegistersA;
    PointerArray pPendingUnregistersA;
    unsigned char cNotifying;
};

struct CellPointerArray {
    void* pVTable;
    TESObjectCELL** pBase;
    unsigned short usMaxSize;
    unsigned short usSize;
    unsigned short usESize;
    unsigned short usGrowBy;
};

struct TESDataHandler : HotloadEventSource {
    char singletonBase;
    TESObjectList* pObjectList;
    PointerArray pFormArrayA[159];
    TESRegionList* pRegionList;
    CellPointerArray arrayInteriorCells;
    int ForEachFormOfType(unsigned int, ForEachWorldSpaceFunctor&);
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

int TESObjectCELL_ForEachReference_CheckRefAgainstConditionsFunc(TESObjectCELL* apCell, CheckRefAgainstConditionsFunc& arFunc);

int ForEachPersistentCellReference_CheckRefAgainstConditionsFunc(CheckRefAgainstConditionsFunc& arFunc, TESObjectCELL* apStartCell, TESWorldSpace* apStartWorld, unsigned int auiStartKey)
{
    TESDataHandler* dh = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    int result;
    if (!apStartWorld) {
        result = 1;
        unsigned int i = 0;
        unsigned int n = dh->arrayInteriorCells.usSize;
        if (apStartCell) {
            for (; i < n; ++i) {
                if (apStartCell == dh->arrayInteriorCells.pBase[i])
                    break;
            }
        }
        for (; i < n; ++i) {
            if (result != 1)
                break;
            TESObjectCELL* c = dh->arrayInteriorCells.pBase[i];
            if (c)
                result = TESObjectCELL_ForEachReference_CheckRefAgainstConditionsFunc(c, arFunc);
        }
        dh = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    } else {
        result = 1;
    }
    if (result == 1) {
        ForEachWorldSpaceFunctor func;
        func.uiStartKey = auiStartKey;
        func.uiCursor = 0x7fff7fff;
        func.eResult = 1;
        func.pFunc = &arFunc;
        func.pStartWorld = apStartWorld;
        func.bStarted = false;
        dh->ForEachFormOfType(WRLD_ID, func);
        result = func.eResult;
    }
    return result;
}
}   // namespace ns_ForEachPersistentCellReference_CheckRefAgainstConditionsFunc

// @f4 0x1405ea740  shared/events/BGSStoryEvent.h:43
namespace ns_BGSStoryEvent_ForEachRefMember_lambda_41724be0 {
bool BGSStoryEvent_CheckMemberType(void* object, int index, int unused);
int TESQuest_lambda_41724be0_operator_call(void* target, int* value);

struct BGSStoryEvent
{
    uint64_t unk00;
    void* slots[6];
    void ForEachRefMember(void* target);
};

void BGSStoryEvent::ForEachRefMember(void* arFunc)
{
    int result = 1;
    for (uint32_t i = 0; i < 6; ++i)
    {
        if (result != 1)
            break;

        if (slots[i] != 0 && BGSStoryEvent_CheckMemberType(this, i, 0))
        {
            int value = (int)(uintptr_t)slots[i];
            result = TESQuest_lambda_41724be0_operator_call(arFunc, &value);
        }
    }
}
}   // namespace ns_BGSStoryEvent_ForEachRefMember_lambda_41724be0

// @f4 0x1405ea8d0  shared/tesforms/character/TESQuest.h:809
namespace ns_TESQuest_ForEachScene_lambda_4b461259 {
extern "C" void BGSSaveLoadGame_UnloadForm(void* manager, void* item, uint8_t flags);

extern void* pSaveLoadGame;

class TESQuest
{
public:
    uint8_t unknown000[0x290];
    void** ScenesA_pBuffer;
    uint8_t unknown298[0x8];
    uint32_t ScenesA_iSize;
public:
    void ForEachScene();
};

void TESQuest::ForEachScene()
{
    void** begin = ScenesA_iSize == 0 ? 0 : ScenesA_pBuffer;
    void** end = ScenesA_iSize == 0 ? 0 : ScenesA_pBuffer + ScenesA_iSize;
    for (void** item = begin; item != end; ++item)
        BGSSaveLoadGame_UnloadForm(pSaveLoadGame, *item, 0);
}
}   // namespace ns_TESQuest_ForEachScene_lambda_4b461259

// @f4 0x1405ea9a0  shared/tesforms/world/BGSLocation.h:362
namespace ns_BGSLocation_ForEachSpecialRef_FindUnloadedDataForSpecialRefVisitor {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}


// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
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

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(Allocator::data) + size); }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }

    // Visits the elements until the functor stops.
    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

// src: PC_PDB_2019 (BSTTuple)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// Where an unloaded reference is.  src: PC_PDB_2019 (UnloadedRefData, 12 bytes; layout from its use)
struct UnloadedRefData
{
    UnloadedRefData(unsigned int auiRefID) : uiRefID(auiRefID), uiParentSpaceID(0), iCellKey(0x7fff7fff) {}
    // Q14: member-wise copies, as the kept BSTArray<UnloadedRefData>::Add 0x14018e690 copies the element dword by dword
    UnloadedRefData(const UnloadedRefData& arRhs) : uiRefID(arRhs.uiRefID), uiParentSpaceID(arRhs.uiParentSpaceID), iCellKey(arRhs.iCellKey) {}
    UnloadedRefData& operator=(const UnloadedRefData& arRhs) { uiRefID = arRhs.uiRefID; uiParentSpaceID = arRhs.uiParentSpaceID; iCellKey = arRhs.iCellKey; return *this; }

    unsigned int uiRefID;
    unsigned int uiParentSpaceID;
    int iCellKey;
};

// src: PC_PDB_2019 (SpecialRefData, 24 bytes)
struct SpecialRefData
{
    BGSLocationRefType* pType;
    UnloadedRefData Data;
};

// Finds the unloaded data of a special reference.  src: PC_PDB_2019 (FindUnloadedDataForSpecialRefVisitor, 16 bytes)
class FindUnloadedDataForSpecialRefVisitor
{
public:
    BSContainer::ForEachResult operator()(const UnloadedRefData& arData)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        // Q14: the element ID is the left operand (the game loads it and compares it with the search ID in memory)
        if (arData.uiRefID == uiSearchID)
        {
            *pFoundData = arData;
            eResult = BSContainer::Stop;
        }
        return eResult;
    }

    UnloadedRefData* pFoundData;
    unsigned int uiSearchID;
};

// src: PC_PDB_2019 (BGSLocation, 320 bytes: SpecialRefsA at 0x80, NewSpecialRefsA at 0xd0)
class BGSLocation
{
public:
    template <class F>
    BSContainer::ForEachResult ForEachSpecialRef(F& aVisitor) const;

    char cData[0x80];
    BSTArray<SpecialRefData> SpecialRefsA;
    char cData2[0xd0 - 0x98];
    BSTArray<BSTTuple<BGSLocationRefType*, unsigned int> > NewSpecialRefsA;
};

// src: PC_PDB_2019 0x1405ea9a0
template <>
BSContainer::ForEachResult BGSLocation::ForEachSpecialRef<FindUnloadedDataForSpecialRefVisitor>(FindUnloadedDataForSpecialRefVisitor& aVisitor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    const unsigned int uiCount = SpecialRefsA.size;
    for (unsigned int i = 0; i < uiCount && eResult == BSContainer::Continue; ++i)
        eResult = aVisitor(SpecialRefsA[i].Data);
    if (eResult == BSContainer::Continue)
    {
        for (BSTArray<BSTTuple<BGSLocationRefType*, unsigned int> >::const_iterator it = NewSpecialRefsA.begin(), itEnd = NewSpecialRefsA.end(); it != itEnd; ++it)
        {
            eResult = aVisitor(UnloadedRefData((*it).second));
            if (eResult != BSContainer::Continue)
                break;
        }
    }
    return eResult;
}
}   // namespace ns_BGSLocation_ForEachSpecialRef_FindUnloadedDataForSpecialRefVisitor

// @f4 0x1405eaaa0  shared/tesforms/world/BGSLocation.h:362
namespace ns_BGSLocation_ForEachSpecialRef_FindUnloadedSpecialRefsForRefTypeVisitor {
struct BGSLocation;
struct FindUnloadedSpecialRefsForRefTypeVisitor;
struct Object3;

struct BGSLocation
{
    uint8_t pad0[0x80];
    void* SpecialRefsA_pBuffer; // +0x80
    uint8_t pad88[0x8];
    int32_t SpecialRefsA_iSize; // +0x90
    uint8_t pad94[0x3c];
    unsigned char md0; // +0xd0
    int ForEachSpecialRef(FindUnloadedSpecialRefsForRefTypeVisitor* apArg1);
};

struct FindUnloadedSpecialRefsForRefTypeVisitor
{
    void* pGoodDataArray; // +0x0
    void* pRefType; // +0x8
    uint8_t pad10[0x8];
    unsigned char bAllowDead; // +0x18
    unsigned char bAllowDisabled; // +0x19
    unsigned char bAllowReserved; // +0x1a
    unsigned char bAllowDestroyed; // +0x1b
};

struct Object3
{
    void* __restrict m0; // +0x0
};

struct StackObj48
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
    int m10; // +0x10
};

void BSTArray_SpecialRefData_BSTArrayHeapAllocator_Add(void*, Object3*);
unsigned char TESQuest_CanRefBeAlias_SpecialRefData(Object3*, int, int, int32_t, unsigned char);
void BSTArray_ForEach_lambda_2b5bf754(void*, void*);

int BGSLocation::ForEachSpecialRef(FindUnloadedSpecialRefsForRefTypeVisitor* aVisitor)
{
    int eres;
    StackObj30 tempdata;
    StackObj48 tmp3;
    eres = BSContainer::Continue;
    int value;
    value = SpecialRefsA_iSize;
    if (value != 0)
    {
        unsigned __int64 cur = (unsigned int)value;
        __int64 cur2 = 0;
        Object3* sub;
        do
        {
            auto t2 = (uint8_t*)SpecialRefsA_pBuffer;
            sub = (Object3*)(t2 + cur2);
            if (sub->m0 == aVisitor->pRefType)
            {
                if ((TESQuest_CanRefBeAlias_SpecialRefData(sub, aVisitor->bAllowDead, aVisitor->bAllowDisabled, aVisitor->bAllowReserved, aVisitor->bAllowDestroyed)) != 0)
                {
                    auto t1 = aVisitor->pGoodDataArray;
                    BSTArray_SpecialRefData_BSTArrayHeapAllocator_Add(t1, sub);
                }
            }
            eres = BSContainer::Continue;
            cur2 = 0x18 + cur2;
            cur = cur - 1;
        } while ((cur) != 0);
    }
    tempdata.m0 = 0;
    tmp3.m0 = &tempdata;
    tempdata.m8 = 0;
    tempdata.m10 = 0x7fff7fff;
    tmp3.m10 = aVisitor;
    tmp3.m8 = &eres;
    BSTArray_ForEach_lambda_2b5bf754(&md0, &tmp3);
    return eres;
}
}   // namespace ns_BGSLocation_ForEachSpecialRef_FindUnloadedSpecialRefsForRefTypeVisitor

// @f4 0x1405eac00  shared/tesforms/character/TESQuest.h:997
namespace ns_TESQuest_ForEachTopicArray_ClearAllSaidOnceInfosFunctor {
struct Item { char pad[0x30]; };
struct Target;

void BSTScatterTableBase_ForEachImpl_ClearAllSaidOnceInfosFunctor(Item* item, void* arg);
void TESTopic_ClearSaidOnceInfos(void* p);

struct PtrArray
{
    void** data;
    uint32_t pad08[2];
    uint32_t size;
    uint32_t pad14;

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

struct TESQuest
{
    char pad00[0x1a8];
    union
    {
        Item items[2];
        struct
        {
            char pad[0x58];
            PtrArray arrays[6];
        } tail;
    };
    void ForEachTopicArray(void* arg);
};

void TESQuest::ForEachTopicArray(void* functor)
{
    for (int i = 0; i < 2; ++i)
        BSTScatterTableBase_ForEachImpl_ClearAllSaidOnceInfosFunctor(&items[i], functor);
    for (int i = 0; i < 6; ++i)
    {
        PtrArray* a = &tail.arrays[i];
        if (a)
        {
            void** it = a->begin();
            void** last = a->end();
            for (; it != last; ++it)
                TESTopic_ClearSaidOnceInfos(*it);
        }
    }
}
}   // namespace ns_TESQuest_ForEachTopicArray_ClearAllSaidOnceInfosFunctor

// @f4 0x1405eacb0  shared/tesforms/character/TESQuest.h:997
namespace ns_TESQuest_ForEachTopicArray_ContainsDialogueOfSubtypeFunctor {
class TESFile;
class TESGlobal;

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }

    // src: PC_PDB_2019 0x1405e87b0 (the game's own out-of-line copy for this functor)
    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& arFunctor)
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        iterator it = begin();
        iterator itEnd = end();
        for (; it != itEnd; ++it)
        {
            eResult = arFunctor(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Key, class Value, class KVStorage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits {};

template <class Traits>
class BSTScatterTableBase
{
public:
    template <class Functor>
    void ForEach(const Functor& arFunctor) const { ForEachImpl(arFunctor); }

protected:
    template <class Functor>
    void ForEachImpl(const Functor& arFunctor) const;

public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
};

template <class Key, class Value> struct BSTDefaultScatterTable;

// Only the part this function uses: an 8-byte header, then the scatter table at +0x08 (layout inferred).
template <class Key, class Value, template <class, class> class TableType>
class BSTHashMap
{
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<Key>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
        Table;

    uint64_t uiUnknown00;   // meaning unknown
    Table kTable;
};

template <class Container, class Access> struct BSTSmallIndexScatterTableTraits;

template <class Traits>
class BSTSmallIndexScatterTable
{
public:
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};


class TESTopic : public TESForm, public TESFullName
{
public:
    unsigned char ucUnknown30;   // meaning unknown
    unsigned char ucUnknown31;   // meaning unknown
    unsigned short usSubtype;    // dialogue subtype (name inferred)
    uint32_t uiUnknown34;        // meaning unknown
    BGSDialogueBranch* pOwnerBranch;   // name inferred
};

typedef BSTArray<TESTopic*, BSTArrayHeapAllocator> TopicArray;

class TESQuest : public BGSStoryManagerTreeForm, public TESFullName
{
public:
    class ContainsDialogueOfSubtypeFunctor
    {
    public:
        BSContainer::ForEachResult operator()(TESTopic* apTopic)
        {
            if ((!pBranch || apTopic->pOwnerBranch == pBranch) && apTopic->usSubtype == uiSubtype)
                pFound = apTopic;
            return pFound == 0 ? BSContainer::kContinue : BSContainer::kStop;
        }

        TESTopic* pFound;            // name inferred
        BGSDialogueBranch* pBranch;  // name inferred
        unsigned int uiSubtype;      // name inferred
    };

    template <class Functor>
    class ForEachTopicFunctor
    {
    public:
        void operator()(TopicArray* apTopics) const
        {
            if (apTopics)
                apTopics->ForEach(rFunctor);
        }

        Functor& rFunctor;
    };

    template <class Functor>
    void ForEachTopicArray(const Functor& functor);

    struct ListStagesAccess;
    struct ListObjectivesAccess;
    struct AliasesAccess;

    BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator> InstanceDataA;
    unsigned int uiCurrentInstanceID;
    BSTArray<BSTTuple<TESFile*, unsigned int>, BSTArrayHeapAllocator> FileOffsetA;
    BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator> pAliasesA;
    BSTHashMap<unsigned int, BGSLocation*, BSTDefaultScatterTable> pAliasedLocMap;
    BSTArray<void*, BSTArrayHeapAllocator> hAliasedHandlesA;   // element type not modelled
    BSReadWriteLock AliasAccessLock;
    BGSLocation* pNonDormantLocation;
    TESGlobal* pQuestCompleteXPGlobal;
    BSFixedString cSWFFile;
    QUEST_DATA data;
    unsigned int uiEventID;
    BSTArray<TESQuestStage*, BSTArrayHeapAllocator> m_listStages;
    BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator> m_listObjectives;
    BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<TESQuestStage*, BSTArrayHeapAllocator>,
        ListStagesAccess> > StageTable;
    BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>,
        ListObjectivesAccess> > ObjectiveTable;
    BSTSmallIndexScatterTable<BSTSmallIndexScatterTableTraits<BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>,
        AliasesAccess> > AliasesTable;
    TESCondition objConditions;
    TESCondition StoryManagerConditions;
    BSTHashMap<BGSDialogueBranch*, TopicArray*, BSTDefaultScatterTable> BranchedDialogueA[2];
    TopicArray TopicsA[6];
};

// src: PC_PDB_2019 0x1405eacb0
template <>
void TESQuest::ForEachTopicArray<TESQuest::ForEachTopicFunctor<TESQuest::ContainsDialogueOfSubtypeFunctor> >(
    const TESQuest::ForEachTopicFunctor<TESQuest::ContainsDialogueOfSubtypeFunctor>& functor)
{
    for (int i = 0; i < 2; ++i)
        BranchedDialogueA[i].kTable.ForEach(functor);

    for (int i = 0; i < 6; ++i)
        functor(&TopicsA[i]);
}
}   // namespace ns_TESQuest_ForEachTopicArray_ContainsDialogueOfSubtypeFunctor

// @f4 0x1405ead80  shared/tesforms/character/TESQuest.h:997
namespace ns_TESQuest_ForEachTopicArray_ContainsKeywordDialogueFunctor {
struct TESTopic {
    uint8_t pad00[0x32];
    uint16_t subtype;
    uint8_t pad34[4];
    BGSDialogueBranch* ownerBranch;
    uint8_t pad40[8];
    BGSKeyword* subtypeKeyword;
};

namespace {
struct ContainsKeywordDialogueFunctor {
    TESTopic* result;
    void* keyword;
    void* branch;

    bool operator()(TESTopic* topic) const {
        if (!branch || topic->ownerBranch == branch) {
            switch (topic->subtype) {
            case 0:
                if (keyword == topic->subtypeKeyword) {
                    const_cast<ContainsKeywordDialogueFunctor*>(this)->result = topic;
                }
                break;
            case 2:
                if (keyword == 0) {
                    const_cast<ContainsKeywordDialogueFunctor*>(this)->result = topic;
                }
                break;
            }
        }
        return result == 0;
    }
};
}

struct ScatterTableView {
    uint8_t data[0x28];
};

struct BranchedDialogueSlot {
    uint8_t pad00[8];
    ScatterTableView table;
};

template <typename T>
struct BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
    struct iterator {
        T* ptr;
        explicit iterator(T* p) : ptr(p) {}
        T& operator*() const { return *ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
    };

    iterator begin() const {
        return iterator(size == 0 ? 0 : static_cast<T*>(data));
    }
    iterator end() const {
        return iterator(size == 0 ? 0 : static_cast<T*>(data) + size_t(size));
    }
};

class TESQuest {
public:
    template <typename T>
    struct ForEachTopicFunctor {
        T& rFunctor;

        void operator()(BSTArray<TESTopic*>* pTopics) const {
            if (!pTopics) return;
            T& func = rFunctor;
            BSTArray<TESTopic*>::iterator first = pTopics->begin();
            BSTArray<TESTopic*>::iterator last = pTopics->end();
            for (; first != last; ++first) {
                if (!func(*first)) {
                    break;
                }
            }
        }
    };

    uint8_t pad00[0x1a0];
    BranchedDialogueSlot BranchedDialogueA[2];
    BSTArray<TESTopic*> TopicsA[6];

    template <typename T>
    void ForEachTopicArray(const T& functor);
};

void BSTScatterTableBase_ForEachImpl_ContainsKeywordDialogueFunctor(ScatterTableView* table, const TESQuest::ForEachTopicFunctor<ContainsKeywordDialogueFunctor>* functor);

// src: PC_PDB_2019 0x1405ead80
template <>
void TESQuest::ForEachTopicArray<TESQuest::ForEachTopicFunctor<ContainsKeywordDialogueFunctor> >(
    const TESQuest::ForEachTopicFunctor<ContainsKeywordDialogueFunctor>& functor)
{
    for (int i = 0; i < 2; ++i) {
        BSTScatterTableBase_ForEachImpl_ContainsKeywordDialogueFunctor(&BranchedDialogueA[i].table, &functor);
    }
    for (int i = 0; i < 6; ++i) {
        functor(&TopicsA[i]);
    }
}
}   // namespace ns_TESQuest_ForEachTopicArray_ContainsKeywordDialogueFunctor

// @f4 0x1405eae60  shared/tesforms/character/TESQuest.h:997
namespace ns_TESQuest_ForEachTopicArray_HasGreetingsFunctor {
// src: PC_PDB_2019 0x1405eae60

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class TESTopic
{
public:
    char pad00[0x32];
    unsigned short usSubtype;   // +0x32
};


template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() const { return iterator(!size ? 0 : static_cast<T*>(A::data)); }
    iterator end() const { return iterator(!size ? 0 : static_cast<T*>(A::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (iterator kIter = begin(), kEnd = end(); kIter != kEnd && eResult == BSContainer::kContinue; ++kIter)
            eResult = arFunctor(*kIter);
        return eResult;
    }
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits {};

class TESQuest;

template <class Traits>
class BSTScatterTableBase
{
    friend class TESQuest;

protected:
    template <class F>
    void ForEachImpl(const F& arFunctor) const;

public:
    char pad00[0x28];
};

typedef BSTArray<TESTopic*, BSTArrayHeapAllocator> TopicArray;
typedef BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch*, TopicArray*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch*, TopicArray*, BSTScatterTableDefaultKVStorage> >, 8> >
    BranchTopicTable;

struct BranchTopicMap
{
    void* pPad00;
    BranchTopicTable kTable;   // +0x08
};

class TESQuest
{
public:
    class HasGreetingsFunctor
    {
    public:
        BSContainer::ForEachResult operator()(TESTopic* apTopic)
        {
            if (apTopic->usSubtype == 0x76)
                bHasGreetings = true;
            return BSContainer::kContinue;
        }
        bool bHasGreetings;
    };

    template <class T>
    class ForEachTopicFunctor
    {
    public:
        void operator()(const TopicArray* apTopics) const
        {
            if (apTopics)
                apTopics->ForEach(rFunctor);
        }
        T& rFunctor;
    };

    template <class F>
    void ForEachTopicArray(const F& functor);

    char pad000[0x1a0];
    BranchTopicMap BranchedDialogueA[2];   // +0x1a0
    TopicArray TopicsA[6];                 // +0x200
};

template <class F>
void TESQuest::ForEachTopicArray(const F& functor)
{
    for (unsigned int i = 0; i < 2; ++i)
        BranchedDialogueA[i].kTable.ForEachImpl(functor);
    for (unsigned int i = 0; i < 6; ++i)
        functor(&TopicsA[i]);
}

template void TESQuest::ForEachTopicArray<TESQuest::ForEachTopicFunctor<TESQuest::HasGreetingsFunctor> >(const TESQuest::ForEachTopicFunctor<TESQuest::HasGreetingsFunctor>&);
}   // namespace ns_TESQuest_ForEachTopicArray_HasGreetingsFunctor

// @f4 0x1405eaf20  shared/tesforms/character/TESQuest.h:997
namespace ns_TESQuest_ForEachTopicArray_HasHellosFunctor {
// src: PC_PDB_2019 0x1405eaf20

namespace BSContainer
{
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

class TESTopic
{
public:
    char pad00[0x32];
    unsigned short usSubtype;   // +0x32
};


template <class T, class A>
class BSTArray : public A, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() const { return iterator(!size ? 0 : static_cast<T*>(A::data)); }
    iterator end() const { return iterator(!size ? 0 : static_cast<T*>(A::data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (iterator kIter = begin(), kEnd = end(); kIter != kEnd && eResult == BSContainer::kContinue; ++kIter)
            eResult = arFunctor(*kIter);
        return eResult;
    }
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits {};

class TESQuest;

template <class Traits>
class BSTScatterTableBase
{
    friend class TESQuest;

protected:
    template <class F>
    void ForEachImpl(const F& arFunctor) const;

public:
    char pad00[0x28];
};

typedef BSTArray<TESTopic*, BSTArrayHeapAllocator> TopicArray;
typedef BSTScatterTableBase<BSTScatterTableTraits<BGSDialogueBranch*, TopicArray*, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BGSDialogueBranch*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSDialogueBranch*, TopicArray*, BSTScatterTableDefaultKVStorage> >, 8> >
    BranchTopicTable;

struct BranchTopicMap
{
    void* pPad00;
    BranchTopicTable kTable;   // +0x08
};

class TESQuest
{
public:
    class HasHellosFunctor
    {
    public:
        BSContainer::ForEachResult operator()(TESTopic* apTopic)
        {
            if (apTopic->usSubtype == 0x58)
                bHasHellos = true;
            return BSContainer::kContinue;
        }
        bool bHasHellos;
    };

    template <class T>
    class ForEachTopicFunctor
    {
    public:
        void operator()(const TopicArray* apTopics) const
        {
            if (apTopics)
                apTopics->ForEach(rFunctor);
        }
        T& rFunctor;
    };

    template <class F>
    void ForEachTopicArray(const F& functor);

    char pad000[0x1a0];
    BranchTopicMap BranchedDialogueA[2];   // +0x1a0
    TopicArray TopicsA[6];                 // +0x200
};

template <class F>
void TESQuest::ForEachTopicArray(const F& functor)
{
    for (unsigned int i = 0; i < 2; ++i)
        BranchedDialogueA[i].kTable.ForEachImpl(functor);
    for (unsigned int i = 0; i < 6; ++i)
        functor(&TopicsA[i]);
}

template void TESQuest::ForEachTopicArray<TESQuest::ForEachTopicFunctor<TESQuest::HasHellosFunctor> >(const TESQuest::ForEachTopicFunctor<TESQuest::HasHellosFunctor>&);
}   // namespace ns_TESQuest_ForEachTopicArray_HasHellosFunctor

// @f4 0x1405eafe0  shared/tesforms/character/TESQuest.h:997
namespace ns_TESQuest_ForEachTopicArray_TESQuest_ClearArraysFunctor {
struct Table;
void TraverseEntries(Table* table, void* context);

struct Tab
{
    char bytes[0x30];
};

class TESTopic
{
public:
    virtual ~TESTopic();
    char pad[0x38];
    void* pOwnerQuest;
};

extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
void TESDataHandler_ReleaseForm(void* manager, TESTopic* object);

struct Array : public BSTArrayHeapAllocator, public BSTArrayBase
{
    TESTopic** begin() { return size == 0 ? 0 : (TESTopic**)data; }
    TESTopic** end() { return size == 0 ? 0 : (TESTopic**)data + size; }
};

class TESQuest
{
public:
    void TESQuest_ForEachTopicArray_TESQuest_ClearArraysFunctor(void* context);

    char pad[0x1a8];
    union
    {
        Tab tabs[2];      // 0x1a8
        struct
        {
            char pad1a8[0x58];
            Array arrays[6];  // 0x200
        };
    };
};

void TESQuest::TESQuest_ForEachTopicArray_TESQuest_ClearArraysFunctor(void* functor)
{
    for (int i = 0; i < 2; ++i)
        TraverseEntries((Table*)&tabs[i], functor);
    Array* array = arrays;
    for (int64_t n = 6; n != 0; --n, ++array)
    {
        if (array)
        {
            TESTopic** it = array->begin();
            TESTopic** last = array->end();
            for (; it != last; ++it)
            {
                TESTopic* object = *it;
                if (object)
                {
                    TESDataHandler_ReleaseForm(BSTSingletonSDMBase_pinstanceS_TESDataHandler, object);
                    object->pOwnerQuest = 0;
                    delete object;
                }
            }
            if (array->data)
            {
                array->Deallocate();
                array->size = 0;
            }
        }
    }
}
}   // namespace ns_TESQuest_ForEachTopicArray_TESQuest_ClearArraysFunctor

// @f4 0x1405eb430  shared/tesforms/world/BGSLocation.h:348
namespace ns_BGSLocation_ForEachUniqueNPC_FindUnloadedUniqueActorForAliasVisitor {
struct Entry
{
    uint8_t unknown000[0x18];
};

struct BGSLocation
{
    uint8_t unknown000[0x98];
    Entry* UniqueNPCsA_pBuffer;
    uint8_t unknown0a0[0x8];
    uint32_t UniqueNPCsA_iSize;
    void ForEachUniqueNPC(void* context);
};

uint32_t FindUnloadedUniqueActorForAliasVisitor_operator_call(void* context, Entry* entry);

void BGSLocation::ForEachUniqueNPC(void* aVisitor)
{
    uint32_t count = UniqueNPCsA_iSize;
    uint32_t result = 1;
    for (uint32_t index = 0; index < count && result == 1; ++index)
    {
        Entry* entries = UniqueNPCsA_pBuffer;
        result = FindUnloadedUniqueActorForAliasVisitor_operator_call(aVisitor, &entries[index]);
    }
}
}   // namespace ns_BGSLocation_ForEachUniqueNPC_FindUnloadedUniqueActorForAliasVisitor

// @f4 0x1405eb4a0  shared/tesforms/world/BGSLocation.h:348
namespace ns_BGSLocation_ForEachUniqueNPC_FindUnloadedUniqueNPCRefsForAliasVisitor {
struct Entry
{
    uint8_t unknown000[0x18];
};

struct BGSLocation
{
    uint8_t unknown000[0x98];
    Entry* UniqueNPCsA_pBuffer;
    uint8_t unknown0a0[0x8];
    uint32_t UniqueNPCsA_iSize;
    void ForEachUniqueNPC(void* context);
};

uint32_t FindUnloadedUniqueNPCRefsForAliasVisitor_operator_call(void* context, Entry* entry);

void BGSLocation::ForEachUniqueNPC(void* aVisitor)
{
    uint32_t count = UniqueNPCsA_iSize;
    uint32_t result = 1;
    for (uint32_t index = 0; index < count && result == 1; ++index)
    {
        Entry* entries = UniqueNPCsA_pBuffer;
        result = FindUnloadedUniqueNPCRefsForAliasVisitor_operator_call(aVisitor, &entries[index]);
    }
}
}   // namespace ns_BGSLocation_ForEachUniqueNPC_FindUnloadedUniqueNPCRefsForAliasVisitor

// @f4 0x1405eb510  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_TESQuest {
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
bool BSTScatterTableKernel_GetAt_TESQuest(Table* t, Entry* apTable, uint32_t auiHashValue, uint64_t* aKey, uint32_t* aValue) {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_TESQuest

// @f4 0x1405eb580  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSDialogueBranch_BSTArray_TESQuest {
// Hash lookup: walks one bucket chain of 24-byte entries and hands back the
// value of the entry whose key matches.
// src: reasoned name (hash bucket lookup)

struct HashEntry {
    void* key;        // 0x00
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

struct HashTable {
    uint32_t unk00;       // 0x00
    uint32_t bucketCount; // 0x04
    uint32_t unk08;       // 0x08
    uint32_t unk0c;       // 0x0c
    HashEntry* end;       // 0x10
};

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSDialogueBranch_BSTArray_TESQuest(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, void** aKey, void** aValue)
{
    HashEntry* found = 0;
    if (apTable != 0) {
        HashEntry* entry = &apTable[(table->bucketCount - 1) & auiHashValue];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *aKey;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok)
        *aValue = found->value;
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSDialogueBranch_BSTArray_TESQuest

// @f4 0x1405eb5f0  bscore/BSTScatterTable.h:342
struct BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESQuest_TESFile_TESQuest_Entry {
    uint64_t key;
    uint64_t value;
    BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESQuest_TESFile_TESQuest_Entry* next;
};

struct BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESQuest_TESFile_TESQuest_Table {
    uint32_t reserved;
    uint32_t capacity;
    uint64_t pad;
    BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESQuest_TESFile_TESQuest_Entry* sentinel;
};

// Looks the key up in its hash chain and copies the found value to the output; false when absent.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESQuest_TESFile_TESQuest(BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESQuest_TESFile_TESQuest_Table* table, BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESQuest_TESFile_TESQuest_Entry* entries, uint32_t hash, const uint64_t* key, uint64_t* value)
{
    BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESQuest_TESFile_TESQuest_Entry* result = 0;
    if (entries) {
        BSTScatterTableKernel_GetAt_BSTScatterTableTraits_TESQuest_TESFile_TESQuest_Entry* entry = &entries[(table->capacity - 1) & hash];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    bool found = result != 0;
    if (found) {
        *value = result->value;
    }
    return found;
}

// @f4 0x1405eb660  bscore/BSTScatterTable.h:342

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_TESQuest_TESFile_NoOpPreviousValueFunctor(HashTableHeader* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}

// @f4 0x1405eb6f0  bscore/bstbtree.h:531
namespace ns_BSTBTreePolicy_InsertEntry_TESQuest_PreviousValueInvokedDetect {
struct TESQuest;
namespace QuestScrapSet {
typedef const TESQuest *Key;
struct Entry {
  Key key;
  Entry() {}
  Entry(const Entry &o) : key(o.key) {}
  Entry(Key v) : key(v) {}
  operator Key() const { return key; }
};
struct TreeNode {
  Entry keys[6];
  TreeNode *children[7];
  unsigned size;
  void BSTBTreePolicy_ShiftRight_TESQuest(unsigned, unsigned);
  void BSTBTreePolicy_MoveToNode_TESQuest(unsigned, TreeNode *, unsigned, unsigned);
};
struct Promotion {
  Entry key;
  TreeNode *right;
  void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_TESQuest(TreeNode *, unsigned);
};
struct ExistingValue {
  void *visitor;
  unsigned countAdded;
};
struct ScrapTree {
  TreeNode *BSTBTreePolicy_NewNode_TESQuest();
  bool BSTBTreePolicy_InsertEntry_TESQuest_PreviousValueInvokedDetect(TreeNode *, unsigned &, Promotion &, const Entry &, void *,
                     ExistingValue &, bool);
};
bool ScrapTree::BSTBTreePolicy_InsertEntry_TESQuest_PreviousValueInvokedDetect(TreeNode *apNode, unsigned &aruiHeightModified,
                              Promotion &arAccum, const Entry &arKey, void *arValue,
                              ExistingValue &arPreviousValue, bool abRequireUnique) {
  unsigned size = apNode->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    unsigned mid = (lo + hi) >> 1;
    if (arKey.key <= apNode->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && apNode->keys[hi] == arKey) {
    if (!abRequireUnique) {
      arPreviousValue.countAdded = 0;
      return true;
    }
    arPreviousValue.countAdded = 0;
    return false;
  }
  Promotion accum;
  accum.right = 0;
  TreeNode *child = apNode->children[hi];
  if (child) {
    bool ok =
        BSTBTreePolicy_InsertEntry_TESQuest_PreviousValueInvokedDetect(child, aruiHeightModified, accum, arKey, arValue, arPreviousValue, abRequireUnique);
    if (!aruiHeightModified)
      return ok;
  } else {
    accum.key = arKey;
    aruiHeightModified = 1;
  }
  if (size < 6) {
    apNode->BSTBTreePolicy_ShiftRight_TESQuest(hi, size);
    new (apNode->keys + hi) Entry(accum.key);
    apNode->children[hi + 1] = accum.right;
    apNode->size = size + 1;
    aruiHeightModified = 0;
    return true;
  }
  TreeNode *right = BSTBTreePolicy_NewNode_TESQuest();
  if (hi < 3) {
    arAccum.BSTBTreePolicy_EntryAccum_AdoptNodeEntry_TESQuest(apNode, 2);
    unsigned n = 2 - hi;
    if (n) {
      size_t bytes = n * sizeof(Key);
      memmove_s(apNode->keys + hi + 1, bytes, apNode->keys + hi, bytes);
      bytes = n * sizeof(TreeNode *);
      memmove_s(apNode->children + hi + 2, bytes, apNode->children + hi + 1, bytes);
    }
    new (apNode->keys + hi) Entry(accum.key);
    apNode->children[hi + 1] = accum.right;
    memcpy_s(right->keys, sizeof(Key) * 3, apNode->keys + 3, sizeof(Key) * 3);
    memcpy_s(right->children + 1, sizeof(TreeNode *) * 3, apNode->children + 4,
             sizeof(TreeNode *) * 3);
  } else {
    unsigned dest = 0;
    unsigned shift = hi - 3;
    if (shift) {
      arAccum.BSTBTreePolicy_EntryAccum_AdoptNodeEntry_TESQuest(apNode, 3);
      unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode_TESQuest(0, apNode, 4, prefix);
      new (right->keys + prefix) Entry(accum.key);
      right->children[prefix + 1] = accum.right;
      dest = shift;
    } else {
      arAccum.key.key = accum.key.key;
      arAccum.right = accum.right;
    }
    if (dest < 3)
      right->BSTBTreePolicy_MoveToNode_TESQuest(dest, apNode, 3 + dest, 3 - dest);
  }
  apNode->size = 3;
  right->size = 3;
  right->children[0] = arAccum.right;
  arAccum.right = right;
  return true;
}

} // namespace QuestScrapSet
}   // namespace ns_BSTBTreePolicy_InsertEntry_TESQuest_PreviousValueInvokedDetect

// @f4 0x1405eb9d0  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_TESQuest_BSTScrapSet {
// Stand-ins (Q5 flagged until include/ has these).
struct Node {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node* f18;   // +0x18
};

struct LocalA {
    void* f0;
    void* f8;
};

struct LocalS {
    uint64_t f0;
    int f8;
};

extern bool BSTBTreePolicy_InsertEntry_TESQuest_PreviousValueInvokedDetect(Cls*, Node*, int*, LocalA*, void*, void*, LocalS*, bool);
extern void* BSTObjectArenaScrapAlloc_Allocate(Cls*, int);

bool BSTBTreePolicy_InsertEntry_TESQuest_BSTScrapSet(Cls* self, Node** arpNode, void* arKey, void* arValue, uint64_t arPreviousValue, bool abRequireUnique)
{
    Node* cur = *arpNode;
    LocalA accum;
    accum.f8 = 0;
    int status = 0;
    LocalS pvhid;
    pvhid.f0 = arPreviousValue;
    pvhid.f8 = 1;
    bool ok = BSTBTreePolicy_InsertEntry_TESQuest_PreviousValueInvokedDetect(self, cur, &status, &accum, arKey, arValue, &pvhid, abRequireUnique);
    if (status != 0) {
        Node* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
            self->fc += 6;
        }
        n->f68 = 1;
        n->f30 = cur;
        n->f00 = accum.f0;
        n->f38 = accum.f8;
        *arpNode = n;
    }
    self->f8 += pvhid.f8;
    return ok;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_TESQuest_BSTScrapSet

// @f4 0x1405ebab0  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_TESQuest {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_TESQuest_BSTScrapSet(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot_TESQuest(Pool* pool, void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_TESQuest_BSTScrapSet(pool, &pool->root, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_TESQuest

// @f4 0x1405ebb50  bscore/bstarrayalg.h:305
namespace ns_IsInArray_QuestStatus_Event_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_QuestStatus_Event_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_QuestStatus_Event_ArrayEqualFunctor

// @f4 0x1405ebbb0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_QuestStatus_Event {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTEventSink_QuestStatus_Event(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_QuestStatus_Event

// @f4 0x1405ebc10  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESQuestEvent_Event_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_TESQuestEvent_Event_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_TESQuestEvent_Event_ArrayEqualFunctor

// @f4 0x1405ebc70  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESQuestEvent_Event {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSTEventSink_TESQuestEvent_Event(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESQuestEvent_Event

// @f4 0x1405ebcd0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESGlobal {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_TESGlobal(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_TESGlobal

// @f4 0x1405ebd30  bscore/bstarrayalg.h:310
namespace ns_IsInArray_TESGlobal_BSTArrayHeapAllocator_TESGlobal {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_TESGlobal_BSTArrayHeapAllocator_TESGlobal(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_TESGlobal_BSTArrayHeapAllocator_TESGlobal

// @f4 0x1405ebd90  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESQuestTarget_BSScrapArrayAllocator {
// A holder with a pointer array at +0x08 (BSTArray<T*> layout).
struct PointerArrayHolder {
    void* header;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;

    bool IsInArray_TESQuestTarget_BSScrapArrayAllocator(void* const& item);
};

// src: reasoned name (linear search of the pointer array, true when found)
bool PointerArrayHolder::IsInArray_TESQuestTarget_BSScrapArrayAllocator(void* const& arValue)
{
    uint32_t size = count.size;
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(items.data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_TESQuestTarget_BSScrapArrayAllocator

// @f4 0x1405ebdf0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESQuestTarget_ArrayEqualFunctor {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_TESQuestTarget_ArrayEqualFunctor(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_TESQuestTarget_ArrayEqualFunctor

// @f4 0x1405ebe50  bscore/bstarrayalg.h:310
namespace ns_IsInArray_TESQuestTarget_BSScrapArrayAllocator_TESQuestTarget {
// A holder with a pointer array at +0x08 (BSTArray<T*> layout).
struct PointerArrayHolder {
    void* header;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;

    bool IsInArray_TESQuestTarget_BSScrapArrayAllocator_TESQuestTarget(void* const& item);
};

// src: reasoned name (linear search of the pointer array, true when found)
bool PointerArrayHolder::IsInArray_TESQuestTarget_BSScrapArrayAllocator_TESQuestTarget(void* const& arValue)
{
    uint32_t size = count.size;
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(items.data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_TESQuestTarget_BSScrapArrayAllocator_TESQuestTarget

// @f4 0x1405ebeb0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_TESQuestTarget_BSTArrayHeapAllocator_TESQuestTarget {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_TESQuestTarget_BSTArrayHeapAllocator_TESQuestTarget(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_TESQuestTarget_BSTArrayHeapAllocator_TESQuestTarget

// @f4 0x1405ebf10  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BGSInstancedQuestObjective_ArrayEqualFunctor {

bool BGSInstancedQuestObjective_operator_eq(const BGSInstancedQuestObjective* entry, const BGSInstancedQuestObjective& key);

struct EntryArray
{
    BGSInstancedQuestObjective* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    bool IsInArray_BGSInstancedQuestObjective_ArrayEqualFunctor(const BGSInstancedQuestObjective& key) const;
};

bool EntryArray::IsInArray_BGSInstancedQuestObjective_ArrayEqualFunctor(const BGSInstancedQuestObjective& arValue) const
{
    const uint32_t end = count;
    const uint32_t missing = uint32_t(-1);
    uint32_t found = missing;
    for (uint32_t index = 0; index < end && found == missing; ++index)
    {
        if (BGSInstancedQuestObjective_operator_eq(&entries[index], arValue))
            found = index;
    }
    return found != missing;
}
}   // namespace ns_IsInArray_BGSInstancedQuestObjective_ArrayEqualFunctor

// @f4 0x1405ebf90  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BGSInstancedQuestObjective {
struct Entry
{
    uint8_t unknown000[0x10];
};

struct SearchArray
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

bool BGSInstancedQuestObjective_operator_eq(const Entry* entry, const void* target);

bool IsInArray_BGSInstancedQuestObjective(SearchArray* arArray, const void* arValue)
{
    uint32_t count = arArray->count;
    int found = -1;
    for (uint32_t index = 0; index < count && found == -1; ++index)
    {
        if (BGSInstancedQuestObjective_operator_eq(&arArray->entries[index], arValue))
            found = index;
    }
    return found != -1;
}
}   // namespace ns_IsInArray_BGSInstancedQuestObjective

// @f4 0x1405ec010  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSDialogueBranch {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BGSDialogueBranch(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSDialogueBranch

// @f4 0x1405ec0d0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_TESQuest_TESFile {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_TESQuest_TESFile(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESQuest_TESFile

// @f4 0x1405ec190  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_BGSLocation_lambda_650bd8fc_BSScrapArrayAllocator {
class Sorter
{
public:
    void QuickSort_BGSLocation_lambda_650bd8fc_BSScrapArrayAllocator(void* compare);

    char pad00[0x18];
    uint32_t size;              // 0x18
};

uint32_t ArrayPartitionRecursive_BGSLocation(Sorter* array, void* compare, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_BGSLocation(Sorter* array, void* compare, uint32_t low, uint32_t high);

void Sorter::QuickSort_BGSLocation_lambda_650bd8fc_BSScrapArrayAllocator(void* arFunctor)
{
    if (size > 1)
    {
        uint32_t high = size - 1;
        if (high != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_BGSLocation(this, arFunctor, 0, high);
            if (pivot != 0)
                ArrayQuickSortRecursive_BGSLocation(this, arFunctor, 0, pivot - 1);
            if (pivot < size - 1)
                ArrayQuickSortRecursive_BGSLocation(this, arFunctor, pivot + 1, high);
        }
    }
}
}   // namespace ns_QuickSort_BGSLocation_lambda_650bd8fc_BSScrapArrayAllocator

// @f4 0x1405ec210  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_TESQuest_QuestSorter_BSScrapArrayAllocator {
unsigned int ArrayPartitionRecursive_TESQuest_QuestSorter_BSScrapArrayAllocator(void* array, const void* functor, unsigned int low, unsigned int high);
void ArrayQuickSortRecursive_TESQuest_QuestSorter_BSScrapArrayAllocator(void* array, const void* functor, unsigned int low, unsigned int high);

struct QuestArray
{
    char padding[0x18];
    unsigned int iSize;
};

// QuickSort<TESQuest *, QuestSorter, BSScrapArrayAllocator>  // src: PDB 1.10.155
void QuickSort_TESQuest_QuestSorter_BSScrapArrayAllocator(QuestArray* arArray, const void* arFunctor)
{
    unsigned int iSize = arArray->iSize;
    if (iSize > 1)
    {
        unsigned int last = iSize - 1;
        if (last != 0)
        {
            unsigned int pivot = ArrayPartitionRecursive_TESQuest_QuestSorter_BSScrapArrayAllocator(arArray, arFunctor, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_TESQuest_QuestSorter_BSScrapArrayAllocator(arArray, arFunctor, 0, pivot - 1);
            if (pivot < arArray->iSize - 1)
                ArrayQuickSortRecursive_TESQuest_QuestSorter_BSScrapArrayAllocator(arArray, arFunctor, pivot + 1, last);
        }
    }
}
}   // namespace ns_QuickSort_TESQuest_QuestSorter_BSScrapArrayAllocator

// @f4 0x1405ec290  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_lambda_f1dca098 {
uint32_t ArrayPartitionRecursive_lambda_f1dca098(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_lambda_f1dca098(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_lambda_f1dca098(CountedList* arArray, void* arFunctor) {
    uint32_t count = arArray->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_lambda_f1dca098(arArray, arFunctor, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_lambda_f1dca098(arArray, arFunctor, 0, found - 1);
            }
            if (found < arArray->count - 1) {
                ArrayQuickSortRecursive_lambda_f1dca098(arArray, arFunctor, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_lambda_f1dca098

// @f4 0x1405ec310  bscore/bstarrayalg.inl:487
uint64_t BSRandom_UnsignedInt_uint(uint32_t);

uint64_t RandomElement(uint64_t arArray)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arArray + 0x10);
    const uint64_t callResult1 = BSRandom_UnsignedInt_uint(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arArray);
    return value3 + (static_cast<uint64_t>(static_cast<uint32_t>(callResult1)) * 4);
}

// @f4 0x1405ec330  bscore/bstarrayalg.h:409
namespace ns_RemoveFirstEqual_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_BSTSmallArrayHeapAllocator {
struct Array {
    uint32_t m_o00;
    uint32_t m_o04;
    union {
        uint32_t* m_o08_ptr;
        uint32_t m_o08_inline[2];
    };
    uint32_t m_o10;
};

extern void BSTArray_Remove_BSPointerHandle_4(Array* arr, uint32_t index, uint32_t count);

bool RemoveFirstEqual_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_BSTSmallArrayHeapAllocator(Array* arArray, const uint32_t* arValue) {
    int32_t idx = -1;
    uint32_t count = arArray->m_o10;
    for (uint32_t i = 0; i < count && idx == -1; ++i) {
        const uint32_t* data = (arArray->m_o00 & 0x80000000) ? arArray->m_o08_inline : arArray->m_o08_ptr;
        if (data[i] == *arValue) {
            idx = static_cast<int32_t>(i);
        }
    }
    if (idx != -1) {
        BSTArray_Remove_BSPointerHandle_4(arArray, static_cast<uint32_t>(idx), 1);
    }
    return idx != -1;
}
}   // namespace ns_RemoveFirstEqual_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_BSTSmallArrayHeapAllocator

// @f4 0x1405ec3a0  bscore/bstarrayalg.h:417
namespace ns_RemoveFirstEqual_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTSmallArrayHeapAllocator {
struct Array {
    uint32_t m_o00;
    uint32_t m_o04;
    union {
        uint32_t* m_o08_ptr;
        uint32_t m_o08_inline[2];
    };
    uint32_t m_o10;
};

extern void BSTArray_Remove_BSPointerHandle_4(Array* arr, uint32_t index, uint32_t count);

bool RemoveFirstEqual_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTSmallArrayHeapAllocator(Array* arArray, const uint32_t* arValue) {
    int32_t idx = -1;
    uint32_t count = arArray->m_o10;
    for (uint32_t i = 0; i < count && idx == -1; ++i) {
        const uint32_t* data = (arArray->m_o00 & 0x80000000) ? arArray->m_o08_inline : arArray->m_o08_ptr;
        if (data[i] == *arValue) {
            idx = static_cast<int32_t>(i);
        }
    }
    if (idx != -1) {
        BSTArray_Remove_BSPointerHandle_4(arArray, static_cast<uint32_t>(idx), 1);
    }
    return idx != -1;
}
}   // namespace ns_RemoveFirstEqual_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTSmallArrayHeapAllocator

// @f4 0x1405ec410  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSDialogueBranch_BSTArray_TESTopic_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSDialogueBranch(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BGSDialogueBranch_BSTArray_TESTopic_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BGSDialogueBranch_BSTArray_TESTopic_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSDialogueBranch(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSDialogueBranch_BSTArray_TESTopic_NoOpPreviousValueFunctor

// @f4 0x1405ec580  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSBaseAlias_BSTArray_NoOpPreviousValueFunctor {
struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BGSBaseAlias_BSTArray(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BGSBaseAlias_BSTArray_NoOpPreviousValueFunctor(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BGSBaseAlias_BSTArray_NoOpPreviousValueFunctor(
    ScatterTableEntry* entries,
    uint32_t           auiHashValue,
    const uint64_t*    aKey,
    const uint64_t*    aValue) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSBaseAlias_BSTArray(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSBaseAlias_BSTArray_NoOpPreviousValueFunctor

// @f4 0x1405ec6f0  bscore/BSTScatterTable.h:438


extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESQuest_TESFile(HashTable* table, HashEntry* entries);


inline void Fill(HashEntry* entry, HashEntry* next, const uint64_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

bool BSTScatterTableKernel_SetAt_TESQuest_TESFile_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* entry = bucket;
            bool found = false;
            do {
                if (entry->key == *key) {
                    entry->value = *value;
                    inserted = true;
                    found = true;
                } else {
                    entry = entry->next;
                }
            } while (!found && entry != table->chainEnd);
            if (!found) {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESQuest_TESFile(table, entries);
                if (freeEntry) {
                    uint32_t homeIndex = uint32_t(bucket->key >> 3) & (table->capacity - 1);
                    HashEntry* home = &entries[homeIndex];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}

// @f4 0x1405ec870  bscore/bstbtree.h:280
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_TESQuest_NoOpFunctor {
void BSTBTreePolicy_InsertEntryAtRoot_TESQuest(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void BSTBTreePolicy_SetAtIfNotPresentImpl_TESQuest_NoOpFunctor(void* first, void* arKey, void* arValue, void* arPreviousValue)
{
    BSTBTreePolicy_InsertEntryAtRoot_TESQuest(first, arKey, arValue, arPreviousValue, 1);
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_TESQuest_NoOpFunctor

// @f4 0x1405ec890  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSDialogueBranch_BSTArray_TESTopic_BSTScatterTableKernel {
// Scatter table insert: hashes the key with CRC32, then keeps growing the table until the insert at that hash
// succeeds.

void BSCRC32_GenerateCRC_uint64(uint32_t& a_hash, uint64_t a_key, uint32_t a_seed);

struct KeyHash
{
	uint32_t operator()(uint64_t a_key) const
	{
		uint32_t hash;
		BSCRC32_GenerateCRC_uint64(hash, a_key, 0);
		return hash;
	}
};

struct HashTableEntry
{
	uint64_t key;  // 00
};

struct HashTable
{
	bool BSTScatterTableKernel_SetAt_BGSDialogueBranch_BSTArray_TESTopic_NoOpPreviousValueFunctor(HashTableEntry* a_entries, uint32_t a_hash, const uint64_t& a_key,
		const void* a_value, const void* a_extra);
	void BSTScatterTableBase_Rehash_BGSDialogueBranch();
	void BSTScatterTableBase_SetAtImpl_BGSDialogueBranch_BSTArray_TESTopic_BSTScatterTableKernel(const uint64_t& a_key, const void* a_value, const void* a_extra);

	uint64_t m_flags;                     // 00
	uint32_t capacity;                  // 08
	uint32_t freeCount;                 // 0C
	uint32_t freeOffset;                // 10
	uint32_t unk14;                     // 14
	HashTableEntry* sentinel;  // 18
	HashTableEntry* entries;   // 20
};

void HashTable::BSTScatterTableBase_SetAtImpl_BGSDialogueBranch_BSTArray_TESTopic_BSTScatterTableKernel(const uint64_t& aKey, const void* aValue, const void* arPreviousValue)
{
	uint32_t hash = KeyHash()(aKey);
	while (!BSTScatterTableKernel_SetAt_BGSDialogueBranch_BSTArray_TESTopic_NoOpPreviousValueFunctor(entries, hash, aKey, aValue, arPreviousValue))
		BSTScatterTableBase_Rehash_BGSDialogueBranch();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSDialogueBranch_BSTArray_TESTopic_BSTScatterTableKernel

// @f4 0x1405ec920  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BGSBaseAlias_BSTArray_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BGSBaseAlias_BSTArray(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSBaseAlias_BSTArray_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSBaseAlias_BSTArray_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSBaseAlias_BSTArray_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BGSBaseAlias_BSTArray(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSBaseAlias_BSTArray_BSTScatterTableKernel

// @f4 0x1405ec9b0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESQuest_TESFile_BSTScatterTableKernel {
extern bool BSTScatterTableKernel_SetAt_TESQuest_TESFile_NoOpPreviousValueFunctor(void* table, void* entries, uint32_t hash, const uint64_t* key, void* v1, void* v2);
extern void BSTScatterTableBase_Rehash_TESQuest_TESFile(void* table);

void BSTScatterTableBase_SetAtImpl_TESQuest_TESFile_BSTScatterTableKernel(void* table, const uint64_t* aKey, void* aValue, void* arPreviousValue)
{
    uint8_t* base = static_cast<uint8_t*>(table);
    uint32_t hash = static_cast<uint32_t>(*aKey >> 3);
    while (!BSTScatterTableKernel_SetAt_TESQuest_TESFile_NoOpPreviousValueFunctor(table, *reinterpret_cast<void**>(base + 0x20), hash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_TESQuest_TESFile(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESQuest_TESFile_BSTScatterTableKernel

// @f4 0x1405eca50  bscore/bstarrayalg.inl:336
class SortedArray;
class SortedObject;

extern int32_t FindFirstGreaterEqualSorted_BGSQuestObjective(const SortedArray* entries, SortedObject* const& entry);
extern void BSTArray_BGSQuestObjective_BSTArrayHeapAllocator_Insert(SortedArray* entries, uint32_t index, SortedObject* const& entry);

int32_t SortedInsert_BGSQuestObjective_lambda_c44eb92c_BSTArrayHeapAllocator(SortedArray* entries, SortedObject* const& entry)
{
    const int32_t index = FindFirstGreaterEqualSorted_BGSQuestObjective(entries, entry);
    if (index != -1)
        BSTArray_BGSQuestObjective_BSTArrayHeapAllocator_Insert(entries, index, entry);
    return index;
}

// @f4 0x1405eca90  shared/tesforms/character/TESQuest.cpp:6373
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_UpdateCurrentTargetsUtil_TESQuestTarget_BSScrapArrayAllocator {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class TESQuestTarget;
class BGSQuestObjective;

// One objective as the player has it: the objective and the quest instance (16 bytes, layout from the 2019 PC symbols).
class BGSInstancedQuestObjective
{
public:
    BGSInstancedQuestObjective(BGSQuestObjective* apObjective, unsigned int auiInstanceID);
    bool operator==(const BGSInstancedQuestObjective& arRhs) const;

    BGSQuestObjective* pObjective;     // 0x0
    unsigned int       uiInstanceID;   // 0x8
};

// Only the members used here are modelled (offsets from the 2019 PC symbols; the flag's name is reasoned).
class TESQuest
{
public:
    bool QCompleted() const { return bCompleted; }

    char          unk000[0x50];
    unsigned int  uiCurrentInstanceID;   // 0x50
    char          unk054[0xA0];
    unsigned short bEnabled : 1;         // 0xF4 (QUEST_DATA flags; the names are reasoned)
    unsigned short bCompleted : 1;
    unsigned short usOtherFlags : 14;
};

namespace
{
// Adds the targets of one objective to the target array (the visitor VisitTargets calls).
template <class T, class A>
struct TargetsUpdater
{
    BSTArray<T, A>*    pTargetArray;   // 0x00
    TESQuest*          pQuest;         // 0x08
    BGSQuestObjective* pObjective;     // 0x10
    bool               bRepath;        // 0x18
};
}

class BGSQuestObjective
{
public:
    // BGSQuestObjective::VisitTargets<TargetsUpdater<TESQuestTarget*, BSScrapArrayAllocator> >
    void VisitTargets(TargetsUpdater<TESQuestTarget*, BSScrapArrayAllocator>& arUpdater);
};

// The array's inline const iterator (a pointer; null for an empty array), with the free begin and end a range-based
// for finds.
template <class T>
class ArrayConstIterator
{
public:
    explicit ArrayConstIterator(const T* apItem) : pItem(apItem) {}
    bool operator!=(const ArrayConstIterator& arRhs) const { return pItem != arRhs.pItem; }
    ArrayConstIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    const T& operator*() const { return *pItem; }

    const T* pItem;
};

template <class T, class A>
inline ArrayConstIterator<T> begin(const BSTArray<T, A>& arArray)
{
    return ArrayConstIterator<T>(arArray.size == 0 ? 0 : static_cast<const T*>(arArray.QBuffer()));
}

template <class T, class A>
inline ArrayConstIterator<T> end(const BSTArray<T, A>& arArray)
{
    return ArrayConstIterator<T>(arArray.size == 0 ? 0 : static_cast<const T*>(arArray.QBuffer()) + arArray.size);
}

// Index of the first item equal to the given one, or -1 (the array's inline search).
template <class T, class A>
inline unsigned int FindIndexOf(const BSTArray<T, A>& arArray, const T& arItem)
{
    unsigned int uiIndex = 0xFFFFFFFF;
    const unsigned int uiSize = arArray.size;
    for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (static_cast<const T*>(arArray.QBuffer())[i] == arItem)
            uiIndex = i;
    }
    return uiIndex;
}

namespace
{
// Rebuilds the current targets of the objectives the player has in the quest, or clears them once it is completed.
// src: PC_PDB_2019 0x1405eca90
template <class T, class A>
void UpdateCurrentTargetsUtil(BSTArray<T, A>& arTargetArray, const BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>& arPlayerObjectives, const BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>& arQuestObjectives, TESQuest* apQuest, bool abRepath)
{
    if (apQuest->QCompleted())
    {
        if (arTargetArray.QBuffer())
            arTargetArray.size = 0;
        return;
    }
    for (BGSQuestObjective* pObjective : arQuestObjectives)
    {
        BGSInstancedQuestObjective matchItem(pObjective, apQuest->uiCurrentInstanceID);
        if (FindIndexOf(arPlayerObjectives, matchItem) != 0xFFFFFFFF)
        {
            TargetsUpdater<T, A> updater = { &arTargetArray, apQuest, pObjective, abRepath };
            pObjective->VisitTargets(updater);
        }
    }
}

template void UpdateCurrentTargetsUtil<TESQuestTarget*, BSScrapArrayAllocator>(BSTArray<TESQuestTarget*, BSScrapArrayAllocator>&, const BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>&, const BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>&, TESQuest*, bool);
}
}   // namespace ns_UpdateCurrentTargetsUtil_TESQuestTarget_BSScrapArrayAllocator
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1405ecbe0  shared/tesforms/character/TESQuest.cpp:6373
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_UpdateCurrentTargetsUtil_TESQuestTarget_BSTArrayHeapAllocator {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class TESQuestTarget;
class BGSQuestObjective;

// One objective as the player has it: the objective and the quest instance (16 bytes, layout from the 2019 PC symbols).
class BGSInstancedQuestObjective
{
public:
    BGSInstancedQuestObjective(BGSQuestObjective* apObjective, unsigned int auiInstanceID);
    bool operator==(const BGSInstancedQuestObjective& arRhs) const;

    BGSQuestObjective* pObjective;     // 0x0
    unsigned int       uiInstanceID;   // 0x8
};

// Only the members used here are modelled (offsets from the 2019 PC symbols; the flag's name is reasoned).
class TESQuest
{
public:
    bool QCompleted() const { return bCompleted; }

    char          unk000[0x50];
    unsigned int  uiCurrentInstanceID;   // 0x50
    char          unk054[0xA0];
    unsigned short bEnabled : 1;         // 0xF4 (QUEST_DATA flags; the names are reasoned)
    unsigned short bCompleted : 1;
    unsigned short usOtherFlags : 14;
};

namespace
{
// Adds the targets of one objective to the target array (the visitor VisitTargets calls).
template <class T, class A>
struct TargetsUpdater
{
    BSTArray<T, A>*    pTargetArray;   // 0x00
    TESQuest*          pQuest;         // 0x08
    BGSQuestObjective* pObjective;     // 0x10
    bool               bRepath;        // 0x18
};
}

class BGSQuestObjective
{
public:
    // BGSQuestObjective::VisitTargets<TargetsUpdater<TESQuestTarget*, BSTArrayHeapAllocator> >
    void VisitTargets(TargetsUpdater<TESQuestTarget*, BSTArrayHeapAllocator>& arUpdater);
};

// The array's inline const iterator (a pointer; null for an empty array), with the free begin and end a range-based
// for finds.
template <class T>
class ArrayConstIterator
{
public:
    explicit ArrayConstIterator(const T* apItem) : pItem(apItem) {}
    bool operator!=(const ArrayConstIterator& arRhs) const { return pItem != arRhs.pItem; }
    ArrayConstIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    const T& operator*() const { return *pItem; }

    const T* pItem;
};

template <class T, class A>
inline ArrayConstIterator<T> begin(const BSTArray<T, A>& arArray)
{
    return ArrayConstIterator<T>(arArray.size == 0 ? 0 : static_cast<const T*>(arArray.QBuffer()));
}

template <class T, class A>
inline ArrayConstIterator<T> end(const BSTArray<T, A>& arArray)
{
    return ArrayConstIterator<T>(arArray.size == 0 ? 0 : static_cast<const T*>(arArray.QBuffer()) + arArray.size);
}

// Index of the first item equal to the given one, or -1 (the array's inline search).
template <class T, class A>
inline unsigned int FindIndexOf(const BSTArray<T, A>& arArray, const T& arItem)
{
    unsigned int uiIndex = 0xFFFFFFFF;
    const unsigned int uiSize = arArray.size;
    for (unsigned int i = 0; i < uiSize && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (static_cast<const T*>(arArray.QBuffer())[i] == arItem)
            uiIndex = i;
    }
    return uiIndex;
}

namespace
{
// Rebuilds the current targets of the objectives the player has in the quest, or clears them once it is completed.
// src: PC_PDB_2019 0x1405ecbe0
template <class T, class A>
void UpdateCurrentTargetsUtil(BSTArray<T, A>& arTargetArray, const BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>& arPlayerObjectives, const BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>& arQuestObjectives, TESQuest* apQuest, bool abRepath)
{
    if (apQuest->QCompleted())
    {
        if (arTargetArray.QBuffer())
            arTargetArray.size = 0;
        return;
    }
    for (BGSQuestObjective* pObjective : arQuestObjectives)
    {
        BGSInstancedQuestObjective matchItem(pObjective, apQuest->uiCurrentInstanceID);
        if (FindIndexOf(arPlayerObjectives, matchItem) != 0xFFFFFFFF)
        {
            TargetsUpdater<T, A> updater = { &arTargetArray, apQuest, pObjective, abRepath };
            pObjective->VisitTargets(updater);
        }
    }
}

template void UpdateCurrentTargetsUtil<TESQuestTarget*, BSTArrayHeapAllocator>(BSTArray<TESQuestTarget*, BSTArrayHeapAllocator>&, const BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>&, const BSTArray<BGSQuestObjective*, BSTArrayHeapAllocator>&, TESQuest*, bool);
}
}   // namespace ns_UpdateCurrentTargetsUtil_TESQuestTarget_BSTArrayHeapAllocator
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1405ecd30  shared/tesforms/character/BGSQuestObjective.h:77
namespace ns_BGSQuestObjective_VisitTargets_TargetsUpdater_BSScrapArrayAllocator {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;

// The scrap heap block of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
class Unknown_Allocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_Allocator* allocator;
};

// A quest.  src: RTTI (TESQuest is a TESForm)
class TESQuest : public TESForm {
};


// Sets every field of a ConditionCheckParams to its default.  src: f4decomp_symbols.json
uint8_t* ConditionCheckParams_ctor_TESCondition(uint8_t* fields) throw();

// What a condition is checked against.  src: PC_PDB_2019 ConditionCheckParams
class BGSStoryEvent;
class Actor;
class BGSPackageDataList;
struct ConditionCheckParams {
    ConditionCheckParams() { ConditionCheckParams_ctor_TESCondition(reinterpret_cast<uint8_t*>(this)); }

    void InitFromForm(const TESForm* form);

    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const TESQuest* pScopeQuest;
    const BGSStoryEvent* pScopeEvent;
    Actor* pScopeActor;
    const BGSPackageDataList* pRunningPackageData;
    void* pObjectTemplateItem;
    const TESForm* pExtraForms[5];
    uint32_t uiExtraFormCount;
    bool bOutDispFailure;
};

// A BSTArray of the references a target points at.
class Unknown_RefArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// A target of a quest objective.  src: PC_PDB_2019 TESQuestTarget
class TESConditionItem;
class BGSKeyword;
class TESQuestTarget {
public:
    void UpdateTargetArray(const TESQuest& quest, ConditionCheckParams* params, bool force);

    uint8_t cFlags;
    TESConditionItem* objConditions;
    uint32_t uiTargetAlias;
    BGSKeyword* pKeyword;
    Unknown_RefArray TargetA;
};

// An objective of a quest.  src: PC_PDB_2019 BGSQuestObjective
class BGSQuestObjective {
public:

    void VisitTargets(struct Unknown_Updater& arFunc);

    const char* strDisplayText;
    TESQuest* pOwnerQuest;
    TESQuestTarget** pTargetsA;
    uint32_t uiNumTargets;
    uint16_t usIndex;
    bool bInitialized;
    int8_t cState;
    uint32_t uiFlags;
};

// A BSScrapArray of quest targets.
class Unknown_Array : public Unknown_Allocator, public BSTArrayBase {
public:
    uint32_t GetItemIndex(TESQuestTarget* const& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<TESQuestTarget**>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(TESQuestTarget* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(TESQuestTarget*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            TESQuestTarget** slot = static_cast<TESQuestTarget**>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(TESQuestTarget*));
        --size;
    }
};

// Updates the targets of an objective and keeps the list of the ones that have something to point at.
struct Unknown_Updater {
    void operator()(TESQuestTarget* target)
    {
        if (target && pObjective) {
            ConditionCheckParams params;
            params.InitFromForm(pQuest);
            if (pObjective->cState == 1) {
                target->UpdateTargetArray(*pQuest, &params, bForce);
                if (target->TargetA.size) {
                    if (rTargets.GetItemIndex(target) == (uint32_t)-1) {
                        rTargets.Add(target);
                    }
                    return;
                }
            }
            uint32_t index = rTargets.GetItemIndex(target);
            if (index != (uint32_t)-1) {
                rTargets.RemoveFast(index);
            }
        }
    }

    bool IsDone() const { return pObjective == nullptr; }


    Unknown_Array& rTargets;
    const TESQuest* pQuest;
    const BGSQuestObjective* pObjective;
    bool bForce;
};

// Visits every target of the objective with the updater until it asks to stop (VisitTargets).
// src: PC_PDB_2019 0x1405ecd30
void BGSQuestObjective::VisitTargets(Unknown_Updater& arFunc)
{
    for (uint32_t i = 0; i < uiNumTargets; ++i) {
        arFunc(pTargetsA[i]);
        if (arFunc.IsDone()) {
            i = uiNumTargets;
        }
    }
}
}   // namespace ns_BGSQuestObjective_VisitTargets_TargetsUpdater_BSScrapArrayAllocator

// @f4 0x1405ecf10  shared/tesforms/character/BGSQuestObjective.h:77
namespace ns_BGSQuestObjective_VisitTargets_TargetsUpdater_TESQuestTarget {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

class TESQuest : public TESForm {
};

// The context a condition is evaluated in.  src: PC_PDB_2019 ConditionCheckParams
class TESObjectREFR;
class BGSStoryEvent;
class Actor;
class BGSPackageDataList;
struct ConditionCheckParams {
    ConditionCheckParams();
    void InitFromForm(const TESForm* form);

    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const TESQuest* pScopeQuest;
    const BGSStoryEvent* pScopeEvent;
    Actor* pScopeActor;
    const BGSPackageDataList* pRunningPackageData;
    void* pObjectTemplateItem;
    const TESForm* pExtraForms[5];
    uint32_t uiExtraFormCount;
    bool bOutDispFailure;
};

// A BSTArray on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t moved = count;
        uint32_t remaining = size - index - 1;
        if (remaining < moved) {
            moved = remaining;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class TESQuestTarget;

// The quest target's references.  src: PC_PDB_2019 TESQuestTarget
class TESConditionItem;
class BGSKeyword;
class TESQuestTarget {
public:
    void UpdateTargetArray(const TESQuest& quest, ConditionCheckParams* params, bool forceRepath);

    uint8_t cFlags;
    TESConditionItem* objConditions;
    uint32_t uiTargetAlias;
    BGSKeyword* pKeyword;
    BSTArray<void*> TargetA;
};

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
};
}

class BGSQuestObjective;

// Collects the objective's targets that have references and drops the others.
// src: PC_PDB_2019 `anonymous-namespace'::TargetsUpdater<TESQuestTarget *,BSTArrayHeapAllocator>
struct TargetsUpdater {
    BSContainer::ForEachResult operator()(TESQuestTarget* apTarget)
    {
        if (apTarget && pObjective) {
            ConditionCheckParams paramdata;
            paramdata.InitFromForm(pQuest);
            if (ObjectiveState() == 1 && UpdateTarget(apTarget, &paramdata)) {

                if (TargetArray.GetItemIndex(apTarget) == (uint32_t)-1) {
                    TargetArray.Add(apTarget);
                }
            } else {
                uint32_t index = TargetArray.GetItemIndex(apTarget);
                if (index != (uint32_t)-1) {
                    TargetArray.RemoveFast(index, 1);
                }
            }
        }
        return pObjective ? BSContainer::kContinue : BSContainer::kStop;
    }
    // Refreshes the target's references; true when it has any.
    bool UpdateTarget(TESQuestTarget* apTarget, ConditionCheckParams* params)
    {
        apTarget->UpdateTargetArray(*pQuest, params, bForceRepath);
        return apTarget->TargetA.size != 0;
    }
    inline char ObjectiveState() const;

    BSTArray<TESQuestTarget*>& TargetArray;
    TESQuest* pQuest;
    BGSQuestObjective* pObjective;
    bool bForceRepath;
};

// A quest objective.  src: PC_PDB_2019 BGSQuestObjective
class BGSQuestObjective {
public:
    void VisitTargets(TargetsUpdater& arFunc);

    void* strDisplayText;
    TESQuest* pOwnerQuest;
    TESQuestTarget** pTargetsA;
    uint32_t uiNumTargets;
    uint16_t usIndex;
    bool bInitialized;
    char cState;
    uint32_t uiFlags;
};

inline char TargetsUpdater::ObjectiveState() const
{
    return pObjective->cState;
}

// Hands every target to arFunc until it asks to stop.  src: PC_PDB_2019 0x1405ecf10
void BGSQuestObjective::VisitTargets(TargetsUpdater& arFunc)
{
    for (uint32_t i = 0; i < uiNumTargets; ++i) {
        if (arFunc(pTargetsA[i]) == BSContainer::kStop) {
            i = uiNumTargets;
        }
    }
}
}   // namespace ns_BGSQuestObjective_VisitTargets_TargetsUpdater_TESQuestTarget

// @f4 0x1405ed0e0  shared/tesforms/character/TESTopic.h:254
namespace ns_TESTopic_VisitTopicInfos_lambda_58211eaf {
// Layouts from the 1.10.155 PDB (data\pdb155_types.h).  // src: PDB 1.10.155


class TESGlobal;

class TESQuest;

namespace BSContainer
{
enum ForEachResult
{
    kStop = 0,
    kContinue = 1,
    kDelete = 2
};
}

extern unsigned __int64 pSaveLoadGame;
void BGSSaveLoadGame_LoadForm(unsigned __int64 saveLoadGame, TESTopicInfo* info);

// The visitor used by TESQuest::LoadAllChildData.
struct LoadTopicInfoVisitor
{
    BSContainer::ForEachResult operator()(TESTopicInfo* info) const
    {
        BGSSaveLoadGame_LoadForm(pSaveLoadGame, info);
        info->iFormFlags &= ~0x200000u;
        return BSContainer::kContinue;
    }
};

static bool HasMoreTopicInfos(const TESTopic* topic, unsigned int i)
{
    const unsigned int count = topic->uiNumTopicInfos;
    if (i >= count)
        return false;
    return true;
}

// TESTopic::VisitTopicInfos<lambda>  // src: PC_PDB_2019 0x1405ed0e0
BSContainer::ForEachResult TESTopic_VisitTopicInfos_lambda_58211eaf(TESTopic* topic, const LoadTopicInfoVisitor& arFunc)
{
    for (unsigned int i = 0; HasMoreTopicInfos(topic, i); ++i)
    {
        if (arFunc(topic->pTopicInfosA[i]) == BSContainer::kStop)
            return BSContainer::kStop;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_TESTopic_VisitTopicInfos_lambda_58211eaf

// @f4 0x1405ed130  shared/tesforms/character/TESTopic.h:254
namespace ns_TESTopic_VisitTopicInfos_lambda_7d47fbdd {
struct FormLoadManager;

struct LoadableForm
{
    void* dispatchTable;
    void* sourceFiles;
    uint32_t flags;
};

extern FormLoadManager* pSaveLoadGame;
bool BGSSaveLoadGame_LoadForm(FormLoadManager* manager, LoadableForm* form);

struct FormCollection
{
    LoadableForm** forms;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    bool Get(uint32_t index, LoadableForm*& form) const
    {
        if (index >= count)
            return false;
        form = forms[index];
        return true;
    }
};

struct TESTopic
{
    uint8_t groupState[0x50];
    FormCollection forms;

    int32_t TESTopic_VisitTopicInfos_lambda_7d47fbdd();
};

int32_t TESTopic::TESTopic_VisitTopicInfos_lambda_7d47fbdd()
{
    const uint32_t pendingLoad = 0x00200000;
    uint32_t index = 0;
    LoadableForm* form;
    while (forms.Get(index, form))
    {
        BGSSaveLoadGame_LoadForm(pSaveLoadGame, form);
        form->flags &= ~pendingLoad;
        ++index;
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESTopic_VisitTopicInfos_lambda_7d47fbdd

// @f4 0x1405ed180  shared/tesforms/character/TESTopic.h:254
namespace ns_TESTopic_VisitTopicInfos_lambda_b1cbd501 {


extern BGSSaveLoadGame* pSaveLoadGame;

namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

struct TESTopic {
    char pad00[0x50];
    TESForm** topicInfos;
    char pad58[0x08];
    uint32_t numTopicInfos;
};

struct UnloadTopicInfoFunctor {
    BSContainer::ForEachResult operator()(TESForm* form) const
    {
        pSaveLoadGame->UnloadForm(form, false);
        return BSContainer::kContinue;
    }
};

BSContainer::ForEachResult TESTopic_VisitTopicInfos_lambda_b1cbd501(const TESTopic* self, const UnloadTopicInfoFunctor& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; eResult == BSContainer::kContinue && i < self->numTopicInfos; ++i) {
        eResult = arFunc(self->topicInfos[i]);
    }
    return eResult;
}

}   // namespace ns_TESTopic_VisitTopicInfos_lambda_b1cbd501

// @f4 0x1405ed210  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BGSLocation_ctor_uint {
class BGSLocation;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BGSLocation*>: a BSTArray<BGSLocation*, BSScrapArrayAllocator>.
class BGSLocationPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BGSLocationPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BGSLocationPtrScrapArray* BGSLocationPtrScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, sizeof(BGSLocation*));
    return this;
}
}   // namespace ns_BSScrapArray_BGSLocation_ctor_uint

// @f4 0x1405ed280  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_TESQuest_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_TESQuest_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_TESQuest_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_TESQuest_ctor

// @f4 0x1405ed2b0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_TESCondition_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_TESCondition_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_TESCondition_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_TESCondition_ctor

// @f4 0x1405ed300  bscore/BSTArray.inl:43
namespace ns_BSTArray_SharedConditionCache_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_SharedConditionCache_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_SharedConditionCache_BSTArrayHeapAllocator_ctor

// @f4 0x1405ed320  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_QuestStatus_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_QuestStatus_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_QuestStatus_Event_BSTArrayHeapAllocator_ctor

// @f4 0x1405ed340  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_TESQuestEvent_Event_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTEventSink_TESQuestEvent_Event_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTEventSink_TESQuestEvent_Event_BSTArrayHeapAllocator_ctor

// @f4 0x1405ed360  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator_ctor

// @f4 0x1405ed380  bscore/BSTArray.inl:56
namespace ns_BSTArray_BGSLocation_BSScrapArrayAllocator_ctor_uint {
// The scrap heap a scratch array takes its blocks from.
class ScrapHeap;

void* BSTArrayBase_ctor(uint32_t* size);
bool BSTArrayBase_InitialReserve(uint32_t* size, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t capacity, uint32_t itemSize);

// An array of pointers taken from a scrap heap.
class PointerScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

// Builds an empty array with room for the requested number of items and returns it.
PointerScrapArray* BSTArray_BGSLocation_BSScrapArrayAllocator_ctor_uint(PointerScrapArray* array, uint32_t aiReserveSize)
{
    array->heap = nullptr;
    array->data = nullptr;
    array->capacity = 0;
    BSTArrayBase_ctor(&array->size);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    BSTArrayBase_InitialReserve(&array->size, &functor, aiReserveSize, 0x8);
    return array;
}
}   // namespace ns_BSTArray_BGSLocation_BSScrapArrayAllocator_ctor_uint

// @f4 0x1405ed3f0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSQuestInstanceText_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSQuestInstanceText_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSQuestInstanceText_BSTArrayHeapAllocator_ctor

// @f4 0x1405ed410  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSQuestObjective_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSQuestObjective_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSQuestObjective_BSTArrayHeapAllocator_ctor

// @f4 0x1405ed430  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSScene_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSScene_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSScene_BSTArrayHeapAllocator_ctor

// @f4 0x1405ed450  bscore/BSTArray.inl:43
namespace ns_BSTArray_TESGlobal_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_TESGlobal_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_TESGlobal_BSTArrayHeapAllocator_ctor

// @f4 0x1405ed470  bscore/BSTArray.inl:43
namespace ns_BSTArray_TESQuest_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_TESQuest_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_TESQuest_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_TESQuest_BSScrapArrayAllocator_ctor

// @f4 0x1405ed4a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_TESQuestStage_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_TESQuestStage_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_TESQuestStage_BSTArrayHeapAllocator_ctor

// @f4 0x1405ed4c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_TESTopic_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_TESTopic_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_TESTopic_BSTArrayHeapAllocator_ctor

// @f4 0x1405ed4e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_TESCondition_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_TESCondition_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_TESCondition_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_TESCondition_BSScrapArrayAllocator_ctor

// @f4 0x1405ed510  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTTuple_TESFile_unsigned_int_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSTTuple_TESFile_unsigned_int_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSTTuple_TESFile_unsigned_int_BSTArrayHeapAllocator_ctor

// @f4 0x1405ed530  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSLocationReferenceIDArray_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSLocationReferenceIDArray_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSLocationReferenceIDArray_BSTArrayHeapAllocator_ctor

// @f4 0x1405ed550  bscore/BSTArray.inl:43
namespace ns_BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_ctor

// @f4 0x1405ed570  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_TESObjectREFR_4 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_TESObjectREFR_4(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTArray_ctor_TESObjectREFR_4

// @f4 0x1405ed5a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTSmallArray_1 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTSmallArray_1(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTSmallArray_1

// @f4 0x1405ed770  bscore/bstbtree.h:1212
namespace ns_BSTBTree_ctor_TESQuest {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_TESQuest(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTree_ctor_TESQuest

// @f4 0x1405ed7c0  bscore/bstbtree.h:1214
namespace ns_BSTBTree_ctor_BSPointerHandle_TESQuest {
struct BlockAllocatorBase;

void BSTObjectArenaScrapAllocBase_ctor(BlockAllocatorBase* allocator);

// Node handed out by the allocator (0x80 bytes).
struct ListNode
{
    uint8_t pad00[0x20];
    ListNode* next;      // 0x20
    uint8_t pad28[0x68 - 0x28];
    uint32_t count;      // 0x68
    uint8_t pad6c[0x80 - 0x6c];
};

// Fixed-size block allocator (initialised by BSTObjectArenaScrapAllocBase_ctor).
struct BlockAllocatorBase
{
    BlockAllocatorBase() { BSTObjectArenaScrapAllocBase_ctor(this); }

    uint8_t data[8];
};

ListNode* BSTObjectArenaScrapAlloc_Allocate(BlockAllocatorBase* allocator, uint32_t size);

// List whose nodes come from its own block allocator; starts with one empty node.
struct NodeList : BlockAllocatorBase
{
    uint32_t used;      // 0x08
    uint32_t pageSize;  // 0x0c
    ListNode* head;     // 0x10
    ListNode* tail;     // 0x18

    NodeList() : used(0), pageSize(8), head(0), tail(0)
    {
        ListNode* node = BSTObjectArenaScrapAlloc_Allocate(this, sizeof(ListNode));
        node->count = 0;
        node->next = 0;
        head = node;
    }

    NodeList* BSTBTree_ctor_BSPointerHandle_TESQuest();
};

// Constructor.
NodeList* NodeList::BSTBTree_ctor_BSPointerHandle_TESQuest()
{
    this->NodeList::NodeList();
    return this;
}
}   // namespace ns_BSTBTree_ctor_BSPointerHandle_TESQuest

// @f4 0x1405ed810  bscore/bstbtree.h:212
namespace ns_BSTBTreePolicy_ctor_TESQuest {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor_TESQuest(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTreePolicy_ctor_TESQuest

// @f4 0x1405ed860  bscore/bstbtree.h:227
namespace ns_BSTBTreePolicy_ctor_BSPointerHandle_TESQuest {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTBTreePolicy_ctor_BSPointerHandle(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace ns_BSTBTreePolicy_ctor_BSPointerHandle_TESQuest

// @f4 0x1405ed8f0  bscore/bstevent.h:126
namespace ns_BSTEventSource_QuestStatus_Event_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists1405ED8F0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1405ED8F0();
};

// Starts unlocked with empty lists.
LockedLists1405ED8F0::LockedLists1405ED8F0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_QuestStatus_Event_ctor

// @f4 0x1405ed960  bscore/bstevent.h:126
namespace ns_BSTEventSource_TESQuestEvent_Event_ctor {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class LocalBSTEventSource {
public:
    LocalBSTEventSource();
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

// src: modding community (BSTEventSource<Event> default constructor; the event type is not recoverable here)
LocalBSTEventSource::LocalBSTEventSource() : notifying(false)
{
}
}   // namespace ns_BSTEventSource_TESQuestEvent_Event_ctor

// @f4 0x1405eda50  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_TESQuest {
void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor_TESQuest(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTHashMapBase_ctor_TESQuest

// @f4 0x1405edaa0  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_BSPointerHandle_TESQuest {
struct ScratchHeap;

struct PoolBlock {
    std::aligned_storage<0x20, 8>::type header;
    PoolBlock* next;
    std::aligned_storage<0x40, 8>::type records;
    uint32_t count;
    std::aligned_storage<0x14, 4>::type allocationState;
};

struct PoolAllocator {
    ScratchHeap* heap;
    void BSTObjectArenaScrapAllocBase_ctor();
    PoolBlock* BSTObjectArenaScrapAlloc_Allocate(uint32_t bytes);
};

struct BlockPool : PoolAllocator {
    uint32_t count;
    uint32_t blockCapacity;
    PoolBlock* first;
    PoolBlock* freeBlocks;

    BlockPool* BSTHashMapBase_ctor_BSPointerHandle_TESQuest();
};

BlockPool* BlockPool::BSTHashMapBase_ctor_BSPointerHandle_TESQuest() {
    BSTObjectArenaScrapAllocBase_ctor();
    blockCapacity = 8;
    count = 0;
    first = 0;
    freeBlocks = 0;
    PoolBlock* block = BSTObjectArenaScrapAlloc_Allocate(sizeof(PoolBlock));
    block->count = 0;
    block->next = 0;
    first = block;
    return this;
}
}   // namespace ns_BSTHashMapBase_ctor_BSPointerHandle_TESQuest

// @f4 0x1405edaf0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_ctor {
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

void* BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_ctor(void* apArg1)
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
}   // namespace ns_BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_ctor
