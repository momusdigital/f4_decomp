// Functions of shared/fileio/TESDataHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "BSReadWriteLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "Setting.h"
#include <string.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "BSSimpleList.h"
#include <ctype.h>
#include "MemoryManager.h"
#include <stddef.h>
#include <emmintrin.h>
#include <cstdint>
#include "TESForm.h"
#include "BSScrapArray.h"
#include <functional>
#include <memory>
#include "shared/ArrayCount.h"
#include "shared/CountedList.h"
#include "shared/Ctrl.h"
#include "shared/DatabaseHandles.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/InitObject.h"
#include "shared/Interface.h"
#include "shared/ListNode.h"
#include "shared/ManagedObject.h"
#include "shared/MatchContext.h"
#include "shared/NoOpFunctor.h"
#include "shared/Part.h"
#include "shared/PointerEntry.h"
#include "shared/PointerList.h"
#include "shared/PolymorphicObject.h"
#include "shared/ReadWriteLock.h"
#include "shared/RecordTable.h"
#include "shared/ReferenceHandle.h"
#include "shared/SavedContext.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableCounts.h"
#include "shared/SearchValue.h"
#include "shared/SortedRange.h"
#include "shared/ValueChainNode.h"
#include "NiPointer.h"
#include "shared/TESObjectWEAP.h"
#include "shared/TESDataHandler.h"
#include "shared/FixedString.h"
#include "BSTEventSink.h"
#include "shared/HashEntry.h"
#include "shared/FixedStr.h"
#include "shared/TableEntry.h"
#include "shared/NiTMallocInterface.h"
#include "BSFixedString.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "shared/Resource.h"
#include "shared/TESRegionList.h"
#include "BSTEventSource.h"
#include "BSTSingletonSDM.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BGSLocalizedString.h"
#include "BSHandleRefObject.h"
#include "shared/HandleManager.h"
#include "fields/GridCellArray.h"
#include "types/NiNode.h"
#include "types/NiFogProperty.h"
#include "types/TESObjectCELL.h"
#include "types/TESFullName.h"
#include "types/PositionPlayerEvent.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/ActorCause.h"
#include "types/FORM.h"
#include "types/BGSEquipSlot.h"
#include "types/TESRace.h"
#include "types/BGSBodyPartData.h"
#include "types/ScrapHeap.h"
#include "types/TESContainer.h"
#include "types/BGSBodyPart.h"
#include "types/BGSScene.h"
#include "types/BGSStoryManagerBranchNode.h"
#include "types/BGSStoryManagerQuestNode.h"
#include "types/BGSStoryManagerEventNode.h"
#include "types/ExtraDataList.h"
#include "types/_FILETIME.h"
#include "types/_WIN32_FIND_DATAA.h"
#include "types/QueuedItem.h"
#include "shared/ItemList.h"
#include "shared/TESCondition.h"
#include "enums/BSContainer.h"
#include "enums/BSEventNotifyControl.h"
#include "enums/BSJobs.h"
#include "enums/COUNT_TYPE.h"
#include "enums/IO_TASK_PRIORITY.h"
#include "shared/BSSystemFile.h"

// @f4 0x14010dfe0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESDataHandler_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESDataHandler_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESDataHandler_lambda_3917b636_operator_call

// @f4 0x14010e030  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESDataHandler_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESDataHandler_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESDataHandler_lambda_4b841932_operator_call

// @f4 0x14010e0a0  bsmain/Setting.h:704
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

int TESDataHandler_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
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

// @f4 0x14010e100  bsmain/Setting.h:728
namespace ns_TESDataHandler_lambda_8070c6ed_operator_call {
// TESDataHandler_lambda_8070c6ed_operator_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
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

    uint32_t TESDataHandler_lambda_8070c6ed_operator_call(void* a_key, Item* a_item);
};

uint32_t Callback::TESDataHandler_lambda_8070c6ed_operator_call(void* a_key, Item* apSetting)
{
    if (apSetting) {
        *result &= checker->ReadSetting(apSetting);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESDataHandler_lambda_8070c6ed_operator_call

// @f4 0x14010e680  shared/fileio/TESDataHandler.cpp:1201
namespace ns_TESDataHandler_LoadForm {
// Tests bit 0 of a flags word (named MaskDwordAt334By1 elsewhere); the caller uses its result as a bool.
bool TESFile_GetMaster(const uint32_t* value);
void SetDwordBitAt10Mask1(uint32_t* flags, bool set);
bool TESFile_GetActive(void* source);

struct TESForm {
    virtual void Unk00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk28();
    virtual void Unk30();
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load();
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
    virtual void SetFlag(bool value);

    uint64_t SourceFiles;
    uint32_t iFormFlags;  // +0x10
};

bool TESDataHandler_LoadForm(TESForm* apForm, uint32_t* apFile)
{
    bool wasSet = (apForm->iFormFlags & 1) != 0;
    bool result = apForm->Load();
    if (!wasSet) {
        SetDwordBitAt10Mask1((uint32_t*)apForm, TESFile_GetMaster(apFile));
    } else {
        SetDwordBitAt10Mask1((uint32_t*)apForm, true);
    }
    if (TESFile_GetActive(apFile)) {
        apForm->SetFlag(true);
    }
    return result;
}
}   // namespace ns_TESDataHandler_LoadForm

// @f4 0x14010e700  shared/fileio/TESDataHandler.cpp:1257
namespace ns_TESDataHandler_GetFormName {
class IFormFactory {
public:
    virtual ~IFormFactory();
    virtual void* CreateForm();
    virtual const char* GetName();
    static IFormFactory* GetFormFactory(unsigned char formType);
};

struct TESDataHandler {
    const char* GetFormName(unsigned char formType);
};

const char* TESDataHandler::GetFormName(unsigned char aeType)
{
    const char* name = 0;
    if (IFormFactory* factory = IFormFactory::GetFormFactory(aeType)) {
        name = factory->GetName();
    }
    return name;
}
}   // namespace ns_TESDataHandler_GetFormName

// @f4 0x14010e730  shared/fileio/TESDataHandler.cpp:6005
namespace ns_TESDataHandler_CleanUpBadForms {
extern unsigned char TESForm_bFormIDsBashed;

struct HandleStub
{
    unsigned int value;
    HandleStub() {}
};

void BSCoreMessage_Command(const char* a1, unsigned __int64 a2, unsigned __int64 a3, unsigned __int64 a4);
extern "C" void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESDataHandler(const HandleStub& handle);
extern "C" void NiTPointerListBase_DFALL_NiTListItem_TESForm_TESForm_RemoveAll(void* list);

struct TLSValueScope
{
    __forceinline TLSValueScope(unsigned int value) : previous(etMemContextS) { etMemContextS = value; }
    unsigned int previous;
};

struct TESObjectREFRStub
{
    HandleStub TESObjectREFR_GetHandle();
};

struct TESForm
{
    virtual void FUN_v00(unsigned int) {}
    virtual void FUN_v01() {}
    virtual void FUN_v02() {}
    virtual void FUN_v03() {}
    virtual void FUN_v04() {}
    virtual void FUN_v05() {}
    virtual void FUN_v06() {}
    virtual void FUN_v07() {}
    virtual void FUN_v08() {}
    virtual void FUN_v09() {}
    virtual void FUN_v10() {}
    virtual void FUN_v11() {}
    virtual void FUN_v12() {}
    virtual void FUN_v13() {}
    virtual void FUN_v14() {}
    virtual void FUN_v15() {}
    virtual void FUN_v16() {}
    virtual void FUN_v17() {}
    virtual void FUN_v18() {}
    virtual void FUN_v19() {}
    virtual void FUN_v20() {}
    virtual void FUN_v21() {}
    virtual void FUN_v22() {}
    virtual void FUN_v23() {}
    virtual void FUN_v24() {}
    virtual void FUN_v25() {}
    virtual void FUN_v26() {}
    virtual void FUN_v27() {}
    virtual void FUN_v28() {}
    virtual void FUN_v29() {}
    virtual void FUN_v30() {}
    virtual void FUN_v31() {}
    virtual void FUN_v32() {}
    virtual void FUN_v33() {}
    virtual void FUN_v34() {}
    virtual void FUN_v35() {}
    virtual void FUN_v36() {}
    virtual void FUN_v37() {}
    virtual void FUN_v38() {}
    virtual void FUN_v39() {}
    virtual void FUN_v40() {}
    virtual void FUN_v41() {}
    virtual void FUN_v42() {}
    virtual void FUN_v43() {}
    virtual void FUN_v44() {}
    virtual void FUN_v45() {}
    virtual void FUN_v46() {}
    virtual void FUN_v47() {}
    virtual void FUN_v48() {}
    virtual void FUN_v49() {}
    virtual void FUN_v50() {}
    virtual TESObjectREFRStub* FUN_v51() {}

    unsigned __int64 SourceFiles;
    unsigned int iFormFlags;
};

struct Node
{
    Node* next;
    unsigned __int64 field08;
    TESForm* item;
};

struct FormList
{
    Node* head;
    Node* tail;
};

struct TESDataHandler
{
    char pad00[0xf88];
    FormList badForms;
    unsigned int badFormCount;
    char padf9c[0x100d - 0xf9c];
    unsigned char flag100d;

    void CleanUpBadForms();
};

// src: PC_PDB_2019 0x14010e730
void TESDataHandler::CleanUpBadForms()
{
    if (badFormCount != 0 && TESForm_bFormIDsBashed != 0) {
        BSCoreMessage_Command("ShowNext", 0, 0, 0);
        return;
    }

    TLSValueScope scope(0x62);

    Node* node = badForms.head;
    const unsigned char previousFlag = flag100d;
    flag100d = 1;
    if (node) {
        do {
            TESForm* form = node->item;
            TESForm** pp = &node->item;
            if (pp) form = *pp;
            node = node->next;
            form->iFormFlags &= 0xffdfffff;
            if (TESObjectREFRStub* ref = form->FUN_v51()) {
                BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESDataHandler(ref->TESObjectREFR_GetHandle());
            } else {
                form->FUN_v00(1);
            }
        } while (node);
    }
    NiTPointerListBase_DFALL_NiTListItem_TESForm_TESForm_RemoveAll(&badForms);
    flag100d = previousFlag;
    etMemContextS = scope.previous;
}
}   // namespace ns_TESDataHandler_CleanUpBadForms

// @f4 0x14010eeb0  shared/fileio/TESDataHandler.cpp:1671
namespace ns_TESDataHandler_NotUniqueID {
struct Form { char pad[0x1a]; uint8_t type; };

void MemoryManager_AutoScrapBuffer_ctor_uint64(char**, size_t, unsigned int);
void MemoryManager_AutoScrapBuffer_dtor(char**);
Form* TESForm_GetFormByEditorID_char(const char*);

uint8_t TESDataHandler_NotUniqueID(TESDataHandler* unused, const char* newID)
{
    size_t size = strlen(newID) + 1;
    char* buff;
    MemoryManager_AutoScrapBuffer_ctor_uint64(&buff, size, 8);
    char* text = buff;
    strcpy_s(text, size, newID);
    Form* form = TESForm_GetFormByEditorID_char(text);
    uint8_t result = form ? form->type : 0;
    MemoryManager_AutoScrapBuffer_dtor(&buff);
    return result;
}
}   // namespace ns_TESDataHandler_NotUniqueID

// @f4 0x14010ef40  shared/fileio/TESDataHandler.cpp:1717
namespace ns_TESDataHandler_GetObjectCounts {

// src: PC_PDB_2019 (IFormFactory: one per form type; the factories are looked up by type)
class IFormFactory
{
public:
    virtual ~IFormFactory();                         // slot 0
    virtual TESForm* DoCreate() = 0;                 // slot 1
    virtual const char* GetFormName() const = 0;     // slot 2
    virtual unsigned int GetFormID() const = 0;      // slot 3
    virtual const char* GetObjectName() const;       // slot 4
    virtual unsigned int GetObjectCategory() const;  // slot 5; reasoned name: the base returns the category count (0x7e)

    static IFormFactory* GetFormFactory(unsigned char eType);
};

// One form array per form type: BSTArray<TESForm*, BSTArrayHeapAllocator> in the PDB, built here from the shared bases.
struct TESFormArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// src: PC_PDB_2019 (TESDataHandler; only the form arrays are needed here)
class TESDataHandler
{
public:
    void GetObjectCounts();

    unsigned char pad_0000[0x68];
    TESFormArray pFormArrayA[0x9f];   // +0x68
};

// TESDataHandler::GetObjectCounts: tallies the loaded forms per object category. Nothing reads the tally in this
// build, so only the walk over the factories and their category calls remain in the code.
// src: PC_PDB_2019 0x14010ef40
void TESDataHandler::GetObjectCounts()
{
    unsigned int count[128];
    for (unsigned char eType = 0; eType < 0x9f; eType++)
    {
        TESFormArray* pArray = &pFormArrayA[eType];
        if (pArray && pArray->size > 0)
        {
            IFormFactory* pFactory = IFormFactory::GetFormFactory(eType);
            if (pFactory)
                count[pFactory->GetObjectCategory()] = pArray->size;
        }
    }
}
}   // namespace ns_TESDataHandler_GetObjectCounts

// @f4 0x14010efa0  shared/fileio/TESDataHandler.cpp:1758
namespace ns_TESDataHandler_UpdateAutoCalcNPCs {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// The flags of an actor base.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ACTOR_BASE_DATA_FLAGS {
    ACTOR_BASE_DATA_FLAG_AUTO_CALC = 0x80
};

// An actor base.  src: RTTI
class TESNPC {
public:
    // TESNPC::InitValues  // src: modding community (Buffout 4 PDB)
    void InitValues(bool reset);

    bool IsAutoCalc() const { return (flags & ACTOR_BASE_DATA_FLAG_AUTO_CALC) != 0; }

    uint8_t pad000[0x70];
    uint32_t flags;  // src: reasoned (+0x70; bit 7: values are calculated)
};

// Holds every form the game loaded.  src: modding community (Buffout 4 PDB)
class TESDataHandler {
public:
    // TESDataHandler::UpdateAutoCalcNPCs  // src: modding community (Buffout 4 PDB)
    void UpdateAutoCalcNPCs();

    uint8_t pad000[0x4a0];  // src: reasoned (the actor bases start at +0x4a0)
    PointerArray<TESNPC> npcs;
};

// Recalculates the values of every actor base whose values are calculated.
void TESDataHandler::UpdateAutoCalcNPCs()
{
    for (TESNPC* npc : npcs) {
        if (npc && npc->IsAutoCalc()) {
            npc->InitValues(false);
        }
    }
}
}   // namespace ns_TESDataHandler_UpdateAutoCalcNPCs

// @f4 0x140112530  shared/fileio/TESDataHandler.cpp:1628
namespace ns_TESDataHandler_EnumReferencesCloseToPoint {
class TESDataHandler;
class EventTarget;
class EventSource;
struct TES {
    uint8_t unk00[0x58];
    EventTarget* pInteriorCell;
};

extern TES* tes_2;
void TESObjectCELL_EnumReferencesCloseToPointFromInterior(EventTarget* target, void* sender, float value, void* data, float weight, void* extra, void* context);
EventSource* TES_GetWorldSpace(TES* manager);
void TESWorldSpace_EnumReferencesCloseToPoint(EventSource* source, void* sender, float value, void* data, float weight, void* extra, void* context);

// Forwards the event to the manager's override target when one is set, otherwise to its current source.
void TESDataHandler_EnumReferencesCloseToPoint(TESDataHandler* unused, void* aPoint1, float afRadius1, void* aPoint2, float afRadius2, void* apfnEnumFunc, void* aiEnumData) {
    TES* manager = tes_2;
    if (manager->pInteriorCell) {
        TESObjectCELL_EnumReferencesCloseToPointFromInterior(manager->pInteriorCell, aPoint1, afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData);
    } else if (TES_GetWorldSpace(manager)) {
        TESWorldSpace_EnumReferencesCloseToPoint(TES_GetWorldSpace(tes_2), aPoint1, afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData);
    }
}
}   // namespace ns_TESDataHandler_EnumReferencesCloseToPoint

// @f4 0x1401125e0  shared/fileio/TESDataHandler.cpp:11043
namespace ns_TESDataHandler_EnumReferencesCloseToPoint_TESObjectCELL {
struct TESObjectCELL {
    uint8_t pad0[0x40];
    uint8_t flags;
    uint8_t pad41[0x87];
    void* pWorldSpace;
};

void TESWorldSpace_EnumReferencesCloseToPoint(void* h, void* c, float d, void* e, float f, void* g, void* hh);
void TESObjectCELL_EnumReferencesCloseToPoint(void* o, void* c, float d, void* e, float f, void* g, void* hh);

void TESDataHandler_EnumReferencesCloseToPoint_TESObjectCELL(TESDataHandler* a, TESObjectCELL* apPoint1Cell, void* aPoint1, float afRadius1, void* aPoint2, float afRadius2, void* apfnEnumFunc, void* aiEnumData)
{
    if (apPoint1Cell) {
        if (apfnEnumFunc) {
            if (!(apPoint1Cell->flags & 1)) {
                if (apPoint1Cell->pWorldSpace) {
                    TESWorldSpace_EnumReferencesCloseToPoint(apPoint1Cell->pWorldSpace, aPoint1, afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData);
                }
            } else {
                TESObjectCELL_EnumReferencesCloseToPoint(apPoint1Cell, aPoint1, afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData);
            }
        }
    }
}
}   // namespace ns_TESDataHandler_EnumReferencesCloseToPoint_TESObjectCELL

// @f4 0x140112670  shared/fileio/TESDataHandler.cpp:1648
namespace ns_TESDataHandler_EnumReferencesCloseToRef {
struct ImpactEffectTarget
{
    char pad00[0x40];
    uint8_t flags;
};

struct ImpactEffectOwner
{
    char pad00[0xb8];
    ImpactEffectTarget* effectTarget;
    char padC0[0x10];
    char position[0x10];
};

void* TESObjectREFR_GetWorldSpace(ImpactEffectOwner* owner);
void TESObjectCELL_EnumReferencesCloseToPointFromInterior(ImpactEffectTarget* target, void* position, float scale, void* data, float time, void* extraA, void* extraB);
void TESWorldSpace_EnumReferencesCloseToPoint(void* handler, void* position, float scale, void* data, float time, void* extraA, void* extraB);

// src: reasoned name (forwards an effect to the owner's enabled target, or to its fallback handler)
void ForwardImpactEffect(void* self, ImpactEffectOwner* apRef, float afRadius1, void* aPoint2, float afRadius2, void* apfnEnumFunc, void* aiEnumData)
{
    if (!apRef)
        return;
    ImpactEffectTarget* target = apRef->effectTarget;
    if (target && !(target->flags & 1))
        target = 0;
    void* handler = TESObjectREFR_GetWorldSpace(apRef);
    if (target)
        TESObjectCELL_EnumReferencesCloseToPointFromInterior(target, apRef->position, afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData);
    else if (handler)
        TESWorldSpace_EnumReferencesCloseToPoint(handler, apRef->position, afRadius1, aPoint2, afRadius2, apfnEnumFunc, aiEnumData);
}
}   // namespace ns_TESDataHandler_EnumReferencesCloseToRef

// @f4 0x140112760  shared/fileio/TESDataHandler.cpp:2088
namespace ns_TESDataHandler_GetFormOfTypeAtIndex {
class TESForm;
// One array of pointers per category (24 bytes: items, capacity, size).
struct ItemArray {
    void** items;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;
    uint32_t unk14;
};

struct TESDataHandler {
    uint8_t unk00[0x68];
    ItemArray arrays[1];
    void* GetFormOfTypeAtIndex(uint8_t category, uint32_t index);
};

// The item at the index in the category's array, or nothing past its end.
void* TESDataHandler::GetFormOfTypeAtIndex(uint8_t aeType, uint32_t uiIndex)
{
    if (uiIndex < arrays[aeType].size)
        return arrays[aeType].items[uiIndex];
    return nullptr;
}
}   // namespace ns_TESDataHandler_GetFormOfTypeAtIndex

// @f4 0x140112790  shared/fileio/TESDataHandler.cpp:2096
struct GroupedReferenceArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase elements;
};

// src: reasoned first-match lookup within an indexed group of reference arrays.
uint32_t FindGroupedReferenceIndex(const void *owner, uint8_t group,
                                  const void *value) {
  const GroupedReferenceArray *array =
      reinterpret_cast<const GroupedReferenceArray *>(
          static_cast<const uint8_t *>(owner) + 0x68) +
      group;
  uint32_t found = static_cast<uint32_t>(-1);
  uint32_t count = array->elements.size;
  for (uint32_t index = 0; index < count; ++index) {
    if (found != static_cast<uint32_t>(-1))
      break;
    void *const *entries = static_cast<void *const *>(array->allocator.data);
    if (entries[index] == value)
      found = index;
  }
  return found;
}

// @f4 0x1401127e0  shared/fileio/TESDataHandler.cpp:2101
namespace ns_TESDataHandler_RemoveFastFromFormList {
class TESForm;
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct TESDataHandler {
    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t pObjectList;
    PointerArray groups[2];

    void TESDataHandler_RemoveFastFromFormList(uint8_t index, TESForm* item);
};

void TESDataHandler::TESDataHandler_RemoveFastFromFormList(uint8_t aeType, TESForm* apForm)
{
    PointerArray* arr = &groups[aeType];
    uint32_t found = 0xffffffff;
    uint32_t i = 0;
    if (arr->size) {
        size_t off = i;
        for (; i < arr->size && found == 0xffffffff; ++i, off += 8) {
            if (*(void**)((uint8_t*)arr->data + off) == apForm)
                found = i;
        }
    }
    if (found != 0xffffffff) {
        uint32_t count = 1;
        uint32_t remaining = arr->size - found - 1;
        if (remaining < count)
            count = remaining;
        arr->MoveItems(arr->data, found, arr->size - count, count, 8);
        --arr->size;
    }
}
}   // namespace ns_TESDataHandler_RemoveFastFromFormList

// @f4 0x140112890  shared/fileio/TESDataHandler.cpp:2113
struct TESDataHandler_GetSizeOfFormList_Entry
{
    uint32_t value;
    uint8_t  unk04[0x14];
};

// Reasoned: the value of entry i (24-byte entries at 0x78).
struct TESDataHandler_GetSizeOfFormList_Table
{
    uint32_t TESDataHandler_GetSizeOfFormList(uint8_t index) const;

    uint8_t             unk00[0x78];
    TESDataHandler_GetSizeOfFormList_Entry entries[1]; // 0x78
};

uint32_t TESDataHandler_GetSizeOfFormList_Table::TESDataHandler_GetSizeOfFormList(uint8_t index) const
{
    return entries[index].value;
}

// @f4 0x1401128b0  shared/fileio/TESDataHandler.cpp:2127
// Does nothing (an empty override or callback).
void TESDataHandler_SortScriptList()
{
}

// @f4 0x1401128c0  shared/fileio/TESDataHandler.cpp:2035
namespace ns_TESDataHandler_GetAddonNode {
struct TESDataHandler
{
    char pad00[0xf78];
    void** arrayAddonNodes_m_pBase;           // 0xf78
    uint8_t padf80[2];
    uint16_t arrayAddonNodes_m_usSize;         // 0xf82

    void* TESDataHandler_GetAddonNode(uint32_t index);
};

void* TESDataHandler::TESDataHandler_GetAddonNode(uint32_t aiIndex)
{
    if (aiIndex >= arrayAddonNodes_m_usSize)
        return 0;
    return arrayAddonNodes_m_pBase[aiIndex];
}
}   // namespace ns_TESDataHandler_GetAddonNode

// @f4 0x1401129f0  shared/fileio/TESDataHandler.cpp:2078
namespace ns_TESDataHandler_RemoveAddonNode {
extern unsigned tls_index;                 // _tls_index
extern __declspec(thread) int etMemContextS;   // current node tag

// src: PDB 1.10.155
struct BGSAddonNode
{
    uint8_t pad0[0xa8];
    uint32_t iIndex; // 0xa8
};

// src: PDB 1.10.155
struct AddonNodeArray
{
    void* vftable;          // 0x00
    BGSAddonNode** m_pBase; // 0x08
    uint16_t m_usMaxSize;   // 0x10
    uint16_t m_usSize;      // 0x12
    uint16_t m_usESize;     // 0x14
    uint16_t m_usGrowBy;    // 0x16
};

// src: PDB 1.10.155
struct TESDataHandler
{
    uint8_t pad0[0xf70];
    AddonNodeArray arrayAddonNodes; // 0xf70
    void RemoveAddonNode(BGSAddonNode* apAddonNode);
};

// Saves the current node tag for the scope and marks a removal.  // src: PDB 1.10.155
struct NodeTagScope
{
    int saved;
    NodeTagScope() : saved(etMemContextS) { etMemContextS = 0x62; }
    ~NodeTagScope() { etMemContextS = saved; }
};

// TESDataHandler::RemoveAddonNode  // src: PDB 1.10.155
void TESDataHandler::RemoveAddonNode(BGSAddonNode* apAddonNode)
{
    if (apAddonNode == nullptr)
        return;

    NodeTagScope scope;

    AddonNodeArray& nodes = arrayAddonNodes;
    uint32_t iIndex = apAddonNode->iIndex;
    if (iIndex < nodes.m_usSize)
    {
        BGSAddonNode** base = nodes.m_pBase;
        BGSAddonNode** slot = base + iIndex;
        BGSAddonNode* removed = *slot;
        *slot = nullptr;
        if (removed != nullptr)
            --nodes.m_usESize;
        unsigned int last = (uint16_t)(nodes.m_usSize - 1);
        if (iIndex == last)
            nodes.m_usSize = (uint16_t)last;
    }

    etMemContextS = scope.saved;
}
}   // namespace ns_TESDataHandler_RemoveAddonNode

// @f4 0x140112a80  shared/fileio/TESDataHandler.cpp:1572
namespace ns_TESDataHandler_NewCell_int {
extern "C" {
extern unsigned tls_index;                 // _tls_index  // src: PDB 1.10.155
extern unsigned char MemoryManager_Instance_cbuffer[];           // MemoryManager cbuffer  // src: PDB 1.10.155
extern unsigned MemoryManager_Instance_uiinitFence;                  // MemoryManager uiinitFence  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS;    // per-thread cell tag  // src: PDB 1.10.155
}

// TESObjectCELL vtable order  // src: PDB 1.10.155
struct TESObjectCELL
{
    virtual void* dtr_BaseFormComponent(int flags) = 0; // +0x000 slot 0
    virtual void GetFormComponentType() = 0;                             // +0x008
    virtual void InitializeDataComponent() = 0;                             // +0x010
    virtual void ClearDataComponent() = 0;                             // +0x018
    virtual void InitComponent() = 0;                             // +0x020
    virtual void v05() = 0;                             // +0x028
    virtual void v06() = 0;                             // +0x030
    virtual void InitializeData() = 0;                             // +0x038
    virtual void ClearData() = 0;                             // +0x040
    virtual void Load() = 0;                             // +0x048
    virtual void LoadPartial() = 0;                             // +0x050
    virtual void LoadEdit() = 0;                             // +0x058
    virtual void CreateDuplicateForm() = 0;                             // +0x060
    virtual void AddChange() = 0;                             // +0x068
    virtual void RemoveChange() = 0;                             // +0x070
    virtual void FindInFileFast() = 0;                             // +0x078
    virtual void CheckSaveGame() = 0;                             // +0x080
    virtual void SaveGame() = 0;                             // +0x088
    virtual void LoadGame() = 0;                             // +0x090
    virtual void InitLoadGame() = 0;                             // +0x098
    virtual void FinishLoadGame() = 0;                             // +0x0a0
    virtual void Revert() = 0;                             // +0x0a8
    virtual void InitItemImpl() = 0;                             // +0x0b0
    virtual void GetRevertFile() = 0;                             // +0x0b8
    virtual void GetDescriptionOwnerFile() = 0;                             // +0x0c0
    virtual void GetSavedFormType() = 0;                             // +0x0c8
    virtual void GetFormDetailedString() = 0;                             // +0x0d0
    virtual void GetKnown() = 0;                             // +0x0d8
    virtual void GetRandomAnim() = 0;                             // +0x0e0
    virtual void GetPlayable() = 0;                             // +0x0e8
    virtual void IsHeadingMarker() = 0;                             // +0x0f0
    virtual void IsHeadtrackMarker() = 0;                             // +0x0f8
    virtual void GetDangerous() = 0;                             // +0x100
    virtual void QHasCurrents() = 0;                             // +0x108
    virtual void GetObstacle() = 0;                             // +0x110
    virtual void QIsLODLandObject() = 0;                             // +0x118
    virtual void GetOnLocalMap() = 0;                             // +0x120
    virtual void GetMustUpdate() = 0;                             // +0x128
    virtual void SetOnLocalMap() = 0;                             // +0x130
    virtual void GetIgnoredBySandbox() = 0;                             // +0x138
    virtual void SetDelete() = 0;                             // +0x140
    virtual void SetAltered() = 0;                             // +0x148
    virtual void SaveObjectBound() = 0;                             // +0x150
    virtual void LoadObjectBound() = 0;                             // +0x158
    virtual void SavePreviewTransform() = 0;                             // +0x160
    virtual void LoadPreviewTransform() = 0;                             // +0x168
    virtual void IsBoundObject() = 0;                             // +0x170
    virtual void IsObject() = 0;                             // +0x178
    virtual void IsMagicItem() = 0;                             // +0x180
    virtual void IsWater() = 0;                             // +0x188
    virtual void v50() = 0;                             // +0x190
    virtual void v51() = 0;                             // +0x198
    virtual void GetRefCount() = 0;                             // +0x1a0
    virtual void GetTextForParsedSubTag() = 0;                             // +0x1a8
    virtual void Copy() = 0;                             // +0x1b0
    virtual void BelongsInGroup() = 0;                             // +0x1b8
    virtual void CreateGroupData() = 0;                             // +0x1c0
    virtual void GetFormEditorIDLength() = 0;                             // +0x1c8
    virtual void GetFormEditorID() = 0;                             // +0x1d0
    virtual void SetFormEditorID(const char* editorID) = 0; // +0x1d8 slot 59

    char pad08[0x38];
    unsigned short sCellFlags; // +0x40
};

struct TESWorldSpace; // src: PDB 1.10.155

// src: PDB 1.10.155
struct TESDataHandler
{
    TESObjectCELL* NewCell(const char* apName, int aiX, int aiY, TESWorldSpace* apWorldSpace);
};

void MemoryManager_UpdateInitState(void* cbuffer, unsigned* initFence);                          // MemoryManager::UpdateInitState  // src: PDB 1.10.155
void* MemoryManager_Allocate(void* cbuffer, size_t size, unsigned int align, bool zeroed); // MemoryManager::Allocate        // src: PDB 1.10.155
TESObjectCELL* TESObjectCELL_ctor(TESObjectCELL* cell);                                // TESObjectCELL::TESObjectCELL    // src: PDB 1.10.155
void TESObjectCELL_SetInterior(TESObjectCELL* cell, bool interior);                           // TESObjectCELL::SetInterior      // src: PDB 1.10.155
void TESObjectCELL_CreateCellData(TESObjectCELL* cell);                                          // TESObjectCELL::CreateCellData   // src: PDB 1.10.155
void TESObjectCELL_SetDataCoord(TESObjectCELL* cell, int x, int y);                            // TESObjectCELL::SetDataCoord     // src: PDB 1.10.155
bool TESWorldSpace_AddCell(TESWorldSpace* worldSpace, TESObjectCELL* cell);               // TESWorldSpace::AddCell          // src: PDB 1.10.155
void TESForm_InitItem(TESObjectCELL* cell);                                          // TESForm::InitItem               // src: PDB 1.10.155
void TESObjectCELL_SetHasTempData(TESObjectCELL* cell, bool hasTempData);                        // TESObjectCELL::SetHasTempData   // src: PDB 1.10.155

// Saves the thread-local cell tag on construction; the caller restores it when done.  // src: PDB 1.10.155
struct CellTagScope
{
    int saved;
    CellTagScope(int tag) : saved(etMemContextS) { etMemContextS = tag; }
};

// TESDataHandler::NewCell  // src: PC_PDB_2019 0x140112a80
TESObjectCELL* TESDataHandler::NewCell(const char* apName, int aiX, int aiY, TESWorldSpace* apWorldSpace)
{
    if (apWorldSpace == nullptr)
        return nullptr;

    CellTagScope scope(0x67);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    TESObjectCELL* allocated = (TESObjectCELL*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xF0, 0, false);
    TESObjectCELL* cell;
    if (allocated != nullptr)
        cell = TESObjectCELL_ctor(allocated);
    else
        cell = nullptr;

    if (apName != nullptr)
        cell->SetFormEditorID(apName);
    TESObjectCELL_SetInterior(cell, false);
    cell->sCellFlags |= 2;
    TESObjectCELL_CreateCellData(cell);
    TESObjectCELL_SetDataCoord(cell, aiX, aiY);

    if (!TESWorldSpace_AddCell(apWorldSpace, cell))
    {
        cell->dtr_BaseFormComponent(1);
        cell = nullptr;
    }
    else
    {
        TESForm_InitItem(cell);
        TESObjectCELL_SetHasTempData(cell, true);
    }

    etMemContextS = scope.saved;
    return cell;
}
}   // namespace ns_TESDataHandler_NewCell_int

// @f4 0x140112cf0  shared/fileio/TESDataHandler.cpp:2137
namespace ns_TESDataHandler_GetInteriorCellCount {
struct TESDataHandler
{
    uint16_t TESDataHandler_GetInteriorCellCount() const;

    uint8_t unk00[0xF6C];
    uint16_t arrayInteriorCells_m_usESize; // 0xF6C
};

// Returns the field at 0xF6C.
uint16_t TESDataHandler::TESDataHandler_GetInteriorCellCount() const
{
    return arrayInteriorCells_m_usESize;
}
}   // namespace ns_TESDataHandler_GetInteriorCellCount

// @f4 0x140112d00  shared/fileio/TESDataHandler.cpp:2146
namespace ns_TESDataHandler_GetInteriorCellByIndex {
class TESDataHandler;
extern "C" void NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_Compact(void* self);

extern "C" void* TESDataHandler_GetInteriorCellByIndex(TESDataHandler* self, uint32_t aiIndex)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_Compact(p + 0xF58);
    void** table = *reinterpret_cast<void***>(p + 0xF60);
    return table[aiIndex];
}
}   // namespace ns_TESDataHandler_GetInteriorCellByIndex

// @f4 0x140112d40  shared/fileio/TESDataHandler.cpp:2155
namespace ns_TESDataHandler_SortInteriorCells {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};


template <class T, class Allocator> class NiTArray
{
public:
    virtual ~NiTArray();
    void Compact();

    unsigned int GetEffectiveSize() const { return m_usESize; }
    T GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

    void SetAt(unsigned int uiIndex, const T& arElement)
    {
        if (uiIndex >= m_usSize)
        {
            m_usSize = (unsigned short)(uiIndex + 1);
            if (arElement)
                ++m_usESize;
        }
        else if (arElement)
        {
            if (!m_pBase[uiIndex])
                ++m_usESize;
        }
        else if (m_pBase[uiIndex])
        {
            --m_usESize;
        }
        m_pBase[uiIndex] = arElement;
    }

    T* m_pBase;
    unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
};

template <class T> class NiTPrimitiveArray : public NiTArray<T, NiTMallocInterface<T> > {};

class TESObjectCELL
{
public:
    // Editor ID of the cell (the name is a guess); this build keeps no editor IDs, so it is empty.
    const char* GetEditorID() const { return ""; }
};

class TESObjectList;
struct BGSHotloadCompletedEvent;


template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Allocator {};

class TESDataHandler : public BSTEventSource<BGSHotloadCompletedEvent>,
                       public BSTSingletonSDM<TESDataHandler, BSTSingletonSDMOpStaticBuffer>
{
public:
    void SortInteriorCells();

    TESObjectList* pObjectList;
    // One form array for each of the 159 form types.
    BSTArray<TESForm*> pFormArrayA[159];
    TESRegionList* pRegionList;
    NiTPrimitiveArray<TESObjectCELL*> arrayInteriorCells;
};

// src: PC_PDB_2019 0x140112d40
// Selection sort of the interior cells by editor ID.
void TESDataHandler::SortInteriorCells()
{
    arrayInteriorCells.Compact();
    int iCount = arrayInteriorCells.GetEffectiveSize();
    for (int i = 0; i < iCount - 1; ++i)
    {
        TESObjectCELL* pFirst = arrayInteriorCells.GetAt(i);
        TESObjectCELL* pLowest = pFirst;
        int iLowest = i;
        for (int j = i + 1; j < iCount; ++j)
        {
            TESObjectCELL* pCell = arrayInteriorCells.GetAt(j);
            if (pLowest)
            {
                if (pCell && _stricmp(pCell->GetEditorID(), pLowest->GetEditorID()) < 0)
                {
                    pLowest = pCell;
                    iLowest = j;
                }
            }
            else
            {
                pLowest = pCell;
                iLowest = j;
            }
        }
        if (pLowest && pLowest != pFirst)
        {
            arrayInteriorCells.SetAt(i, pLowest);
            arrayInteriorCells.SetAt(iLowest, pFirst);
        }
    }
}
}   // namespace ns_TESDataHandler_SortInteriorCells

// @f4 0x140112f40  shared/fileio/TESDataHandler.cpp:2199
namespace ns_TESDataHandler_GetCellCount {
// A BSTArray of pointers, walked from the first item to the last.  src: modding community (CommonLibF4); layout src:
// shared header
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    T** begin() { return empty() ? 0 : static_cast<T**>(data); }
    T** end() { return empty() ? 0 : static_cast<T**>(data) + size; }
};

// A worldspace.  src: RTTI
class TESWorldSpace {
public:
    // TESWorldSpace::GetCellCount  // src: modding community (Buffout 4 PDB)
    uint32_t GetCellCount();
};

// Holds every form the game loaded.  src: modding community (Buffout 4 PDB)
class TESDataHandler {
public:
    // TESDataHandler::GetCellCount  // src: modding community (Buffout 4 PDB)
    uint32_t GetCellCount();

    uint8_t pad000[0x758];  // src: reasoned (the worldspaces start at +0x758)
    PointerArray<TESWorldSpace> worldSpaces;
    uint8_t pad770[0x7fc];  // src: reasoned (the interior cell count is at +0xf6c)
    uint16_t interiorCellCount;
};

// The interior cells plus the cells of every worldspace.
uint32_t TESDataHandler::GetCellCount()
{
    uint32_t count = interiorCellCount;
    for (TESWorldSpace* worldSpace : worldSpaces) {
        if (worldSpace) {
            count += worldSpace->GetCellCount();
        }
    }
    return count;
}
}   // namespace ns_TESDataHandler_GetCellCount

// @f4 0x140113420  shared/fileio/TESDataHandler.cpp:2269
namespace ns_TESDataHandler_GetCellFromWorldCoord {
struct Obj;

extern float real_3f800000;

void TESDataHandler_GetCellFromCellCoord(Obj* self, int a, int b, uint64_t c, uint8_t flag);

static inline int Cell(float v)
{
    int i = (int)v;
    float f = (float)i;
    if (!(v - f >= 0.0f))
        f -= real_3f800000;
    return (int)f >> 12;
}

void TESDataHandler_GetCellFromWorldCoord(Obj* self, float afX, float afY, uint64_t apWorldSpace, bool abCreateCell)
{
    int cx = Cell(afX);
    int cy = Cell(afY);
    TESDataHandler_GetCellFromCellCoord(self, cx, cy, apWorldSpace, abCreateCell);
}
}   // namespace ns_TESDataHandler_GetCellFromWorldCoord

// @f4 0x140113480  shared/fileio/TESDataHandler.cpp:2282
namespace ns_TESDataHandler_GetCellFromCellCoord {
extern uint8_t str_empty[];
extern __declspec(thread) char TESDataHandler_bSaveLoad;
uint64_t TESWorldSpace_GetCellFromKey(uint64_t, uint32_t);
uint64_t TESDataHandler_NewCell(uint64_t, uint64_t, uint32_t, uint32_t, uint64_t);

int64_t TESDataHandler_GetCellFromCellCoord(uint64_t self,int aiX,int aiY,int64_t apWorldSpace,bool abCreateCell)

{
  int64_t value1;
  if (apWorldSpace != 0) {
    value1 = TESWorldSpace_GetCellFromKey((uint64_t)(apWorldSpace),(uint32_t)(aiX << 0x10 | aiY & 0xffff));
    if (value1 != 0) {
      return value1;
    }
    if ((TESDataHandler_bSaveLoad == '\0') && (abCreateCell != '\0')) {
      value1 = TESDataHandler_NewCell((uint64_t)(self),(uint64_t)(str_empty),(uint32_t)(aiX),(uint32_t)(aiY),(uint64_t)(apWorldSpace));
      return value1;
    }
  }
  return 0;
}
}   // namespace ns_TESDataHandler_GetCellFromCellCoord

// @f4 0x140113930  shared/fileio/TESDataHandler.cpp:2306
namespace ns_TESDataHandler_GetWorldSpaceForCell {
class TESWorldSpace;


// src: PC_PDB_2019 (TESWorldSpace)
class TESWorldSpace
{
public:
    TESObjectCELL* GetPersistentCell() const;
    TESObjectCELL* GetCellFromKey(unsigned int auiKey) const;
};

// src: PC_PDB_2019 (BSTArray)
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() const { return !size ? 0 : static_cast<T*>(Allocator::data); }
    T* end() const { return !size ? 0 : static_cast<T*>(Allocator::data) + size; }
};

extern TESWorldSpace* pLastFoundWorld;

// src: PC_PDB_2019 (TESDataHandler)
class TESDataHandler
{
public:
    TESWorldSpace* GetWorldSpaceForCell(const TESObjectCELL* apCell);

    char pad000[0x758];
    BSTArray<TESWorldSpace*, BSTArrayHeapAllocator> kWorldSpaces;
};

// src: PC_PDB_2019 0x140113930
TESWorldSpace* TESDataHandler::GetWorldSpaceForCell(const TESObjectCELL* apCell)
{
    TESWorldSpace* pWorld = 0;
    if (pLastFoundWorld)
    {
        TESObjectCELL* pCell;
        if (apCell->GetPersistentCell())
        {
            pCell = pLastFoundWorld->GetPersistentCell();
        }
        else
        {
            int icellX;
            int icellY;
            apCell->GetDataXandY(icellX, icellY);
            pCell = pLastFoundWorld->GetCellFromKey((static_cast<short>(icellX) << 16) | static_cast<unsigned short>(icellY));
        }
        if (pCell == apCell)
            pWorld = pLastFoundWorld;
    }
    if (!pWorld)
    {
        for (TESWorldSpace** ppWorld = kWorldSpaces.begin(), **ppEnd = kWorldSpaces.end(); ppWorld != ppEnd; ++ppWorld)
        {
            TESWorldSpace* pCurrent = *ppWorld;
            if (pCurrent)
            {
                bool bPersistent = apCell->GetPersistentCell();
                pLastFoundWorld = pCurrent;
                TESObjectCELL* pCell;
                if (bPersistent)
                {
                    pCell = pCurrent->GetPersistentCell();
                }
                else
                {
                    int icellX;
                    int icellY;
                    apCell->GetDataXandY(icellX, icellY);
                    pCell = pCurrent->GetCellFromKey((static_cast<short>(icellX) << 16) | static_cast<unsigned short>(icellY));
                }
                if (pCell == apCell)
                {
                    pWorld = pCurrent;
                    break;
                }
            }
        }
    }
    return pWorld;
}
}   // namespace ns_TESDataHandler_GetWorldSpaceForCell

// @f4 0x140113a60  shared/fileio/TESDataHandler.cpp:2888
namespace ns_TESDataHandler_UnloadCell_short {
class TESWorldSpace;
// The thread heap flag (TLS offset 0x9c0) and the cache-state byte (0x6f9).  src: reasoned name
extern "C" __declspec(thread) int32_t etMemContextS;
extern "C" __declspec(thread) uint8_t TESDataHandler_bSaveLoad;

extern "C" void* TESWorldSpace_GetCellFromKey(void* object, uint32_t packed);
extern "C" void* TESDataHandler_NewCell(void* self, const char* empty, int32_t first, int32_t second,
                              void* object);
extern "C" void TESDataHandler_UnloadCell_TESObjectCELL(void* self, void* result);

// The owner passed to the lookup and the final call.  src: reasoned name
struct TESDataHandler
{
    uint8_t m_auGap00[0x10];
    void* m_pField10;  // 0x10
    void UnloadCell(int16_t first, int16_t second, TESWorldSpace* object);
};

// Saves and restores the thread heap flag.  src: reasoned name
struct ThreadFlagGuard
{
    int32_t m_uSaved;

    explicit ThreadFlagGuard(int32_t value) throw() : m_uSaved(etMemContextS)
    {
        etMemContextS = value;
    }
    ~ThreadFlagGuard() throw() { etMemContextS = m_uSaved; }
};

// src: reasoned name — resolves or builds the entry for the packed key pair.
void TESDataHandler::UnloadCell(int16_t aiX, int16_t aiY, TESWorldSpace* apWorldSpace)
{
    ThreadFlagGuard flag(0x67);

    int32_t secondValue = aiY;
    int32_t firstValue = aiX;

    void* result;
    if (apWorldSpace)
    {
        result = TESWorldSpace_GetCellFromKey(apWorldSpace, ((uint32_t)firstValue << 16) | (uint16_t)secondValue);
        if (!result)
        {
            if (TESDataHandler_bSaveLoad != 0)
                result = NULL;
            else
                result = TESDataHandler_NewCell(this, "", firstValue, secondValue, apWorldSpace);
        }
    }
    else
    {
        result = NULL;
    }

    TESDataHandler_UnloadCell_TESObjectCELL(this, result);
}
}   // namespace ns_TESDataHandler_UnloadCell_short

// @f4 0x140114ad0  shared/fileio/TESDataHandler.cpp:9140
namespace ns_TESDataHandler_SelectCell {
class TESWorldSpace;
class TESObjectCELL;

class TES
{
public:
    TESWorldSpace* GetWorldSpace() const;
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetCellFromKey(unsigned int auiKey) const;
};

extern "C" TES* tes_2;
extern "C" __declspec(thread) bool TESDataHandler_bSaveLoad;

class TESDataHandler
{
public:
    TESObjectCELL* NewCell(const char* apName, int aiX, int aiY, TESWorldSpace* apWorldSpace);
    TESObjectCELL* SelectCell(NiPoint3& arLoc, bool* apbCreated, TESWorldSpace* apWorldSpace);
};

static inline int FastFloorInt(float afVal)
{
    float fVal = static_cast<float>(static_cast<int>(afVal));
    return static_cast<int>((afVal - fVal >= 0.0f) ? fVal : (fVal - 1.0f));
}

// src: PC_PDB_2019 0x140114ad0
TESObjectCELL* TESDataHandler::SelectCell(NiPoint3& location, bool* cellCreated, TESWorldSpace* apWorldSpace)
{
    TESWorldSpace* pWS = apWorldSpace ? apWorldSpace : tes_2->GetWorldSpace();

    if (cellCreated)
        *cellCreated = false;

    short sX = static_cast<short>(FastFloorInt(location.x) >> 12);
    short sY = static_cast<short>(FastFloorInt(location.y) >> 12);
    int iY = sY;
    int iX = sX;

    if (pWS)
    {
        unsigned int uiKey = (static_cast<unsigned int>(iX) << 16) | static_cast<unsigned short>(iY);
        TESObjectCELL* pCell = pWS->GetCellFromKey(uiKey);
        if (pCell)
            return pCell;

        if (!TESDataHandler_bSaveLoad)
        {
            pCell = NewCell("", iX, iY, pWS);
            if (pCell)
                return pCell;
        }
    }

    location.z = 0.0f;
    location.x = static_cast<float>(iX << 12);
    location.y = static_cast<float>(iY << 12);
    TESObjectCELL* pCell = NewCell("", iX, iY, pWS);
    if (cellCreated)
        *cellCreated = true;
    return pCell;
}
}   // namespace ns_TESDataHandler_SelectCell

// @f4 0x140114c40  shared/fileio/TESDataHandler.cpp:9185
namespace ns_TESDataHandler_AssignToCell {
class TESWorldSpace;
class TESObjectCELL;
class TESBoundObject;
class TESObjectLAND;
class NavMeshArray;
class BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
namespace BGSWaterCollisionManager { class AutoWater; class BGSWaterUpdateI; }

template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray : public Alloc, public BSTArrayBase {};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer { public: T* pPtr; };
template <class T>
class NiPointer { public: T* m_pObject; };

template <class T> struct BSTScatterTableTraits {};
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class T> struct BSTHashMapTraits {};
template <class T> struct BSTScatterTableEntry;

template <class T>
struct BSTScatterTableKernel : BSTScatterTableTraits<T>, BSTScatterTableDefaultHashPolicy<T> {
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry<T>* pTerminator;
};

template <class T>
struct BSTScatterTableBase : BSTScatterTableKernel<T> {
    BSTScatterTableHeapAllocator<T> allocator;
    BSTScatterTableEntry<T>* pTable;
};

template <class T>
struct BSTSet : BSTHashMapTraits<T>, BSTScatterTableBase<T> {};

class TESFileArray;
class TESForm
{
public:
    // Unknown virtuals keep their offsets in the primary table.
    virtual ~TESForm();
    virtual void UnknownVirtual008();
    virtual void UnknownVirtual010();
    virtual void UnknownVirtual018();
    virtual void UnknownVirtual020();
    virtual void UnknownVirtual028();
    virtual void UnknownVirtual030();
    virtual void UnknownVirtual038();
    virtual void UnknownVirtual040();
    virtual void UnknownVirtual048();
    virtual void UnknownVirtual050();
    virtual void UnknownVirtual058();
    virtual void UnknownVirtual060();
    virtual void UnknownVirtual068();
    virtual void UnknownVirtual070();
    virtual void UnknownVirtual078();
    virtual void UnknownVirtual080();
    virtual void UnknownVirtual088();
    virtual void UnknownVirtual090();
    virtual void UnknownVirtual098();
    virtual void UnknownVirtual0A0();
    virtual void UnknownVirtual0A8();
    virtual void UnknownVirtual0B0();
    virtual void UnknownVirtual0B8();
    virtual void UnknownVirtual0C0();
    virtual void UnknownVirtual0C8();
    virtual void UnknownVirtual0D0();
    virtual void UnknownVirtual0D8();
    virtual void UnknownVirtual0E0();
    virtual void UnknownVirtual0E8();
    virtual void UnknownVirtual0F0();
    virtual void UnknownVirtual0F8();
    virtual void UnknownVirtual100();
    virtual void UnknownVirtual108();
    virtual void UnknownVirtual110();
    virtual void UnknownVirtual118();
    virtual void UnknownVirtual120();
    virtual void UnknownVirtual128();
    virtual void UnknownVirtual130();
    virtual void UnknownVirtual138();
    virtual void UnknownVirtual140();
    virtual void SetAltered(bool abAltered);

    TESFileArray* pSourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t usInGameFormFlags;
    uint8_t cFormType;
};


class TESFullName
{
public:
    virtual ~TESFullName();
    BGSLocalizedString cFullName;
};

class TESObjectREFR;

class INTERIOR_DATA;
class TESObjectCELL : public TESForm, public TESFullName
{
public:
    TESWorldSpace* GetWorldSpace() const { return (sCellFlags & 1) ? 0 : pWorldSpace; }
    void AddReference(TESObjectREFR* apRef, bool abFlag);

    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    unsigned short sCellFlags;
    unsigned short sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    BSTSmartPointer<ExtraDataList> spExtraList;
    INTERIOR_DATA* pCellData;
    TESObjectLAND* pCellLand;
    float fWaterHeight;
    NavMeshArray* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR> > ReferencesA;
    BSTSmartPointer<BGSWaterCollisionManager::AutoWater> spAutoWater;
    BSTSet<BSTSmartPointer<BGSWaterCollisionManager::BGSWaterUpdateI> > WaterSet;
    BSSpinLock kSpinLock;
    TESWorldSpace* pWorldSpace;
};

class TESWorldSpace
{
public:
    TESObjectCELL* GetCellFromKey(unsigned int auiKey) const;
};


class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

class IAnimationGraphManagerHolder { public: virtual ~IAnimationGraphManagerHolder(); };

struct OBJ_REFR
{
    NiPoint3A Angle;
    NiPoint3A Location;
    TESBoundObject* pObjectReference;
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
};


extern const char str_empty[];                 // empty string
extern TESBoundObject* pDoorMarker;              // a base object (meaning unknown)
extern TESBoundObject* pTravelMarker;              // a base object (meaning unknown)
extern __declspec(thread) bool TESDataHandler_bSaveLoad;      // thread flag at TLS offset 0x6f9 (meaning unknown)

class TESDataHandler
{
public:
    TESObjectCELL* NewCell(const char* apName, int aiX, int aiY, TESWorldSpace* apWorldSpace);

    // Same unit as the target; the game copy is 0x140113480.
    TESObjectCELL* GetCellFromCellCoord(int aiX, int aiY, TESWorldSpace* apWorldSpace, bool abCreate)
    {
        TESObjectCELL* pCell = 0;
        if (apWorldSpace) {
            TESObjectCELL* pFound = apWorldSpace->GetCellFromKey((aiX << 16) | (aiY & 0xFFFF));
            if (pFound)
                pCell = pFound;
            else if (!TESDataHandler_bSaveLoad && abCreate)
                pCell = NewCell(str_empty, aiX, aiY, apWorldSpace);
        }
        return pCell;
    }

    // Same unit as the target; the game copy is 0x140113420.
    TESObjectCELL* GetCellFromWorldCoord(float afX, float afY, TESWorldSpace* apWorldSpace, bool abCreate)
    {
        float fFloorX = (float)(int)afX;
        int iCellX = (int)(afX - fFloorX >= 0.0f ? fFloorX : fFloorX - 1.0f) >> 12;
        float fFloorY = (float)(int)afY;
        int iCellY = (int)(afY - fFloorY >= 0.0f ? fFloorY : fFloorY - 1.0f) >> 12;
        return GetCellFromCellCoord(iCellX, iCellY, apWorldSpace, abCreate);
    }

    bool AssignToCell(TESObjectCELL* apCell, TESObjectREFR* apRef);
};

// src: PC_PDB_2019 0x140114c40
bool TESDataHandler::AssignToCell(TESObjectCELL* apCell, TESObjectREFR* apRef)
{
    if (!apCell || !apRef)
        return false;

    float fX = apRef->data.Location.x;
    float fY = apRef->data.Location.y;
    if (apCell != GetCellFromWorldCoord(fX, fY, apCell->GetWorldSpace(), true))
        return false;

    bool bAltered = (apCell->iFormFlags >> 1) & 1;
    apCell->AddReference(apRef, false);
    if (apRef->data.pObjectReference == pDoorMarker || apRef->data.pObjectReference == pTravelMarker)
        apCell->SetAltered(bAltered);
    return true;
}
}   // namespace ns_TESDataHandler_AssignToCell

// @f4 0x140114dd0  shared/fileio/TESDataHandler.cpp:9212
namespace ns_TESDataHandler_PlaceInExterior {
// addr: 0x140114dd0
// src: public PC_PDB_2019 0x140114dd0 TESDataHandler::PlaceInExterior

class NiPoint3A
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3A& other) { x = other.x; y = other.y; z = other.z; }
    float x, y, z;
};

class TESWorldSpace;

class TESObjectREFR
{
public:
    char pad00[0xd0];
    NiPoint3A location;      // 0xd0
};

class TESDataHandler;

extern __declspec(noalias) TESObjectCELL* TESDataHandler_SelectCell(TESDataHandler* handler, NiPoint3A akPosition, bool* abCellCreated, TESWorldSpace* apWorldSpace);
extern bool TESDataHandler_AssignToCell(TESDataHandler* handler, TESObjectCELL* apCell, TESObjectREFR* apRef);

class TESDataHandler
{
public:
    bool TESDataHandler_PlaceInExterior(TESObjectREFR* apRef, TESWorldSpace* apWorldSpace);
};

bool TESDataHandler::TESDataHandler_PlaceInExterior(TESObjectREFR* apRef, TESWorldSpace* apWorldSpace)
{
    if (!apRef)
        return false;
    bool bcellCreated;
    TESObjectCELL* cell = TESDataHandler_SelectCell(this, apRef->location, &bcellCreated, apWorldSpace);
    return TESDataHandler_AssignToCell(this, cell, apRef);
}
}   // namespace ns_TESDataHandler_PlaceInExterior

// @f4 0x1401151e0  shared/fileio/TESDataHandler.cpp:9098
namespace ns_TESDataHandler_CreateHazardAtLocation {
class TESBoundObject {
public:
    char formData[0x1a];
    unsigned char formType;
};
class BGSHazard;
class TESWorldSpace;
class PlayerCharacter;
extern TESObjectREFR *pPlayer_2;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern NiPoint3 NiPoint3_ZERO;
template<int Bits, int Age> class BSUntypedPointerHandle {
public:
    unsigned value;
    BSUntypedPointerHandle() : value(BSUntypedPointerHandle_21_5_hNull) {}
};
template<class T, class H = BSUntypedPointerHandle<21,5> > class BSPointerHandle : public H {};
template<class T, class M> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T *apPtr);
};
struct SpawnData {
    BGSHazard *pHazard;
    TESObjectCELL *pCell;
    NiPoint3 Location, ImpactNormal, ForwardVector;
    ActorCause *pActorCause;
    float fDuration, fRadius, fMagnitude;
    bool bMustSpawn, bPersistent, bIgnoreRadiusCheck;
    SpawnData()
        : pHazard(0), pCell(0), ImpactNormal(NiPoint3_ZERO), ForwardVector(NiPoint3_ZERO), pActorCause(0),
          fDuration(0.0f), fRadius(0.0f), fMagnitude(0.0f), bMustSpawn(false), bPersistent(false),
          bIgnoreRadiusCheck(false) {}
};
class Hazard : public TESObjectREFR {
public:
    static Hazard *Spawn(const SpawnData &arSpawnData);
};
extern TESObjectCELL *TESWorldSpace_GetCellFromKey(TESWorldSpace const *self, unsigned int auiKey);
extern TESWorldSpace *TESObjectREFR_GetWorldSpace(TESObjectREFR *self);
static inline float FloorToFloat(float value) {
    float t = static_cast<float>(static_cast<int>(value));
    return value - t >= 0.0f ? t : t - 1.0f;
}
static __forceinline BSPointerHandle<TESObjectREFR> GetHandle(TESObjectREFR *apRef) {
    if (apRef && (apRef->m_uiRefCount & 0x3ff) == 0)
        return BSPointerHandle<TESObjectREFR>();
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
}
class TESDataHandler {
public:
    BSPointerHandle<TESObjectREFR> CreateHazardAtLocation(TESBoundObject *apObject, const NiPoint3 &aLocation,
                                                          TESObjectCELL *apInterior, TESWorldSpace *apWorld,
                                                          bool abForcePersist);
};

// src: PC_PDB_2019 0x1401151e0
BSPointerHandle<TESObjectREFR> TESDataHandler::CreateHazardAtLocation(TESBoundObject *apObject,
                                                                      const NiPoint3 &aLocation,
                                                                      TESObjectCELL *apInterior,
                                                                      TESWorldSpace *apWorld, bool abForcePersist) {
    Hazard *pHazard = 0;
    if (apObject && apObject->formType == 0x34) {
        TESObjectCELL *pCell;
        if (apWorld) {
            short x = static_cast<short>(static_cast<int>(FloorToFloat(aLocation.x)) >> 12);
            short y = static_cast<short>(static_cast<int>(FloorToFloat(aLocation.y)) >> 12);
            pCell = TESWorldSpace_GetCellFromKey(apWorld, (static_cast<unsigned>(x) << 16) | static_cast<unsigned short>(y));
            if (!pCell)
                TESObjectREFR_GetWorldSpace(pPlayer_2);
        } else {
            pCell = apInterior;
        }
        if (pCell) {
            SpawnData spawnData;
            spawnData.pHazard = reinterpret_cast<BGSHazard *>(apObject);
            spawnData.pCell = pCell;
            spawnData.Location = aLocation;
            spawnData.bMustSpawn = true;
            spawnData.bPersistent = abForcePersist;
            pHazard = Hazard::Spawn(spawnData);
        }
    }
    return GetHandle(pHazard);
}
}   // namespace ns_TESDataHandler_CreateHazardAtLocation

// @f4 0x140115390  shared/fileio/TESDataHandler.cpp:3533
namespace ns_TESDataHandler_GetListFile {
int64_t TESDataHandler_GetListFile(int64_t self,int64_t pname)

{

  int64_t *value1;

  int64_t value2;

  int value3;

  value1 = (int64_t *)(self + 0xfb0);

  if (pname != 0) {

    for (; (value1 != (int64_t *)0x0 && (value2 = *value1, value2 != 0));

        value1 = (int64_t *)value1[1]) {

      value3 = _stricmp((const char*)(pname), (const char*)(value2 + 0x70));

      if (value3 == 0) {

        return value2;

      }

    }

  }

  return 0;

}
}   // namespace ns_TESDataHandler_GetListFile

// @f4 0x1401156a0  shared/fileio/TESDataHandler.cpp:8351
namespace ns_TESDataHandler_RemoveIDFromDataHandler {
extern BSSpinLock NextIDLock;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (count == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct TESDataHandler
{
    char pad00[0xfa0];
    uint32_t iNextID;                   // 0xfa0
    char pad_fa4[0xff0 - 0xfa4];
    char table[0x21];                 // 0xff0
    uint8_t bDontRemoveIDs;                   // 0x1011

    void TESDataHandler_RemoveIDFromDataHandler(uint32_t id);
};

void BSTArray_unsigned_int_BSTArrayHeapAllocator_Add(void* table, uint32_t* id) throw();

void TESDataHandler::TESDataHandler_RemoveIDFromDataHandler(uint32_t aiID)
{
    if (aiID != 0 && (aiID & 0xff000000) == 0xff000000 && bDontRemoveIDs == 0 && aiID < iNextID && (aiID & 0xffffff) > 0x7ff)
    {
        BSAutoLock guard(&NextIDLock);
        BSTArray_unsigned_int_BSTArrayHeapAllocator_Add(table, &aiID);
    }
}
}   // namespace ns_TESDataHandler_RemoveIDFromDataHandler

// @f4 0x140115740  shared/fileio/TESDataHandler.cpp:8401
namespace ns_TESDataHandler_GetNextID {
// TESDataHandler::GetNextID  // src: PC_PDB_2019 0x140115740

extern "C" BSSpinLock NextIDLock;
extern "C" void* pSaveLoadGame;

void* TESForm_GetFormByNumericID(unsigned int aId);
bool BGSSaveLoadGame_IsFormIDInUse(void* apGame, unsigned int aId);
bool TESForm_IsUnloadedFormID(unsigned int aId);

struct ReleasedIdArray {
    unsigned int* data;
    unsigned char pad[8];
    union {
        unsigned int count;
        volatile unsigned int vcount;
    };
};

class TESDataHandler {
public:
    unsigned int GetNextID();
private:
    unsigned char pad0[0xfa0];
    unsigned int iNextID;
    unsigned char pad1[0x4c];
    ReleasedIdArray releasedIds;
};

unsigned int TESDataHandler::GetNextID()
{
    unsigned int id = 0;
    NextIDLock.Lock();

    while (releasedIds.count != 0)
    {
        id = releasedIds.data[releasedIds.vcount - 1];
        if (TESForm_GetFormByNumericID(id) || BGSSaveLoadGame_IsFormIDInUse(pSaveLoadGame, id) || TESForm_IsUnloadedFormID(id))
            id = 0;
        else
            id = releasedIds.data[releasedIds.vcount - 1];
        --releasedIds.count;
        if (id == 0)
            continue;
        break;
    }

    if (id == 0)
    {
        for (;;)
        {
            id = iNextID;
            if (!TESForm_GetFormByNumericID(id) && !BGSSaveLoadGame_IsFormIDInUse(pSaveLoadGame, id) && !TESForm_IsUnloadedFormID(id))
            {
                id = iNextID;
                iNextID = id + 1;
                if ((iNextID & 0xffffff) >= 0x3fffff)
                    iNextID = (iNextID & 0xff000000) + 0x800;
                break;
            }
            ++iNextID;
            if ((iNextID & 0xffffff) >= 0x3fffff)
                iNextID = (iNextID & 0xff000000) + 0x800;
        }
    }

    NextIDLock.Unlock();
    return id;
}
}   // namespace ns_TESDataHandler_GetNextID

// @f4 0x1401158c0  shared/fileio/TESDataHandler.cpp:8441
namespace ns_TESDataHandler_AddCompiledFile {
extern "C" bool TESFileCollection_IsInCollection(void* self);
extern "C" bool TESFile_GetSmallFile(void* self);
extern "C" uint32_t TESFileCollection_AddSmallFile(void* self, void* other);
extern "C" uint8_t TESFileCollection_AddNormalFile(void* self, void* other);
extern "C" void TESFile_SetCompileIndex(void* self, uint8_t value);

struct TESDataHandler {
    uint8_t unk00[0xfc0];
    uint8_t unk_fc0[0x10];
};

struct TESFile {
    uint8_t unk00[0x372];
    uint16_t sSmallFileCompileIndex;
};

extern "C" void TESDataHandler_AddCompiledFile(TESDataHandler* self, TESFile* apFile)
{
    uint8_t* rbx = self->unk_fc0;
    if (TESFileCollection_IsInCollection(rbx)) {
        return;
    }
    if (TESFile_GetSmallFile(apFile)) {
        uint32_t v = TESFileCollection_AddSmallFile(rbx, apFile);
        TESFile_SetCompileIndex(apFile, 0xfe);
        apFile->sSmallFileCompileIndex = static_cast<uint16_t>(v);
        return;
    }
    uint8_t v = TESFileCollection_AddNormalFile(rbx, apFile);
    TESFile_SetCompileIndex(apFile, v);
    apFile->sSmallFileCompileIndex = 0;
}
}   // namespace ns_TESDataHandler_AddCompiledFile

// @f4 0x140115940  shared/fileio/TESDataHandler.cpp:786
namespace ns_TESDataHandler_ClearFileList {
// The thread-local value at .tls offset 0x9c0.  src: reasoned name
extern "C" __declspec(thread) int etMemContextS;

// Updates the object's state.  src: reasoned name
extern "C" void TESFile_DeleteFileList(void* self);

// The object.  src: reasoned name
struct TESDataHandler
{
    char pad000[0xfb0];
    void ClearFileList();
};

// Runs the update under a temporary thread-local value.
// src: reasoned name
void TESDataHandler::ClearFileList()
{
    int old = etMemContextS;
    etMemContextS = 0x56;

    TESFile_DeleteFileList((char*)this + 0xfb0);

    etMemContextS = old;
}
}   // namespace ns_TESDataHandler_ClearFileList

// @f4 0x140116020  shared/fileio/TESDataHandler.cpp:3324
namespace ns_TESDataHandler_FindAndInsertFiles {
typedef void *HANDLE;
static const unsigned MAX_PATH = 260;
extern "C" __declspec(dllimport) long __stdcall
CompareFileTime(const _FILETIME *, const _FILETIME *);
enum {
  FILE_ATTRIBUTE_ARCHIVE = 0x20,
  FILE_ATTRIBUTE_NORMAL = 0x80,
  FILE_ATTRIBUTE_SPARSE_FILE = 0x200
};

class NiFile {
public:
  enum OpenMode { ReadOnly };
};
extern void *operator_new(size_t);
class TESFile {
public:
  char fileData[0x310];
  _FILETIME lastWriteTime;
  char headerData[0x3c0 - 0x318];
  TESFile(const char *, const char *, unsigned, NiFile::OpenMode,
          TESFile *) throw();
  bool CloseTES(bool) throw();
  bool GetMaster() const throw();
  static void *operator new(size_t size) throw() { return operator_new(size); }
  static void operator delete(void *);
};
class BSSystemFile {
public:
  enum ErrorCode { Success };
};
class BSSystemDir;
extern void BSSystemDir_ctor(BSSystemDir *, const char *) throw();
class BSSystemDir {
public:
  char directory[MAX_PATH];
  HANDLE handle;
  _WIN32_FIND_DATAA entry;
  bool firstEntry;
  int error;
  // BSSystemDir_ctor clears this field at 0x258. Without it the store
  // overwrites the caller's saved RBX in FindAndInsertFiles.
  unsigned __int64 totalSize;
  explicit BSSystemDir(const char *path) { BSSystemDir_ctor(this, path); }
  ~BSSystemDir() throw();
  BSSystemFile::ErrorCode NextEntry(bool &) throw();
};
static_assert(offsetof(BSSystemDir, totalSize) == 0x258, "directory size field");
struct FileInfo {
  _FILETIME accessTime, writeTime, creationTime;
  unsigned __int64 size;
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, unsigned *) throw();
typedef BSSimpleList<TESFile *> FileListNode;
static inline void *AllocateNode() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
  return MemoryManager_Instance_cbuffer.Allocate(sizeof(FileListNode), 0, false);
}
struct FileNode : FileListNode {
  FileNode(TESFile *file) {
    m_item = file;
    m_pkNext = 0;
  }
  static void *operator new(size_t) throw() { return AllocateNode(); }
  static void operator delete(void *);
};
__forceinline void AppendFile(FileListNode *node, TESFile *file) {
  if (!file)
    return;
  while (node->m_pkNext)
    node = node->m_pkNext;
  if (node->m_item)
    node->m_pkNext = new FileNode(file);
  else
    node->m_item = file;
}
__forceinline void PrependFile(FileListNode *node, TESFile *file) {
  if (!file)
    return;
  if (node->m_item) {
    FileListNode *copy = new FileNode(node->m_item);
    copy->m_pkNext = node->m_pkNext;
    node->m_pkNext = copy;
  }
  node->m_item = file;
}
class TESDataHandler {
public:
  char formState[0xfb0];
  FileListNode listFiles;
  TESFile *GetListFile(const char *) throw();
  __forceinline void InsertFile(TESFile *file, const FileInfo &info) {
    FileListNode *prev = 0;
    FileListNode *node = &listFiles;
    for (; node && node->m_item; prev = node, node = node->m_pkNext) {
      TESFile *other = node->m_item;
      if ((other->GetMaster() && file->GetMaster()) ||
          (!other->GetMaster() && !file->GetMaster())) {
        if (CompareFileTime(&other->lastWriteTime, &info.writeTime) >= 0) {
          PrependFile(node, file);
          return;
        }
      } else if (file->GetMaster()) {
        PrependFile(node, file);
        return;
      }
    }
    if (prev)
      AppendFile(prev, file);
    else
      AppendFile(&listFiles, file);
  }
  void FindAndInsertFiles(const char *) throw();
};
// src: PC_PDB_2019 0x140116020
void TESDataHandler::FindAndInsertFiles(const char *apDirectory) throw() {
  BSSystemDir dir(apDirectory);
  if (dir.error)
    return;
  bool bcomplete = false;
  while (!dir.NextEntry(bcomplete) && !bcomplete) {
    if (!(dir.entry.dwFileAttributes &
          (FILE_ATTRIBUTE_ARCHIVE | FILE_ATTRIBUTE_NORMAL |
           FILE_ATTRIBUTE_SPARSE_FILE)))
      continue;
    const char *extension = 0;
    const char *p = dir.entry.cFileName + 1;
    for (int ch = dir.entry.cFileName[0]; ch; ch = *p++)
      if (ch == '.')
        extension = p;
    if (!extension || tolower(extension[0]) != 'e' ||
        tolower(extension[1]) != 's')
      continue;
    int type = tolower(extension[2]);
    if ((type != 'm' && type != 'p' && type != 'l') || extension[3])
      continue;
    FileInfo info;
    info.creationTime = dir.entry.ftCreationTime;
    info.accessTime = dir.entry.ftLastAccessTime;
    info.writeTime = dir.entry.ftLastWriteTime;
    info.size = (static_cast<unsigned __int64>(dir.entry.nFileSizeHigh) << 32) |
                dir.entry.nFileSizeLow;
    if (!info.size || GetListFile(dir.entry.cFileName))
      continue;
    TESFile *file = new TESFile(apDirectory, dir.entry.cFileName, 0x800,
                                NiFile::ReadOnly, 0);
    file->CloseTES(false);
    InsertFile(file, info);
  }
}
}   // namespace ns_TESDataHandler_FindAndInsertFiles

// @f4 0x140116460  shared/fileio/TESDataHandler.cpp:3412
namespace ns_TESDataHandler_SortFileListByParentage {
class TESFile;typedef BSSimpleList<TESFile*> List;
class TESFile{public:bool TESFile_GetMaster();void TESFile_GenIndexTable(List*,unsigned);unsigned GetIndexCount();TESFile* GetIndexFile(unsigned);};
extern int MemoryManager_Instance_uiinitFence;struct Allocator{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);void MemoryManager_Deallocate(void*,bool);};extern Allocator MemoryManager_Instance_cbuffer;
inline void* Allocate(size_t n){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);return MemoryManager_Instance_cbuffer.MemoryManager_Allocate(n,0,false);}inline void Free(void* p){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(p,false);}
void BSSimpleList_TESFile_RemoveAll(List*,bool,bool);
struct Node:List{Node(TESFile* p){m_item=p;m_pkNext=0;}static void* operator new(size_t n){return Allocate(n);}};
struct Array:BSTArrayHeapAllocator,BSTArrayBase{};
class TESDataHandler{public:unsigned long long unk00,unk08,unk10,unk18,unk20,unk28,unk30,unk38,unk40,unk48,unk50,unk58;void* objects;Array forms[159];void* regions;unsigned long long cells0,cells8,cells10,addons0,addons8,addons10,bad0,bad8,bad10;unsigned nextID;void* active;List files;void SortFileListByParentage();};
// src: PC_PDB_2019 0x140116460
void TESDataHandler::SortFileListByParentage(){List* head=&files;List* current=head;while(current){if(!current->m_pkNext&&!current->m_item)break;TESFile* file=current->m_item;bool moved=false;if(file->TESFile_GetMaster()){file->TESFile_GenIndexTable(head,0);unsigned i=0;if(file->GetIndexCount()){do{TESFile* parent=file->GetIndexFile(++i);if(parent){List* found=current;while(found&&found->m_item!=parent)found=found->m_pkNext;if(found){List* next=current->m_pkNext;if(next||current->m_item){List* node=current;List* prev=current;while(node&&node->m_item!=parent){prev=node;node=node->m_pkNext;}if(node){if(node==current){if(next){current->m_pkNext=next->m_pkNext;current->m_item=next->m_item;next->m_pkNext=0;BSSimpleList_TESFile_RemoveAll(next,false,false);Free(next);}else current->m_item=0;}else{prev->m_pkNext=node->m_pkNext;node->m_pkNext=0;BSSimpleList_TESFile_RemoveAll(node,false,false);Free(node);}}if(current->m_item){List* added=new Node(current->m_item);added->m_pkNext=current->m_pkNext;current->m_pkNext=added;}}current->m_item=parent;moved=true;}}}while(i<file->GetIndexCount());}}if(!moved)current=current->m_pkNext;}}
}   // namespace ns_TESDataHandler_SortFileListByParentage

// @f4 0x1401166b0  shared/fileio/TESDataHandler.cpp:3444
namespace ns_TESDataHandler_RegenFileListIndexTables {
class TESDataHandler;
class TESFile;

struct LoadedFileListEntry {
    TESFile* file;
    LoadedFileListEntry* next;
};

bool TESFile_GenIndexTable(TESFile* file, LoadedFileListEntry* loadedFiles, bool);

// src: reasoned name from resolving each file's master names against the loaded file list.
void ResolveLoadedFileMasters(TESDataHandler* dataHandler)
{
    LoadedFileListEntry* loadedFiles = reinterpret_cast<LoadedFileListEntry*>(
        reinterpret_cast<unsigned char*>(dataHandler) + 0xfb0);
    for (LoadedFileListEntry* entry = loadedFiles; entry; entry = entry->next) {
        if (!entry->next && !entry->file) {
            break;
        }
        TESFile_GenIndexTable(entry->file, loadedFiles, false);
    }
}
}   // namespace ns_TESDataHandler_RegenFileListIndexTables

// @f4 0x140116710  shared/fileio/TESDataHandler.cpp:3460
namespace ns_TESDataHandler_MoveFileAfterFileInFileList {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);

struct Entry;
struct EntryNode;
typedef void (*NodeCallback)(EntryNode *, void *);
extern void BSSimpleList_TESFile_RemoveAll(EntryNode *, NodeCallback, void *);
extern void BSSimpleList_TESFile_Remove(EntryNode *, Entry *const &, NodeCallback, void *);

struct EntryNode {
  Entry *item;
  EntryNode *next;

  EntryNode(Entry *entry) : item(entry), next(0) {}

  void dispose() {
    next = 0;
    BSSimpleList_TESFile_RemoveAll(this, 0, 0);
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
  }
};

struct TESDataHandler {
  unsigned char state[0xfb0];
  EntryNode listFiles;
    void MoveFileAfterFileInFileList(Entry *argument, Entry *after);
};

void TESDataHandler::MoveFileAfterFileInFileList(Entry *apFileToMove, Entry *apFileToFollow) {
  Entry *const entry = apFileToMove;
  EntryNode *previous = 0;
  bool removed = false;
  EntryNode *node = &listFiles;
  while (node) {
    if (node->item == entry) {
      if (previous) {
        if (entry && (previous->next || previous->item)) {
          EntryNode *scan = previous;
          EntryNode *predecessor = previous;
          for (; scan; scan = scan->next) {
            if (scan->item == entry) {
              if (scan == previous) {
                if (EntryNode *following = previous->next) {
                  previous->next = following->next;
                  previous->item = following->item;
                  following->dispose();
                } else {
                  previous->item = 0;
                }
              } else {
                predecessor->next = scan->next;
                scan->dispose();
              }
              break;
            }
            predecessor = scan;
          }
        }
        node = previous->next;
      } else {
        if (entry && (node->next || node->item)) {
          EntryNode *scan = node;
          EntryNode *predecessor = node;
          for (; scan; scan = scan->next) {
            if (scan->item == entry) {
              if (scan == node) {
                if (EntryNode *following = node->next) {
                  node->next = following->next;
                  node->item = following->item;
                  following->dispose();
                } else {
                  node->item = 0;
                }
              } else {
                predecessor->next = scan->next;
                scan->dispose();
              }
              break;
            }
            predecessor = scan;
          }
        }
      }
      removed = true;
    } else if (node->item == apFileToFollow) {
      EntryNode *following = node->next;
      if (!following) {
        if (entry) {
          EntryNode *tail = node;
          while (tail->next)
            tail = tail->next;
          if (tail->item) {
            if (MemoryManager_Instance_uiinitFence != 2)
              MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            tail->next =
                new (MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(EntryNode), 0, false))
                    EntryNode(entry);
          } else
            tail->item = entry;
        }
      } else if (following->item != entry) {
        if (!removed)
          BSSimpleList_TESFile_Remove(following, apFileToMove, 0, 0);
        if (entry) {
          if (following->item) {
            if (MemoryManager_Instance_uiinitFence != 2)
              MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            EntryNode *old =
                new (MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(EntryNode), 0, false))
                    EntryNode(following->item);
            old->next = following->next;
            following->next = old;
          }
          following->item = entry;
        }
      }
      break;
    } else {
      previous = node;
      node = node->next;
    }
  }
}
}   // namespace ns_TESDataHandler_MoveFileAfterFileInFileList

// @f4 0x140116a70  shared/fileio/TESDataHandler.cpp:3516
namespace ns_TESDataHandler_CreateThreadSafeFiles {
// src: PC_PDB_2019 0x140116a70
// Shared/FileIO/TESDataHandler.cpp
// Creates the thread-safe copy of every loaded file in the handler's file list.

class TESFile
{
public:
    bool GetChecked() const;                            // 0x140132040
    TESFile* GetThreadSafeFile(unsigned int auiFlags);  // 0x1401322b0
};

class TESDataHandler
{
public:
    void CreateThreadSafeFiles();

private:
    unsigned char aucUnknown0000[0xFB0]; // +0x0000
    BSSimpleList<TESFile*> listFiles;    // +0x0FB0
};

// The file reader's per-thread current chunk marker.
extern __declspec(thread) unsigned int etMemContextS;

void TESDataHandler::CreateThreadSafeFiles()
{
    unsigned int savedChunk[1];
    savedChunk[0] = etMemContextS;
    etMemContextS = 0x61;

    for (BSSimpleList<TESFile*>* pNode = &listFiles;
         pNode && (pNode->m_pkNext || pNode->m_item);
         pNode = pNode->m_pkNext)
    {
        TESFile* pFile = pNode->m_item;
        if (pFile->GetChecked())
            pFile->GetThreadSafeFile(0x4000);
    }

    etMemContextS = savedChunk[0];
}
}   // namespace ns_TESDataHandler_CreateThreadSafeFiles

// @f4 0x140116b30  shared/fileio/TESDataHandler.cpp:3657
namespace ns_TESDataHandler_CountCheckedFiles {
struct TESFile {};

bool TESFile_GetMaster(TESFile* item);
bool TESFile_GetChecked(TESFile* item);
bool TESFile_GetActive(TESFile* item);

struct Node
{
    TESFile* item;   // 0x00
    Node* next;   // 0x08
};

struct TESDataHandler
{
    char pad[0xfb0];
    Node listFiles;    // 0xfb0
    int TESDataHandler_CountCheckedFiles(int mode);
};

int TESDataHandler::TESDataHandler_CountCheckedFiles(int type)
{
    int count = 0;
    for (Node* n = &listFiles; n; n = n->next) {
        TESFile* item = n->item;
        if (!item)
            break;
        switch (type) {
        case COUNT_ALL:
            if (TESFile_GetChecked(item))
                ++count;
            break;
        case COUNT_MASTERS:
            if (TESFile_GetMaster(item) && TESFile_GetChecked(item))
                ++count;
            break;
        case COUNT_PLUGINS:
            if (!TESFile_GetMaster(item) && TESFile_GetChecked(item))
                ++count;
            break;
        case COUNT_ACTIVE:
            if (!TESFile_GetMaster(item) && TESFile_GetActive(item))
                ++count;
            break;
        }
    }
    return count;
}
}   // namespace ns_TESDataHandler_CountCheckedFiles

// @f4 0x140117d00  shared/fileio/TESDataHandler.cpp:3695
namespace ns_TESDataHandler_CheckModsLoaded {
extern "C" void* pPlayer_2;
extern "C" int BSTArray_TESFile_BSTArrayHeapAllocator_ForEach_lambda_cdd53177(void* self, void** out);


extern "C" uint8_t TESDataHandler_CheckModsLoaded(TESDataHandler* self, bool flag)
{
    uint8_t result = 0;
    if (flag) {
        void* rax = pPlayer_2;
        if (rax != nullptr && (*(reinterpret_cast<uint8_t*>(rax) + 0xe02) & 0x40) != 0) {
            return 1;
        }
        result = 0;
    }
    uint8_t* out = &result;
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 0xfc0;
    void* slot = out;
    if (BSTArray_TESFile_BSTArrayHeapAllocator_ForEach_lambda_cdd53177(base, &slot) == 1) {
        BSTArray_TESFile_BSTArrayHeapAllocator_ForEach_lambda_cdd53177(base + 0x18, &slot);
    }
    return result;
}
}   // namespace ns_TESDataHandler_CheckModsLoaded

// @f4 0x140117d80  shared/fileio/TESDataHandler.cpp:3721
namespace ns_TESDataHandler_SortAndLoadPluginsFromPluginsFile {
class TESFile;

extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];   // BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> vtable
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];   // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];   // BSTArrayBase::IAllocatorFunctor vtable

struct PluginsFunctor { const void* const* vtable; void* allocator; };

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
extern void BSFixedString_dtor(BSFixedString*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, PluginsFunctor&, unsigned, unsigned);
extern void PluginsFile_CollectFiles(void*, bool);
extern const char* BSFixedString_QString(const BSFixedString*);
extern const char* BSGameDataSystemUtility_GetDLCMasterFile(unsigned);
extern unsigned BSGameDataSystemUtility_GetCCFileCount();
extern const char* BSGameDataSystemUtility_GetCCFile(unsigned);
extern bool TESFile_GetMaster(const TESFile*);
extern void TESFile_SetChecked(TESFile*, bool);
extern bool TESFile_GenIndexTable(TESFile*, void*, bool);
extern void BSSimpleList_TESFile_RemoveAll(void*, void*, void*);
extern bool TESFile_CheckMastersPresent(TESFile*);
extern void MemoryManager_UpdateInitState(char*, unsigned*);
extern void MemoryManager_Deallocate(void*, void*, bool);
extern void* MemoryManager_Allocate(void*, unsigned __int64, unsigned, bool);
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void TESDataHandler_SortFileListByParentage(void*);
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase*, PluginsFunctor&, unsigned, unsigned);

struct HeapPtrArray { BSTArrayHeapAllocator a; BSTArrayBase b; };
struct ScrapPtrArray { BSScrapArrayAllocator a; BSTArrayBase b; };

class TESDataHandler {
public:
    char pad[0xfb0];
    BSSimpleList<TESFile*> listFiles;
    bool SortAndLoadPluginsFromPluginsFile(bool abSortOnly);
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

static __forceinline void InitHeap(HeapPtrArray& h) {
    BSTArrayHeapAllocator_ctor(&h.a);
    BSTArrayBase_ctor(&h.b);
    PluginsFunctor f; f.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable; f.allocator = &h.a;
    BSTArrayBase_InitialReserve(&h.b, f, 32, 8);
}
static __forceinline void InitScrap(ScrapPtrArray& s) {
    s.a.heap = 0; s.a.data = 0; s.a.capacity = 0;
    BSTArrayBase_ctor(&s.b);
    PluginsFunctor f; f.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable; f.allocator = &s.a;
    BSTArrayBase_InitialReserve(&s.b, f, 32, 8);
}
static __forceinline void ScrapPush(ScrapPtrArray& s, TESFile* v) {
    PluginsFunctor f; f.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable; f.allocator = &s.a;
    unsigned idx = BSTArrayBase_AddUninitialized(&s.b, f, s.a.capacity, 8);
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != 0xffffffff) {
        TESFile** p = &((TESFile**)s.a.data)[idx];
        if (p) *p = v;
    }
}
static __forceinline bool ScrapHas(ScrapPtrArray& s, TESFile* v) {
    unsigned idx = 0xffffffff;
    for (unsigned i = 0; i < s.b.size; ++i) {
        if (idx != 0xffffffff) break;
        if (((TESFile**)s.a.data)[i] == v) idx = i;
    }
    return idx != 0xffffffff;
}


// Array iterators are one-member classes, as in the engine's containers.
template <class T> struct Iter { T* p; };

static __forceinline BSFixedString* Begin(HeapPtrArray& h) {
    BSFixedString* p = (BSFixedString*)h.a.data;
    if (!h.b.size) p = 0;
    return p;
}
static __forceinline BSFixedString* End(HeapPtrArray& h) {
    BSFixedString* p;
    if (!h.b.size) p = 0; else p = (BSFixedString*)h.a.data + h.b.size;
    return p;
}
static __forceinline TESFile** Begin(ScrapPtrArray& h) {
    TESFile** p = (TESFile**)h.a.data;
    if (!h.b.size) p = 0;
    return p;
}
static __forceinline TESFile** End(ScrapPtrArray& h) {
    TESFile** p;
    if (!h.b.size) p = 0; else p = (TESFile**)h.a.data + h.b.size;
    return p;
}
static __forceinline void DestroyRange(BSFixedString* p, unsigned n) {
    for (unsigned i = 0; i < n; ++i) BSFixedString_dtor(&p[i]);
}
static __forceinline BSSimpleList<TESFile*>* InitNode(BSSimpleList<TESFile*>* n, TESFile* const& item) {
    n->m_item = item;
    n->m_pkNext = 0;
    return n;
}
static __forceinline void AddHead(BSSimpleList<TESFile*>& list, TESFile* const& item) {
    if (list.m_item) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        BSSimpleList<TESFile*>* node = (BSSimpleList<TESFile*>*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 16, 0, false);
        node = node ? InitNode(node, list.m_item) : 0;
        node->m_pkNext = list.m_pkNext;
        list.m_pkNext = node;
        list.m_item = item;
    } else {
        list.m_item = item;
    }
}
static __forceinline TESFile* FindFile(BSSimpleList<TESFile*>* list, const char* name) {
    TESFile* file = 0;
    BSSimpleList<TESFile*>* node = list;
    if (!name) return 0;
    for (; node && node->m_item; node = node->m_pkNext) {
        TESFile* cur = node->m_item;
        if (!_stricmp(name, (const char*)cur + 0x70)) { file = cur; break; }
    }
    return file;
}

// src: PC_PDB_2019 0x140117d80
bool TESDataHandler::SortAndLoadPluginsFromPluginsFile(bool abSortOnly) {
    bool result = false;
    ScrapPtrArray allFilesA, pluginsA;
    HeapPtrArray filenameA, checkedfilenameA;
    InitHeap(filenameA);
    PluginsFile_CollectFiles(&filenameA, false);
    InitHeap(checkedfilenameA);
    if (!abSortOnly) PluginsFile_CollectFiles(&checkedfilenameA, true);

    InitScrap(pluginsA);
    {
        Iter<BSFixedString> it; it.p = Begin(filenameA);
        Iter<BSFixedString> end; end.p = End(filenameA);
        for (; it.p != end.p; ++it.p) {
            const char* name = BSFixedString_QString(it.p);
            TESFile* file = FindFile(&BSTSingletonSDMBase_pinstanceS_TESDataHandler->listFiles, name);
            if (file && TESFile_CheckMastersPresent(file)) {
                ScrapPush(pluginsA, file);
                if (!abSortOnly) {
                    HeapPtrArray& p = checkedfilenameA;
                    unsigned idx = 0xffffffff;
                    for (unsigned i = 0; i < p.b.size; ++i) {
                        if (idx != 0xffffffff) break;
                        if (((const void**)p.a.data)[i] == *(const void**)it.p) idx = i;
                    }
                    if (idx != 0xffffffff) { TESFile_SetChecked(file, true); result = true; }
                }
            }
        }
    }
    InitScrap(allFilesA);
    for (unsigned i = 0; i < 7; ++i) {
        const char* name = BSGameDataSystemUtility_GetDLCMasterFile(i);
        TESFile* file = FindFile(&listFiles, name);
        if (file) {
            if (!abSortOnly) TESFile_SetChecked(file, true);
            ScrapPush(allFilesA, file);
        }
    }
    for (unsigned i = 0; i < BSGameDataSystemUtility_GetCCFileCount(); ++i) {
        const char* name = BSGameDataSystemUtility_GetCCFile(i);
        TESFile* file = FindFile(&listFiles, name);
        if (file) {
            if (!abSortOnly) TESFile_SetChecked(file, true);
            ScrapPush(allFilesA, file);
        }
    }
    {
        Iter<TESFile*> it; it.p = Begin(pluginsA);
        Iter<TESFile*> end; end.p = End(pluginsA);
        for (; it.p != end.p; ++it.p) {
            TESFile* f = *it.p;
            if (f && TESFile_GetMaster(f) && !ScrapHas(allFilesA, f)) ScrapPush(allFilesA, f);
        }
    }
    for (BSSimpleList<TESFile*>* n = &BSTSingletonSDMBase_pinstanceS_TESDataHandler->listFiles; n; n = n->m_pkNext) {
        TESFile* f = n->m_item;
        if (!f) break;
        if (TESFile_GetMaster(f) && !ScrapHas(allFilesA, f)) ScrapPush(allFilesA, f);
    }
    {
        Iter<TESFile*> it; it.p = Begin(pluginsA);
        Iter<TESFile*> end; end.p = End(pluginsA);
        for (; it.p != end.p; ++it.p) {
            TESFile* f = *it.p;
            if (f && !TESFile_GetMaster(f) && !ScrapHas(allFilesA, f)) ScrapPush(allFilesA, f);
        }
    }
    for (BSSimpleList<TESFile*>* n = &BSTSingletonSDMBase_pinstanceS_TESDataHandler->listFiles; n; n = n->m_pkNext) {
        TESFile* f = n->m_item;
        if (!f) break;
        if (!TESFile_GetMaster(f) && !ScrapHas(allFilesA, f)) ScrapPush(allFilesA, f);
    }
    TESDataHandler* dh = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    while (dh->listFiles.m_pkNext) {
        BSSimpleList<TESFile*>* head = dh->listFiles.m_pkNext;
        BSSimpleList<TESFile*>* next = head->m_pkNext;
        head->m_pkNext = 0;
        BSSimpleList<TESFile*>* tail = dh->listFiles.m_pkNext;
        if (tail) {
            BSSimpleList_TESFile_RemoveAll(tail, 0, 0);
            if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, tail, false);
        }
        dh->listFiles.m_pkNext = next;
    }
    dh->listFiles.m_item = 0;
    for (int i = (int)allFilesA.b.size - 1; i >= 0; --i) {
        TESFile*& file = ((TESFile**)allFilesA.a.data)[i];
        if (file) AddHead(dh->listFiles, file);
    }
    TESDataHandler_SortFileListByParentage(BSTSingletonSDMBase_pinstanceS_TESDataHandler);
    {
        BSSimpleList<TESFile*>* list = &BSTSingletonSDMBase_pinstanceS_TESDataHandler->listFiles;
        BSSimpleList<TESFile*>* n = list;
        if (n) {
            while (n->m_pkNext || n->m_item) {
                TESFile_GenIndexTable(n->m_item, list, false);
                n = n->m_pkNext;
                if (!n) break;
            }
        }
    }
    if (allFilesA.a.data) { allFilesA.a.Deallocate(); allFilesA.b.size = 0; }
    BSTArrayBase_dtor(&allFilesA.b);
    if (pluginsA.a.data) { pluginsA.a.Deallocate(); pluginsA.b.size = 0; }
    BSTArrayBase_dtor(&pluginsA.b);
    if (BSFixedString* p = (BSFixedString*)checkedfilenameA.a.data) {
        DestroyRange(p, checkedfilenameA.b.size);
        checkedfilenameA.a.Deallocate(); checkedfilenameA.b.size = 0;
    }
    BSTArrayBase_dtor(&checkedfilenameA.b);
    BSTArrayHeapAllocator_dtor(&checkedfilenameA.a);
    if (BSFixedString* p = (BSFixedString*)filenameA.a.data) {
        DestroyRange(p, filenameA.b.size);
        filenameA.a.Deallocate(); filenameA.b.size = 0;
    }
    BSTArrayBase_dtor(&filenameA.b);
    BSTArrayHeapAllocator_dtor(&filenameA.a);
    return result;
}
}   // namespace ns_TESDataHandler_SortAndLoadPluginsFromPluginsFile

// @f4 0x1401186f0  shared/fileio/TESDataHandler.cpp:1272
namespace ns_TESDataHandler_CloseAllTES {
class TESDataHandler;
extern "C" void TESFile_CloseTES(void* self, uint8_t flag);
extern "C" void TESFile_ClearThreadSafeFiles(void* self);

struct Node {
    Node* unk00;
    Node* unk08;
};

extern "C" void TESDataHandler_CloseAllTES(TESDataHandler* self, bool abForceClose)
{
    Node* node = reinterpret_cast<Node*>(reinterpret_cast<uint8_t*>(self) + 0xFB0);
    if (node != nullptr) {
        do {
            Node* cur = node->unk00;
            if (cur == nullptr) {
                break;
            }
            TESFile_CloseTES(cur, abForceClose);
            if (abForceClose != 0) {
                TESFile_ClearThreadSafeFiles(cur);
            }
            node = node->unk08;
        } while (node != nullptr);
    }
}
}   // namespace ns_TESDataHandler_CloseAllTES

// @f4 0x140118750  shared/fileio/TESDataHandler.cpp:6904
namespace ns_TESDataHandler_ConstructObjectList {

struct TESFile {
    char pad_0000[0x29C];
    FORM m_currentform;             // 29C  src: CommonLibF4
    char pad_02B4[0x0C];
    unsigned int m_fileoffset;      // 2C0  src: CommonLibF4
};

struct TESWorldSpace;


struct TESDataHandler {
    char pad_0000[0x1012];
    unsigned __int8 ucGameSettingsLoadState;  // 1012  src: PDB 1.10.155

    unsigned __int8 ConstructObjectList(TESFile* pFile, bool abNoExistingForms);  // src: PDB 1.10.155
};


// The base-form-component vtable, modelled up to the slot that returns the editor ID.
class TESFormVtbl60 {
public:
    virtual void slot00() {}
    virtual void slot01() {}
    virtual void slot02() {}
    virtual void slot03() {}
    virtual void slot04() {}
    virtual void slot05() {}
    virtual void slot06() {}
    virtual void slot07() {}
    virtual void slot08() {}
    virtual void slot09() {}
    virtual void slot10() {}
    virtual void slot11() {}
    virtual void slot12() {}
    virtual void slot13() {}
    virtual void slot14() {}
    virtual void slot15() {}
    virtual void slot16() {}
    virtual void slot17() {}
    virtual void slot18() {}
    virtual void slot19() {}
    virtual void slot20() {}
    virtual void slot21() {}
    virtual void slot22() {}
    virtual void slot23() {}
    virtual void slot24() {}
    virtual void slot25() {}
    virtual void slot26() {}
    virtual void slot27() {}
    virtual void slot28() {}
    virtual void slot29() {}
    virtual void slot30() {}
    virtual void slot31() {}
    virtual void slot32() {}
    virtual void slot33() {}
    virtual void slot34() {}
    virtual void slot35() {}
    virtual void slot36() {}
    virtual void slot37() {}
    virtual void slot38() {}
    virtual void slot39() {}
    virtual void slot40() {}
    virtual void slot41() {}
    virtual void slot42() {}
    virtual void slot43() {}
    virtual void slot44() {}
    virtual void slot45() {}
    virtual void slot46() {}
    virtual void slot47() {}
    virtual void slot48() {}
    virtual void slot49() {}
    virtual void slot50() {}
    virtual void slot51() {}
    virtual void slot52() {}
    virtual void slot53() {}
    virtual void slot54() {}
    virtual void slot55() {}
    virtual void slot56() {}
    virtual void slot57() {}
    virtual const char* GetFormEditorID() { return ""; }  // 1D0, slot 3A  src: CommonLibF4
};


// Globals.  src: PDB 1.10.155
extern TESObjectCELL* pLastLoadedCell;             // pLastLoadedCell
extern TESWorldSpace* pLastLoadedWorld;             // pLastLoadedWorld
extern unsigned int formEnumString_80_iFormString;               // formEnumString[80].iFormString
extern unsigned int iFormsLoaded;               // iFormsLoaded
extern void* TESForm_pAllFormsByEditorID;                      // TESForm::pAllFormsByEditorID
extern BSReadWriteLock TESForm_AllFormsEditorIDMapLock;            // TESForm::AllFormsEditorIDMapLock

// Callees.  src: PDB 1.10.155
extern bool TESFile_OpenTES(TESFile* pFile, int aeAccessMode, bool abLock);
extern void LoadInStartsEnabledQuestsForFile(TESFile* pFile);
extern bool TESFile_QDelocalized(TESFile* pFile);
extern void BGSLocalizedStrings_Precache(TESFile* pFile);
extern int TESFile_GetTESForm(TESFile* pFile);
extern bool TESDataHandler_FormGroupLoadsInGame(TESDataHandler* pHandler, TESFile* pFile, FORM* pCurrentForm);
extern bool TESFile_NextGroup(TESFile* pFile);
extern void TESFile_AddAuxBuffer(TESFile* pFile, unsigned int auiOffset, unsigned int auiLength);
extern void TESWorldSpace_AdjustCellOffsets(TESWorldSpace* pWorld, TESFile* pFile, unsigned int auiOffset);
extern void TESObjectCELL_SetTempDataOffset(TESObjectCELL* pCell, TESFile* pFile, unsigned int auiOffset);
extern bool TESDataHandler_ConstructObject(TESDataHandler* pHandler, TESFile* pFile, bool abNoExistingForms, TESObjectCELL* apOldForm, bool abIgnoreMissingLastLoadedCell);
extern TESForm* TESForm_GetFormByNumericID(unsigned int auiFormID);
extern void TESForm_AllFormsByEditorID_SetAt(void* pMap, const char* apEditorID, TESForm* pForm);
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock* pLock);
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock* pLock);
extern bool TESFile_NextForm(TESFile* pFile, bool abSkipIgnored);
extern void TESFile_CloseTES(TESFile* pFile, bool abForceClose);

// TESDataHandler::ConstructObjectList  src: PDB 1.10.155
unsigned __int8 TESDataHandler::ConstructObjectList(TESFile* pFile, bool abNoExistingForms)
{
    unsigned __int8 ucOk;        // 1 when every record was handled  src: PDB 1.10.155
    bool abAdvanceForm;          // skip this record's payload and step on  src: PDB 1.10.155
    bool abReadForm;             // false ends the loop  src: PDB 1.10.155
    unsigned int iFormID;        // current record's form ID  src: PDB 1.10.155
    TESForm* pForm;              // created form, looked up by ID  src: PDB 1.10.155
    TESForm* pCreated;           // same pointer, kept for the map insert  src: reasoned
    int cFormType;               // the created form's type  src: PDB 1.10.155
    const char* pEditorID;       // the created form's editor ID  src: PDB 1.10.155
    const char* pKey;            // editor ID used as the map key  src: reasoned

    TESFile_OpenTES(pFile, 0, false);
    LoadInStartsEnabledQuestsForFile(pFile);
    ucOk = 1;
    pLastLoadedCell = nullptr;
    pLastLoadedWorld = nullptr;
    if ( TESFile_QDelocalized(pFile) )
        BGSLocalizedStrings_Precache(pFile);
    this->ucGameSettingsLoadState = 0;
    do
    {
        abAdvanceForm = 1;
        abReadForm = true;
        if ( TESFile_GetTESForm(pFile) == 2 )
        {
            FORM* pCurrentForm = &pFile->m_currentform;
            if ( pCurrentForm->iFormID == 0 && pCurrentForm->flags == formEnumString_80_iFormString )
            {
                pLastLoadedCell = nullptr;
                pLastLoadedWorld = nullptr;
            }
            if ( !TESDataHandler_FormGroupLoadsInGame(this, pFile, pCurrentForm) )
            {
                abAdvanceForm = 0;
                if ( !TESFile_NextGroup(pFile) )
                    abReadForm = false;
            }
        }
        else if ( TESFile_GetTESForm(pFile) == 0x59 )
        {
            iFormID = pFile->m_currentform.iFormID;
            if ( iFormID == -1 )
            {
                abAdvanceForm = 0;
                abReadForm = false;
            }
            else if ( iFormID == -2 )
            {
                TESFile_AddAuxBuffer(pFile, pFile->m_fileoffset + 24, pFile->m_currentform.length);
                abAdvanceForm = 0;
                abReadForm = false;
            }
            else if ( pLastLoadedWorld != nullptr )
            {
                TESWorldSpace_AdjustCellOffsets(pLastLoadedWorld, pFile, iFormID - pFile->m_fileoffset + 24);
            }
            else if ( pLastLoadedCell != nullptr && (pLastLoadedCell->sCellFlags & 1) != 0 )
            {
                TESObjectCELL_SetTempDataOffset(pLastLoadedCell, pFile, iFormID);
            }
        }
        else if ( !TESDataHandler_ConstructObject(this, pFile, abNoExistingForms, nullptr, false) )
        {
            ucOk = 0;
        }
        else
        {
            pForm = TESForm_GetFormByNumericID(pFile->m_currentform.iFormID);
            pCreated = pForm;
            if ( pForm != nullptr )
            {
                cFormType = pForm->cFormType;
                if ( cFormType != 45 && (unsigned int)(cFormType - 64) > 9 )
                {
                    pEditorID = pForm->GetFormEditorID();
                    pKey = pEditorID;
                    if ( pEditorID != nullptr && *pEditorID != 0 )
                    {
                        BSReadWriteLock_LockForWrite(&TESForm_AllFormsEditorIDMapLock);
                        TESForm_AllFormsByEditorID_SetAt(TESForm_pAllFormsByEditorID, pKey, pCreated);
                        BSReadWriteLock_UnlockWrite(&TESForm_AllFormsEditorIDMapLock);
                    }
                }
            }
        }
        ++iFormsLoaded;
        if ( abAdvanceForm != 0 )
            abReadForm = TESFile_NextForm(pFile, true);
    }
    while ( abReadForm );
    TESFile_CloseTES(pFile, false);
    return ucOk;
}
}   // namespace ns_TESDataHandler_ConstructObjectList

// @f4 0x140119d70  shared/fileio/TESDataHandler.cpp:8293
namespace ns_TESDataHandler_FormGroupLoadsInGame {
class TESFile;
struct FORM {
    uint8_t unk00[8];
    uint32_t formID;
    uint32_t groupType;
};

struct TESForm {
    uint8_t unk00[0x1a];
    uint8_t formType;
    uint8_t unk1b[0xbd];
    uint64_t unkD8;
    uint8_t unkE0[0x14];
    uint16_t flags;
};

extern "C" TESForm* TESForm_GetFormByNumericID(uint32_t formID);
extern "C" bool TESFile_GetMaster(void* target);

class TESDataHandler {
public:
    bool FormGroupLoadsInGame(TESFile* apFile, FORM* apFormGroup);
};

// src: PC_PDB_2019 0x140119d70
bool TESDataHandler::FormGroupLoadsInGame(TESFile* apFile, FORM* apFormGroup)
{
    bool result = true;
    if (apFormGroup != 0) {
        uint32_t groupType = apFormGroup->groupType;
        if (groupType >= 4) {
            if (groupType <= 5 || groupType == 9) {
                if (apFile != 0 && !TESFile_GetMaster(apFile))
                    result = true;
                else
                    result = false;
            } else if (groupType == 10) {
                TESForm* form = TESForm_GetFormByNumericID(apFormGroup->formID);
                if (form != 0 && form->formType == 0x50) {
                    uint16_t flags = form->flags;
                    uint8_t bit = static_cast<uint8_t>(flags >> 4);
                    if (result && (bit & 1) && form->unkD8 == 0)
                        form->flags = static_cast<uint16_t>(flags | 0x8000);
                    else
                        result = false;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_TESDataHandler_FormGroupLoadsInGame

// @f4 0x140119e80  shared/fileio/TESDataHandler.cpp:6863
namespace ns_TESDataHandler_SetMasterFileLargeBuffer {
class TESFile {
public:
    bool GetMaster() const;
    bool GetChecked() const;
    void ChangeBufferSize(int aiSize);
};

// Thread's memory-context id.
extern __declspec(thread) uint32_t etMemContextS;

class TESDataHandler {
public:
    uint8_t unk000[0xfb0];
    BSSimpleList<TESFile*> listFiles;

    void SetMasterFileLargeBuffer(int aiLargeBuffer);
};

// Applies the large read buffer size to every checked master file.
// src: PC_PDB_2019 0x140119e80
void TESDataHandler::SetMasterFileLargeBuffer(int aiLargeBuffer)
{
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x61;
    for (BSSimpleList<TESFile*>* node = &listFiles; node && node->m_item; node = node->m_pkNext) {
        TESFile* file = node->m_item;
        if (file->GetMaster() && file->GetChecked())
            file->ChangeBufferSize(aiLargeBuffer);
    }
    etMemContextS = saved.value;
}
}   // namespace ns_TESDataHandler_SetMasterFileLargeBuffer

// @f4 0x140119f50  shared/fileio/TESDataHandler.cpp:11372
namespace ns_TESDataHandler_SortAllList {
struct NamedEntry;
struct NamedEntryArray
{
    NamedEntry** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    void Sort(uint32_t first, uint32_t last);
};

typedef int (*EntryCompare)(const NamedEntry* left, const NamedEntry* right);
int SortRaceArray(const NamedEntry* left, const NamedEntry* right);
uint32_t ArrayPartitionRecursive_TESForm_int(NamedEntryArray* array, EntryCompare compare, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_TESForm_int(NamedEntryArray* array, EntryCompare compare, uint32_t first, uint32_t last);

__forceinline void NamedEntryArray::Sort(uint32_t first, uint32_t last)
{
    if (first < last)
    {
        uint32_t pivot = ArrayPartitionRecursive_TESForm_int(this, SortRaceArray, first, last);
        if (pivot > first)
            ArrayQuickSortRecursive_TESForm_int(this, SortRaceArray, first, pivot - 1);
        if (pivot < count - 1)
            ArrayQuickSortRecursive_TESForm_int(this, SortRaceArray, pivot + 1, last);
    }
}

struct TESDataHandler
{
    NamedEntryArray& Entries()
    {
        return *reinterpret_cast<NamedEntryArray*>(reinterpret_cast<uint8_t*>(this) + 0x200);
    }

    void TESDataHandler_SortAllList();
};

void TESDataHandler::TESDataHandler_SortAllList()
{
    NamedEntryArray& array = Entries();
    if (array.count > 1)
        array.Sort(0, array.count - 1);
}
}   // namespace ns_TESDataHandler_SortAllList

// @f4 0x14011ab20  shared/fileio/TESDataHandler.cpp:11464
namespace ns_TESDataHandler_RegisterSingleArchive {
struct ResourceLocation;
extern const void* const TESDataHandler_ArchiveRegistrationListener_vftable[];

struct ArchiveRegistrationListener
{
    const void* const* dispatch;
};

void BSResource_RegisterArchive2RegisteredEvent(ArchiveRegistrationListener* listener);
void BSResource_UnregisterArchive2RegisteredEvent(ArchiveRegistrationListener* listener);
const char* BSFixedString_QString(const FixedString& archiveName);
void BSResource_RegisterArchive(const char* name, ResourceLocation* location, bool optional);

struct TESDataHandler
{
    void RegisterSingleArchive(const FixedString& archiveName);
};

void TESDataHandler::RegisterSingleArchive(const FixedString& aFileName)
{
    ArchiveRegistrationListener registrationListener = { TESDataHandler_ArchiveRegistrationListener_vftable };
    BSResource_RegisterArchive2RegisteredEvent(&registrationListener);
    BSResource_RegisterArchive(BSFixedString_QString(aFileName), 0, false);
    BSResource_UnregisterArchive2RegisteredEvent(&registrationListener);
}
}   // namespace ns_TESDataHandler_RegisterSingleArchive

// @f4 0x14011ab70  shared/fileio/TESDataHandler.cpp:11473
namespace ns_TESDataHandler_GetModFileSize {
extern const char str_empty[];
class FixedStringBuffer260 {
public:
    char storage[260];
    char *text;
    unsigned length;
    FixedStringBuffer260() : text(0), length(0) {}
    const char *c_str() const { return text ? text : str_empty; }
};
extern int FormatFixedString260(FixedStringBuffer260 *, const char *, ...);
extern void FilePathUtilities_SplitExt(const char *, FixedStringBuffer260 *, FixedStringBuffer260 *);
struct ApplicationPaths {
    char settings[0x44c];
    char root[260];
    const char *rootPath() const { return root; }
};
extern ApplicationPaths *BSGameDataSystemUtility_QInstance();
extern const char *TESDataHandler_pMainArchiveSuffixC, *TESDataHandler_pTexturesArchivesSuffixC;
struct ResourceFile {
    unsigned status;
    void *file;
    void getSize(unsigned __int64 &size);
};
extern void BSSystemFile_ctor_char(ResourceFile *, const char *, unsigned, unsigned, bool, void *, bool);
extern unsigned BSSystemFile_DoGetSize(ResourceFile *, unsigned __int64 *);
extern void BSSystemFile_dtor(ResourceFile *);

inline void ResourceFile::getSize(unsigned __int64 &size) {
    if (!(status & 0x3fffffff)) {
        unsigned error = BSSystemFile_DoGetSize(this, &size);
        status = (status & 0x80000000) | error;
    } else {
        size = 0;
    }
}

struct PluginFile {
    char header[0x2bc];
    unsigned size;
};
struct PluginList;
extern PluginFile *TESDataHandler_GetListFile(PluginList *, const char *);
unsigned __int64 TESDataHandler_GetModFileSize(PluginList *plugins, const char *apPluginName) {
    FixedStringBuffer260 pluginBaseName, pluginExt;
    FilePathUtilities_SplitExt(apPluginName, &pluginBaseName, &pluginExt);
    FixedStringBuffer260 archiveFile;
    unsigned __int64 archiveSize = 0;
    FormatFixedString260(&archiveFile, "%sdata/%s%s", BSGameDataSystemUtility_QInstance()->rootPath(), pluginBaseName.c_str(), TESDataHandler_pMainArchiveSuffixC);
    {
        ResourceFile file;
        BSSystemFile_ctor_char(&file, archiveFile.c_str(), BSSystemFile::AM_RDONLY, BSSystemFile::OM_NONE, false, 0, false);
        file.getSize(archiveSize);
        BSSystemFile_dtor(&file);
    }
    unsigned __int64 total = archiveSize;
    archiveSize = 0;
    FormatFixedString260(&archiveFile, "%sdata/%s%s", BSGameDataSystemUtility_QInstance()->rootPath(), pluginBaseName.c_str(), TESDataHandler_pTexturesArchivesSuffixC);
    {
        ResourceFile file;
        BSSystemFile_ctor_char(&file, archiveFile.c_str(), BSSystemFile::AM_RDONLY, BSSystemFile::OM_NONE, false, 0, false);
        file.getSize(archiveSize);
        BSSystemFile_dtor(&file);
    }
    total += archiveSize;
    archiveSize = 0;
    FormatFixedString260(&archiveFile, "%sdata/%s.ini", BSGameDataSystemUtility_QInstance()->rootPath(), pluginBaseName.c_str());
    {
        ResourceFile file;
        BSSystemFile_ctor_char(&file, archiveFile.c_str(), BSSystemFile::AM_RDONLY, BSSystemFile::OM_NONE, false, 0, false);
        file.getSize(archiveSize);
        BSSystemFile_dtor(&file);
    }
    total += archiveSize;
    PluginFile *plugin = TESDataHandler_GetListFile(plugins, apPluginName);
    return plugin ? total + plugin->size : total;
}
}   // namespace ns_TESDataHandler_GetModFileSize

// @f4 0x14011ae30  shared/fileio/TESDataHandler.cpp:6814
namespace ns_TESDataHandler_GetCompiledFileForFormID {
struct TESFile;

struct FileArray
{
    TESFile** data;         // 0x00
    uint64_t capacity;      // 0x08
    uint32_t count;         // 0x10
    uint32_t pad14;
};

struct TESFileCollection
{
    FileArray files;          // 0xfc0
    FileArray smallFiles;     // 0xfd8

    TESFile* GetFile(uint32_t formID) const
    {
        uint32_t index = formID >> 24;
        if (index == 0xfe)
        {
            uint32_t small = (formID >> 12) & 0xfff;
            if (small < smallFiles.count)
                return smallFiles.data[small];
        }
        else if (index < files.count)
            return files.data[index];
        return 0;
    }
};

// src: PC_PDB_2019 0x14011ae30
class TESDataHandler
{
public:
    TESFile* GetCompiledFileForFormID(uint32_t auiFormID);

    char pad[0xfc0];
    TESFileCollection CompiledFileCollection;
};

TESFile* TESDataHandler::GetCompiledFileForFormID(uint32_t auiFormID)
{
    return CompiledFileCollection.GetFile(auiFormID);
}
}   // namespace ns_TESDataHandler_GetCompiledFileForFormID

// @f4 0x14011ae80  shared/fileio/TESDataHandler.cpp:6822
namespace ns_TESDataHandler_GetCompiledFile {
class TESFile;
// TESDataHandler_GetCompiledFile: entry a_index of the pointer array at +0xFC0, or null when a_index is not below the count at +0xFD0.
// src: reasoned (name unknown)
struct TESDataHandler {
    uint64_t mLock;  // 00
    uint64_t pSinksA_pBuffer;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t pPendingRegistersA_pBuffer;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t pPendingUnregistersA_pBuffer;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t pObjectList;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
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
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t unk390;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t unk5D0;  // 5D0
    uint64_t unk5D8;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t unk5F0;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t unk608;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t unk628;  // 628
    uint64_t unk630;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t unk650;  // 650
    uint64_t unk658;  // 658
    uint64_t unk660;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t unk680;  // 680
    uint64_t unk688;  // 688
    uint64_t unk690;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t unk6E0;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t unk6F0;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t unk738;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t unk750;  // 750
    uint64_t unk758;  // 758
    uint64_t unk760;  // 760
    uint64_t unk768;  // 768
    uint64_t unk770;  // 770
    uint64_t unk778;  // 778
    uint64_t unk780;  // 780
    uint64_t unk788;  // 788
    uint64_t unk790;  // 790
    uint64_t unk798;  // 798
    uint64_t unk7A0;  // 7A0
    uint64_t unk7A8;  // 7A8
    uint64_t unk7B0;  // 7B0
    uint64_t unk7B8;  // 7B8
    uint64_t unk7C0;  // 7C0
    uint64_t unk7C8;  // 7C8
    uint64_t unk7D0;  // 7D0
    uint64_t unk7D8;  // 7D8
    uint64_t unk7E0;  // 7E0
    uint64_t unk7E8;  // 7E8
    uint64_t unk7F0;  // 7F0
    uint64_t unk7F8;  // 7F8
    uint64_t unk800;  // 800
    uint64_t unk808;  // 808
    uint64_t unk810;  // 810
    uint64_t unk818;  // 818
    uint64_t unk820;  // 820
    uint64_t unk828;  // 828
    uint64_t unk830;  // 830
    uint64_t unk838;  // 838
    uint64_t unk840;  // 840
    uint64_t unk848;  // 848
    uint64_t unk850;  // 850
    uint64_t unk858;  // 858
    uint64_t unk860;  // 860
    uint64_t unk868;  // 868
    uint64_t unk870;  // 870
    uint64_t unk878;  // 878
    uint64_t unk880;  // 880
    uint64_t unk888;  // 888
    uint64_t unk890;  // 890
    uint64_t unk898;  // 898
    uint64_t unk8A0;  // 8A0
    uint64_t unk8A8;  // 8A8
    uint64_t unk8B0;  // 8B0
    uint64_t unk8B8;  // 8B8
    uint64_t unk8C0;  // 8C0
    uint64_t unk8C8;  // 8C8
    uint64_t unk8D0;  // 8D0
    uint64_t unk8D8;  // 8D8
    uint64_t unk8E0;  // 8E0
    uint64_t unk8E8;  // 8E8
    uint64_t unk8F0;  // 8F0
    uint64_t unk8F8;  // 8F8
    uint64_t unk900;  // 900
    uint64_t unk908;  // 908
    uint64_t unk910;  // 910
    uint64_t unk918;  // 918
    uint64_t unk920;  // 920
    uint64_t unk928;  // 928
    uint64_t unk930;  // 930
    uint64_t unk938;  // 938
    uint64_t unk940;  // 940
    uint64_t unk948;  // 948
    uint64_t unk950;  // 950
    uint64_t unk958;  // 958
    uint64_t unk960;  // 960
    uint64_t unk968;  // 968
    uint64_t unk970;  // 970
    uint64_t unk978;  // 978
    uint64_t unk980;  // 980
    uint64_t unk988;  // 988
    uint64_t unk990;  // 990
    uint64_t unk998;  // 998
    uint64_t unk9A0;  // 9A0
    uint64_t unk9A8;  // 9A8
    uint64_t unk9B0;  // 9B0
    uint64_t unk9B8;  // 9B8
    uint64_t unk9C0;  // 9C0
    uint64_t unk9C8;  // 9C8
    uint64_t unk9D0;  // 9D0
    uint64_t unk9D8;  // 9D8
    uint64_t unk9E0;  // 9E0
    uint64_t unk9E8;  // 9E8
    uint64_t unk9F0;  // 9F0
    uint64_t unk9F8;  // 9F8
    uint64_t unkA00;  // A00
    uint64_t unkA08;  // A08
    uint64_t unkA10;  // A10
    uint64_t unkA18;  // A18
    uint64_t unkA20;  // A20
    uint64_t unkA28;  // A28
    uint64_t unkA30;  // A30
    uint64_t unkA38;  // A38
    uint64_t unkA40;  // A40
    uint64_t unkA48;  // A48
    uint64_t unkA50;  // A50
    uint64_t unkA58;  // A58
    uint64_t unkA60;  // A60
    uint64_t unkA68;  // A68
    uint64_t unkA70;  // A70
    uint64_t unkA78;  // A78
    uint64_t unkA80;  // A80
    uint64_t unkA88;  // A88
    uint64_t unkA90;  // A90
    uint64_t unkA98;  // A98
    uint64_t unkAA0;  // AA0
    uint64_t unkAA8;  // AA8
    uint64_t unkAB0;  // AB0
    uint64_t unkAB8;  // AB8
    uint64_t unkAC0;  // AC0
    uint64_t unkAC8;  // AC8
    uint64_t unkAD0;  // AD0
    uint64_t unkAD8;  // AD8
    uint64_t unkAE0;  // AE0
    uint64_t unkAE8;  // AE8
    uint64_t unkAF0;  // AF0
    uint64_t unkAF8;  // AF8
    uint64_t unkB00;  // B00
    uint64_t unkB08;  // B08
    uint64_t unkB10;  // B10
    uint64_t unkB18;  // B18
    uint64_t unkB20;  // B20
    uint64_t unkB28;  // B28
    uint64_t unkB30;  // B30
    uint64_t unkB38;  // B38
    uint64_t unkB40;  // B40
    uint64_t unkB48;  // B48
    uint64_t unkB50;  // B50
    uint64_t unkB58;  // B58
    uint64_t unkB60;  // B60
    uint64_t unkB68;  // B68
    uint64_t unkB70;  // B70
    uint64_t unkB78;  // B78
    uint64_t unkB80;  // B80
    uint64_t unkB88;  // B88
    uint64_t unkB90;  // B90
    uint64_t unkB98;  // B98
    uint64_t unkBA0;  // BA0
    uint64_t unkBA8;  // BA8
    uint64_t unkBB0;  // BB0
    uint64_t unkBB8;  // BB8
    uint64_t unkBC0;  // BC0
    uint64_t unkBC8;  // BC8
    uint64_t unkBD0;  // BD0
    uint64_t unkBD8;  // BD8
    uint64_t unkBE0;  // BE0
    uint64_t unkBE8;  // BE8
    uint64_t unkBF0;  // BF0
    uint64_t unkBF8;  // BF8
    uint64_t unkC00;  // C00
    uint64_t unkC08;  // C08
    uint64_t unkC10;  // C10
    uint64_t unkC18;  // C18
    uint64_t unkC20;  // C20
    uint64_t unkC28;  // C28
    uint64_t unkC30;  // C30
    uint64_t unkC38;  // C38
    uint64_t unkC40;  // C40
    uint64_t unkC48;  // C48
    uint64_t unkC50;  // C50
    uint64_t unkC58;  // C58
    uint64_t unkC60;  // C60
    uint64_t unkC68;  // C68
    uint64_t unkC70;  // C70
    uint64_t unkC78;  // C78
    uint64_t unkC80;  // C80
    uint64_t unkC88;  // C88
    uint64_t unkC90;  // C90
    uint64_t unkC98;  // C98
    uint64_t unkCA0;  // CA0
    uint64_t unkCA8;  // CA8
    uint64_t unkCB0;  // CB0
    uint64_t unkCB8;  // CB8
    uint64_t unkCC0;  // CC0
    uint64_t unkCC8;  // CC8
    uint64_t unkCD0;  // CD0
    uint64_t unkCD8;  // CD8
    uint64_t unkCE0;  // CE0
    uint64_t unkCE8;  // CE8
    uint64_t unkCF0;  // CF0
    uint64_t unkCF8;  // CF8
    uint64_t unkD00;  // D00
    uint64_t unkD08;  // D08
    uint64_t unkD10;  // D10
    uint64_t unkD18;  // D18
    uint64_t unkD20;  // D20
    uint64_t unkD28;  // D28
    uint64_t unkD30;  // D30
    uint64_t unkD38;  // D38
    uint64_t unkD40;  // D40
    uint64_t unkD48;  // D48
    uint64_t unkD50;  // D50
    uint64_t unkD58;  // D58
    uint64_t unkD60;  // D60
    uint64_t unkD68;  // D68
    uint64_t unkD70;  // D70
    uint64_t unkD78;  // D78
    uint64_t unkD80;  // D80
    uint64_t unkD88;  // D88
    uint64_t unkD90;  // D90
    uint64_t unkD98;  // D98
    uint64_t unkDA0;  // DA0
    uint64_t unkDA8;  // DA8
    uint64_t unkDB0;  // DB0
    uint64_t unkDB8;  // DB8
    uint64_t unkDC0;  // DC0
    uint64_t unkDC8;  // DC8
    uint64_t unkDD0;  // DD0
    uint64_t unkDD8;  // DD8
    uint64_t unkDE0;  // DE0
    uint64_t unkDE8;  // DE8
    uint64_t unkDF0;  // DF0
    uint64_t unkDF8;  // DF8
    uint64_t unkE00;  // E00
    uint64_t unkE08;  // E08
    uint64_t unkE10;  // E10
    uint64_t unkE18;  // E18
    uint64_t unkE20;  // E20
    uint64_t unkE28;  // E28
    uint64_t unkE30;  // E30
    uint64_t unkE38;  // E38
    uint64_t unkE40;  // E40
    uint64_t unkE48;  // E48
    uint64_t unkE50;  // E50
    uint64_t unkE58;  // E58
    uint64_t unkE60;  // E60
    uint64_t unkE68;  // E68
    uint64_t unkE70;  // E70
    uint64_t unkE78;  // E78
    uint64_t unkE80;  // E80
    uint64_t unkE88;  // E88
    uint64_t unkE90;  // E90
    uint64_t unkE98;  // E98
    uint64_t unkEA0;  // EA0
    uint64_t unkEA8;  // EA8
    uint64_t unkEB0;  // EB0
    uint64_t unkEB8;  // EB8
    uint64_t unkEC0;  // EC0
    uint64_t unkEC8;  // EC8
    uint64_t unkED0;  // ED0
    uint64_t unkED8;  // ED8
    uint64_t unkEE0;  // EE0
    uint64_t unkEE8;  // EE8
    uint64_t unkEF0;  // EF0
    uint64_t unkEF8;  // EF8
    uint64_t unkF00;  // F00
    uint64_t unkF08;  // F08
    uint64_t unkF10;  // F10
    uint64_t unkF18;  // F18
    uint64_t unkF20;  // F20
    uint64_t unkF28;  // F28
    uint64_t unkF30;  // F30
    uint64_t unkF38;  // F38
    uint64_t unkF40;  // F40
    uint64_t unkF48;  // F48
    uint64_t pRegionList;  // F50
    uint64_t unkF58;  // F58
    uint64_t arrayInteriorCells_m_pBase;  // F60
    uint64_t unkF68;  // F68
    uint64_t unkF70;  // F70
    uint64_t arrayAddonNodes_m_pBase;  // F78
    uint64_t unkF80;  // F80
    uint64_t listBadForms_m_pkHead;  // F88
    uint64_t listBadForms_m_pkTail;  // F90
    uint64_t unkF98;  // F98
    uint64_t unkFA0;  // FA0
    uint64_t pActiveFile;  // FA8
    uint64_t listFiles_m_item;  // FB0
    uint64_t listFiles_m_pkNext;  // FB8
    void**   CompiledFileCollection_FileA_pBuffer;  // FC0
    uint32_t CompiledFileCollection_FileA_iAllocSize;  // FC8
    uint32_t unkFCC;  // FCC
    uint32_t CompiledFileCollection_FileA_iSize;  // FD0

    void* TESDataHandler_GetCompiledFile(uint32_t a_index);
};

void* TESDataHandler::TESDataHandler_GetCompiledFile(uint32_t index)
{
    return index < CompiledFileCollection_FileA_iSize ? CompiledFileCollection_FileA_pBuffer[index] : 0;
}
}   // namespace ns_TESDataHandler_GetCompiledFile

// @f4 0x14011aea0  shared/fileio/TESDataHandler.cpp:6829
namespace ns_TESDataHandler_GetHighestMasterFile {
class TESFile;

uint32_t MaskDwordAt334By1(const uint32_t* file) throw();

struct FileArray
{
    TESFile** data;             // 0x00
    uint32_t capacity;          // 0x08
    uint32_t size;              // 0x0c
};

// src: PC_PDB_2019 0x14011aea0
class TESDataHandler
{
public:
    TESFile* GetHighestMasterFile() const;

    char pad000[0xfc0];
    TESFile** fileData;         // 0xfc0
    uint32_t fileCapacity;      // 0xfc8
    char padfcc[4];
    uint32_t fileCount;         // 0xfd0
};

TESFile* TESDataHandler::GetHighestMasterFile() const
{
    TESFile* result = 0;
    uint32_t index = fileCount;
    for (int64_t i = index; i >= 0; --index, --i)
    {
        if (result)
            break;
        if (index < fileCount)
        {
            TESFile* file = fileData[i];
            if (file && (uint8_t)MaskDwordAt334By1((const uint32_t*)file))
                result = file;
        }
    }
    return result;
}
}   // namespace ns_TESDataHandler_GetHighestMasterFile

// @f4 0x14011b060  shared/fileio/TESDataHandler.cpp:8472
// True when the second argument is 0xFF000000 or above; the first argument is not read.
bool TESDataHandler_IsFormIDCreated(void* a_unused, unsigned int a_value)
{
	return a_value >= 0xFF000000u;
}

// @f4 0x14011b070  shared/fileio/TESDataHandler.cpp:4418
namespace ns_TESDataHandler_InitAllForms {
// TESDataHandler_InitAllForms: runs after all files are loaded: finishes every form, runs the init jobs per form type,
// sorts one form list and clears the load-time state.


struct FormArray : BSTArrayHeapAllocator, BSTArrayBase {
    Form** begin() { return size == 0 ? 0 : (Form**)data; }
    Form** end() { return size == 0 ? 0 : (Form**)data + size; }
};

struct FormRange {
    FormRange(FormArray& forms) : first(forms.begin()), last(forms.end()) {}
    Form** first;
    Form** last;
};

struct TESDataHandler {
    uint8_t unk00[0x68];
    FormArray formArrays[0x9f];
    void InitAllForms();
};

struct Player {
    virtual void Unk000();
    uint8_t unk08[0xc8];
    void* unkD0;
    void* unkD8;
    void* unkE0;
};

struct Holder {
    uint8_t unk00[0x30];
    void* unk30;
};

struct Tag {
    uint8_t value;
};

typedef void JobFunction(void*);
typedef int FormCompare(Form**, Form**);

void Main_OnInitAllFormsStart();
void BGSAnimationSubGraphDataSingleton_InitializeSubGraphData(void* a);
void TESForm_InitItem(Form* form);
Form* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
void* Calendar_ctor(void* a);
Holder* TESObjectLAND_GetDefaultTexture();
void IOManager_LoadQueuedPriority(void* a, int b);
void TESQuest_InitSearchTables(Form* form);
void InitJL_Init(TESDataHandler* handler);
void BSJobs_JobList_AddJob(void* jobs, JobFunction* function, int64_t arg, const char* name);
void BSJobs_JobList_InsertSyncPoint(void* jobs, int mode);
void BSJobs_JobList_Submit(void* jobs, int a, int b);
void BSJobs_JobList_Wait(void* jobs);
void BSJobs_JobList_dtor(void* jobs);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void* TES_GetNavMeshInfoMap(void* a);
void TESIdleManager_InitLoadedIdles(void* a);
void BGSCameraPathManager_InitLoadedPaths(void* a);
void ProcessRegisteredObjects();
void TESFaction_CheckFactionReactions();
void BGSEquipSlot_InitEquipSlots();
Form* BSTSingletonImplicit_NavMeshObstacleCoverManager_QInstance();
Form* BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance();
uint32_t ArrayPartitionRecursive_TESForm_int(FormArray* forms, FormCompare* compare, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_TESForm_int(FormArray* forms, FormCompare* compare, uint32_t low, uint32_t high);
void* TESForm_GetFormByNumericID(int type);
void AnimationSystemUtils_ClearPreloadedAnimationData();
void AnimationSystemUtils_PreloadAnimationData();
void* BSTGlobalEvent_EventSource_AnimationDataCleanupEvent_ctor(void* a, void* b);
void* BSTGlobalEvent_EventSource_AnimationDataSetupEvent_ctor(void* a, void* b);
void BSTEventSource_AnimationDataCleanupEvent_Notify(void* a, Tag* b);
void BSTEventSource_AnimationDataSetupEvent_Notify(void* a, Tag* b);
void BSResource_REntryCache_Clear_BSAnimationDBData(void* a);
void BSResource_EntryBucketQueue_Process_lambda_356f3084(void* a, void** b);
void TESRace_InitializeRootBehaviorGraphNames(Form* form);

void InitJL_DoInits(void*);
void InitJL_DoInitStoryNodes(void*);
void InitJL_DoGetNVInfoMap(void*);
void InitJL_DoCopyPhasesAndActions(void*);
void InitJL_DoExtInit(void*);
void InitJL_DoIntInit(void*);
int SortRaceArray(Form**, Form**);
extern "C" void InitJL_DoInitAV(void*);
extern "C" void InitJL_DoTemplateActorBaseCopy(void*);

extern void* BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton;
extern void* BSTSingletonSDMBase_pinstanceS_Calendar;
extern uint8_t BSTSingletonSDMOpStaticBuffer_Calendar_QBuffer_cBuffer;
extern void* pIOManager_2;
extern void* InitJL_spInitJL;
extern void* tes_2;
extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BSTSingletonSDMBase_pinstanceS_TESIdleManager;
extern void* pCameraPathManager;
extern void* pLastLoadedCell;
extern void* BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent;
extern void* BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent;
extern uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataCleanupEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataSetupEvent;
extern uint8_t* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
extern __declspec(thread) uint8_t TESDataHandler_bHotLoading;

static inline void HeapFree(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(block, false);
}

void TESDataHandler::InitAllForms()
{
    Main_OnInitAllFormsStart();
    BGSAnimationSubGraphDataSingleton_InitializeSubGraphData(BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton);

    {
        FormRange range(formArrays[0x6f]);
        for (Form** it = range.first; it != range.last; ++it) {
            if (*it)
                TESForm_InitItem(*it);
        }
    }
    TESForm_InitItem(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance());
    {
        FormRange range(formArrays[0x5e]);
        for (Form** it = range.first; it != range.last; ++it) {
            if (*it)
                TESForm_InitItem(*it);
        }
    }
    {
        FormRange range(formArrays[0x80]);
        for (Form** it = range.first; it != range.last; ++it) {
            if (*it)
                TESForm_InitItem(*it);
        }
    }
    {
        FormRange range(formArrays[0x90]);
        for (Form** it = range.first; it != range.last; ++it) {
            if (*it)
                TESForm_InitItem(*it);
        }
    }

    if (!BSTSingletonSDMBase_pinstanceS_Calendar)
        BSTSingletonSDMBase_pinstanceS_Calendar = Calendar_ctor(&BSTSingletonSDMOpStaticBuffer_Calendar_QBuffer_cBuffer);
    if (TESObjectLAND_GetDefaultTexture()) {
        void* value = ((Player*)BSTSingletonImplicit_BGSDefaultObjectManager_QInstance())->unkD0;
        TESObjectLAND_GetDefaultTexture()->unk30 = value;
    }
    IOManager_LoadQueuedPriority(pIOManager_2, IO_TASK_PRIORITY_VERY_LOW);

    {
        FormRange range(formArrays[0x50]);
        for (Form** it = range.first; it != range.last; ++it) {
            if (*it)
                TESQuest_InitSearchTables(*it);
        }
    }
    InitJL_Init(this);

    BSJobs_JobList_AddJob(InitJL_spInitJL, InitJL_DoInits, 0x38, "InitsJob");
    BSJobs_JobList_InsertSyncPoint(InitJL_spInitJL, BSJobs::SYNC_SIGNAL);
    BSJobs_JobList_AddJob(InitJL_spInitJL, InitJL_DoInits, 9, "InitsJob");
    BSJobs_JobList_AddJob(InitJL_spInitJL, InitJL_DoInits, 0x11, "InitsJob");
    BSJobs_JobList_AddJob(InitJL_spInitJL, InitJL_DoInits, 0x4e, "InitsJob");
    BSJobs_JobList_AddJob(InitJL_spInitJL, InitJL_DoInitStoryNodes, 0, "InitStoryNodes");
    BSJobs_JobList_InsertSyncPoint(InitJL_spInitJL, BSJobs::SYNC_SYNCHRONIZE);
    BSJobs_JobList_InsertSyncPoint(InitJL_spInitJL, BSJobs::SYNC_SIGNAL);
    for (uint32_t type = 1; type < 0x9f; ++type) {
        switch (type) {
        case 0x09:
        case 0x11:
        case 0x16:
        case 0x17:
        case 0x1d:
        case 0x2d:
        case 0x38:
        case 0x4a:
        case 0x4e:
        case 0x50:
        case 0x5a:
        case 0x5e:
        case 0x68:
        case 0x69:
        case 0x6f:
        case 0x74:
        case 0x75:
        case 0x76:
        case 0x7e:
        case 0x80:
        case 0x90:
            break;
        default:
            BSJobs_JobList_AddJob(InitJL_spInitJL, InitJL_DoInits, (int)type, "InitsJob");
            break;
        }
    }
    BSJobs_JobList_InsertSyncPoint(InitJL_spInitJL, BSJobs::SYNC_SYNCHRONIZE);
    BSJobs_JobList_InsertSyncPoint(InitJL_spInitJL, BSJobs::SYNC_SIGNAL);
    BSJobs_JobList_AddJob(InitJL_spInitJL, InitJL_DoInits, 0x17, "InitsJob");
    BSJobs_JobList_AddJob(InitJL_spInitJL, InitJL_DoInits, 0x1d, "InitsJob");
    BSJobs_JobList_AddJob(InitJL_spInitJL, InitJL_DoInits, 0x69, "InitsJob");
    BSJobs_JobList_AddJob(InitJL_spInitJL, InitJL_DoInits, 0x7e, "InitsJob");
    BSJobs_JobList_AddJob(InitJL_spInitJL, InitJL_DoInits, 0x5a, "InitsJob");
    BSJobs_JobList_AddJob(InitJL_spInitJL, InitJL_DoInits, 0x2d, "InitsJob");
    BSJobs_JobList_InsertSyncPoint(InitJL_spInitJL, BSJobs::SYNC_SYNCHRONIZE);
    BSJobs_JobList_AddJob(InitJL_spInitJL, InitJL_DoInits, 0x68, "InitsJob");
    BSJobs_JobList_InsertSyncPoint(InitJL_spInitJL, BSJobs::SYNC_SIGNAL);
    BSJobs_JobList_AddJob(InitJL_spInitJL, InitJL_DoInitAV, 0, "InitAV");
    if (TES_GetNavMeshInfoMap(tes_2))
        BSJobs_JobList_AddJob(InitJL_spInitJL, InitJL_DoGetNVInfoMap, 0, "GetNVInfoMap");
    BSJobs_JobList_InsertSyncPoint(InitJL_spInitJL, BSJobs::SYNC_SYNCHRONIZE);
    BSJobs_JobList_AddJob(InitJL_spInitJL, InitJL_DoTemplateActorBaseCopy, 0, "TemplateActorBC");
    BSJobs_JobList_InsertSyncPoint(InitJL_spInitJL, BSJobs::SYNC_SIGNAL);
    BSJobs_JobList_AddJob(InitJL_spInitJL, InitJL_DoInits, 0x50, "InitsJob");
    BSJobs_JobList_AddJob(InitJL_spInitJL, InitJL_DoCopyPhasesAndActions, 0, "CopyPhasesAndActions");
    BSJobs_JobList_InsertSyncPoint(InitJL_spInitJL, BSJobs::SYNC_SYNCHRONIZE);
    BSJobs_JobList_AddJob(InitJL_spInitJL, InitJL_DoExtInit, 0, "ExtInit");
    BSJobs_JobList_AddJob(InitJL_spInitJL, InitJL_DoIntInit, 0, "IntInit");
    BSJobs_JobList_Submit(InitJL_spInitJL, 0, 0);
    BSJobs_JobList_Wait(InitJL_spInitJL);

    void* jobs = InitJL_spInitJL;
    if (jobs) {
        BSJobs_JobList_dtor(jobs);
        HeapFree(jobs);
        InitJL_spInitJL = 0;
    }

    TESIdleManager_InitLoadedIdles(BSTSingletonSDMBase_pinstanceS_TESIdleManager);
    BGSCameraPathManager_InitLoadedPaths(pCameraPathManager);
    ProcessRegisteredObjects();
    TESFaction_CheckFactionReactions();
    BGSEquipSlot_InitEquipSlots();
    TESForm_InitItem(BSTSingletonImplicit_NavMeshObstacleCoverManager_QInstance());
    TESForm_InitItem(BSTSingletonImplicit_BGSObjectVisibilityManager_QInstance());

    FormArray* sorted = &formArrays[0x11];
    if (sorted->size > 1) {
        uint32_t high = sorted->size - 1;
        if (0 < high) {
            uint32_t middle = ArrayPartitionRecursive_TESForm_int(sorted, SortRaceArray, 0, high);
            if (0 < middle)
                ArrayQuickSortRecursive_TESForm_int(sorted, SortRaceArray, 0, middle - 1);
            if (middle < sorted->size - 1)
                ArrayQuickSortRecursive_TESForm_int(sorted, SortRaceArray, middle + 1, high);
        }
    }

    pLastLoadedCell = 0;
    Player* object = (Player*)TESForm_GetFormByNumericID(0x14);
    (*(void (**)(Player*, void*))(*(uint8_t**)object + 0x550))(object, object->unkE0);

    if (!TESDataHandler_bHotLoading) {
        AnimationSystemUtils_ClearPreloadedAnimationData();
        {
            Tag unused = Tag();
            void* table = BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent;
            if (!table) {
                table = BSTGlobalEvent_EventSource_AnimationDataCleanupEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataCleanupEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
                BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent = table;
            }
            BSTEventSource_AnimationDataCleanupEvent_Notify((uint8_t*)table + 0x10, &unused);
        }
        BSResource_REntryCache_Clear_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x180);
        {
            void* source = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x100;
            void* target = (uint8_t*)source + 0x22600;
            for (size_t count = 0x20; count; --count)
                BSResource_EntryBucketQueue_Process_lambda_356f3084(target, &source);
        }
        if (!TESDataHandler_bHotLoading) {
            Tag unused = Tag();
            void* table = BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent;
            if (!table) {
                table = BSTGlobalEvent_EventSource_AnimationDataSetupEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataSetupEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
                BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent = table;
            }
            BSTEventSource_AnimationDataSetupEvent_Notify((uint8_t*)table + 0x10, &unused);
        }
    }

    {
        FormRange range(*sorted);
        for (Form** it = range.first; it != range.last; ++it) {
            Form* form = *it;
            if (form && form->formType == 0x11)
                TESRace_InitializeRootBehaviorGraphNames(form);
        }
    }
    AnimationSystemUtils_PreloadAnimationData();
}
}   // namespace ns_TESDataHandler_InitAllForms

// @f4 0x14011cf30  shared/fileio/TESDataHandler.cpp:4276
namespace ns_TESDataHandler_TemplateActorBaseCopy {
struct ObjectModification {
  struct Methods {
    void *formMethods[7];
    unsigned (*hasName)(ObjectModification *);
    const char *(*name)(ObjectModification *);
  } *methods;
  char formData[8];
  char *data;
  unsigned descriptorOffset;
  struct Descriptor {
    unsigned bytes : 24;
    unsigned kind : 8;
  };
  struct Property {
    unsigned fields[4];
  };
  void properties(char *base, const Property *&first, unsigned &count) const {
    if (base) {
      const Descriptor *descriptor =
          reinterpret_cast<const Descriptor *>(base + descriptorOffset);
      if (descriptor) {
        unsigned offset = 0;
        for (unsigned i = 0; i < 2; ++i) {
          unsigned char kind = static_cast<unsigned char>(descriptor->kind);
          if (!kind) {
            first = reinterpret_cast<const Property *>(base + offset);
            count = descriptor->bytes / sizeof(Property);
            return;
          }
          if (kind == 255)
            break;
          offset += descriptor++->bytes;
        }
      }
    }
    first = 0;
    count = 0;
  }
};
struct ObjectTemplate {
  char header[8];
  ObjectModification **items;
  unsigned long long allocator;
  unsigned count;
};
struct ItemModel {
  struct Methods {
    void *slots[7];
    void (*reset)(ItemModel *, bool);
  } *methods;
};
struct Form {
  char formState[0x68];
  ItemModel model;
  char objectState[0x138 - 0x70];
  char modelData;
  ObjectTemplate *TESForm_GetFormComponent_2(unsigned tag);
  void TESNPC_FreeTintingData(bool);
};
extern void BGSDestructibleObjectForm_InitHealthFromOwner(void *modelData, Form *);
extern void BSsprintf_char_uint64(char *, unsigned, const char *, ...);
struct TESDataHandler;
struct Visitor {
  Form **form;
  TESDataHandler *manager;
  int TESDataHandler_lambda_f8d35099_operator_call(const ObjectModification::Property &);
};
struct TESDataHandler {
  struct Iterator {
    Form **p;
    Iterator(Form **f) : p(f) {}
    Iterator &operator++() {
      ++p;
      return *this;
    }
    Form *operator*() const { return *p; }
    bool operator!=(const Iterator &it) const { return p != it.p; }
  };
  bool empty() const { return count == 0; }
  Iterator begin() const { return empty() ? 0 : forms; }
  Iterator end() const { return empty() ? 0 : forms + count; }
  char registry[0x4a0];
  Form **forms;
  unsigned long long allocator;
  unsigned count;
    void TemplateActorBaseCopy();
};
void TESDataHandler::TemplateActorBaseCopy() {
  for (Form *pnpc : *this) {
    pnpc->model.methods->reset(&pnpc->model, false);
    BGSDestructibleObjectForm_InitHealthFromOwner(&pnpc->modelData, pnpc);
    ObjectTemplate *object = pnpc->TESForm_GetFormComponent_2('TJBO');
    if (object) {
      unsigned n = object->count;
      unsigned i = 0;
      if (n)
        do {
          ObjectModification *mod = object->items[i];
          if (mod) {
            char pitemname[260];
            if (mod->methods->hasName(mod))
              BSsprintf_char_uint64(pitemname, sizeof(pitemname), "'%s' (%u)",
                            mod->methods->name(mod), i);
            else
              BSsprintf_char_uint64(pitemname, sizeof(pitemname), "(%u)", i);
            char *payload = mod->data;
            Visitor visit = {&pnpc, this};
            unsigned count;
            const ObjectModification::Property *props;
            mod->properties(payload, props, count);
            unsigned j = 0;
            while (j < count && visit.TESDataHandler_lambda_f8d35099_operator_call(props[j++]) == 1) {
            }
          }
        } while (++i < n);
    }
    pnpc->TESNPC_FreeTintingData(true);
  }
}
}   // namespace ns_TESDataHandler_TemplateActorBaseCopy

// @f4 0x14011d410  shared/fileio/TESDataHandler.cpp:11557
namespace ns_TESDataHandler_RegisterAdditionalArchivesForFile {
// src: PC_PDB_2019 (class name)
template <unsigned int N>
class BSStaticStringT {
public:
    BSStaticStringT() : pString(nullptr), sLen(0), sMaxLen(0) {}

    const char* c_str() const { return pString ? pString : ""; }

    char buffer[(N + 7) & ~7u];
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

namespace FilePathUtilities {
    bool SplitExt(const char* path, BSStaticStringT<260>& baseName, BSStaticStringT<260>& extension);
}

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);

namespace BSResource {
    class Location;
    class ArchiveFoundStreamCB;

    void RegisterArchive(const char* name, Location* location, ArchiveFoundStreamCB* callback);
    bool Exists(const char* name, Location* location);
}

namespace BSStaticTriShapeDB {
    void RegisterList(const char* list);
}

namespace BGSCombinedCellGeometryDB {
    void RegisterResourceIndexList(const char* list, size_t compileIndex);
}

// src: PC_PDB_2019 (class name)
class BGSGrassManager {
public:
    static void CreateCellGrassDirectory();
};

template <class T>
class BSTArray {
public:
    T* data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
    uint32_t pad14;
};


// src: PC_PDB_2019 (class name)
class BSGameDataSystemUtility {
public:
    static BSGameDataSystemUtility& QInstance();
    static bool IsDLCMasterFile(const char* fileName);

    uint8_t unk000[0x6b0];
    BSTArray<BSFixedString*> kArchives;
};

// src: PC_PDB_2019 (class name)
class TESDataHandler {
public:
    // src: RTTI
    class ArchiveRegistrationListener {
    public:
        virtual void ProcessEvent(const void* event, void* source);
    };

    // src: RTTI
    class PSGRegistrationListener {
    public:
        virtual void ProcessEvent(const void* event, void* source);
    };

    static void RegisterBaseArchivesForFile(const char* fileName);
    static void RegisterAdditionalArchivesForFile(const char* apPluginName, unsigned int aCompileIndex);
};

// BSResource::RegisterArchive2RegisteredEvent / UnregisterArchive2RegisteredEvent (bound in the shared symbol map)
void BSResource_RegisterArchive2RegisteredEvent(TESDataHandler::ArchiveRegistrationListener* listener);
void BSResource_UnregisterArchive2RegisteredEvent(TESDataHandler::ArchiveRegistrationListener* listener);
// BSStaticTriShapeDB::RegisterPSGRegisteredEvent / UnregisterPSGRegisteredEvent (bound in the shared symbol map)
void BSStaticTriShapeDB_RegisterPSGRegisteredEvent(TESDataHandler::PSGRegistrationListener* listener);
void BSStaticTriShapeDB_UnregisterPSGRegisteredEvent(TESDataHandler::PSGRegistrationListener* listener);

extern bool bAutoloadDLC_uValue_str;
extern const char* TESDataHandler_pGeometryPSGSuffixC;
extern const char* TESDataHandler_pGeometryCSGSuffixC;
extern const char* TESDataHandler_pCDXSuffixC;
extern const char* TESDataHandler_pVoiceArchivePreLangSuffixC;
extern const char* TESDataHandler_pVoiceArchivePostLangSuffixC;
extern const char* sLanguage_uValue_str;
extern const char* sDLCDefaultVoiceSuffix_uValue_str;

// src: PC_PDB_2019 0x14011d410
void TESDataHandler::RegisterAdditionalArchivesForFile(const char* apPluginName, unsigned int aCompileIndex)
{
    if (!aCompileIndex) {
        return;
    }
    BSStaticStringT<260> pluginBaseName;
    BSStaticStringT<260> pluginExt;
    FilePathUtilities::SplitExt(apPluginName, pluginBaseName, pluginExt);
    if (_stricmp(pluginExt.c_str(), ".ESP") && _stricmp(pluginExt.c_str(), ".ESM") &&
        _stricmp(pluginExt.c_str(), ".ESL")) {
        return;
    }
    ArchiveRegistrationListener archiveRegistrationListener;
    PSGRegistrationListener psgRegistrationListener;
    BSResource_RegisterArchive2RegisteredEvent(&archiveRegistrationListener);
    BSStaticTriShapeDB_RegisterPSGRegisteredEvent(&psgRegistrationListener);
    char ppattern[260] = {};
    if (!bAutoloadDLC_uValue_str || !BSGameDataSystemUtility::IsDLCMasterFile(apPluginName) ||
        !BSGameDataSystemUtility::QInstance().kArchives.size) {
        RegisterBaseArchivesForFile(apPluginName);
    }
    FormatTextBuffer(ppattern, sizeof(ppattern), "%s%s", pluginBaseName.c_str(), TESDataHandler_pGeometryPSGSuffixC);
    BSStaticTriShapeDB::RegisterList(ppattern);
    FormatTextBuffer(ppattern, sizeof(ppattern), "%s%s", pluginBaseName.c_str(), TESDataHandler_pGeometryCSGSuffixC);
    BSStaticTriShapeDB::RegisterList(ppattern);
    FormatTextBuffer(ppattern, sizeof(ppattern), "%s%s", pluginBaseName.c_str(), TESDataHandler_pCDXSuffixC);
    BGSCombinedCellGeometryDB::RegisterResourceIndexList(ppattern, aCompileIndex);
    const char* language = sLanguage_uValue_str;
    const char* defaultLanguage = sDLCDefaultVoiceSuffix_uValue_str;
    FormatTextBuffer(ppattern, sizeof(ppattern), "%s%s%s%s", pluginBaseName.c_str(), TESDataHandler_pVoiceArchivePreLangSuffixC, language,
                     TESDataHandler_pVoiceArchivePostLangSuffixC);
    bool registerArchive = true;
    if (!BSResource::Exists(ppattern, nullptr)) {
        if (_stricmp(language, defaultLanguage)) {
            FormatTextBuffer(ppattern, sizeof(ppattern), "%s%s%s%s", pluginBaseName.c_str(), TESDataHandler_pVoiceArchivePreLangSuffixC,
                             defaultLanguage, TESDataHandler_pVoiceArchivePostLangSuffixC);
        } else {
            registerArchive = false;
        }
    }
    if (registerArchive) {
        BSResource::RegisterArchive(ppattern, nullptr, nullptr);
    }
    BGSGrassManager::CreateCellGrassDirectory();
    BSResource_UnregisterArchive2RegisteredEvent(&archiveRegistrationListener);
    BSStaticTriShapeDB_UnregisterPSGRegisteredEvent(&psgRegistrationListener);
}
}   // namespace ns_TESDataHandler_RegisterAdditionalArchivesForFile

// @f4 0x14011d700  shared/fileio/TESDataHandler.cpp:694
namespace ns_TESDataHandler_ArchiveRegistrationListener_ProcessEvent {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

struct RegisteredEvent
{
    uint8_t pad0[0x30];
    const char* name;
};

struct BSFixedString
{
    uint64_t data;
    uint64_t pad;
};

void BSFixedString_ctor_char(BSFixedString* self, const char* str);
void BSFixedString_dtor(BSFixedString* self);
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESDataHandler_2(void* table, void* entries, uint32_t hash, BSFixedString* key, RegisteredEvent* value, NoOpFunctor* functor);
void BSTScatterTableBase_Rehash_Stream(void* table);

extern long RegisteredPluginArchiveLock;
extern uint8_t RegisteredPluginArchiveStreams_at_8[];
extern void* RegisteredPluginArchiveStreams_pTable;

struct ArchiveRegistrationListener
{
    int ProcessEvent(RegisteredEvent* aEvent, void* formal);
};

int ArchiveRegistrationListener::ProcessEvent(RegisteredEvent* aEvent, void* formal)
{
    long releaseValue = 0;
    uint32_t spinCount = (uint32_t)releaseValue;

    while (_InterlockedCompareExchange(&RegisteredPluginArchiveLock, 1, 0) != 0)
    {
        if (spinCount < 10000)
        {
            ++spinCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();

    uint32_t hash;
    BSFixedString name;
    NoOpFunctor functor;

    BSFixedString_ctor_char(&name, aEvent->name);
    BSCRC32_GenerateCRC_uint64(&hash, name.data, 0);

    uint32_t selected = hash;

    if (!BSTScatterTableKernel_SetAt_TESDataHandler_2(RegisteredPluginArchiveStreams_at_8, RegisteredPluginArchiveStreams_pTable, selected, &name, aEvent, &functor))
    {
        do
        {
            BSTScatterTableBase_Rehash_Stream(RegisteredPluginArchiveStreams_at_8);
        } while (!BSTScatterTableKernel_SetAt_TESDataHandler_2(RegisteredPluginArchiveStreams_at_8, RegisteredPluginArchiveStreams_pTable, selected, &name, aEvent, &functor));
    }

    BSFixedString_dtor(&name);
    _mm_mfence();
    _InterlockedExchange(&RegisteredPluginArchiveLock, releaseValue);
    return Continue;
}
}   // namespace ns_TESDataHandler_ArchiveRegistrationListener_ProcessEvent

// @f4 0x14011d810  shared/fileio/TESDataHandler.cpp:705
namespace ns_TESDataHandler_PSGRegistrationListener_ProcessEvent {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct FixedString
{
    const char* text;
};


struct PSGRegisteredEvent
{
    void* spSource;
    const char* pNameText;
};

extern unsigned char RegisteredPluginArchiveStreams_at_8[];
extern unsigned __int64 RegisteredPluginArchiveStreams_pTable;
extern volatile long RegisteredPluginArchiveLock;

FixedString* BSFixedString_ctor_char(FixedString* string, const char* text);
void BSFixedString_dtor(FixedString* string);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* text, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESDataHandler_2(void* table, unsigned __int64 buckets, uint32_t hash,
    const FixedString* key, const PSGRegisteredEvent* entry, NoOpPreviousValueFunctor* previousValue);
void BSTScatterTableBase_Rehash_Stream(void* table);

uint64_t TESDataHandler_PSGRegistrationListener_ProcessEvent(void* visitor, const PSGRegisteredEvent* entry, void* source)  // src: PDB 1.10.155 TESDataHandler::PSGRegistrationListener::ProcessEvent
{
    uint32_t retries = 0;
    while (_InterlockedCompareExchange(&RegisteredPluginArchiveLock, 1, 0) != 0)
    {
        if (retries < 10000)
        {
            ++retries;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();

    FixedString name;
    BSFixedString_ctor_char(&name, entry->pNameText);
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, name.text, 0);
    const uint32_t nameHash = hash;
    NoOpPreviousValueFunctor previousValue;
    while (!BSTScatterTableKernel_SetAt_TESDataHandler_2(&RegisteredPluginArchiveStreams_at_8, RegisteredPluginArchiveStreams_pTable, nameHash, &name, entry, &previousValue))
        BSTScatterTableBase_Rehash_Stream(&RegisteredPluginArchiveStreams_at_8);

    BSFixedString_dtor(&name);
    _mm_mfence();
    _InterlockedExchange(&RegisteredPluginArchiveLock, 0);
    return Continue;
}
}   // namespace ns_TESDataHandler_PSGRegistrationListener_ProcessEvent

// @f4 0x14011d930  shared/fileio/TESDataHandler.cpp:8373
namespace ns_TESDataHandler_IsFormIDInUse {
extern unsigned __int64 pSaveLoadGame;
unsigned __int64 TESForm_GetFormByNumericID(unsigned int);
unsigned char BGSSaveLoadGame_IsFormIDInUse(unsigned __int64, unsigned int);
unsigned char TESForm_IsUnloadedFormID(unsigned int);

unsigned char TESDataHandler_IsFormIDInUse(void*, unsigned int aiFormID)
{
	unsigned __int64 formByNumericID = TESForm_GetFormByNumericID((unsigned int)aiFormID);
	if (!formByNumericID)
	{
	unsigned char formIDInUse = BGSSaveLoadGame_IsFormIDInUse(pSaveLoadGame, (unsigned int)aiFormID);
	if (!(unsigned char)formIDInUse)
	{
	unsigned char unloadedFormID = TESForm_IsUnloadedFormID((unsigned int)aiFormID);
	if (!(unsigned char)unloadedFormID)
	{
	return (unsigned char)unloadedFormID;
	}
	}
	}
	return 1;
}
}   // namespace ns_TESDataHandler_IsFormIDInUse

// @f4 0x14011da20  shared/tesforms/character/BGSBaseAlias.h:166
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
int TESDataHandler_lambda_936d0afb_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}

// @f4 0x14011da50  shared/tesforms/character/BGSBaseAlias.h:166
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
int TESDataHandler_lambda_936d0afb_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}

// @f4 0x14011da90  game/ai/AIProcess.h:1380
namespace ns_TESDataHandler_lambda_a7c0039a_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESDataHandler_lambda_a7c0039a_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESDataHandler_lambda_a7c0039a_operator_call

// @f4 0x14011dac0  game/ai/AIProcess.h:1395
namespace ns_TESDataHandler_lambda_111e7072_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESDataHandler_lambda_111e7072_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_TESDataHandler_lambda_111e7072_operator_call

// @f4 0x14011db10  shared/fileio/TESDataHandler.cpp:566
namespace ns_TESDataHandler_lambda_2676b183_operator_call {
void BGSScene_CopyInheritedPhasesAndActions(void*, void*);

int TESDataHandler_lambda_2676b183_operator_call(void* apArg1, void* apForm)
{
    BGSScene_CopyInheritedPhasesAndActions(apForm, apForm);
    return BSContainer::Continue;
}
}   // namespace ns_TESDataHandler_lambda_2676b183_operator_call

// @f4 0x14011db30  shared/fileio/TESDataHandler.cpp:566
namespace ns_TESDataHandler_lambda_2676b183_helper_func_cdecl {
uint32_t BGSScene_CopyInheritedPhasesAndActions(void* first, void* second, void* third, void* fourth);

// Forward the incoming arguments to the queued worker and report success.
uint32_t TESDataHandler_lambda_2676b183_helper_func_cdecl(void* apForm, void* second, void* third, void* fourth)
{
    BGSScene_CopyInheritedPhasesAndActions(apForm, second, third, fourth);
    return BSContainer::Continue;
}
}   // namespace ns_TESDataHandler_lambda_2676b183_helper_func_cdecl

// @f4 0x14011db60  shared/fileio/TESDataHandler.cpp:1137
namespace ns_TESDataHandler_lambda_ea7eb199_operator_call {
// TESDataHandler_lambda_ea7eb199_operator_call: 41 bytes.
// With a non-null object argument it runs both calls on the object,
// in order, and reports success either way. The object type is not
// in the shared headers yet, so it is only declared.

struct GuardedObject;

void TESFile_RemoveFromOwnedIDMap(GuardedObject* object);
void TESFile_ClearCompileIndex(GuardedObject* object);

int TESDataHandler_lambda_ea7eb199_operator_call(void* context, GuardedObject* apFile)
{
    if (apFile != nullptr)
    {
        TESFile_RemoveFromOwnedIDMap(apFile);
        TESFile_ClearCompileIndex(apFile);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESDataHandler_lambda_ea7eb199_operator_call

// @f4 0x14011db90  shared/fileio/TESDataHandler.cpp:1146
namespace ns_TESDataHandler_lambda_ea7eb199_helper_func_cdecl {
void TESFile_ClearCompileIndex(void*);
void TESFile_RemoveFromOwnedIDMap(void*);

int TESDataHandler_lambda_ea7eb199_helper_func_cdecl(void* apFile)
{
    if (apFile != 0)
    {
        TESFile_RemoveFromOwnedIDMap(apFile);
        TESFile_ClearCompileIndex(apFile);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESDataHandler_lambda_ea7eb199_helper_func_cdecl

// @f4 0x14011dbd0  shared/fileio/TESDataHandler.cpp:1774
namespace ns_ClearStartsEnabledQuestsMap {
// src: PC_PDB_2019 0x14011dbd0
// Shared/FileIO/TESDataHandler.cpp
// Clears the quest-start bookkeeping table before the loaded data is discarded.

struct QuestStartEntry
{
    unsigned int uiQuestID;      // +0x00
    bool bStartsEnabled;         // +0x04
    QuestStartEntry* pNextEntry; // +0x08
};

struct QuestStartTable
{
    unsigned int uiUnk00;       // +0x00
    unsigned int uiCount;       // +0x04
    unsigned int uiCapacity;    // +0x08
    unsigned int uiUnk0C;       // +0x0C
    unsigned int uiUnk10;       // +0x10
    unsigned int uiUnk14;       // +0x14
    unsigned int uiUnk18;       // +0x18
    unsigned int uiUnk1C;       // +0x1C
    QuestStartEntry* pEntries;  // +0x20
};

extern "C"
{
    void BSTScatterTableKernel_NoOpFunctor_uint_bool(const unsigned int& auiQuestID, const bool& abStartsEnabled);
    void MemoryManager_UpdateInitState(char* apBuffer, unsigned int* apInitState);
    void MemoryManager_Deallocate(char* apBuffer, void* apData, bool abUnknown);
    extern char MemoryManager_Instance_cbuffer[];
    extern unsigned int MemoryManager_Instance_uiinitFence;
    extern QuestStartTable StartsEnabledQuestsMap_at_8;
}

inline void operator delete(void* apData)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apData, false);
}

void ClearStartsEnabledQuestsMap()
{
    if (StartsEnabledQuestsMap_at_8.pEntries)
    {
        QuestStartEntry* pEntry = StartsEnabledQuestsMap_at_8.pEntries;
        unsigned int i = StartsEnabledQuestsMap_at_8.uiCount;
        while (i != 0)
        {
            --i;
            if (pEntry->pNextEntry)
            {
                BSTScatterTableKernel_NoOpFunctor_uint_bool(pEntry->uiQuestID, pEntry->bStartsEnabled);
                pEntry->pNextEntry = nullptr;
            }
            ++pEntry;
        }
        operator delete(StartsEnabledQuestsMap_at_8.pEntries);
        StartsEnabledQuestsMap_at_8.pEntries = nullptr;
    }
    *reinterpret_cast<unsigned __int64*>(&StartsEnabledQuestsMap_at_8.uiCount) = 0;
    StartsEnabledQuestsMap_at_8.uiUnk0C = 0;
}
}   // namespace ns_ClearStartsEnabledQuestsMap

// @f4 0x14011dc80  shared/fileio/TESDataHandler.cpp:1780
namespace ns_IsStartsEnabledQuestID {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

extern uint32_t StartsEnabledQuestsMap_uiSize;
extern void* StartsEnabledQuestsMap_pTerminator;
extern void* StartsEnabledQuestsMap_pTable;

struct QuestIDEntry {
    uint32_t key;
    uint8_t pad04[4];
    QuestIDEntry* next;
};

namespace {

// src: PC_PDB_2019 0x14011dc80
bool IsStartsEnabledQuestID(unsigned int auiID)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, auiID, 0);

    QuestIDEntry* result = 0;
    QuestIDEntry* entries = (QuestIDEntry*)StartsEnabledQuestsMap_pTable;
    if (entries) {
        QuestIDEntry* entry = &entries[hash & (StartsEnabledQuestsMap_uiSize - 1)];
        if (entry && entry->next) {
            QuestIDEntry* sentinel = (QuestIDEntry*)StartsEnabledQuestsMap_pTerminator;
            do {
                if (entry->key == auiID) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return result ? true : false;
}

}
}   // namespace ns_IsStartsEnabledQuestID

// @f4 0x14011dfb0  shared/fileio/TESDataHandler.cpp:2120
namespace ns_SortScriptArray {
// Orders two named objects by their case-insensitive name.
struct TESForm {
    virtual void VFunc00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void VFunc05();
    virtual void VFunc06();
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
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetName();  // vtable slot 0x3a; src: reasoned name
};

// src: reasoned name
int CompareNamedObjects(TESForm* apFormID1, TESForm* apFormID2)  // SortScriptArray
{
    const char* rightName = apFormID2->GetName();
    int cmp = _stricmp(apFormID1->GetName(), rightName);
    if (cmp > 0)
        return 1;
    return (cmp >= 0) - 1;
}
}   // namespace ns_SortScriptArray

// @f4 0x14011e240  shared/fileio/TESDataHandler.cpp:2964
namespace ns_TESDataHandler_lambda_4760523d_operator_call {
// addr: 0x14011e240
// src: public symbols, PC_PDB_2019 0x14011e240
// Door reference visitor: records whether the door leads to a cell of the
// wanted kind and tells the caller to stop once that was seen.
extern "C" void* TESObjectREFR_GetTeleport(const void*);
extern "C" void* DoorTeleportData_GetTeleportCell(void*);
unsigned int TESDataHandler_lambda_4760523d_operator_call(bool** self, const void* apRef) {
    if (apRef) {
        void* teleport = TESObjectREFR_GetTeleport(apRef);
        if (teleport) {
            **self = DoorTeleportData_GetTeleportCell(teleport) && *((unsigned char*)DoorTeleportData_GetTeleportCell(teleport) + 0x44) == 8;
        }
    }
    return **self == false;
}
}   // namespace ns_TESDataHandler_lambda_4760523d_operator_call

// @f4 0x14011e4d0  shared/fileio/TESDataHandler.cpp:3705
namespace ns_TESDataHandler_lambda_cdd53177_operator_call {
extern "C" bool TESFile_IsCompiledFile(void* self);
extern "C" bool TESFile_GetCompileIndex(void* self);
extern "C" bool BSGameDataSystemUtility_IsDLCMasterOrCCFile(void* self);

extern "C" bool TESDataHandler_lambda_cdd53177_operator_call(uint8_t** self, void* apFile)
{
    if (apFile != nullptr) {
        if (TESFile_IsCompiledFile(apFile)) {
            if (TESFile_GetCompileIndex(apFile)) {
                if (!BSGameDataSystemUtility_IsDLCMasterOrCCFile(reinterpret_cast<uint8_t*>(apFile) + 0x70)) {
                    *self[0] = 1;
                }
            }
        }
    }
    return *self[0] == 0;
}
}   // namespace ns_TESDataHandler_lambda_cdd53177_operator_call

// @f4 0x14011e550  shared/fileio/TESDataHandler.cpp:3732
namespace ns_TESDataHandler_lambda_39c10eae_operator_call {
class TESFile
{
public:
    bool HasAllMasters() const;
    void SetChecked(bool checked);
};

class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;                 // 0x00
    TESFile** data;             // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

struct Manager;
struct Name;

extern Manager* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
Name* BSFixedString_QString(void* name);
TESFile* TESDataHandler_GetListFile(Manager* manager, Name* name);
bool IsInArray_BSFixedString_BSTArrayHeapAllocator_BSFixedString(void* context, void* name);

struct Closure
{
    ScrapArray* files;    // 0x00
    bool* failed;                   // 0x08
    void* context;                  // 0x10
    bool* found;                    // 0x18

    int TESDataHandler_lambda_39c10eae_operator_call(void* name);
};

int Closure::TESDataHandler_lambda_39c10eae_operator_call(void* arFilename)
{
    TESFile* file = TESDataHandler_GetListFile(BSTSingletonSDMBase_pinstanceS_TESDataHandler, BSFixedString_QString(arFilename));
    if (file && file->HasAllMasters())
    {
        ScrapArray* array = files;
        uint32_t capacity = array->capacity;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
        uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(TESFile*));
        if (index != 0xffffffff)
            new (array->data + index) TESFile*(file);
        if (!*failed && IsInArray_BSFixedString_BSTArrayHeapAllocator_BSFixedString(context, arFilename))
        {
            file->SetChecked(true);
            *found = true;
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESDataHandler_lambda_39c10eae_operator_call

// @f4 0x14011e640  shared/fileio/TESDataHandler.cpp:4191
namespace ns_TESDataHandler_lambda_ad328526_operator_call {
extern "C" bool TESFile_OpenTES(void* self, int param2, int param3);
extern "C" int iTotalForms;

extern "C" int TESDataHandler_lambda_ad328526_operator_call(void* self, void* apFile)
{
    if (TESFile_OpenTES(apFile, 0, 0)) {
        iTotalForms += *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(apFile) + 0x32C);
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESDataHandler_lambda_ad328526_operator_call

// @f4 0x14011e6a0  shared/fileio/TESDataHandler.cpp:4228
uint64_t TESDataHandler_ConstructObjectList(uint64_t, uint64_t, uint32_t);

uint32_t TESDataHandler_lambda_e042c936_operator_call(uint64_t self, uint64_t apFile)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self);
    const uint8_t value3 = *reinterpret_cast<const uint8_t*>(value1);
    TESDataHandler_ConstructObjectList(value2, apFile, static_cast<uint32_t>(value3));
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    *reinterpret_cast<uint8_t*>(value5) = 0;
    return 1;
}

// @f4 0x14011e700  shared/fileio/TESDataHandler.cpp:4303
namespace ns_TESDataHandler_lambda_f8d35099_operator_call {
// src: PC_PDB_2019 0x14011e700


namespace BGSMod
{
namespace Attachment
{
class Mod;
}
}


template <class T>
struct BSScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};


class TESNPC {
public:
    uint8_t unk00[0xd0];
    TESContainer container;
    uint8_t unkD8[0xd0];
    TESRace* race;
};


struct ModEntry {
    BGSMod::Attachment::Mod* mod;
    uint8_t slot;
    uint8_t pad[7];
};

struct OuterClosure {
    TESNPC** ppNpc;
    TESDataHandler* dataHandler;
};

struct PartClosure {
    const char* psearch;
    BSScrapArray<TESObjectWEAP*>* eresult;
    TESObjectWEAP** pneededweap;
    int* allmatchA;
    TESDataHandler** dataHandler;
};

void BSTArrayBase_ctor(BSTArrayBase* self);
void BSTArrayBase_dtor(BSTArrayBase* self);
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* self);

TESObjectWEAP* TESObjectWEAP_FindEmbeddedWeaponForModAndEquipSlot(BGSMod::Attachment::Mod* mod, BGSEquipSlot* slot, BSScrapArray<TESObjectWEAP*>* result);
BGSBodyPartData* TESRace_GetBodyPartData(TESRace* race);
void BGSBodyPartData_ForEachPart_lambda_79303b83(BGSBodyPartData* bodyPartData, PartClosure* functor);
int TESContainer_GetObjectCount(TESContainer* container, const TESObjectWEAP* weapon);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

extern const char str_u_2[];

int TESDataHandler_lambda_f8d35099_operator_call(OuterClosure* self, ModEntry* arMod)
{
    if (!arMod->mod)
        return true;

    BSScrapArray<TESObjectWEAP*> allmatchA;
    allmatchA.allocator.heap = 0;
    allmatchA.allocator.data = 0;
    allmatchA.allocator.capacity = 0;
    BSTArrayBase_ctor(&allmatchA.base);

    TESObjectWEAP* pneededweap = TESObjectWEAP_FindEmbeddedWeaponForModAndEquipSlot(arMod->mod, 0, &allmatchA);
    if (pneededweap) {
        if (allmatchA.base.size > 1) {
            BGSBodyPartData* bodyPartData = TESRace_GetBodyPartData((*self->ppNpc)->race);
            if (bodyPartData) {
                char psearch[10];
                FormatTextBuffer(psearch, 10, str_u_2, arMod->slot);
                int eresult = BSContainer::Continue;
                PartClosure functor;
                functor.psearch = psearch;
                functor.eresult = &allmatchA;
                functor.pneededweap = &pneededweap;
                functor.allmatchA = &eresult;
                functor.dataHandler = &self->dataHandler;
                BGSBodyPartData_ForEachPart_lambda_79303b83(bodyPartData, &functor);
            }
        }
        TESContainer_GetObjectCount(&(*self->ppNpc)->container, pneededweap);
    }

    if (allmatchA.allocator.data) {
        BSScrapArrayAllocator_Deallocate(&allmatchA.allocator);
        allmatchA.base.size = 0;
    }
    BSTArrayBase_dtor(&allmatchA.base);
    return true;
}
}   // namespace ns_TESDataHandler_lambda_f8d35099_operator_call

// @f4 0x14011e870  shared/fileio/TESDataHandler.cpp:4321
namespace ns_TESDataHandler_lambda_79303b83_operator_call {

struct LinkedObject;
struct Candidate;
struct Component;

struct NamedObject
{
    FixedString name;
    unsigned char objectState[0xf8];
    LinkedObject* link;
};

struct FormList
{
    Form** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t size;

    Form** At(uint32_t index) const
    {
        if (!size)
            return 0;
        return entries + index;
    }

    Form** Begin() const { return At(0); }
    Form** End() const { return At(size); }
};

struct FormRegistry
{
    void* registryHeader;
    FormList formLists[129];
};

struct MatchContext
{
    NamedObject* object;
    Candidate* candidates;
    Component** matchedComponent;
    int32_t* status;
};

const char* BSFixedString_QString(const FixedString* name);
const char* BSstristr_BGSModelMaterialSwap(const char* text, const char* substring);
int32_t TESDataHandler_lambda_2e7a9eb9_operator_call(MatchContext* context, Form* form);

struct ObjectSearch
{
    const char* nameFilter;
    Candidate* candidates;
    Component** matchedComponent;
    int32_t* status;
    FormRegistry** registry;

    bool TESDataHandler_lambda_79303b83_operator_call(NamedObject* object) const;
};

bool ObjectSearch::TESDataHandler_lambda_79303b83_operator_call(NamedObject* arPart) const
{
    if (BSFixedString_QString(&arPart->name) &&
        BSstristr_BGSModelMaterialSwap(BSFixedString_QString(&arPart->name), nameFilter) && arPart->link)
    {
        MatchContext context = {arPart, candidates, matchedComponent, status};
        const FormList& list = (*registry)->formLists[128];
        Form** current = list.Begin();
        Form** end = list.End();

        for (; current != end; ++current)
        {
            Form* form = *current;
            if (form && TESDataHandler_lambda_2e7a9eb9_operator_call(&context, form) == 0)
                break;
        }
    }
    return *status == 1;
}
}   // namespace ns_TESDataHandler_lambda_79303b83_operator_call

// @f4 0x14011e970  shared/fileio/TESDataHandler.cpp:4326
namespace ns_TESDataHandler_lambda_2e7a9eb9_operator_call {
struct ExtraList;

// Component at 0xf0 of a member: slot 7 returns its extra data list.
class TESObjectWEAP
{
public:
    virtual void Slot00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Slot05();
    virtual void Slot06();
    virtual ExtraList* GetExtraList(int index);
};

// A group member.
struct Member
{
    uint8_t unk000[0xf0];
    TESObjectWEAP extras;  // 0xf0
};

// BSTArray<Member*>.
struct MemberArray : BSTArrayHeapAllocator, BSTArrayBase
{
    Member** begin() const { return size == 0 ? 0 : static_cast<Member**>(data); }
    Member** end() const { return size == 0 ? 0 : static_cast<Member**>(data) + size; }
};

struct MemberGroup
{
    uint64_t unk00;
    MemberArray members;  // 0x08
};

struct GroupOwner
{
    uint8_t unk000[0x100];
    void* parent;  // 0x100
};

class ActorValueInfo;

// What the callback searches with.
struct MemberSearch
{
    GroupOwner* owner;
    MemberGroup* group;  // 0x08
    Member** found;      // 0x10
    int* status;         // 0x18
};

bool BGSEquipSlot_UsesSlot(ExtraList* list, BGSEquipSlot* item, bool exact);

// For items under the owner, finds the member whose extra list holds the item; returns the status (0 once found).
int TESDataHandler_lambda_2e7a9eb9_operator_call(MemberSearch* search, BGSEquipSlot* apForm)
{
    if (apForm->pConditionActorValue == search->owner->parent)
    {
        MemberArray& members = search->group->members;
        Member** it = members.begin();
        Member** last = members.end();
        for (; it != last; ++it)
        {
            Member* member = *it;
            ExtraList* list = member->extras.GetExtraList(0);
            if (list && BGSEquipSlot_UsesSlot(list, apForm, true))
            {
                *search->found = member;
                *search->status = 0;
                break;
            }
        }
    }
    return *search->status;
}
}   // namespace ns_TESDataHandler_lambda_2e7a9eb9_operator_call

// @f4 0x14011ea60  shared/fileio/TESDataHandler.cpp:4582
namespace ns_TESDataHandler_lambda_b49f5b48_operator_call {
void TESQuest_InitSearchTables(void*, void*);

int TESDataHandler_lambda_b49f5b48_operator_call(void* apArg1, void* apForm)
{
    TESQuest_InitSearchTables(apForm, apForm);
    return BSContainer::Continue;
}
}   // namespace ns_TESDataHandler_lambda_b49f5b48_operator_call

// @f4 0x14011ea80  shared/fileio/TESDataHandler.cpp:4585
namespace ns_TESDataHandler_lambda_b49f5b48_helper_func_cdecl {
void TESQuest_InitSearchTables();

int TESDataHandler_lambda_b49f5b48_helper_func_cdecl()
{
    TESQuest_InitSearchTables();
    return BSContainer::Continue;
}
}   // namespace ns_TESDataHandler_lambda_b49f5b48_helper_func_cdecl

// @f4 0x14011eab0  shared/fileio/TESDataHandler.cpp:5019
namespace ns_TESDataHandler_lambda_b0b98d44_operator_call {
uint64_t TESRace_InitializeRootBehaviorGraphNames(uint64_t);

uint32_t TESDataHandler_lambda_b0b98d44_operator_call(uint64_t self, uint64_t apRace)
{
    if (apRace == 0) {
        return BSContainer::Continue;
    }
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(apRace + 0x1a);
    if (value1 != 0x11) {
        return BSContainer::Continue;
    }
    TESRace_InitializeRootBehaviorGraphNames(apRace);
    return BSContainer::Continue;
}
}   // namespace ns_TESDataHandler_lambda_b0b98d44_operator_call

// @f4 0x14011eae0  shared/fileio/TESDataHandler.cpp:5024
extern "C" {
    void TESRace_InitializeRootBehaviorGraphNames(void* param_rcx);
}

struct TESDataHandler_lambda_b0b98d44_helper_func_cdecl_Struct {
    uint8_t unk00[0x1a];
    uint8_t flag;
};

int32_t TESDataHandler_lambda_b0b98d44_helper_func_cdecl(void* apRace)
{
    if (apRace != nullptr)
    {
        TESDataHandler_lambda_b0b98d44_helper_func_cdecl_Struct* p_struct = (TESDataHandler_lambda_b0b98d44_helper_func_cdecl_Struct*)apRace;
        if (p_struct->flag == 0x11)
        {
            TESRace_InitializeRootBehaviorGraphNames(apRace);
        }
    }

    return 1;
}

// @f4 0x14011eb20  shared/fileio/TESDataHandler.cpp:5224
namespace ns_TESDataHandler_lambda_75764778_operator_call {
void TESObjectCELL_Clear3D(void*);
void TESObjectCELL_ClearWaterObjects(void*);
void TESObjectCELL_ClearReference3D(void*);
void TESObjectCELL_Detach(void*, unsigned char, int);

int TESDataHandler_lambda_75764778_operator_call(void* apArg1, void* arCell)
{
    TESObjectCELL_Detach(arCell, 1, 0);
    TESObjectCELL_ClearWaterObjects(arCell);
    TESObjectCELL_ClearReference3D(arCell);
    TESObjectCELL_Clear3D(arCell);
    return BSContainer::Continue;
}
}   // namespace ns_TESDataHandler_lambda_75764778_operator_call

// @f4 0x14011eb60  shared/fileio/TESDataHandler.cpp:5231
namespace ns_TESDataHandler_lambda_75764778_helper_func_cdecl {
void TESObjectCELL_Clear3D(void*);
void TESObjectCELL_ClearWaterObjects(void*);
void TESObjectCELL_ClearReference3D(void*);
void TESObjectCELL_Detach(void*, unsigned char, int);

int TESDataHandler_lambda_75764778_helper_func_cdecl(void* arCell)
{
    TESObjectCELL_Detach(arCell, 1, 0);
    TESObjectCELL_ClearWaterObjects(arCell);
    TESObjectCELL_ClearReference3D(arCell);
    TESObjectCELL_Clear3D(arCell);
    return BSContainer::Continue;
}
}   // namespace ns_TESDataHandler_lambda_75764778_helper_func_cdecl

// @f4 0x14011ebb0  shared/fileio/TESDataHandler.cpp:5375
namespace ns_TESDataHandler_lambda_dbd4a933_operator_call {
void TESObjectCELL_Clear3D(void*);
void TESObjectCELL_ClearWaterObjects(void*);
void TESObjectCELL_ClearReference3D(void*);
void TESObjectCELL_Detach(void*, unsigned char, int);

int TESDataHandler_lambda_dbd4a933_operator_call(void* apArg1, void* arCell)
{
    TESObjectCELL_Detach(arCell, 1, 0);
    TESObjectCELL_ClearWaterObjects(arCell);
    TESObjectCELL_ClearReference3D(arCell);
    TESObjectCELL_Clear3D(arCell);
    return BSContainer::Continue;
}
}   // namespace ns_TESDataHandler_lambda_dbd4a933_operator_call

// @f4 0x14011ebf0  shared/fileio/TESDataHandler.cpp:5382
namespace ns_TESDataHandler_lambda_dbd4a933_helper_func_cdecl {
void TESObjectCELL_Clear3D(void*);
void TESObjectCELL_ClearWaterObjects(void*);
void TESObjectCELL_ClearReference3D(void*);
void TESObjectCELL_Detach(void*, unsigned char, int);

int TESDataHandler_lambda_dbd4a933_helper_func_cdecl(void* arCell)
{
    TESObjectCELL_Detach(arCell, 1, 0);
    TESObjectCELL_ClearWaterObjects(arCell);
    TESObjectCELL_ClearReference3D(arCell);
    TESObjectCELL_Clear3D(arCell);
    return BSContainer::Continue;
}
}   // namespace ns_TESDataHandler_lambda_dbd4a933_helper_func_cdecl

// @f4 0x14011ec40  shared/fileio/TESDataHandler.cpp:5387
namespace ns_TESDataHandler_lambda_48af346b_operator_call {
extern "C" void* tes_2;
extern "C" void TESObjectCELL_AttachToWorld(void* self, void* arg);
extern "C" void TESObjectCELL_AttachModels(void* self, bool flag);

extern "C" int TESDataHandler_lambda_48af346b_operator_call(void* self, void* arCell)
{
    void* p = tes_2;
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x20);
    TESObjectCELL_AttachToWorld(arCell, q);
    TESObjectCELL_AttachModels(arCell, true);
    return BSContainer::Continue;
}
}   // namespace ns_TESDataHandler_lambda_48af346b_operator_call

// @f4 0x14011ec80  shared/fileio/TESDataHandler.cpp:5392
namespace ns_TESDataHandler_lambda_48af346b_helper_func_cdecl {
uint64_t TESObjectCELL_AttachToWorld(uint64_t, uint64_t);
uint64_t TESObjectCELL_AttachModels(uint64_t, uint8_t);

extern uint64_t tes_2;

uint32_t TESDataHandler_lambda_48af346b_helper_func_cdecl(uint64_t arCell)
{
    const uint64_t value1 = tes_2;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x20);
    TESObjectCELL_AttachToWorld(arCell, value2);
    TESObjectCELL_AttachModels(arCell, 1);
    return BSContainer::Continue;
}
}   // namespace ns_TESDataHandler_lambda_48af346b_helper_func_cdecl

// @f4 0x14011ecd0  shared/fileio/TESDataHandler.cpp:5540
namespace ns_TESDataHandler_lambda_f1eb1234_operator_call {
struct ActorProcess;

struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;

    void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
        {
            DeleteThis();
        }
    }
};

class TESFileArray;
struct Actor
{
    void* formVtable;
    TESFileArray* formOwner;
    uint32_t formFlags;
    uint32_t formId;
    uint16_t formType;
    NiRefObject handleRef;
};

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const ReferenceHandle* handle, Actor** actor);
void Actor_ForceUpdateCachedMovementType(Actor* actor);

uint32_t TESDataHandler_lambda_f1eb1234_operator_call(ActorProcess* process, const ReferenceHandle* ahActor)
{
    Actor* spactor = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ahActor, &spactor);
    Actor* actor = spactor;
    if (actor)
    {
        Actor_ForceUpdateCachedMovementType(actor);
        actor->handleRef.Release();
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESDataHandler_lambda_f1eb1234_operator_call

// @f4 0x14011ed30  shared/fileio/TESDataHandler.cpp:5544
namespace ns_TESDataHandler_lambda_f1eb1234_helper_func_cdecl {
// Resolves a weak actor handle and refreshes the cached movement type.

extern "C" {
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void* handle, void* outPointer);
void Actor_ForceUpdateCachedMovementType(void* actor);
}

struct BSPointerHandle
{
    unsigned int value;
};

struct NiPointerActor
{
    void* m_pObject;
};

// BSHandleRefObject subobject of Actor. // src: PDB 1.10.155
struct BSHandleRefObject
{
    virtual void ReleaseRef() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount; // +8
};

struct ActorObject
{
    char pad[0x20];
    BSHandleRefObject handleRefObject; // +0x20
};

__int64 TESDataHandler_lambda_f1eb1234_helper_func_cdecl(unsigned int* ahActor)
{
    BSPointerHandle handle;
    NiPointerActor spActor;
    handle.value = *ahActor;
    spActor.m_pObject = nullptr;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &spActor);

    ActorObject* actor = (ActorObject*)spActor.m_pObject;
    if (actor != nullptr)
    {
        Actor_ForceUpdateCachedMovementType(actor);
        BSHandleRefObject* refObject = &actor->handleRefObject;
        if ((_InterlockedDecrement(&refObject->m_uiRefCount) & 0x3FF) == 0)
            refObject->DeleteThis();
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESDataHandler_lambda_f1eb1234_helper_func_cdecl

// @f4 0x14011edc0  shared/fileio/TESDataHandler.cpp:7597
namespace ns_TESDataHandler_lambda_38d013ea_operator_call {
struct TESForm {
    void* vtable;
};


class TESFileArray;
struct TESObjectREFR {
    TESFileArray* vtable;
    virtual void* slot00() {}
    virtual void* GetFormComponentType() {}
    virtual void* InitializeDataComponent() {}
    virtual void* ClearDataComponent() {}
    virtual void* InitComponent() {}
    virtual void* slot05() {}
    virtual void* slot06() {}
    virtual void* InitializeData() {}
    virtual void* ClearData() {}
    virtual void* Load() {}
    virtual void* LoadPartial() {}
    virtual void* LoadEdit() {}
    virtual void* CreateDuplicateForm() {}
    virtual void* AddChange() {}
    virtual void* RemoveChange() {}
    virtual void* FindInFileFast() {}
    virtual void* CheckSaveGame() {}
    virtual void* SaveGame() {}
    virtual void* LoadGame() {}
    virtual void* InitLoadGame() {}
    virtual void* FinishLoadGame() {}
    virtual void* Revert() {}
    virtual void* InitItemImpl() {}
    virtual void* GetRevertFile() {}
    virtual void* GetDescriptionOwnerFile() {}
    virtual void* GetSavedFormType() {}
    virtual void* GetFormDetailedString() {}
    virtual void* GetKnown() {}
    virtual void* GetRandomAnim() {}
    virtual void* GetPlayable() {}
    virtual void* IsHeadingMarker() {}
    virtual void* IsHeadtrackMarker() {}
    virtual void* GetDangerous() {}
    virtual void* QHasCurrents() {}
    virtual void* GetObstacle() {}
    virtual void* QIsLODLandObject() {}
    virtual void* GetOnLocalMap() {}
    virtual void* GetMustUpdate() {}
    virtual void* SetOnLocalMap() {}
    virtual void* GetIgnoredBySandbox() {}
    virtual void* SetDelete() {}
    virtual void* SetAltered() {}
    virtual void* SaveObjectBound() {}
    virtual void* LoadObjectBound() {}
    virtual void* SavePreviewTransform() {}
    virtual void* LoadPreviewTransform() {}
    virtual void* IsBoundObject() {}
    virtual void* IsObject() {}
    virtual void* IsMagicItem() {}
    virtual void* IsWater() {}
    virtual void* slot50() {}
    virtual TESObjectREFR* IsReference_2() = 0; // slot 51 (offset 0x198)
};

// TESObjectCELL::ClearPreCalcedData  // src: PDB 1.10.155
void TESObjectCELL_ClearPreCalcedData(TESObjectCELL* aThis);

// TESObjectREFR::InvalidatesPreCalcDataForCell  // src: PDB 1.10.155
char TESObjectREFR_InvalidatesPreCalcDataForCell(TESObjectCELL* apCell, TESObjectCELL* a3);

// <lambda_38d013ea106a30b312362fc105a42149>::operator()  // src: PDB 1.10.155
void TESDataHandler_lambda_38d013ea_operator_call(TESForm* apChildForm, TESObjectCELL* apCell, TESObjectCELL* a3)
{
    if (a3 != nullptr) {
        void** vtable = (void**)apChildForm->vtable;
        void* dtr_BaseFormComponent = vtable[0];
        if (dtr_BaseFormComponent != nullptr) {
            unsigned int preCombineDate = a3->usPreCombineDate;
            if (preCombineDate != 0) {
                unsigned int v6 = *(unsigned short*)((char*)dtr_BaseFormComponent + 0x2ac);
                if (v6 == 0 || preCombineDate < v6) {
                    char v7 = 1;
                    if (apCell != nullptr) {
                        TESObjectREFR* pRef = (TESObjectREFR*)apCell;
                        TESObjectREFR* refResult = pRef->IsReference_2();
                        if (refResult != nullptr) {
                            v7 = TESObjectREFR_InvalidatesPreCalcDataForCell(apCell, a3);
                        } else {
                            v7 = (apCell->cFormType != 0x4c);
                        }
                    }
                    if (v7) {
                        TESObjectCELL_ClearPreCalcedData(a3);
                    }
                }
            }
        }
    }
}
}   // namespace ns_TESDataHandler_lambda_38d013ea_operator_call

// @f4 0x14011ee50  shared/fileio/TESDataHandler.cpp:11359
namespace ns_SortGlobArray {
class TESForm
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
    virtual void v50();
    virtual void v51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual const char* GetEditorID();
};

namespace {
// src: PC_PDB_2019 0x14011ee50
int SortGlobArray(TESForm* apFormID1, TESForm* apFormID2)
{
    const char* a = apFormID2->GetEditorID();
    const char* b = apFormID1->GetEditorID();
    int result = _stricmp(b, a);
    if (result > 0)
        return 1;
    return result < 0 ? -1 : 0;
}
}
}   // namespace ns_SortGlobArray

// @f4 0x14011eec0  shared/fileio/TESDataHandler.cpp:11365
namespace ns_SortRaceArray {
extern "C" int (__cdecl* imp_stricmp)(const char*, const char*);

struct Vtbl {
    uint8_t unk00[0x40];
    const char* (__fastcall* getString)(void* self);
};

struct Obj {
    uint8_t unk00[0x20];
    Vtbl* vtbl;
};

extern "C" int SortRaceArray(Obj* apName1, Obj* apName2)
{
    const char* a = apName2->vtbl->getString(&apName2->vtbl);
    const char* b = apName1->vtbl->getString(&apName1->vtbl);
    int cmp = imp_stricmp(b, a);
    if (cmp > 0) {
        return 1;
    }
    return cmp >= 0 ? 0 : -1;
}
}   // namespace ns_SortRaceArray

// @f4 0x14011ef40  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESDataHandler_lambda_fedb82b4_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESDataHandler_lambda_fedb82b4_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESDataHandler_lambda_fedb82b4_operator_call

// @f4 0x14011efc0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESDataHandler_lambda_aaae21d4_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESDataHandler_lambda_aaae21d4_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESDataHandler_lambda_aaae21d4_operator_call

// @f4 0x14011f040  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESDataHandler_lambda_0b23ba47_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESDataHandler_lambda_0b23ba47_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESDataHandler_lambda_0b23ba47_operator_call

// @f4 0x14011f0c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_TESDataHandler_lambda_25767eae_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESDataHandler_lambda_25767eae_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BGSCombinedCellGeometryDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_ModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_TESDataHandler_lambda_25767eae_operator_call

// @f4 0x14011f150  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESDataHandler_lambda_cdeafdc8_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESDataHandler_lambda_cdeafdc8_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESDataHandler_lambda_cdeafdc8_operator_call

// @f4 0x14011f170  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESDataHandler_lambda_cdeafdc8_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESDataHandler_lambda_cdeafdc8_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_TESDataHandler_lambda_cdeafdc8_helper_func_cdecl

// @f4 0x14011f1e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESDataHandler_lambda_611978a5_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESDataHandler_lambda_611978a5_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_TESDataHandler_lambda_611978a5_operator_call

// @f4 0x14011f230  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESDataHandler_lambda_611978a5_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESDataHandler_lambda_611978a5_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_TESDataHandler_lambda_611978a5_helper_func_cdecl

// @f4 0x14011f290  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESDataHandler_lambda_bc926776_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESDataHandler_lambda_bc926776_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESDataHandler_lambda_bc926776_operator_call

// @f4 0x14011f2e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESDataHandler_lambda_bc926776_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESDataHandler_lambda_bc926776_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESDataHandler_lambda_bc926776_helper_func_cdecl

// @f4 0x14011f360  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESDataHandler_lambda_a2657beb_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESDataHandler_lambda_a2657beb_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_ModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESDataHandler_lambda_a2657beb_operator_call

// @f4 0x14011f3b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_TESDataHandler_lambda_a2657beb_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_ModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESDataHandler_lambda_a2657beb_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_ModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSCombinedCellGeometryDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESDataHandler_lambda_a2657beb_helper_func_cdecl

// @f4 0x14011f4e0  game/ai/AIProcess.h:1441
namespace ns_TESDataHandler_lambda_c108a690_operator_call {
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
}   // namespace ns_TESDataHandler_lambda_c108a690_operator_call

// @f4 0x14011f520  game/ai/AIProcess.h:1453
namespace ns_TESDataHandler_lambda_5f1dc015_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int TESDataHandler_lambda_5f1dc015_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_TESDataHandler_lambda_5f1dc015_operator_call

// @f4 0x14011f610  game/ai/AIProcess.h:1441
namespace ns_TESDataHandler_lambda_207c9681_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int TESDataHandler_lambda_207c9681_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_TESDataHandler_lambda_207c9681_operator_call

// @f4 0x14011f690  bscore/BSTArray.inl:629
namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_Add_TESWorldSpace {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_TESForm_BSTArrayHeapAllocator_Add_TESWorldSpace(PointerArray* array, void* aP0)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(aP0);
    return index;
}
}   // namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_Add_TESWorldSpace

// @f4 0x14011f6f0  bscore/bstarrayalg.h:351
namespace ns_AddUnique_unsigned_int_BSScrapArrayAllocator {
// src: PC_PDB_2019 0x14011f6f0
// Shared/FileIO/TESDataHandler.cpp


template <class T, class Allocator>
class BSTArray
{
public:
    Allocator allocator;    // 0x00
    BSTArrayBase base;      // after the allocator
};

typedef BSTArray<unsigned int, BSScrapArrayAllocator> UIntScrapArray;

template <class T, class Allocator>
uint32_t FindIndex(BSTArray<T, Allocator> const& arArray, T const& arValue)
{
    uint32_t index = uint32_t(-1);
    for (uint32_t i = 0; i < arArray.base.size && index == uint32_t(-1); ++i)
    {
        if (static_cast<T*>(arArray.allocator.data)[i] == arValue)
            index = i;
    }
    return index;
}

template <class T, class Allocator>
uint32_t AppendValue(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    BSTArrayAllocatorFunctor<Allocator> allocator(&arArray.allocator);
    uint32_t index = arArray.base.AddUninitialized(allocator, arArray.allocator.capacity, sizeof(T));
    if (index != uint32_t(-1))
    {
        T* pEntry = static_cast<T*>(arArray.allocator.data) + index;
        if (pEntry)
            *pEntry = arValue;
    }
    return index;
}

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, T const& arValue)
{
    uint32_t index = FindIndex(arArray, arValue);
    if (index == uint32_t(-1))
        index = AppendValue(arArray, arValue);
    return index;
}

template unsigned int AddUnique<unsigned int, BSScrapArrayAllocator>(
    UIntScrapArray& arArray, unsigned int const& arValue);
}   // namespace ns_AddUnique_unsigned_int_BSScrapArrayAllocator

// @f4 0x14011f7a0  bscore/bstarrayalg.h:351
namespace ns_AddUnique_TESFile_BSScrapArrayAllocator {
// The array allocator that hands out blocks from a scrap heap.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    ScrapHeap* scrapHeap;      // 0x00
    void* items;          // 0x08
    uint32_t capacity;    // 0x10
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapArrayAllocatorFunctor;

// One script functor the array keeps.  src: reasoned name
class ScriptFunctor;

// The array of script functors whose storage comes from a scrap heap.  src: reasoned name
class FunctorArray : public BSScrapArrayAllocator {
public:
    BSTArrayBase base;    // 0x18

    inline uint32_t Find(ScriptFunctor* const& entry) const
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (static_cast<ScriptFunctor**>(items)[index] == entry)
                found = index;
        }
        return found;
    }

    inline uint32_t Append(ScriptFunctor* const& entry)
    {
        ScrapArrayAllocatorFunctor allocator(this);
        uint32_t index = base.AddUninitialized(allocator, capacity, sizeof(ScriptFunctor*));
        if (index != UINT32_MAX)
        {
            ScriptFunctor** slot = static_cast<ScriptFunctor**>(items) + index;
            if (slot)
                *slot = entry;
        }
        return index;
    }
};

uint32_t AddUnique_TESFile_BSScrapArrayAllocator(FunctorArray* arArray, ScriptFunctor* const& arValue)
{
    uint32_t found = arArray->Find(arValue);
    if (found == UINT32_MAX)
        found = arArray->Append(arValue);
    return found;
}
}   // namespace ns_AddUnique_TESFile_BSScrapArrayAllocator

// @f4 0x14011f850  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_TESForm_int {

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, F&, unsigned, unsigned);

typedef TESForm* ItemPtr;
typedef int ItemOrder(TESForm*, TESForm*);

// src: PC_PDB_2019 0x14011f850
template <>
unsigned ArrayPartitionRecursive<ItemPtr, ItemOrder, BSTArrayHeapAllocator>(
    BSTArray<ItemPtr,BSTArrayHeapAllocator>& arArray, ItemOrder& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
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
}   // namespace ns_ArrayPartitionRecursive_TESForm_int

// @f4 0x14011f940  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_TESForm_int {
unsigned int ArrayPartitionRecursive_TESForm_int(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_TESForm_int(SortedRange* arArray, void* arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    while (aiLowIndex < aiHighIndex) {
        unsigned int split = ArrayPartitionRecursive_TESForm_int(arArray, arFunctor, aiLowIndex, aiHighIndex);
        if (split != 0) {
            ArrayQuickSortRecursive_TESForm_int(arArray, arFunctor, aiLowIndex, split - 1);
        }
        if (split >= arArray->count - 1) {
            break;
        }
        aiLowIndex = split + 1;
    }
}
}   // namespace ns_ArrayQuickSortRecursive_TESForm_int

// @f4 0x14011f9d0  bscore/bstarrayalg.h:137
namespace ns_ClearArray_TESForm_BSTArrayHeapAllocator {
// ClearArray_TESForm_BSTArrayHeapAllocator: deletes every item an array points to; then, when the array has a buffer, empties it and, when asked,
// also gives the buffer back. The items are a private polymorphic stand-in; the array uses the shared include/ types.

class TESForm
{
public:
    virtual ~TESForm();
};

struct ItemArray
{
    TESForm** begin() { return base.size == 0 ? 0 : static_cast<TESForm**>(allocator.data); }
    TESForm** end() { return base.size == 0 ? 0 : static_cast<TESForm**>(allocator.data) + base.size; }

    void ClearArray_TESForm_BSTArrayHeapAllocator(bool release);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ItemArray::ClearArray_TESForm_BSTArrayHeapAllocator(bool abFreeMemory)
{
    for (TESForm* item : *this)
        delete item;
    if (allocator.data)
    {
        if (abFreeMemory)
            allocator.Deallocate();
        base.size = 0;
    }
}
}   // namespace ns_ClearArray_TESForm_BSTArrayHeapAllocator

// @f4 0x14011fd90  bscore/bstarrayalg.h:197
namespace ns_Find_ArrayEqualFunctor_BSScrapArrayAllocator {
// Linear search of a dynamic array for a 32-bit key, returning its index or -1.
// The array sits after one leading pointer-sized member of the owning class.
// src: reasoned name (shape found on 530 template instantiations)

struct Prefix {
    uint64_t unknown0;
};

struct Arr : Prefix, BSTArrayHeapAllocator, BSTArrayBase {};

int Find_ArrayEqualFunctor_BSScrapArrayAllocator(const Arr* arArray, const uint32_t* arValue, uint32_t aiStartIndex)
{
    int index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (((const uint32_t*)arArray->data)[i] == *arValue)
            index = i;
    }
    return index;
}
}   // namespace ns_Find_ArrayEqualFunctor_BSScrapArrayAllocator

// @f4 0x14011fde0  bscore/bstarrayalg.h:220
uint32_t Find_unsigned_int_BSScrapArrayAllocator_unsigned_int(uint8_t* arr, const uint32_t* key)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 0x18);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint32_t* buf = *reinterpret_cast<const uint32_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}

// @f4 0x14011fe30  bscore/bstarrayalg.h:197
namespace ns_Find_BGSHotloadCompletedEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSHotloadCompletedEvent;  // BSTEventSink<BGSHotloadCompletedEvent>

// BSTArray<BSTEventSink<BGSHotloadCompletedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSHotloadCompletedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSHotloadCompletedEvent>*, BSTEventSink<BGSHotloadCompletedEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSHotloadCompletedEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSHotloadCompletedEvent* a, const BSTEventSinkBGSHotloadCompletedEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_BGSHotloadCompletedEvent_ArrayEqualFunctor(BSTEventSinkBGSHotloadCompletedEventPtrArray& arArray, BSTEventSinkBGSHotloadCompletedEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkBGSHotloadCompletedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSHotloadCompletedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSHotloadCompletedEvent_ArrayEqualFunctor

// @f4 0x14011fe80  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_BGSHotloadCompletedEvent {
struct BSTEventSinkBGSHotloadCompletedEvent;  // BSTEventSink<BGSHotloadCompletedEvent>

// BSTArray<BSTEventSink<BGSHotloadCompletedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSHotloadCompletedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_BGSHotloadCompletedEvent(BSTEventSinkBGSHotloadCompletedEventPtrArray& arArray, BSTEventSinkBGSHotloadCompletedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSHotloadCompletedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_BGSHotloadCompletedEvent

// @f4 0x14011fed0  bscore/bstarrayalg.h:197
namespace ns_Find_TESDataHandlerPostBuildFileListEvent_ArrayEqualFunctor {
struct BSTEventSinkTESDataHandlerPostBuildFileListEvent;  // BSTEventSink<TESDataHandlerPostBuildFileListEvent>

// BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESDataHandlerPostBuildFileListEvent>*, BSTEventSink<TESDataHandlerPostBuildFileListEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESDataHandlerPostBuildFileListEventEqualFunctor {
    bool operator()(const BSTEventSinkTESDataHandlerPostBuildFileListEvent* a, const BSTEventSinkTESDataHandlerPostBuildFileListEvent* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESDataHandlerPostBuildFileListEvent_ArrayEqualFunctor(BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray& arArray, BSTEventSinkTESDataHandlerPostBuildFileListEvent*& arValue, uint32_t aiStartIndex, BSTEventSinkTESDataHandlerPostBuildFileListEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESDataHandlerPostBuildFileListEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESDataHandlerPostBuildFileListEvent_ArrayEqualFunctor

// @f4 0x14011ff20  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_TESDataHandlerPostBuildFileListEvent {
struct BSTEventSinkTESDataHandlerPostBuildFileListEvent;  // BSTEventSink<TESDataHandlerPostBuildFileListEvent>

// BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_TESDataHandlerPostBuildFileListEvent(BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray& arArray, BSTEventSinkTESDataHandlerPostBuildFileListEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESDataHandlerPostBuildFileListEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_TESDataHandlerPostBuildFileListEvent

// @f4 0x14011ff70  bscore/bstarrayalg.h:197
int32_t Find_NavMesh_BSScrapArrayAllocator(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}

// @f4 0x14011ffc0  bscore/bstarrayalg.h:220
// Find_NavMesh_BSScrapArrayAllocator_NavMesh: qword-key linear search, implicit start=0; address-unique stand-in (L11/L45).
struct ArrQword {
    void* vptr;
    void* data;
    uint32_t capacity;
    uint32_t reserved14;
    uint32_t size;
};

int Find_NavMesh_BSScrapArrayAllocator_NavMesh(const ArrQword* self, const uint64_t* key) {
    int index = -1;
    for (uint32_t i = 0; i < self->size && index == -1; ++i)
        if (((const uint64_t*)self->data)[i] == *key) index = i;
    return index;
}

// @f4 0x140120010  bscore/bstarrayalg.h:197
int32_t Find_TESFile_BSScrapArrayAllocator(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}

// @f4 0x140120060  bscore/bstarrayalg.h:197
namespace ns_Find_TESFile_ArrayEqualFunctor {
struct TESFile;  // TESFile

// BSTArray<TESFile*, BSTArrayHeapAllocator>
struct TESFilePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<TESFile*, TESFile*>: tells whether two items are the same.
struct TESFileEqualFunctor {
    bool operator()(const TESFile* a, const TESFile* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESFile_ArrayEqualFunctor(TESFilePtrArray& arArray, TESFile*& arValue, uint32_t aiStartIndex, TESFileEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<TESFile**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESFile_ArrayEqualFunctor

// @f4 0x1401200b0  bscore/bstarrayalg.h:220
struct PointerTable
{
    void* allocator;
    const void** entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

uint32_t Find_TESFile_BSScrapArrayAllocator_TESFile(const PointerTable* table, const void* const& key)
{
    const uint32_t count = table->count;
    uint32_t found = uint32_t(-1);
    for (uint32_t index = 0; index < count; ++index)
    {
        if (found != uint32_t(-1))
        {
            break;
        }
        if (table->entries[index] == key)
        {
            found = index;
        }
    }
    return found;
}

// @f4 0x140120100  bscore/bstarrayalg.h:197
int32_t Find_TESForm_BSScrapArrayAllocator(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}

// @f4 0x140120150  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_TESWorldSpace(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x1401201a0  bscore/bstarrayalg.h:197
namespace ns_Find_TESDataHandler {
struct TESForm;  // TESForm

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<TESForm*, TESForm*>: tells whether two items are the same.
struct TESFormEqualFunctor {
    bool operator()(const TESForm* a, const TESForm* b) const { return a == b; }
};

// Find<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item from start on that equal() matches with key, or -1.
uint32_t Find_TESDataHandler(TESFormPtrArray& arArray, TESForm*& arValue, uint32_t aiStartIndex, TESFormEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = aiStartIndex; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<TESForm**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESDataHandler

// @f4 0x1401201f0  bscore/bstarrayalg.h:220
namespace ns_Find_TESForm_BSTArrayHeapAllocator_TESWorldSpace {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_TESForm_BSTArrayHeapAllocator_TESWorldSpace(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESForm_BSTArrayHeapAllocator_TESWorldSpace

// @f4 0x140120240  bscore/bstarrayalg.h:220
namespace ns_Find_TESForm_BSTArrayHeapAllocator_TESForm_TESDataHandler {
struct TESForm;  // TESForm

// BSTArray<TESForm*, BSTArrayHeapAllocator>
struct TESFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_TESForm_BSTArrayHeapAllocator_TESForm_TESDataHandler(TESFormPtrArray& arArray, TESForm*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<TESForm**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_TESForm_BSTArrayHeapAllocator_TESForm_TESDataHandler

// @f4 0x140120290  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_TESForm_ArrayElementDeleter {
class TESForm
{
public:
    virtual void unknown000(int value);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    TESForm** begin() const { return empty() ? 0 : data; }
    TESForm** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_ForEach_TESForm_ArrayElementDeleter();

    TESForm** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach_TESForm_ArrayElementDeleter()
{
    for (TESForm* item : *this)
    {
        if (item != 0)
            item->unknown000(1);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_TESForm_ArrayElementDeleter

// @f4 0x1401202f0  bscore/BSTArray.h:676
namespace ns_BSTArray_BGSDefaultObject_BSTArrayHeapAllocator_ForEach_FormAdder {
class Item;
class ItemProcessor;

extern "C" void TESDataHandler_AddFormToDataHandler(ItemProcessor* processor, Item* item);

extern ItemProcessor* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

class ItemList
{
public:
    uint32_t BSTArray_BGSDefaultObject_BSTArrayHeapAllocator_ForEach_FormAdder();

    Item** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ItemList::BSTArray_BGSDefaultObject_BSTArrayHeapAllocator_ForEach_FormAdder()
{
    Item** begin = count == 0 ? 0 : items;
    Item** end = count == 0 ? 0 : items + count;
    for (; begin != end; ++begin)
    {
        TESDataHandler_AddFormToDataHandler(BSTSingletonSDMBase_pinstanceS_TESDataHandler, *begin);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_BGSDefaultObject_BSTArrayHeapAllocator_ForEach_FormAdder

// @f4 0x140120350  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_158d6047 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_d079204d_lambda_106cba1f(void* element, void* first, void* second);

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_158d6047(PointerList* list, MatchContext* functor) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_d079204d_lambda_106cba1f(element, functor->first, functor->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_158d6047

// @f4 0x1401203d0  bscore/BSTArray.h:700
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_39c10eae {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int TESDataHandler_lambda_39c10eae_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_39c10eae(ElementList* list, void* functor)
{
    int result = 1;
    for (void*& element : *list) {
        result = TESDataHandler_lambda_39c10eae_operator_call(functor, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ForEach_lambda_39c10eae

// @f4 0x140120440  bscore/BSTArray.h:712
namespace ns_BSTArray_TESFile_BSTArrayHeapAllocator_ForEach_lambda_ad328526 {
class TESFile {
public:
    uint32_t fileState[0x32c / sizeof(uint32_t)];
    uint32_t recordCount;
};

enum class FileOpenMode : uint32_t { Read = 0 };

bool TESFile_OpenTES(TESFile* file, FileOpenMode mode, bool temporary);
extern uint32_t iTotalForms;

namespace BSContainer {
enum ForEachResult { kContinue = 1 };
}

struct PluginFileArray : BSTArrayHeapAllocator, BSTArrayBase {
    class ConstIterator {
    public:
        explicit ConstIterator(TESFile* const* item) : current(item) {}
        TESFile* const& operator*() const { return *current; }
        bool operator!=(const ConstIterator& other) const { return current != other.current; }
        void operator++() { ++current; }

    private:
        TESFile* const* current;
    };

    ConstIterator begin() const
    {
        return ConstIterator(size == 0 ? 0 : static_cast<TESFile* const*>(data));
    }

    ConstIterator end() const
    {
        return ConstIterator(size == 0 ? 0 : static_cast<TESFile* const*>(data) + size);
    }
};

BSContainer::ForEachResult BSTArray_TESFile_BSTArrayHeapAllocator_ForEach_lambda_ad328526(const PluginFileArray& plugins)
{
    for (TESFile* const& entry : plugins) {
        TESFile* file = entry;
        if (TESFile_OpenTES(file, FileOpenMode::Read, false))
            iTotalForms += file->recordCount;
    }
    return BSContainer::kContinue;
}
}   // namespace ns_BSTArray_TESFile_BSTArrayHeapAllocator_ForEach_lambda_ad328526

// @f4 0x1401204b0  bscore/BSTArray.h:712
namespace ns_BSTArray_TESFile_BSTArrayHeapAllocator_ForEach_lambda_cdd53177 {
// A file record; only the filename field at offset 0x70 is used here.
// src: PDB 1.10.155
struct TESFile
{
    char pad0[0x70];
    char m_Filename[8];
};

// src: PDB 1.10.155
extern "C" bool TESFile_IsCompiledFile(TESFile* file);
// src: PDB 1.10.155
extern "C" bool TESFile_GetCompileIndex(TESFile* file);
// src: PDB 1.10.155
extern "C" bool BSGameDataSystemUtility_IsDLCMasterOrCCFile(const void* filename);

// The array of files being walked. src: PDB 1.10.155
struct FileArray
{
    TESFile** pBuffer;
    char pad0[8];
    uint32_t iSize;
};

// The functor's captured flag. src: PDB 1.10.155
struct CheckModsFunctor
{
    bool* bmodded;
};

// BSTArray<TESFile*, BSTArrayHeapAllocator>::ForEach for the
// CheckModsLoaded lambda. src: PDB 1.10.155
int BSTArray_TESFile_BSTArrayHeapAllocator_ForEach_lambda_cdd53177(FileArray* self, CheckModsFunctor* functor)
{
    TESFile** pBuffer;
    TESFile** end;
    if (self->iSize == 0)
        pBuffer = nullptr;
    else
        pBuffer = self->pBuffer;
    if (self->iSize == 0)
        end = nullptr;
    else
        end = self->pBuffer + self->iSize;
    if (pBuffer != end)
    {
        int result;
        do
        {
            TESFile* file = *pBuffer;
            if (file != nullptr && TESFile_IsCompiledFile(file) && TESFile_GetCompileIndex(file)
                && !BSGameDataSystemUtility_IsDLCMasterOrCCFile(&file->m_Filename))
            {
                *functor->bmodded = true;
            }
            result = (*functor->bmodded == false);
            if (result != 1)
                break;
            ++pBuffer;
        } while (pBuffer != end);
        return result;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_TESFile_BSTArrayHeapAllocator_ForEach_lambda_cdd53177

// @f4 0x140120570  bscore/BSTArray.h:712
namespace ns_BSTArray_TESFile_BSTArrayHeapAllocator_ForEach_lambda_ea7eb199 {
class Item;

extern "C" void TESFile_RemoveFromOwnedIDMap(Item* item);
extern "C" void TESFile_ClearCompileIndex(Item* item);

class ItemContainer
{
public:
    uint32_t BSTArray_TESFile_BSTArrayHeapAllocator_ForEach_lambda_ea7eb199();

    Item** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ItemContainer::BSTArray_TESFile_BSTArrayHeapAllocator_ForEach_lambda_ea7eb199()
{
    Item** current = count == 0 ? 0 : items;
    Item** end = count == 0 ? 0 : items + count;
    for (; current != end; ++current)
    {
        Item* item = *current;
        if (item != 0)
        {
            TESFile_RemoveFromOwnedIDMap(item);
            TESFile_ClearCompileIndex(item);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_TESFile_BSTArrayHeapAllocator_ForEach_lambda_ea7eb199

// @f4 0x140120680  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_BarterFindFunctor {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t m_uiHandle;
};

// A handle to a reference of a given class.
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    bool operator==(const BSPointerHandle& akOther) const { return this->m_uiHandle == akOther.m_uiHandle; }
    bool operator!=(const BSPointerHandle& akOther) const { return this->m_uiHandle != akOther.m_uiHandle; }
};

class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// The handle that stands for no reference.
extern const ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;

class TESBoundObject;

class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();

    char unk00[0xE0];
    TESBoundObject* pBaseObject;
};

class ExtraDataList {
public:
    ObjectRefHandle GetOriginalReference() const;
};

// The items of one kind in an inventory: the object and a chain of stacks.
class BGSInventoryItem {
public:
    struct Stack {
        uint64_t unk00;
        uint64_t unk08;
        Stack* pNextStack;
        ExtraDataList* pExtra;
    };

    TESBoundObject* pObject;
    Stack* pStackData;
};

namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue
};
}

// Looks for the inventory item that came from a given reference.
class BarterFindFunctor {
public:
    // The first original reference recorded on the item's stacks; it is also kept in the functor.
    ObjectRefHandle FindOriginal(const BGSInventoryItem& arItem)
    {
        BGSInventoryItem::Stack* pStack = arItem.pStackData;
        do {
            if (!pStack) {
                break;
            }
            m_hOriginal = pStack->pExtra->GetOriginalReference();
            pStack = pStack->pNextStack;
        } while (m_hOriginal == BSUntypedPointerHandle_21_5_hNull);
        return m_hOriginal;
    }

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem)
    {
        m_bFound = arItem.pObject == m_pRef->pBaseObject && FindOriginal(arItem) == m_pRef->GetHandle();
        return m_bFound ? BSContainer::kStop : BSContainer::kContinue;
    }

    TESObjectREFR* m_pRef;
    bool m_bFound;
    ObjectRefHandle m_hOriginal;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T* begin() const { return size == 0 ? 0 : static_cast<const T*>(this->data); }
    const T* end() const { return size == 0 ? 0 : static_cast<const T*>(this->data) + size; }

    // src: PC_PDB_2019 0x140120680
    template <class Functor>
    BSContainer::ForEachResult ForEach(Functor& functor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        const T* pIter = begin();
        const T* pEnd = end();
        while (pIter != pEnd) {
            eResult = functor(*pIter);
            if (eResult != BSContainer::kContinue) {
                break;
            }
            ++pIter;
        }
        return eResult;
    }
};

template BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<BarterFindFunctor>(BarterFindFunctor&) const;
}   // namespace ns_BSTArray_ForEach_BarterFindFunctor

// @f4 0x140120750  shared/misc/BGSInventoryList.h:147
namespace ns_BGSInventoryList_ForEach_BarterFindFunctor {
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

    void BGSInventoryList_ForEach_BarterFindFunctor(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_BarterFindFunctor(void* items, void* argument) throw();

// Run BSTArray_ForEach_BarterFindFunctor on the items under the read lock.
void BGSInventoryList::BGSInventoryList_ForEach_BarterFindFunctor(void* arFunctor)
{
    ReadLockGuard guard(&lock);
    BSTArray_ForEach_BarterFindFunctor(items, arFunctor);
}
}   // namespace ns_BGSInventoryList_ForEach_BarterFindFunctor

// @f4 0x1401207a0  shared/misc/GridCell.h:118
namespace ns_GridCellArray_ForEachAttachedCell_ObstacleAdder {
struct TESObjectCELL
{
    uint8_t formHeader[0x44];
    uint8_t cCellState;
};

struct GridCellArray
{
    TESObjectCELL*** rows;
    void* storage;
    uint32_t iDimension;
    uint32_t ForEachAttachedCell(void* context, TESObjectCELL* selected);
};

TESObjectCELL** GridCellArray_Get(GridCellArray* matrix, uint32_t row, uint32_t column);
void TESObjectCELL_AddObstaclesAndDoors(TESObjectCELL* form);

uint32_t GridCellArray::ForEachAttachedCell(void* arFunctor, TESObjectCELL* apStartCell)
{
    for (uint32_t row = 0; row < iDimension; ++row)
    {
        for (uint32_t column = 0; column < iDimension; ++column)
        {
            TESObjectCELL* form = *GridCellArray_Get(this, row, column);
            if (form && form->cCellState == 8)
            {
                if (!apStartCell)
                {
                    TESObjectCELL_AddObstaclesAndDoors(form);
                }
                else if (apStartCell == form)
                {
                    apStartCell = 0;
                    TESObjectCELL_AddObstaclesAndDoors(form);
                }
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_ObstacleAdder

// @f4 0x140120830  shared/misc/GridCell.h:118
namespace ns_GridCellArray_ForEachAttachedCell_ObstacleRemover {
// GridCellArray_ForEachAttachedCell_ObstacleRemover: walks every cell of a square grid, column by column, and hands each occupant of kind 8 to
// TESObjectCELL_RemoveObstaclesAndDoors. When a start occupant is given, the walk begins at it (the occupants before it are passed over).
// Always returns 1; the second argument is not used. The grid and its occupants are private stand-ins in own words.

struct TESObjectCELL
{
    uint8_t unknown000[0x44];
    uint8_t cCellState;
};

struct GridCellArray
{
    uint8_t unknown000[0x10];
    uint32_t iDimension;
    uint32_t ForEachAttachedCell(void* context, TESObjectCELL* start);
};

TESObjectCELL** GridCellArray_Get(GridCellArray* grid, uint32_t column, uint32_t row);
void TESObjectCELL_RemoveObstaclesAndDoors(TESObjectCELL* occupant);

uint32_t GridCellArray::ForEachAttachedCell(void* arFunctor, TESObjectCELL* apStartCell)
{
    for (uint32_t column = 0; column < iDimension; ++column)
    {
        for (uint32_t row = 0; row < iDimension; ++row)
        {
            TESObjectCELL* occupant = *GridCellArray_Get(this, column, row);
            if (occupant && occupant->cCellState == 8)
            {
                if (apStartCell)
                {
                    if (apStartCell != occupant)
                        continue;
                    apStartCell = 0;
                }
                TESObjectCELL_RemoveObstaclesAndDoors(occupant);
            }
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_ObstacleRemover

// @f4 0x1401208c0  shared/misc/GridCell.h:118
namespace ns_GridCellArray_ForEachAttachedCell_lambda_48af346b {
extern uint64_t tes_2;
uint64_t GridCellArray_Get(uint64_t, uint32_t, uint32_t);
void TESObjectCELL_AttachToWorld(uint64_t, uint64_t);
void TESObjectCELL_AttachModels(uint64_t, uint8_t);

uint64_t GridCellArray_ForEachAttachedCell_lambda_48af346b(int64_t self,uint64_t arFunctor,int64_t apStartCell)

{
  int64_t value1;
  uint32_t iDimension2;
  int64_t *get;
  uint32_t index2;
  uint32_t index;

  iDimension2 = ((fields::GridCellArray *)self)->iDimension;
  index = 0;
  if (iDimension2 != 0) {
    do {
      index2 = 0;
      if (iDimension2 != 0) {
        do {
          get = (int64_t *)GridCellArray_Get((uint64_t)(self),(uint32_t)(index),(uint32_t)(index2));
          value1 = *get;
          if ((value1 != 0) && (*(char *)(value1 + 0x44) == '\b')) {
            if (apStartCell != 0) {
              if (apStartCell != value1) goto finish;
              apStartCell = 0;
            }
            TESObjectCELL_AttachToWorld((uint64_t)(value1),(uint64_t)(*(uint64_t *)(tes_2 + 0x20)));
            TESObjectCELL_AttachModels((uint64_t)(value1),(uint8_t)(1));
          }
finish:
          index2 = index2 + 1;
        } while (index2 < ((fields::GridCellArray *)self)->iDimension);
      }
      iDimension2 = ((fields::GridCellArray *)self)->iDimension;
      index = index + 1;
    } while (index < iDimension2);
  }
  return BSContainer::Continue;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_lambda_48af346b

// @f4 0x140120980  shared/misc/GridCell.h:118
namespace ns_GridCellArray_ForEachAttachedCell_lambda_75764778 {
uint64_t GridCellArray_Get(uint64_t, uint32_t, uint32_t);
void TESObjectCELL_Detach(uint64_t, uint8_t, uint64_t);
void TESObjectCELL_ClearWaterObjects(uint64_t);
void TESObjectCELL_ClearReference3D(uint64_t);
void TESObjectCELL_Clear3D(uint64_t);

uint64_t GridCellArray_ForEachAttachedCell_lambda_75764778(int64_t self,uint64_t arFunctor,int64_t apStartCell)

{
  int64_t value1;
  uint32_t iDimension2;
  int64_t *get;
  uint32_t index2;
  uint32_t index;

  iDimension2 = ((fields::GridCellArray *)self)->iDimension;
  index = 0;
  if (iDimension2 != 0) {
    do {
      index2 = 0;
      if (iDimension2 != 0) {
        do {
          get = (int64_t *)GridCellArray_Get((uint64_t)(self),(uint32_t)(index),(uint32_t)(index2));
          value1 = *get;
          if ((value1 != 0) && (*(char *)(value1 + 0x44) == '\b')) {
            if (apStartCell != 0) {
              if (apStartCell != value1) goto finish;
              apStartCell = 0;
            }
            TESObjectCELL_Detach((uint64_t)(value1),(uint8_t)(1),(uint64_t)(0));
            TESObjectCELL_ClearWaterObjects((uint64_t)(value1));
            TESObjectCELL_ClearReference3D((uint64_t)(value1));
            TESObjectCELL_Clear3D((uint64_t)(value1));
          }
finish:
          index2 = index2 + 1;
        } while (index2 < ((fields::GridCellArray *)self)->iDimension);
      }
      iDimension2 = ((fields::GridCellArray *)self)->iDimension;
      index = index + 1;
    } while (index < iDimension2);
  }
  return BSContainer::Continue;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_lambda_75764778

// @f4 0x140120a40  shared/misc/GridCell.h:118
namespace ns_GridCellArray_ForEachAttachedCell_lambda_dbd4a933 {
uint64_t GridCellArray_Get(uint64_t, uint32_t, uint32_t);
void TESObjectCELL_Detach(uint64_t, uint8_t, uint64_t);
void TESObjectCELL_ClearWaterObjects(uint64_t);
void TESObjectCELL_ClearReference3D(uint64_t);
void TESObjectCELL_Clear3D(uint64_t);

uint64_t GridCellArray_ForEachAttachedCell_lambda_dbd4a933(int64_t self,uint64_t arFunctor,int64_t apStartCell)

{
  int64_t value1;
  uint32_t iDimension2;
  int64_t *get;
  uint32_t index2;
  uint32_t index;

  iDimension2 = ((fields::GridCellArray *)self)->iDimension;
  index = 0;
  if (iDimension2 != 0) {
    do {
      index2 = 0;
      if (iDimension2 != 0) {
        do {
          get = (int64_t *)GridCellArray_Get((uint64_t)(self),(uint32_t)(index),(uint32_t)(index2));
          value1 = *get;
          if ((value1 != 0) && (*(char *)(value1 + 0x44) == '\b')) {
            if (apStartCell != 0) {
              if (apStartCell != value1) goto finish;
              apStartCell = 0;
            }
            TESObjectCELL_Detach((uint64_t)(value1),(uint8_t)(1),(uint64_t)(0));
            TESObjectCELL_ClearWaterObjects((uint64_t)(value1));
            TESObjectCELL_ClearReference3D((uint64_t)(value1));
            TESObjectCELL_Clear3D((uint64_t)(value1));
          }
finish:
          index2 = index2 + 1;
        } while (index2 < ((fields::GridCellArray *)self)->iDimension);
      }
      iDimension2 = ((fields::GridCellArray *)self)->iDimension;
      index = index + 1;
    } while (index < iDimension2);
  }
  return BSContainer::Continue;
}
}   // namespace ns_GridCellArray_ForEachAttachedCell_lambda_dbd4a933

// @f4 0x140120b00  shared/formcomponents/BGSMod_Container.h:208
namespace ns_BGSMod_Container_ForEachAttachment_lambda_f8d35099 {
struct TableEntry {
    uint64_t unk00;
    uint64_t unk08;
};

int TESDataHandler_lambda_f8d35099_operator_call(void* context, TableEntry* entry);

int BGSMod_Container_ForEachAttachment_lambda_f8d35099(RecordTable* table, void* arFunctor)
{
    uint32_t index = 0;
    uint32_t count = 0;
    TableEntry* entries = 0;

    uint8_t* payload = table->payload;
    if (payload != 0)
    {
        uint8_t* trailer = payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 2; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 4;
                    entries = (TableEntry*)(payload + offset);
                    count &= 0xfffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    entries = 0;
    count = 0;

scan:
    int result = 1;
    do
    {
        if (index >= count)
            break;
        result = TESDataHandler_lambda_f8d35099_operator_call(arFunctor, &entries[index]);
        ++index;
    } while (result == 1);
    return result;
}
}   // namespace ns_BGSMod_Container_ForEachAttachment_lambda_f8d35099

// @f4 0x140120bb0  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_d079204d_lambda_106cba1f {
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
    ItemArray ParentSlotA;
    uint32_t uiFlags;
    uint32_t field_3c;
    Key* pConditionActorValue;

    bool IsNotFlagged() const { return ((~(uiFlags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_d079204d_lambda_106cba1f(BGSEquipSlot* list, void* arCheckSlotFunctor, Key** arFunctor)
{
    if (list->ParentSlotA.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (BGSEquipSlot* item : list->ParentSlotA) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_d079204d_lambda_106cba1f(item, arCheckSlotFunctor, arFunctor);
                if (result != 1)
                    break;
            }
            return result;
        }
        return BSContainer::Continue;
    }
    return list->pConditionActorValue != *reinterpret_cast<Key**>(*arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_d079204d_lambda_106cba1f

// @f4 0x140120c80  shared/fileio/TESDataHandler.h:570
namespace ns_TESDataHandler_ForEachCompiledFileInLoadOrder_lambda_e042c936 {
struct TESFile;

// src: RTTI (class name)
class TESDataHandler
{
public:
	uint8_t ConstructObjectList(TESFile* file, bool flag);
};

struct LoadContext
{
	TESDataHandler* handler;
	bool* flag;
};

bool TESFile_IsCompiledFile(TESFile* file);

class FileOwner
{
public:
	char pad[0xfa8];
	TESFile* activeFile;                     // 0xfa8
	BSSimpleList<TESFile*> files;            // 0xfb0

	int TESDataHandler_ForEachCompiledFileInLoadOrder_lambda_e042c936(LoadContext* context);
};

int FileOwner::TESDataHandler_ForEachCompiledFileInLoadOrder_lambda_e042c936(LoadContext* arFunc)
{
	BSSimpleList<TESFile*>* node = &files;
	while (node && (node->m_pkNext || node->m_item)) {
		TESFile* file = node->m_item;
		node = node->m_pkNext;
		if (TESFile_IsCompiledFile(file) && file != activeFile) {
			arFunc->handler->ConstructObjectList(file, *arFunc->flag);
			*arFunc->flag = false;
		}
	}
	if (activeFile) {
		arFunc->handler->ConstructObjectList(activeFile, *arFunc->flag);
		*arFunc->flag = false;
	}
	return BSContainer::Continue;
}
}   // namespace ns_TESDataHandler_ForEachCompiledFileInLoadOrder_lambda_e042c936

// @f4 0x140120e30  shared/tesforms/gameplay/BGSDefaultObject.h:32
namespace ns_BGSDefaultObject_ForEachDefaultObject_FormAdder {
struct Object;

struct ObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    bool empty() const { return base.size == 0; }
    Object** begin() const { return empty() ? 0 : static_cast<Object**>(allocator.data); }
    Object** end() const { return empty() ? 0 : static_cast<Object**>(allocator.data) + base.size; }
};

struct Manager;
extern ObjectArray* BGSDefaultObject_pAllObjectsA;
extern Manager* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
void TESDataHandler_AddFormToDataHandler(Manager* manager, Object* object);

void BGSDefaultObject_ForEachDefaultObject_FormAdder()
{
    if (BGSDefaultObject_pAllObjectsA) {
        Object** begin = BGSDefaultObject_pAllObjectsA->begin();
        Object** end = BGSDefaultObject_pAllObjectsA->end();
        for (Object** entry = begin; entry != end; ++entry) {
            TESDataHandler_AddFormToDataHandler(BSTSingletonSDMBase_pinstanceS_TESDataHandler, *entry);
        }
    }
}
}   // namespace ns_BGSDefaultObject_ForEachDefaultObject_FormAdder

// @f4 0x140120ea0  shared/misc/BGSInventoryItem.h:274
namespace ns_BGSInventoryItem_ForEachExtraList_BarterFindFunctor {
struct ListedObject;

// Link of a singly linked object list.
struct Stack
{
    uint8_t headerData[0x10];
    Stack* spNextStack;       // 0x10
    ListedObject* spExtra;   // 0x18
};

// Object list: its first link at 0x08.
class TESBoundObject;
struct BGSInventoryItem
{
    TESBoundObject* pObject;
    Stack* spStackData;  // 0x08

    int BGSInventoryItem_ForEachExtraList_BarterFindFunctor(struct BarterFindFunctor* result);
};

// Receives the handle found for an object.
struct BarterFindFunctor
{
    uint8_t headerData[0xc];
    uint32_t hOriginalRef;  // 0x0c
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

const uint32_t* ExtraDataList_GetOriginalReference(ListedObject* object, uint32_t* handle);

// Stores the first valid handle among the objects; returns 1 when none was found.
int BGSInventoryItem::BGSInventoryItem_ForEachExtraList_BarterFindFunctor(BarterFindFunctor* arFunctor)
{
    int keepLooking = 1;
    for (Stack* node = spStackData; keepLooking == 1 && node; node = node->spNextStack)
    {
        uint32_t handle;
        arFunctor->hOriginalRef = *ExtraDataList_GetOriginalReference(node->spExtra, &handle);
        keepLooking = arFunctor->hOriginalRef == BSUntypedPointerHandle_21_5_hNull;
    }
    return keepLooking;
}
}   // namespace ns_BGSInventoryItem_ForEachExtraList_BarterFindFunctor

// @f4 0x140120ef0  shared/fileio/TESFile.h:836
namespace ns_TESFileCollection_ForEachFile_lambda_ad328526 {
struct TESFileCollection {
    uint8_t unknown000[0x18];
    uint8_t unknown018;
    int ForEachFile(void* value);
};

int BSTArray_TESFile_BSTArrayHeapAllocator_ForEach_lambda_ad328526(void* object, void* value);

int TESFileCollection::ForEachFile(void* arFunc)
{
    int result = BSTArray_TESFile_BSTArrayHeapAllocator_ForEach_lambda_ad328526(this, arFunc);
    if (result == 1)
        result = BSTArray_TESFile_BSTArrayHeapAllocator_ForEach_lambda_ad328526(&unknown018, arFunc);
    return result;
}
}   // namespace ns_TESFileCollection_ForEachFile_lambda_ad328526

// @f4 0x140120f30  shared/fileio/TESFile.h:836
namespace ns_TESFileCollection_ForEachFile_lambda_cdd53177 {
    struct TESFileCollection { uint8_t unknown0[0x18]; void* f18;
    void ForEachFile(void* b);
};
int BSTArray_TESFile_BSTArrayHeapAllocator_ForEach_lambda_cdd53177(void* a, void* b);
// Queries the object, and on a positive result queries its sub-slot.
void TESFileCollection::ForEachFile(void* arFunc)
{
    if (BSTArray_TESFile_BSTArrayHeapAllocator_ForEach_lambda_cdd53177(this, arFunc) == 1)
        BSTArray_TESFile_BSTArrayHeapAllocator_ForEach_lambda_cdd53177(&f18, arFunc);
}
}   // namespace ns_TESFileCollection_ForEachFile_lambda_cdd53177

// @f4 0x140120f70  shared/fileio/TESFile.h:836
namespace ns_TESFileCollection_ForEachFile_lambda_ea7eb199 {
class Object;
class TESFileCollection;

void TESFile_RemoveFromOwnedIDMap(Object* object);
void TESFile_ClearCompileIndex(Object* object);
bool TESFileCollection_ForEachSmallFile_lambda_ea7eb199(TESFileCollection* holder, Object* context);

// An engine dynamic array holding object pointers.
struct ObjectPointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    Object** begin();
    Object** end();
};

inline Object** ObjectPointerArray::begin() { if (!size) return 0; return static_cast<Object**>(data); }
inline Object** ObjectPointerArray::end() { if (!size) return 0; return static_cast<Object**>(data) + size; }

// Holds the arrays of live and pending objects.
class TESFileCollection {
public:
    ObjectPointerArray active;   // 0x00
    ObjectPointerArray SmallFileA;  // 0x18

    bool TESFileCollection_ForEachFile_lambda_ea7eb199(Object* context);
};

// Retires every live object, then the pending ones.
bool TESFileCollection::TESFileCollection_ForEachFile_lambda_ea7eb199(Object* arFunc)
{
    Object** first = active.begin();
    Object** last = active.end();
    for (Object** it = first; it != last; ++it) {
        Object* object = *it;
        if (object) {
            TESFile_RemoveFromOwnedIDMap(object);
            TESFile_ClearCompileIndex(object);
        }
    }
    return TESFileCollection_ForEachSmallFile_lambda_ea7eb199(this, arFunc);
}
}   // namespace ns_TESFileCollection_ForEachFile_lambda_ea7eb199

// @f4 0x140121000  shared/fileio/TESDataHandler.h:384
namespace ns_TESDataHandler_ForEachFormOfType_TESForm_InitItemFunctor {

void TESForm_InitItem(TESForm* form);

class BSTFormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    TESForm** begin() const { return empty() ? 0 : static_cast<TESForm**>(data); }
    TESForm** end() const { return empty() ? 0 : static_cast<TESForm**>(data) + size; }
};

class TESDataHandler {
public:
    void ForEachFormOfType(int32_t formType);

    uint64_t unk00;
    uint64_t pSinksA_pBuffer;
    BSTFormArray unk10;
    BSTFormArray unk28;
    BSTFormArray unk40;
    uint64_t unk58;
    uint64_t pObjectList;
    BSTFormArray formArrays[159];
};

void TESDataHandler::ForEachFormOfType(int32_t aeType)
{
    BSTFormArray& forms = formArrays[aeType];
    for (TESForm* form : forms) {
        if (form) {
            TESForm_InitItem(form);
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_TESForm_InitItemFunctor

// @f4 0x140121060  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_2e7a9eb9 {

int TESDataHandler_lambda_2e7a9eb9_operator_call(void* visitor, TESForm* form);

// An engine array of form pointers: the heap block, then the element count.  src: modding community (layout)
class BSTFormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    TESForm** begin() const { return empty() ? 0 : static_cast<TESForm**>(data); }
    TESForm** end() const { return empty() ? 0 : static_cast<TESForm**>(data) + size; }
};

// The game's form tables, one array per form type from offset 0x68.  src: modding community (layout)
class TESDataHandler {
public:
    void ForEachFormOfType(int32_t formType, void* visitor);

    uint64_t unk00;
    uint64_t pSinksA_pBuffer;
    BSTFormArray unk10;
    BSTFormArray unk28;
    BSTFormArray unk40;
    uint64_t unk58;
    uint64_t pObjectList;
    BSTFormArray formArrays[159];
};

// Hands every form of one type to the visitor until it returns 0.  src: reasoned name
void TESDataHandler::ForEachFormOfType(int32_t aeType, void* arFunc)
{
    BSTFormArray& forms = formArrays[aeType];
    for (TESForm* form : forms) {
        if (form && !TESDataHandler_lambda_2e7a9eb9_operator_call(arFunc, form)) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_2e7a9eb9

// @f4 0x1401210d0  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_2676b183 {

void BGSScene_CopyInheritedPhasesAndActions(TESForm* form);

class BSTFormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    TESForm** begin() const { return empty() ? 0 : static_cast<TESForm**>(data); }
    TESForm** end() const { return empty() ? 0 : static_cast<TESForm**>(data) + size; }
};

class TESDataHandler {
public:
    void ForEachFormOfType(int32_t formType);

    uint64_t unk00;
    uint64_t pSinksA_pBuffer;
    BSTFormArray unk10;
    BSTFormArray unk28;
    BSTFormArray unk40;
    uint64_t unk58;
    uint64_t pObjectList;
    BSTFormArray formArrays[159];
};

void TESDataHandler::ForEachFormOfType(int32_t aeType)
{
    BSTFormArray& forms = formArrays[aeType];
    for (TESForm* form : forms) {
        if (form) {
            BGSScene_CopyInheritedPhasesAndActions(form);
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_2676b183

// @f4 0x140121130  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_b0b98d44 {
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

// A form.  src: RTTI; layout src: modding community (TESForm, form type at +0x1a)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t formType;
};

// A race.  src: RTTI
class TESRace : public TESForm {
public:
    // TESRace::InitializeRootBehaviorGraphNames  // src: modding community (Buffout 4 PDB)
    void InitializeRootBehaviorGraphNames();
};

// Form types.  src: modding community (CommonLibF4 ENUM_FORM_ID values)
enum ENUM_FORM_ID {
    kRACE = 0x11
};

// The game's form tables.  src: RTTI; layout src: reasoned (one array of forms per form type at +0x68)
class TESDataHandler {
public:
    // TESDataHandler::ForEachFormOfType<_lambda_b0b98d4494840ff10f6dcd650f0df788_>  // src: modding community
    // (Buffout 4 PDB)
    template <class F>
    void TESDataHandler_ForEachFormOfType_lambda_b0b98d44(ENUM_FORM_ID type, F& functor);

    uint8_t pad00[0x68];
    BSTArray<TESForm*, BSTArrayHeapAllocator> formArrays[0x9f];
};

// _lambda_b0b98d4494840ff10f6dcd650f0df788_: sets up the behavior graph names of each race (its type has no name in
// C++).
struct InitRacesB0b98d44 {
    BSContainer::ForEachResult operator()(TESForm* form)
    {
        if (form && form->formType == kRACE) {
            static_cast<TESRace*>(form)->InitializeRootBehaviorGraphNames();
        }
        return BSContainer::kContinue;
    }
};

// Calls the lambda on each form of one type until it says to stop.
template <>
void TESDataHandler::TESDataHandler_ForEachFormOfType_lambda_b0b98d44<InitRacesB0b98d44>(ENUM_FORM_ID type, InitRacesB0b98d44& functor)
{
    for (TESForm*& form : formArrays[type]) {
        if (functor(form) != BSContainer::kContinue) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_b0b98d44

// @f4 0x140121190  shared/fileio/TESDataHandler.h:413
namespace ns_TESDataHandler_ForEachFormOfType_lambda_b49f5b48 {

void TESQuest_InitSearchTables(TESForm* form);

class BSTFormArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    TESForm** begin() const { return empty() ? 0 : static_cast<TESForm**>(data); }
    TESForm** end() const { return empty() ? 0 : static_cast<TESForm**>(data) + size; }
};

class TESDataHandler {
public:
    void ForEachFormOfType(int32_t formType);

    uint64_t unk00;
    uint64_t pSinksA_pBuffer;
    BSTFormArray unk10;
    BSTFormArray unk28;
    BSTFormArray unk40;
    uint64_t unk58;
    uint64_t pObjectList;
    BSTFormArray formArrays[159];
};

void TESDataHandler::ForEachFormOfType(int32_t aeType)
{
    BSTFormArray& forms = formArrays[aeType];
    for (TESForm* form : forms) {
        if (form) {
            TESQuest_InitSearchTables(form);
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_b49f5b48

// @f4 0x1401211f0  shared/tesforms/world/TESObjectREFR.h:1004
namespace ns_TESObjectREFR_ForEachInventoryItem_BarterFindFunctor {
struct EventSource;
struct EventManager;


// Shared pending-item storage guarded by its own lock.
struct BGSInventoryList
{
    uint8_t headerData[0x58];
    uint8_t list[0x20];  // 0x58
    BSReadWriteLock RWLock;       // 0x78
};

struct TESObjectREFR
{
    uint8_t headerData[0xf8];
    BGSInventoryList* pInventoryList;  // 0xf8
    void ForEachInventoryItem(QueuedItem* item, bool silent);
};

// The event handed to the manager when there is no pending storage.
struct ItemEvent
{
    EventSource* source;
    QueuedItem* item;
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
void BSTArray_ForEach_BarterFindFunctor(ItemList* list, QueuedItem* item);
EventManager* TESObjectREFR_HasContainer();
EventSource* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_b1ab4beb(EventManager* manager, ItemEvent* event);

// Queues item on the owner's pending storage, or reports it to the event manager when there is none.
void TESObjectREFR::ForEachInventoryItem(QueuedItem* arFunctor, bool abSkipIfOriginalContainer)
{
    BGSInventoryList* pending = pInventoryList;
    if (pending)
    {
        BSReadWriteLock* lock = &pending->RWLock;
        BSReadWriteLock_LockForRead(lock);
        BSTArray_ForEach_BarterFindFunctor(reinterpret_cast<ItemList*>(pending->list), arFunctor);
        if (lock)  // auto-lock release: unlocks only a lock it holds
            BSReadWriteLock_UnlockRead(lock);
    }
    else if (!abSkipIfOriginalContainer)
    {
        EventManager* manager = TESObjectREFR_HasContainer();
        if (manager)
        {
            ItemEvent event = { BGSInventoryItem_GetScratchItem(), arFunctor };
            TESContainer_ForEachContainerObject_lambda_b1ab4beb(manager, &event);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_BarterFindFunctor

// @f4 0x140121280  shared/fileio/TES.h:522
namespace ns_TES_ForEachLoadedCell_ObstacleAdder {
// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, layouts)

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}


// src: PDB 1.10.155 (base, the cell states, cCellState, GetAttached, AddObstaclesAndDoors); a private stand-in until
// include/ has it
class TESObjectCELL : public TESForm
{
public:
    enum CELL_STATE
    {
        CS_NOTLOADED = 0,
        CS_UNLOADING = 1,
        CS_LOADINGDATA = 2,
        CS_LOADING = 3,
        CS_LOADED = 4,
        CS_DETACHING = 5,
        CS_ATTACHQUEUED = 6,
        CS_ATTACHING = 7,
        CS_ATTACHED = 8
    };

    bool GetAttached() const { return cCellState == CS_ATTACHED; }
    void AddObstaclesAndDoors();

private:
    uint8_t unknown020[0x24];
    unsigned char cCellState;
};

namespace
{
// src: PDB 1.10.155 (the call operator with its parameter): adds the obstacles and doors of every loaded cell
struct ObstacleAdder
{
    BSContainer::ForEachResult operator()(TESObjectCELL& arCell) const
    {
        arCell.AddObstaclesAndDoors();
        return BSContainer::Continue;
    }
};
}

// src: PDB 1.10.155; ForEachAttachedCell's instance over ObstacleAdder has no map name and is declared under its
// placeholder
class GridCellArray
{
public:
    // GridCellArray::ForEachAttachedCell<ObstacleAdder> (src: PDB 1.10.155)
    BSContainer::ForEachResult ForEachAttachedCell(const ObstacleAdder& arFunctor, TESObjectCELL* apStartCell);
};


namespace BSResource
{
namespace Archive2
{
struct StreamOpenedEvent;
}
}

class PositionPlayerEvent;

// src: PDB 1.10.155 (bases, pGridCellA, pInteriorCell, GetSkyCell, GetInterior, ForEachLoadedCell with its
// parameters); a private stand-in until include/ has it
class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent>
{
public:
    TESObjectCELL* GetSkyCell() const;
    TESObjectCELL* GetInterior() const { return pInteriorCell; }

    template <class Func>
    BSContainer::ForEachResult ForEachLoadedCell(const Func& arFunc, TESObjectCELL* apStartCell) const;

private:
    uint8_t unknown010[0x8];
    GridCellArray* pGridCellA;
    uint8_t unknown020[0x38];
    TESObjectCELL* pInteriorCell;
    uint8_t unknown060[0xD8];
};

// tes (src: PDB 1.10.155), the game's TES instance: a global the shared map does not name, read through its
// placeholder
extern TES* tes_2;

// The instance is written as its explicit specialization; the body is the template's: the interior cell when one is
// loaded, else every attached cell of the grid and then the sky cell when it is attached, passed to the functor while
// it answers Continue.
template <>
BSContainer::ForEachResult TES::ForEachLoadedCell<ObstacleAdder>(const ObstacleAdder& arFunc,
                                                                  TESObjectCELL* apStartCell) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* pinterior = tes_2->GetInterior();
    if (pinterior)
    {
        result = arFunc(*pinterior);
    }
    else
    {
        result = pGridCellA->ForEachAttachedCell(arFunc, apStartCell);
        if (result == BSContainer::Continue)
        {
            TESObjectCELL* psky = GetSkyCell();
            if (psky && psky->GetAttached())
                result = arFunc(*psky);
        }
    }
    return result;
}
}   // namespace ns_TES_ForEachLoadedCell_ObstacleAdder

// @f4 0x140121300  shared/fileio/TES.h:522
namespace ns_TES_ForEachLoadedCell_ObstacleRemover {
// src: PDB 1.10.155 (function name; class, base, member, method, parameter and enumerator names, layouts)

// src: PDB 1.10.155 (enumerators)
namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}


// src: PDB 1.10.155 (base, the cell states, cCellState, GetAttached, RemoveObstaclesAndDoors); a private stand-in until
// include/ has it
class TESObjectCELL : public TESForm
{
public:
    enum CELL_STATE
    {
        CS_NOTLOADED = 0,
        CS_UNLOADING = 1,
        CS_LOADINGDATA = 2,
        CS_LOADING = 3,
        CS_LOADED = 4,
        CS_DETACHING = 5,
        CS_ATTACHQUEUED = 6,
        CS_ATTACHING = 7,
        CS_ATTACHED = 8
    };

    bool GetAttached() const { return cCellState == CS_ATTACHED; }
    void RemoveObstaclesAndDoors();

private:
    uint8_t unknown020[0x24];
    unsigned char cCellState;
};

namespace
{
// src: PDB 1.10.155 (the call operator with its parameter): removes the obstacles and doors of every loaded cell
struct ObstacleRemover
{
    BSContainer::ForEachResult operator()(TESObjectCELL& arCell) const
    {
        arCell.RemoveObstaclesAndDoors();
        return BSContainer::Continue;
    }
};
}

// src: PDB 1.10.155; ForEachAttachedCell's instance over ObstacleRemover has no map name and is declared under its
// placeholder
class GridCellArray
{
public:
    // GridCellArray::ForEachAttachedCell<ObstacleRemover> (src: PDB 1.10.155)
    BSContainer::ForEachResult ForEachAttachedCell(const ObstacleRemover& arFunctor, TESObjectCELL* apStartCell);
};


namespace BSResource
{
namespace Archive2
{
struct StreamOpenedEvent;
}
}

class PositionPlayerEvent;

// src: PDB 1.10.155 (bases, pGridCellA, pInteriorCell, GetSkyCell, GetInterior, ForEachLoadedCell with its
// parameters); a private stand-in until include/ has it
class TES : public BSTEventSink<BSResource::Archive2::StreamOpenedEvent>, public BSTEventSink<PositionPlayerEvent>
{
public:
    TESObjectCELL* GetSkyCell() const;
    TESObjectCELL* GetInterior() const { return pInteriorCell; }

    template <class Func>
    BSContainer::ForEachResult ForEachLoadedCell(const Func& arFunc, TESObjectCELL* apStartCell) const;

private:
    uint8_t unknown010[0x8];
    GridCellArray* pGridCellA;
    uint8_t unknown020[0x38];
    TESObjectCELL* pInteriorCell;
    uint8_t unknown060[0xD8];
};

// tes (src: PDB 1.10.155), the game's TES instance: a global the shared map does not name, read through its
// placeholder
extern TES* tes_2;

// The instance is written as its explicit specialization; the body is the template's: the interior cell when one is
// loaded, else every attached cell of the grid and then the sky cell when it is attached, passed to the functor while
// it answers Continue.
template <>
BSContainer::ForEachResult TES::ForEachLoadedCell<ObstacleRemover>(const ObstacleRemover& arFunc,
                                                                    TESObjectCELL* apStartCell) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* pinterior = tes_2->GetInterior();
    if (pinterior)
    {
        result = arFunc(*pinterior);
    }
    else
    {
        result = pGridCellA->ForEachAttachedCell(arFunc, apStartCell);
        if (result == BSContainer::Continue)
        {
            TESObjectCELL* psky = GetSkyCell();
            if (psky && psky->GetAttached())
                result = arFunc(*psky);
        }
    }
    return result;
}
}   // namespace ns_TES_ForEachLoadedCell_ObstacleRemover

// @f4 0x140121380  shared/fileio/TES.h:522
namespace ns_TES_ForEachLoadedCell_lambda_48af346b {
struct GridDistantArray;
struct NiDirectionalLight;
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
class Lambda48af346b { public: BSContainer::ForEachResult TESDataHandler_lambda_48af346b_operator_call(TESObjectCELL* apCell) const; };
typedef Lambda48af346b LoadedRefFunc;
using BSContainer::ForEachResult;
class GridCellArray {
public:
    ForEachResult ForEachAttachedCell(LoadedRefFunc const& arFunc);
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
    template<class F> ForEachResult ForEachLoadedCell(const F& arFunc, TESObjectCELL* apStartCell) const;
};

extern TES* tes_2;

static __forceinline ForEachResult VisitCell(TESObjectCELL* apCell)
{
    apCell->AttachToWorld(tes_2->pObjRoot);
    apCell->AttachModels(true);
    return BSContainer::kContinue;
}

// src: PC_PDB_2019 0x140121380
template<> ForEachResult TES::ForEachLoadedCell(const LoadedRefFunc& arFunc, TESObjectCELL* apStartCell) const
{
    ForEachResult result;
    if (TESObjectCELL* interior = tes_2->pInteriorCell) {
        result = VisitCell(interior);
    } else {
        ForEachResult r = pGridCellA->ForEachAttachedCell(arFunc);
        result = r;
        if (r == BSContainer::kContinue) {
            TESObjectCELL* sky = GetSkyCell();
            if (sky && sky->cCellState == 8) {
                result = arFunc.TESDataHandler_lambda_48af346b_operator_call(sky);
            }
        }
    }
    return result;
}
}   // namespace ns_TES_ForEachLoadedCell_lambda_48af346b

// @f4 0x140121430  shared/fileio/TES.h:522
namespace ns_TES_ForEachLoadedCell_lambda_75764778 {
// addr: 0x1401214e0

namespace BSContainer
{
enum ForEachResult { kStop = 0, kContinue = 1 };
}

class TESObjectCELL
{
public:
    void TESObjectCELL_Detach(bool abFull, bool abQueued);
    void TESObjectCELL_ClearWaterObjects();
    void TESObjectCELL_ClearReference3D();
    void TESObjectCELL_Clear3D();
    bool IsAttached() const { return cCellState == 8; }

    char pad00[0x44];
    uint8_t cCellState;
};

struct LoadedCellLambda
{
    BSContainer::ForEachResult operator()(TESObjectCELL* apCell) const
    {
        apCell->TESObjectCELL_Detach(true, false);   // Detach
        apCell->TESObjectCELL_ClearWaterObjects();   // ClearWaterObjects
        apCell->TESObjectCELL_ClearReference3D();   // ClearReference3D
        apCell->TESObjectCELL_Clear3D();   // Clear3D
        return BSContainer::kContinue;
    }
};

class LocalGridCellArray;
BSContainer::ForEachResult GridCellArray_ForEachAttachedCell_lambda_75764778(LocalGridCellArray* apGrid, const LoadedCellLambda& arFunc);   // GridCellArray::ForEachAttachedCell
BSContainer::ForEachResult TESDataHandler_lambda_75764778_operator_call(const LoadedCellLambda& arFunc, TESObjectCELL* apCell);   // lambda call operator

class TES
{
public:
    TESObjectCELL* TES_GetSkyCell() const;   // GetSkyCell
    BSContainer::ForEachResult TES_ForEachLoadedCell_lambda_75764778(const LoadedCellLambda& arFunc, TESObjectCELL* apStartCell) const;

    char pad00[0x18];
    LocalGridCellArray* pGridCellA;
    char pad20[0x58 - 0x20];
    TESObjectCELL* pInteriorCell;
};

extern TES* tes_2;

// src: public PC_PDB_2019 0x1401214e0 TES::ForEachLoadedCell
BSContainer::ForEachResult TES::TES_ForEachLoadedCell_lambda_75764778(const LoadedCellLambda& arFunc, TESObjectCELL* apStartCell) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* cell = tes_2->pInteriorCell;
    if (cell)
        result = arFunc(cell);
    else
    {
        result = GridCellArray_ForEachAttachedCell_lambda_75764778(pGridCellA, arFunc);
        if (result == BSContainer::kContinue)
        {
            cell = TES_GetSkyCell();
            if (cell && cell->IsAttached())
                result = TESDataHandler_lambda_75764778_operator_call(arFunc, cell);
        }
    }
    return result;
}
}   // namespace ns_TES_ForEachLoadedCell_lambda_75764778

// @f4 0x1401214e0  shared/fileio/TES.h:522
namespace ns_TES_ForEachLoadedCell_lambda_dbd4a933 {
// addr: 0x1401214e0

namespace BSContainer
{
enum ForEachResult { kStop = 0, kContinue = 1 };
}

class TESObjectCELL
{
public:
    void TESObjectCELL_Detach(bool abFull, bool abQueued);
    void TESObjectCELL_ClearWaterObjects();
    void TESObjectCELL_ClearReference3D();
    void TESObjectCELL_Clear3D();
    bool IsAttached() const { return cCellState == 8; }

    char pad00[0x44];
    uint8_t cCellState;
};

struct LoadedCellLambda
{
    BSContainer::ForEachResult operator()(TESObjectCELL* apCell) const
    {
        apCell->TESObjectCELL_Detach(true, false);   // Detach
        apCell->TESObjectCELL_ClearWaterObjects();   // ClearWaterObjects
        apCell->TESObjectCELL_ClearReference3D();   // ClearReference3D
        apCell->TESObjectCELL_Clear3D();   // Clear3D
        return BSContainer::kContinue;
    }
};

class LocalGridCellArray;
BSContainer::ForEachResult GridCellArray_ForEachAttachedCell_lambda_dbd4a933(LocalGridCellArray* apGrid, const LoadedCellLambda& arFunc);   // GridCellArray::ForEachAttachedCell
BSContainer::ForEachResult TESDataHandler_lambda_dbd4a933_operator_call(const LoadedCellLambda& arFunc, TESObjectCELL* apCell);   // lambda call operator

class TES
{
public:
    TESObjectCELL* TES_GetSkyCell() const;   // GetSkyCell
    BSContainer::ForEachResult TES_ForEachLoadedCell_lambda_dbd4a933(const LoadedCellLambda& arFunc, TESObjectCELL* apStartCell) const;

    char pad00[0x18];
    LocalGridCellArray* pGridCellA;
    char pad20[0x58 - 0x20];
    TESObjectCELL* pInteriorCell;
};

extern TES* tes_2;

// src: public PC_PDB_2019 0x1401214e0 TES::ForEachLoadedCell
BSContainer::ForEachResult TES::TES_ForEachLoadedCell_lambda_dbd4a933(const LoadedCellLambda& arFunc, TESObjectCELL* apStartCell) const
{
    BSContainer::ForEachResult result;
    TESObjectCELL* cell = tes_2->pInteriorCell;
    if (cell)
        result = arFunc(cell);
    else
    {
        result = GridCellArray_ForEachAttachedCell_lambda_dbd4a933(pGridCellA, arFunc);
        if (result == BSContainer::kContinue)
        {
            cell = TES_GetSkyCell();
            if (cell && cell->IsAttached())
                result = TESDataHandler_lambda_dbd4a933_operator_call(arFunc, cell);
        }
    }
    return result;
}
}   // namespace ns_TES_ForEachLoadedCell_lambda_dbd4a933

// @f4 0x1401215b0  shared/fileio/TESFile.h:822
namespace ns_TESFileCollection_ForEachNormalFile_lambda_ea7eb199 {
struct RegisteredObject;

struct TESFileCollection
{
    RegisteredObject** FileA_pBuffer;
    uint32_t FileA_iAllocSize;
    uint32_t allocatorFlags;
    uint32_t FileA_iSize;

    RegisteredObject** GetIterator(uint32_t index) const
    {
        RegisteredObject** entry = 0;
        if (FileA_iSize)
        {
            entry = FileA_pBuffer + index;
        }
        return entry;
    }
    uint32_t ForEachNormalFile() const;
};

void TESFile_RemoveFromOwnedIDMap(RegisteredObject* object);
void TESFile_ClearCompileIndex(RegisteredObject* object);

uint32_t TESFileCollection::ForEachNormalFile() const
{
    RegisteredObject** current = GetIterator(0);
    RegisteredObject** end = GetIterator(FileA_iSize);
    for (; current != end; ++current)
    {
        if (RegisteredObject* object = *current)
        {
            TESFile_RemoveFromOwnedIDMap(object);
            TESFile_ClearCompileIndex(object);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESFileCollection_ForEachNormalFile_lambda_ea7eb199

// @f4 0x140121620  shared/tesforms/character/BGSBodyPartData.h:75
namespace ns_BGSBodyPartData_ForEachPart_lambda_79303b83 {
// BGSBodyPartData::ForEachPart functor walks the 26 body parts and invokes a
// callback on every form in the matching weapon-form array.  // src: PC_PDB_2019 0x140121620

class ActorValueInfo;
struct BGSBodyPart {
    char reserved[0x100];
    ActorValueInfo* pData;
};

struct BGSBodyPartData {
    char reserved[0x58];
    BGSBodyPart* pPartArray[26];
};

struct BodyPartFunctor {
    const char* psearch;
    void* allmatchA;
    unsigned __int64 pneededweap;
    int* eresult;
    void** dataHandlerRef;
};

struct FormArray {
    void* pBuffer;
    char reserved[8];
    unsigned int iSize;

    void** data() const { return (void**)pBuffer; }
    unsigned int size() const { return iSize; }
};

struct TESDataHandler {
    char reserved[0xc08];
    FormArray forms;
};

struct StackForm {
    void* vftable;
    void* sourceFiles;
    unsigned __int64 formFlags;
    unsigned __int64 inGameFlags;
};

extern "C" {
const char* BSFixedString_QString(void* part);
char* BSstristr_BGSModelMaterialSwap(const char* text, const char* substr);
int TESDataHandler_lambda_2e7a9eb9_operator_call(StackForm* form, void* match);
}

void BGSBodyPartData_ForEachPart_lambda_79303b83(BGSBodyPartData* thisPtr, const BodyPartFunctor& arFunctor)
{
    bool keepGoing = true;
    unsigned int index = 0;
    BGSBodyPart** partCursor = &thisPtr->pPartArray[0];

    do
    {
        if (!keepGoing)
            break;

        BGSBodyPart* part = *partCursor;
        if (part != nullptr)
        {
            if (BSFixedString_QString(part) != nullptr)
            {
                if (BSstristr_BGSModelMaterialSwap(BSFixedString_QString(part), arFunctor.psearch) != nullptr &&
                    part->pData != nullptr)
                {
                    void* allmatchA = arFunctor.allmatchA;
                    StackForm form;
                    form.vftable = part;
                    form.sourceFiles = allmatchA;
                    form.formFlags = arFunctor.pneededweap;
                    form.inGameFlags = (unsigned __int64)arFunctor.eresult;

                    TESDataHandler* handler = *(TESDataHandler**)arFunctor.dataHandlerRef;
                    unsigned int count = handler->forms.size();
                    void** buffer = count == 0 ? nullptr : handler->forms.data();
                    void** end = count == 0 ? nullptr : handler->forms.data() + count;
                    for (void** it = buffer; it != end; ++it)
                    {
                        if (*it != nullptr && TESDataHandler_lambda_2e7a9eb9_operator_call(&form, *it) == 0)
                            break;
                    }
                }
            }
            keepGoing = *arFunctor.eresult == BSContainer::Continue;
        }
        ++index;
        ++partCursor;
    } while (index < 26);
}
}   // namespace ns_BGSBodyPartData_ForEachPart_lambda_79303b83

// @f4 0x140121740  shared/tesforms/world/TESObjectCELL.h:780
namespace ns_TESObjectCELL_ForEachReference_lambda_4760523d {
// addr: 0x140121740
// src: public symbol PC_PDB_2019 0x140121740
// TESObjectCELL::ForEachReference instantiated for a lambda in TESDataHandler.cpp: walks the references
// backwards under the cell lock, recording whether a door leads to an attached cell.

class TESObjectCELL;
struct DoorLambda;

class LocalDoorTeleportData
{
public:
    TESObjectCELL* DoorTeleportData_GetTeleportCell() throw();   // DoorTeleportData::GetTeleportCell
};

class LocalTESObjectREFR
{
public:
    LocalDoorTeleportData* TESObjectREFR_GetTeleport() const throw();   // TESObjectREFR::GetTeleport
};

template <class T>
struct ReferenceArray
{
    T* pData;
    uint32_t uiCapacity;
    uint32_t uiPad;
    uint32_t uiSize;
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class TESObjectCELL
{
public:
    bool IsAttached() const { return cCellState == 8; }

    BSContainer::ForEachResult TESObjectCELL_ForEachReference_lambda_4760523d(const DoorLambda& aFunc);

    char pad00[0x44];
    unsigned char cCellState;
    char pad45[0x70 - 0x45];
    ReferenceArray<LocalTESObjectREFR*> references;
    char pad88[0xC0 - 0x88];
    BSSpinLock spinLock;
};

struct DoorLambda
{
    bool& rbFound;

    BSContainer::ForEachResult operator()(LocalTESObjectREFR* apRef) const
    {
        if (apRef)
        {
            LocalDoorTeleportData* pTeleport = apRef->TESObjectREFR_GetTeleport();
            if (pTeleport)
            {
                rbFound = pTeleport->DoorTeleportData_GetTeleportCell() && pTeleport->DoorTeleportData_GetTeleportCell()->IsAttached();
            }
        }
        return rbFound == false ? BSContainer::kContinue : BSContainer::kStop;
    }
};

BSContainer::ForEachResult TESObjectCELL::TESObjectCELL_ForEachReference_lambda_4760523d(const DoorLambda& aFunc)
{
    BSAutoLock<BSSpinLock> kLock(spinLock);
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (int i = (int)references.uiSize - 1; i >= 0 && eResult == BSContainer::kContinue; --i)
        eResult = aFunc(references.pData[i]);
    return eResult;
}
}   // namespace ns_TESObjectCELL_ForEachReference_lambda_4760523d

// @f4 0x140121860  shared/fileio/TESFile.h:829
namespace ns_TESFileCollection_ForEachSmallFile_lambda_ea7eb199 {
// addr: 0x140121860
// src: reasoned from BSTArray layout and callee signatures

extern "C" void TESFile_RemoveFromOwnedIDMap(void* file);
extern "C" void TESFile_ClearCompileIndex(void* file);

struct PtrArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    bool empty() const { return base.size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

struct TESFileCollection
{
    PtrArray FileA;
    PtrArray smallFiles;

    int TESFileCollection_ForEachSmallFile_lambda_ea7eb199() const;
};

int TESFileCollection::TESFileCollection_ForEachSmallFile_lambda_ea7eb199() const
{
    void** it = smallFiles.begin();
    void** end = smallFiles.end();
    for (; it != end; ++it)
    {
        void* file = *it;
        if (file)
        {
            TESFile_RemoveFromOwnedIDMap(file);
            TESFile_ClearCompileIndex(file);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_TESFileCollection_ForEachSmallFile_lambda_ea7eb199

// @f4 0x1401218d0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_TESDataHandler {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_TESDataHandler(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	TableEntry* found = NULL;
	if (apTable)
	{
		TableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESDataHandler

// @f4 0x140121940  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_TESDataHandler_2 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BSPointerHandle_char(TableHeader* table, TableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	TableEntry* found = NULL;
	if (apTable)
	{
		TableEntry* entry = &apTable[auiHashValue & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_TESDataHandler_2

// @f4 0x140121a00  bscore/BSTScatterTable.h:342

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_Stream(HashTableHeader* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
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

// @f4 0x140121a70  bscore/BSTArray.inl:793
namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_Insert_TESTopic {
struct HeapPointerArray : BSTArrayHeapAllocator {
    BSTArrayBase count;
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void** items,
                   uint32_t capacity, uint32_t position, uint32_t itemSize);

bool BSTArray_TESForm_BSTArrayHeapAllocator_Insert_TESTopic(HeapPointerArray* array, uint32_t aiIndex, void* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    bool ok = BSTArrayBase_InsertUninitialized(&array->count, allocator, static_cast<void**>(array->data), array->capacity, aiIndex, sizeof(void*));
    if (ok) {
        void** target = static_cast<void**>(array->data) + aiIndex;
        if (target != 0)
            *target = aP0;
    }
    return ok;
}
}   // namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_Insert_TESTopic

// @f4 0x140121ae0  bscore/BSTArray.inl:793
namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_Insert_TESWorldSpace {
struct PtrArray : public BSTArrayHeapAllocator
{
    BSTArrayBase base;          // 0x10
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_TESForm_BSTArrayHeapAllocator_Insert_TESWorldSpace(PtrArray* array, uint32_t aiIndex, void* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    bool inserted = BSTArrayBase_InsertUninitialized(&array->base, functor, array->data, array->capacity, aiIndex, sizeof(void*));
    if (inserted)
        new (&((void**)array->data)[aiIndex]) (void*)(aP0);
    return inserted;
}
}   // namespace ns_BSTArray_TESForm_BSTArrayHeapAllocator_Insert_TESWorldSpace

// @f4 0x140121b50  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BGSHotloadCompletedEvent_ArrayEqualFunctor {
struct BSTEventSinkBGSHotloadCompletedEvent;  // BSTEventSink<BGSHotloadCompletedEvent>

// BSTArray<BSTEventSink<BGSHotloadCompletedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSHotloadCompletedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BGSHotloadCompletedEvent>*, BSTEventSink<BGSHotloadCompletedEvent>*>: tells whether two items are the same.
struct BSTEventSinkBGSHotloadCompletedEventEqualFunctor {
    bool operator()(const BSTEventSinkBGSHotloadCompletedEvent* a, const BSTEventSinkBGSHotloadCompletedEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_BGSHotloadCompletedEvent_ArrayEqualFunctor(BSTEventSinkBGSHotloadCompletedEventPtrArray& arArray, BSTEventSinkBGSHotloadCompletedEvent*& arValue, BSTEventSinkBGSHotloadCompletedEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkBGSHotloadCompletedEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BGSHotloadCompletedEvent_ArrayEqualFunctor

// @f4 0x140121bb0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_BGSHotloadCompletedEvent {
struct BSTEventSinkBGSHotloadCompletedEvent;  // BSTEventSink<BGSHotloadCompletedEvent>

// BSTArray<BSTEventSink<BGSHotloadCompletedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSHotloadCompletedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_BGSHotloadCompletedEvent(BSTEventSinkBGSHotloadCompletedEventPtrArray& arArray, BSTEventSinkBGSHotloadCompletedEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBGSHotloadCompletedEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_BGSHotloadCompletedEvent

// @f4 0x140121c10  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESDataHandlerPostBuildFileListEvent_ArrayEqualFunctor {
struct BSTEventSinkTESDataHandlerPostBuildFileListEvent;  // BSTEventSink<TESDataHandlerPostBuildFileListEvent>

// BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<TESDataHandlerPostBuildFileListEvent>*, BSTEventSink<TESDataHandlerPostBuildFileListEvent>*>: tells whether two items are the same.
struct BSTEventSinkTESDataHandlerPostBuildFileListEventEqualFunctor {
    bool operator()(const BSTEventSinkTESDataHandlerPostBuildFileListEvent* a, const BSTEventSinkTESDataHandlerPostBuildFileListEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESDataHandlerPostBuildFileListEvent_ArrayEqualFunctor(BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray& arArray, BSTEventSinkTESDataHandlerPostBuildFileListEvent*& arValue, BSTEventSinkTESDataHandlerPostBuildFileListEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkTESDataHandlerPostBuildFileListEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESDataHandlerPostBuildFileListEvent_ArrayEqualFunctor

// @f4 0x140121c70  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_TESDataHandlerPostBuildFileListEvent {
struct BSTEventSinkTESDataHandlerPostBuildFileListEvent;  // BSTEventSink<TESDataHandlerPostBuildFileListEvent>

// BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_TESDataHandlerPostBuildFileListEvent(BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray& arArray, BSTEventSinkTESDataHandlerPostBuildFileListEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkTESDataHandlerPostBuildFileListEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_TESDataHandlerPostBuildFileListEvent

// @f4 0x140121cd0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_TESFile {
struct TESFile;  // TESFile

// BSTArray<TESFile*, BSTArrayHeapAllocator>
struct TESFilePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<TESFile*, TESFile*>: tells whether two items are the same.
struct TESFileEqualFunctor {
    bool operator()(const TESFile* a, const TESFile* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_TESFile(TESFilePtrArray& arArray, TESFile*& arValue, TESFileEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<TESFile**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESFile

// @f4 0x140121d30  bscore/bstarrayalg.h:310
namespace ns_IsInArray_TESFile_BSTArrayHeapAllocator_TESFile {
struct TESFile;  // TESFile

// BSTArray<TESFile*, BSTArrayHeapAllocator>
struct TESFilePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_TESFile_BSTArrayHeapAllocator_TESFile(TESFilePtrArray& arArray, TESFile*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<TESFile**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_TESFile_BSTArrayHeapAllocator_TESFile

// @f4 0x140121d90  bscore/bstarrayalg.h:305
struct SearchArray
{
    uint8_t unknown000[0x8];
    void** entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

bool IsInArray_TESForm_BSScrapArrayAllocator(SearchArray* array, SearchValue* target)
{
    uint32_t count = array->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        if (array->entries[i] == target->value)
            found = (int)i;
    }
    return found != -1;
}

// @f4 0x140121df0  bscore/bstarrayalg.h:310
// A holder with a pointer array at +0x08 (BSTArray<T*> layout).
struct PointerArrayHolder {
    void* header;
    BSTArrayHeapAllocator items;
    BSTArrayBase count;

    bool Contains(void* const& item);
};

// src: reasoned name (linear search of the pointer array, true when found)
bool PointerArrayHolder::Contains(void* const& item)
{
    uint32_t size = count.size;
    int32_t index = -1;
    for (uint32_t i = 0; i < size && index == -1; ++i) {
        if (static_cast<void**>(items.data)[i] == item) {
            index = i;
        }
    }
    return index != -1;
}

// @f4 0x140121e50  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSFixedString_ArrayEqualFunctor {
// IsInArray_BSFixedString_ArrayEqualFunctor: reports whether a pointer array contains a_item.

struct PointerArray
{
    bool IsInArray_BSFixedString_ArrayEqualFunctor(void* const& a_item) const;

    void** data;
    unsigned int capacity;
    unsigned int pad0c;
    unsigned int size;
};

bool PointerArray::IsInArray_BSFixedString_ArrayEqualFunctor(void* const& arValue) const
{
    unsigned int count = size;
    int found = -1;
    for (unsigned int i = 0; i < count && found == -1; ++i) {
        if (data[i] == arValue) {
            found = i;
        }
    }
    return found != -1;
}
}   // namespace ns_IsInArray_BSFixedString_ArrayEqualFunctor

// @f4 0x140121eb0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSFixedString_BSTArrayHeapAllocator_BSFixedString {
// Element array with the engine's heap block at offset 0 and the element count at offset 0x10.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Returns whether the array holds an element equal to the key.
bool IsInArray_BSFixedString_BSTArrayHeapAllocator_BSFixedString(PointerArray* arArray, void** arValue) {
    int index = -1;
    for (uint32_t i = 0; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSFixedString_BSTArrayHeapAllocator_BSFixedString

// @f4 0x140121f10  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_uint_TESForm {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_uint_TESForm(unsigned char* table, void (*aFunctor)(void* key, void* value), bool abFreeMemory)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                aFunctor(entry, entry + 8);
                next = nullptr;
            }
        }
        if (abFreeMemory) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_uint_TESForm
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140121fd0  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_TESDataHandler {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_TESDataHandler(unsigned char* table, void (*aFunctor)(void* key, void* value), bool abFreeMemory)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 16) {
            void*& next = *reinterpret_cast<void**>(entry + 8);
            if (next) {
                aFunctor(entry, entry + 4);
                next = nullptr;
            }
        }
        if (abFreeMemory) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_TESDataHandler
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140122090  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSPointerHandle_char {
// src: modding community (BSTHashMap entry: a 32-bit key, the value, the chain link)
struct Entry
{
    uint32_t         key;   // 0x00
    uint32_t         unk04;
    uint64_t         value; // 0x08
    Entry* next;  // 0x10, NULL when the slot is free
};

void ScrapHeap_Deallocate(void* allocator, Entry* entries); // frees the entry block

// src: modding community (BSTHashMap)
struct HashMap
{
    void BSTScatterTableBase_KillTable_BSPointerHandle_char(void (*visit)(uint32_t* key, uint64_t* value), bool freeMemory);

    uint32_t         unk00;
    uint32_t         capacity; // 0x04
    uint32_t         free;     // 0x08
    uint32_t         size;     // 0x0C
    uint64_t         unk10;
    void*            allocator; // 0x18
    Entry* entries;   // 0x20
};

// clear: runs the visitor on every used entry and frees the slots (and the entry block when asked).
void HashMap::BSTScatterTableBase_KillTable_BSPointerHandle_char(void (*aFunctor)(uint32_t* key, uint64_t* value), bool abFreeMemory)
{
    Entry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                uint32_t key = entry->key;
                aFunctor(&key, &entry->value);
                entry->next = NULL;
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            ScrapHeap_Deallocate(allocator, entries);
            capacity = 0;
            entries = NULL;
        }
    }
    else
    {
        capacity = 0;
    }
    free = capacity;
    size = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSPointerHandle_char

// @f4 0x140122250  bscore/BSTScatterTable.h:962
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_BGSRelationship {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

void BSTScatterTableBase_KillTable_BGSRelationship(unsigned char* table, void (*aFunctor)(void* key, void* value), bool abFreeMemory)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                aFunctor(entry, entry + 8);
                next = nullptr;
            }
        }
        if (abFreeMemory) {
            unsigned char* storage = entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSRelationship
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140122310  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_AnimationDataCleanupEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataCleanupEvent;
Owner* BSTGlobalEvent_EventSource_AnimationDataCleanupEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_AnimationDataCleanupEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_AnimationDataCleanupEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent)
        BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent = BSTGlobalEvent_EventSource_AnimationDataCleanupEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataCleanupEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_AnimationDataCleanupEvent_Notify(&BSTSingletonSDMBase_pinstanceS_AnimationDataCleanupEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_AnimationDataCleanupEvent

// @f4 0x140122360  bscore/BSTGlobalEvent.h:86
namespace ns_BSTGlobalEvent_Notify_AnimationDataSetupEvent {
struct Pool;
struct Item;

// An object whose working part sits at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part part;
};

extern Owner* BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent;
extern Owner* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern Pool BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataSetupEvent;
Owner* BSTGlobalEvent_EventSource_AnimationDataSetupEvent_ctor(Pool* pool, Part* part);
void BSTEventSource_AnimationDataSetupEvent_Notify(Part* part, Item* item);

// Creates the global on first use, then hands it the item.
void BSTGlobalEvent_Notify_AnimationDataSetupEvent(Item* arEvent)
{
    if (!BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent)
        BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent = BSTGlobalEvent_EventSource_AnimationDataSetupEvent_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationDataSetupEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->part);
    BSTEventSource_AnimationDataSetupEvent_Notify(&BSTSingletonSDMBase_pinstanceS_AnimationDataSetupEvent->part, arEvent);
}
}   // namespace ns_BSTGlobalEvent_Notify_AnimationDataSetupEvent

// @f4 0x1401223b0  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_lambda_356f3084 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t field_00[0x18];
    QueueNode* next;
};

struct QueueSlot {
    long lock;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[32];
    long cursor;
};

struct NodeSink {
    void* target;
};

void BSResource_EntryDBBase_ReleaseEntry_BShkbHkxDB(void* target, QueueNode* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void BSResource_EntryBucketQueue_Process_lambda_356f3084(SlotRing* ring, NodeSink* aFunctor)
{
    long oldValue;
    do {
        oldValue = ring->cursor;
    } while (_InterlockedCompareExchange(&ring->cursor, (oldValue + 1) & 0x1f, oldValue) != oldValue);

    uint32_t index = oldValue;
    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&slot->lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        QueueNode* first = slot->head;
        bool found;
        if (first) {
            node = first;
            slot->head = first->next;
            first->next = 0;
            found = true;
            if (!slot->head)
                slot->tail = &slot->head;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&slot->lock, 0);
        if (!found)
            break;
        BSResource_EntryDBBase_ReleaseEntry_BShkbHkxDB(aFunctor->target, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_356f3084

// @f4 0x1401224b0  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_TESForm_int_cdecl_TESForm_TESForm_BSTArrayHeapAllocator {
uint32_t ArrayPartitionRecursive_TESForm_int(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_TESForm_int(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_TESForm_int_cdecl_TESForm_TESForm_BSTArrayHeapAllocator(CountedList* arArray, void* arFunctor) {
    uint32_t count = arArray->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_TESForm_int(arArray, arFunctor, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_TESForm_int(arArray, arFunctor, 0, found - 1);
            }
            if (found < arArray->count - 1) {
                ArrayQuickSortRecursive_TESForm_int(arArray, arFunctor, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_TESForm_int_cdecl_TESForm_TESForm_BSTArrayHeapAllocator

// @f4 0x140122530  bscore/bstarrayalg.h:409
namespace ns_RemoveFirstEqual_TESFile {
// Removes the first occurrence of an item from an array of pointers; returns whether it was there.


class Item;

// A BSTArray of item pointers; a private stand-in until include/ has the BSTArray template.
class ItemArray
{
public:
    Item** data() const { return static_cast<Item**>(allocator.data); }

    void clear()
    {
        if (data())
            items.size = 0;
    }

    bool RemoveFirstEqual_TESFile(Item* const& item);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase items;
};

bool ItemArray::RemoveFirstEqual_TESFile(Item* const& arValue)
{
    uint32_t index = static_cast<uint32_t>(-1);
    for (int32_t i = 0; static_cast<uint32_t>(i) < items.size && index == static_cast<uint32_t>(-1); ++i)
    {
        if (data()[i] == arValue)
            index = i;
    }

    if (index != static_cast<uint32_t>(-1))
    {
        if (items.size == 1)
        {
            clear();
        }
        else
        {
            items.MoveItems(data(), index, index + 1, items.size - index - 1, sizeof(Item*));
            --items.size;
        }
    }
    return index != static_cast<uint32_t>(-1);
}
}   // namespace ns_RemoveFirstEqual_TESFile

// @f4 0x1401225d0  bscore/bstarrayalg.h:417
namespace ns_RemoveFirstEqual_TESFile_BSTArrayHeapAllocator_TESFile {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_TESFile_BSTArrayHeapAllocator_TESFile(PointerArray* arArray, void** arValue)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < arArray->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (arArray->base.size == 1) {
            if (arArray->allocator.data) {
                arArray->base.size = 0;
            }
        } else {
            uint32_t count = arArray->base.size - index - 1;
            arArray->base.MoveItems(arArray->allocator.data, index, index + 1, count, sizeof(void*));
            --arArray->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_TESFile_BSTArrayHeapAllocator_TESFile

// @f4 0x140122670  bscore/bstarrayalg.h:409
namespace ns_RemoveFirstEqual_TESForm {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_TESForm(PointerArray* arArray, void** arValue)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < arArray->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (arArray->base.size == 1) {
            if (arArray->allocator.data) {
                arArray->base.size = 0;
            }
        } else {
            uint32_t count = arArray->base.size - index - 1;
            arArray->base.MoveItems(arArray->allocator.data, index, index + 1, count, sizeof(void*));
            --arArray->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_TESForm

// @f4 0x140122710  bscore/bstarrayalg.h:417
namespace ns_RemoveFirstEqual_TESForm_BSTArrayHeapAllocator_TESForm {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool RemoveFirstEqual_TESForm_BSTArrayHeapAllocator_TESForm(PointerArray* arArray, void** arValue)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < arArray->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (arArray->base.size == 1) {
            if (arArray->allocator.data) {
                arArray->base.size = 0;
            }
        } else {
            uint32_t count = arArray->base.size - index - 1;
            arArray->base.MoveItems(arArray->allocator.data, index, index + 1, count, sizeof(void*));
            --arArray->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_TESForm_BSTArrayHeapAllocator_TESForm

// @f4 0x1401227b0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_bool_NoOpPreviousValueFunctor {
struct ScatterEntry {
    uint32_t key;
    uint8_t value;
    ScatterEntry* next;

    void Set(const uint32_t& newKey, const uint8_t& newValue, ScatterEntry* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_uint_bool(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint8_t* value);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uint8_t* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_uint_bool(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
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
}   // namespace ns_BSTScatterTableKernel_SetAt_bool_NoOpPreviousValueFunctor

// @f4 0x140122920  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESDataHandler {
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;

    ScatterEntry(const uint32_t& newKey, const uint64_t& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSPointerHandle_char(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const uint64_t* value);
};

bool ScatterTable::InsertEntry(ScatterEntry* entries, uint32_t auiHashValue, const uint32_t* aKey, const uint64_t* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSPointerHandle_char(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESDataHandler

// @f4 0x140122a90  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_TESForm_NoOpPreviousValueFunctor {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry* m_next;     // 10

	ScatterEntry(const BSFixedString& a_key, void* const& a_value, ScatterEntry* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_BSFixedString_TESForm(ScatterEntry* a_entry, ScatterEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSFixedString_TESForm(ScatterEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry* Find(ScatterEntry* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSFixedString_TESForm_NoOpPreviousValueFunctor(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BSFixedString_TESForm_NoOpPreviousValueFunctor(ScatterEntry* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry* found = Find(entry, aKey);
			if (found) {
				found->m_value = aValue;
				inserted = true;
			} else {
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFixedString_TESForm(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_BSFixedString_TESForm(freeEntry, entry->m_next, aKey, aValue);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_BSFixedString_TESForm(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSFixedString_TESForm_NoOpPreviousValueFunctor

// @f4 0x140122c00  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_TESDataHandler_2 {

struct Stream {
    virtual ~Stream();
    uint32_t totalSize;
    volatile long refFlags;
};

struct StreamPtr {
    Stream* ptr;

    __forceinline void Assign(const StreamPtr& o) {
        Stream* old = ptr;
        Stream* np = o.ptr;
        if (np != old) {
            if (np) {
                long cur = np->refFlags;
                long prev;
                do {
                    prev = cur;
                    cur = _InterlockedCompareExchange(&np->refFlags, cur + 0x1000, cur);
                } while (cur != prev);
            }
            ptr = np;
            if (old) {
                long cur = old->refFlags;
                long prev;
                long nextVal;
                do {
                    prev = cur;
                    nextVal = cur - 0x1000;
                    cur = _InterlockedCompareExchange(&old->refFlags, nextVal, cur);
                } while (cur != prev);
                if ((nextVal & 0xFFFFF000) == 0) {
                    delete old;
                }
            }
        }
    }
};

struct ScatterEntry;
struct ScatterTable;

extern "C" void BSTScatterTableKernel_ConstructEntry_BSResource(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const StreamPtr* value);
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_Stream(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry {
    FixedStr key;
    StreamPtr value;
    ScatterEntry* next;
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const StreamPtr* value);
};

// src: PC_PDB_2019 0x140122c00
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const FixedStr* aKey, const StreamPtr* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            BSTScatterTableKernel_ConstructEntry_BSResource(entry, sentinel, aKey, aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    cur->value.Assign(*aValue);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_Stream(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BSResource(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BSResource(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESDataHandler_2

// @f4 0x140122dd0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_uint_bool_BSTScatterTableKernel {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_bool_NoOpPreviousValueFunctor(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_uint_bool(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_uint_bool_BSTScatterTableKernel(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_bool_NoOpPreviousValueFunctor(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_uint_bool(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_bool_BSTScatterTableKernel

// @f4 0x140122e60  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESDataHandler {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_2(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_TESDataHandler(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BSPointerHandle_char(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_TESDataHandler(Object* object, uint32_t* aKey, void* aValue, void* arPreviousValue)
{
    Key key;
    BSCRC32_GenerateCRC_2(&key, *aKey, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_TESDataHandler(object, object->field_20, value, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_BSPointerHandle_char(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESDataHandler

// @f4 0x140122ef0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_TESForm_BSTScatterTableKernel {
struct Value;

struct ScatterTable
{
    void* allocator;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    TableEntry* sentinel;
    TableEntry* entries;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableBase_Rehash_BSFixedString_TESForm(ScatterTable* table);
bool BSTScatterTableKernel_SetAt_BSFixedString_TESForm_NoOpPreviousValueFunctor(ScatterTable* table, TableEntry* entries, uint32_t hash,
                   const uint64_t* key, const Value* value, bool* inserted);

void BSTScatterTableBase_SetAtImpl_BSFixedString_TESForm_BSTScatterTableKernel(ScatterTable* table, const uint64_t& aKey, const Value& aValue, bool* arPreviousValue)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC_uint64(&computedHash, aKey, 0);
    const uint32_t hash = computedHash;
    while (!BSTScatterTableKernel_SetAt_BSFixedString_TESForm_NoOpPreviousValueFunctor(table, table->entries, hash, &aKey, &aValue, arPreviousValue))
    {
        BSTScatterTableBase_Rehash_BSFixedString_TESForm(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_TESForm_BSTScatterTableKernel

// @f4 0x140122f80  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_TESDataHandler_2 {
void BSTScatterTableBase_Rehash_Stream(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_TESDataHandler_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESDataHandler_2(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESDataHandler_2(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_Stream(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESDataHandler_2

// @f4 0x140123060  shared/tesforms/objects/BGSObjectInstance.h:63
namespace ns_BGSObjectInstanceT_TESObjectWEAP_ctor_TBO_InstanceData {
void BGSObjectInstance_ctor_TESForm();

void *BGSObjectInstanceT_TESObjectWEAP_ctor_TBO_InstanceData(void *object) {
  BGSObjectInstance_ctor_TESForm();
  return object;
}
}   // namespace ns_BGSObjectInstanceT_TESObjectWEAP_ctor_TBO_InstanceData

// @f4 0x140123080  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_unsigned_int_ctor_TESDataHandler {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_unsigned_int_ctor_TESDataHandler();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_unsigned_int_ctor_TESDataHandler()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_unsigned_int_ctor_TESDataHandler

// @f4 0x1401230b0  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_NavMesh_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_NavMesh_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_NavMesh_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_NavMesh_ctor

// @f4 0x1401230e0  bscore/BSScrapArray.inl:35
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSScrapArray_TESFile_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_TESFile_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t auiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, auiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSScrapArray_TESFile_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140123150  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_TESForm_ctor_TESDataHandler {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_TESForm_ctor_TESDataHandler();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_TESForm_ctor_TESDataHandler()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_TESForm_ctor_TESDataHandler

// @f4 0x140123180  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_TESObjectWEAP_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_TESObjectWEAP_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_TESObjectWEAP_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_TESObjectWEAP_ctor

// @f4 0x140123200  bscore/BSTArray.inl:43
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_TESDataHandler {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_TESDataHandler();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_TESDataHandler()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_ctor_TESDataHandler

// @f4 0x140123230  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BGSHotloadCompletedEvent {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BGSHotloadCompletedEvent(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BGSHotloadCompletedEvent

// @f4 0x140123250  bscore/BSTArray.inl:43
namespace ns_BSTArray_BGSStoryManagerNodeBase_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BGSStoryManagerNodeBase_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BGSStoryManagerNodeBase_BSTArrayHeapAllocator_ctor

// @f4 0x140123270  bscore/BSTArray.inl:43
namespace ns_BSTArray_NavMesh_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_NavMesh_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_NavMesh_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_NavMesh_BSScrapArrayAllocator_ctor

// @f4 0x1401232a0  bscore/BSTArray.inl:56
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace ns_BSTArray_TESFile_BSScrapArrayAllocator_ctor {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* BSTArray_TESFile_BSScrapArrayAllocator_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t aiReserveSize)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, aiReserveSize, 8);
    return storage;
}
}   // namespace ns_BSTArray_TESFile_BSScrapArrayAllocator_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140123310  bscore/BSTArray.inl:43
namespace ns_BSTArray_TESFile_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_TESFile_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_TESFile_BSTArrayHeapAllocator_ctor

// @f4 0x140123330  bscore/BSTArray.inl:43
namespace ns_BSTArray_TESForm_BSScrapArrayAllocator_ctor_TESDataHandler {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_TESForm_BSScrapArrayAllocator_ctor_TESDataHandler();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_TESForm_BSScrapArrayAllocator_ctor_TESDataHandler()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_TESForm_BSScrapArrayAllocator_ctor_TESDataHandler

// @f4 0x140123360  bscore/BSTArray.inl:43
namespace ns_BSTArray_TESObjectWEAP_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_TESObjectWEAP_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_TESObjectWEAP_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_TESObjectWEAP_BSScrapArrayAllocator_ctor

// @f4 0x140123390  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTSmartPointer_NavMesh {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTSmartPointer_NavMesh(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BSTSmartPointer_NavMesh

// @f4 0x1401233b0  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ctor_TESDataHandler {
// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_BSFixedString_BSTArrayHeapAllocator_ctor_TESDataHandler(PointerEntryArray* array, uint32_t aiReserveSize)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, aiReserveSize, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_BSFixedString_BSTArrayHeapAllocator_ctor_TESDataHandler

// @f4 0x140123510  bscore/BSTScatterTable.h:1679
namespace ns_BSTDefaultScatterTable_unsigned_int_bool_ctor {
void BSTScatterTableBase_ctor_bool_BSTScatterTableHeapAllocator(void* apThis);

void* BSTDefaultScatterTable_unsigned_int_bool_ctor(void* apThis)
{
	BSTScatterTableBase_ctor_bool_BSTScatterTableHeapAllocator(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScatterTable_unsigned_int_bool_ctor

// @f4 0x140123550  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_ctor_char {
extern const char BSTScatterTableKernel_deadbeef_BSPointerHandle_char[];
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

Entry* BSTDefaultScrapScatterTable_ctor_char(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_BSPointerHandle_char;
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
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_char

// @f4 0x1401235e0  bscore/bstevent.h:126
#pragma push_macro("F4_EVENT_SOURCE_STATE_DECLARED")
namespace ns_BSTEventSource_BGSHotloadCompletedEvent_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase* array);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);

#ifndef F4_EVENT_SOURCE_STATE_DECLARED
#define F4_EVENT_SOURCE_STATE_DECLARED
struct EventSinkList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;

    void Initialize()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&array);
    }
};

union EventLockState {
    volatile BSSpinLock words;
    volatile uint64_t state;

    // Reset both words and read back the complete lock state.
    uint64_t Reset()
    {
        words.owningThread = 0;
        words.lockCount = 0;
        return state;
    }
};

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_BGSHotloadCompletedEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_BGSHotloadCompletedEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140123650  bscore/bsthashmap.h:455
namespace ns_BSTHashMap_unsigned_int_bool_BSTDefaultScatterTable_ctor {
void BSTScatterTableBase_ctor_bool_BSTScatterTableHeapAllocator(void*);

void* BSTHashMap_unsigned_int_bool_BSTDefaultScatterTable_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_bool_BSTScatterTableHeapAllocator(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMap_unsigned_int_bool_BSTDefaultScatterTable_ctor

// @f4 0x140123690  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_bool_BSTDefaultScatterTable {
void BSTScatterTableBase_ctor_bool_BSTScatterTableHeapAllocator(void*);

void* BSTHashMapBase_ctor_bool_BSTDefaultScatterTable(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_bool_BSTScatterTableHeapAllocator(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_bool_BSTDefaultScatterTable

// @f4 0x1401236b0  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BSPointerHandle_char {
struct TableAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const TableEntry BSTScatterTableKernel_deadbeef_BSPointerHandle_char;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
TableAllocator* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);

struct ScatterTable
{
    void* dispatch;
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    const TableEntry* chainEnd;
    TableAllocator* allocator;
    TableEntry* volatile entries;
};

ScatterTable* BSTHashMapBase_ctor_BSPointerHandle_char(ScatterTable* table)
{
    table->chainEnd = &BSTScatterTableKernel_deadbeef_BSPointerHandle_char;
    table->capacity = 0;
    table->freeCount = 0;
    table->freeHint = 0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    table->allocator = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    table->entries = 0;
    return table;
}
}   // namespace ns_BSTHashMapBase_ctor_BSPointerHandle_char

// @f4 0x140123730  bscore/BSTScatterTable.h:1593
namespace ns_BSTScatterTable_ctor_bool_BSTScatterTableDefaultKVStorage {
void BSTScatterTableBase_ctor_bool_BSTScatterTableHeapAllocator(void* apThis);

void* BSTScatterTable_ctor_bool_BSTScatterTableDefaultKVStorage(void* apThis)
{
	BSTScatterTableBase_ctor_bool_BSTScatterTableHeapAllocator(apThis);
	return apThis;
}
}   // namespace ns_BSTScatterTable_ctor_bool_BSTScatterTableDefaultKVStorage

// @f4 0x140123770  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_bool_BSTScatterTableHeapAllocator {
struct HashEntry
{
    uint64_t key;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern char BSTScatterTableKernel_deadbeef_uint_bool;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* heap, int* state);
extern void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// Initializes an empty scatter table with its capacity rounded up to a power of two and every entry marked free.
HashTable* BSTScatterTableBase_ctor_bool_BSTScatterTableHeapAllocator(HashTable* table, uint32_t auiSize)
{
    uint32_t capacity;
    if (auiSize != 0) {
        capacity = 1;
        int bits = 31;
        while (capacity < auiSize) {
            if (bits-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->capacity = capacity;
    table->freeCount = capacity;
    table->freeCursor = capacity;
    table->chainEnd = reinterpret_cast<HashEntry*>(&BSTScatterTableKernel_deadbeef_uint_bool);
    HashEntry* entries;
    if (auiSize != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        entries = static_cast<HashEntry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size_t(capacity) << 4, 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (auiSize != 0 && entries && table->capacity) {
        uint32_t remaining = table->capacity;
        for (HashEntry* entry = entries; remaining; --remaining, ++entry)
            entry->next = 0;
    }
    return table;
}
}   // namespace ns_BSTScatterTableBase_ctor_bool_BSTScatterTableHeapAllocator

// @f4 0x140123850  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_BSPointerHandle_char {
extern const char BSTScatterTableKernel_deadbeef_BSPointerHandle_char[];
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

Entry* BSTScatterTableBase_ctor_BSPointerHandle_char(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_BSPointerHandle_char;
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
}   // namespace ns_BSTScatterTableBase_ctor_BSPointerHandle_char

// @f4 0x1401238f0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_TESForm_ctor {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_BSFixedString_TESForm_ctor(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_TESForm_ctor

// @f4 0x140123920  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSResource {
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);

    void* data;
};

struct TESForm {
    __forceinline void IncRefCount() {
        long current = refFlags;
        for (;;) {
            long expected = current;
            current = _InterlockedCompareExchange(&refFlags, expected + 0x1000, expected);
            if (current == expected) {
                break;
            }
        }
    }

    uint8_t unk00[0xc];
    volatile long refFlags;
};

struct NamedFormRef {
    __forceinline NamedFormRef(const BSFixedString& name, TESForm* const& form) : name(name), form(form) {
        if (form) {
            form->IncRefCount();
        }
    }

    NamedFormRef* BSTScatterTableDefaultKVStorage_ctor_BSResource(const BSFixedString& name, TESForm* const& form);

    BSFixedString name;
    TESForm* form;
};

// Constructs the entry in place.
NamedFormRef* NamedFormRef::BSTScatterTableDefaultKVStorage_ctor_BSResource(const BSFixedString& aKey, TESForm* const& aValue) {
    this->NamedFormRef::NamedFormRef(aKey, aValue);
    return this;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSResource

// @f4 0x1401239b0  bscore/BSTScatterTable.h:70
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_BSFixedString_TESForm(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_BSFixedString_TESForm(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_2(&name, s);
    val = v;
    unk10 = a;
    return this;
}

// @f4 0x1401239f0  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_BSResource {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct BSFixedString {
    void* data;
    void* refPtr;
    void* unk10;
};

struct RefCounted {
    uint8_t unk00[0xc];
    volatile long refCount;
};

extern "C" BSFixedString* BSTScatterTableEntry_ctor_BSResource(BSFixedString* self, const void* apNext, void* aKey, void** aValue)
{
    BSFixedString_ctor_2(self, aKey);
    self->refPtr = *aValue;
    RefCounted* r8 = static_cast<RefCounted*>(*aValue);
    if (r8 != nullptr) {
        long eax = r8->refCount;
        long edx;
        do {
            edx = eax;
            eax = _InterlockedCompareExchange(&r8->refCount, edx + 0x1000, edx);
        } while (eax != edx);
    }
    self->unk10 = const_cast<void*>(apNext);
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BSResource

// @f4 0x140123b10  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_char {
struct NodePool;

struct Object
{
    void* unknown000;
};

extern NodePool MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(NodePool* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(NodePool* pool);

Object* BSTScatterTableScrapAllocator_ctor_char(Object* object)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    object->unknown000 = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return object;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_char

// @f4 0x140123b50  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_ctor_char {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_BSPointerHandle_char;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_ctor_char(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_BSPointerHandle_char;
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
}   // namespace ns_BSTScrapHashMap_ctor_char

// @f4 0x140123cd0  gamebryo/corelibs/nimain/NiTArray.inl:19
namespace ns_NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_ctor {
// NiTArray<BGSAddonNode*, NiTMallocInterface<BGSAddonNode*>> (Gamebryo array of 8-byte BGSAddonNode* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_BGSAddonNode {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<BGSAddonNode*, NiTMallocInterface<BGSAddonNode*>> (src: RTTI)
extern const void* const NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_vftable[];
// NiTMallocInterface allocation
void* NiMalloc_uint64(size_t bytes);

// src: RTTI: constructor of NiTArray<BGSAddonNode*, NiTMallocInterface<BGSAddonNode*>>(maxSize, growBy)
NiTArray_BGSAddonNode* ConstructNiTArray_BGSAddonNode(NiTArray_BGSAddonNode* array, uint16_t uiMaxSize, uint16_t uiGrowBy)
{
    array->vtable = NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_vftable;
    array->m_usMaxSize = uiMaxSize;
    array->m_usGrowBy = uiGrowBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (uiMaxSize) {
        array->m_pBase = (void**)NiMalloc_uint64(sizeof(void*) * uiMaxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace ns_NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_ctor

// @f4 0x140123d20  gamebryo/corelibs/nimain/NiTArray.inl:19
namespace ns_NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_ctor {
// NiTArray<TESObjectCELL*, NiTMallocInterface<TESObjectCELL*>> (Gamebryo array of 8-byte TESObjectCELL* elements: base, max size, size, used size, grow-by).  src: RTTI
struct NiTArray_TESObjectCELL {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtable of NiTArray<TESObjectCELL*, NiTMallocInterface<TESObjectCELL*>> (src: RTTI)
extern const void* const NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_vftable[];
// NiTMallocInterface allocation
void* NiMalloc_uint64(size_t bytes);

// src: RTTI: constructor of NiTArray<TESObjectCELL*, NiTMallocInterface<TESObjectCELL*>>(maxSize, growBy)
NiTArray_TESObjectCELL* ConstructNiTArray_TESObjectCELL(NiTArray_TESObjectCELL* array, uint16_t uiMaxSize, uint16_t uiGrowBy)
{
    array->vtable = NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_vftable;
    array->m_usMaxSize = uiMaxSize;
    array->m_usGrowBy = uiGrowBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (uiMaxSize) {
        array->m_pBase = (void**)NiMalloc_uint64(sizeof(void*) * uiMaxSize);
    } else {
        array->m_pBase = nullptr;
    }
    return array;
}
}   // namespace ns_NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_ctor

// @f4 0x140123da0  gamebryo/corelibs/nimain/NiTArray.inl:471
namespace ns_NiTPrimitiveArray_BGSAddonNode_ctor {
// NiTPrimitiveArray<BGSAddonNode*>, a NiTArray<BGSAddonNode*, NiTMallocInterface<BGSAddonNode*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_BGSAddonNode {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<BGSAddonNode*, NiTMallocInterface<BGSAddonNode*>> base and of NiTPrimitiveArray<BGSAddonNode*> (src: RTTI)
extern const void* const NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_vftable[];
extern const void* const NiTPrimitiveArray_BGSAddonNode_vftable[];
// NiTMallocInterface allocation
void* NiMalloc_uint64(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<BGSAddonNode*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_BGSAddonNode* ConstructNiTPrimitiveArray_BGSAddonNode(NiTPrimitiveArray_BGSAddonNode* array, uint16_t uiMaxSize, uint16_t uiGrowBy)
{
    array->vtable = NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_vftable;
    array->m_usMaxSize = uiMaxSize;
    array->m_usGrowBy = uiGrowBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (uiMaxSize) {
        array->m_pBase = (void**)NiMalloc_uint64(sizeof(void*) * uiMaxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = NiTPrimitiveArray_BGSAddonNode_vftable;
    return array;
}
}   // namespace ns_NiTPrimitiveArray_BGSAddonNode_ctor

// @f4 0x140123e00  gamebryo/corelibs/nimain/NiTArray.inl:471
namespace ns_NiTPrimitiveArray_TESObjectCELL_ctor {
// NiTPrimitiveArray<TESObjectCELL*>, a NiTArray<TESObjectCELL*, NiTMallocInterface<TESObjectCELL*>> (Gamebryo array of 8-byte elements: base, max size, size, used size,
// grow-by).  src: RTTI
struct NiTPrimitiveArray_TESObjectCELL {
    const void* const* vtable;
    void** m_pBase;
    uint16_t m_usMaxSize;
    uint16_t m_usSize;
    uint16_t m_usESize;
    uint16_t m_usGrowBy;
};

// vtables of the NiTArray<TESObjectCELL*, NiTMallocInterface<TESObjectCELL*>> base and of NiTPrimitiveArray<TESObjectCELL*> (src: RTTI)
extern const void* const NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_vftable[];
extern const void* const NiTPrimitiveArray_TESObjectCELL_vftable[];
// NiTMallocInterface allocation
void* NiMalloc_uint64(size_t bytes);

// src: RTTI: constructor of NiTPrimitiveArray<TESObjectCELL*>(maxSize, growBy) (base constructor inlined)
NiTPrimitiveArray_TESObjectCELL* ConstructNiTPrimitiveArray_TESObjectCELL(NiTPrimitiveArray_TESObjectCELL* array, uint16_t uiMaxSize, uint16_t uiGrowBy)
{
    array->vtable = NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_vftable;
    array->m_usMaxSize = uiMaxSize;
    array->m_usGrowBy = uiGrowBy;
    array->m_usSize = 0;
    array->m_usESize = 0;
    if (uiMaxSize) {
        array->m_pBase = (void**)NiMalloc_uint64(sizeof(void*) * uiMaxSize);
    } else {
        array->m_pBase = nullptr;
    }
    array->vtable = NiTPrimitiveArray_TESObjectCELL_vftable;
    return array;
}
}   // namespace ns_NiTPrimitiveArray_TESObjectCELL_ctor

// @f4 0x140123f00  game/savegame/buffers/BGSLoadFormBuffer.h:110
namespace ns_BGSLoadFormBuffer_ctor {
struct Member28
{
	char data[0x8];
};

struct BGSLoadFormBuffer
{
	void** pVtable;
	char pad08[0x20];
	Member28 k28;
};
void BGSLoadGameBuffer_ctor(BGSLoadFormBuffer* apThis);
void BGSLoadFormData_ctor(void* apThis);
extern void* BGSLoadFormBuffer_vftable[];

BGSLoadFormBuffer* BGSLoadFormBuffer_ctor(BGSLoadFormBuffer* apThis)
{
	BGSLoadGameBuffer_ctor(apThis);
	BGSLoadFormData_ctor(&apThis->k28);
	apThis->pVtable = BGSLoadFormBuffer_vftable;
	return apThis;
}
}   // namespace ns_BGSLoadFormBuffer_ctor

// @f4 0x140123fa0  shared/radiant story/BGSStoryManagerNodeBase.h:33
namespace ns_BGSStoryManagerNodeBase_ctor {

struct BGSStoryManagerNodeBase
{
	void** pVtable;
	char pad08[0x18];
	unsigned int iLastVisitorID;
	char pad24[0x1c];
	TESCondition Conditions;
};
void TESForm_ctor(BGSStoryManagerNodeBase* apThis);
extern void* BGSStoryManagerNodeBase_vftable[];
void TESCondition_ctor(void* apThis);
void BGSStoryManagerNodeBase_InitializeData(BGSStoryManagerNodeBase* apThis);

BGSStoryManagerNodeBase* BGSStoryManagerNodeBase_ctor(BGSStoryManagerNodeBase* apThis)
{
	TESForm_ctor(apThis);
	apThis->iLastVisitorID = 0;
	apThis->pVtable = BGSStoryManagerNodeBase_vftable;
	TESCondition_ctor(&apThis->Conditions);
	BGSStoryManagerNodeBase_InitializeData(apThis);
	return apThis;
}
}   // namespace ns_BGSStoryManagerNodeBase_ctor

// @f4 0x140123fe0  shared/radiant story/BGSStoryManagerTreeForm.h:52
namespace ns_BGSStoryManagerTreeForm_ctor {
// The constructor of BGSStoryManagerTreeForm: builds the base part, sets its own vtable and clears the 32-bit value at +0x20.
// src: RTTI (the vtable it stores)

// The base part. Its out-of-line constructor (0x140151e30, which also sets the base's vtable) has no bound name yet, so
// this stand-in only forwards to it.
class __declspec(novtable) Base {
public:
    Base() { TESForm_ctor(); }
    virtual ~Base();

    void TESForm_ctor();  // the base part's constructor body

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

// src: RTTI
class BGSStoryManagerTreeForm : public Base {
public:
    BGSStoryManagerTreeForm();
    virtual ~BGSStoryManagerTreeForm();

    uint32_t value;  // 20
};

BGSStoryManagerTreeForm::BGSStoryManagerTreeForm() : value(0)
{
}
}   // namespace ns_BGSStoryManagerTreeForm_ctor

// @f4 0x140124060  shared/fileio/TESDataHandler.cpp:436
uint64_t BSJobs_JobList_ctor(uint64_t, uint64_t, uint8_t, uint32_t, uint32_t, uint32_t, uint8_t, uint64_t, uint8_t);

uint64_t InitJL_ctor(uint64_t self, uint64_t arName, uint64_t apHandler)
{
    BSJobs_JobList_ctor(self, arName, 1, 4, 0x800, 8, 0, 0, 0);
    *reinterpret_cast<uint64_t*>(self + 0x8) = apHandler;
    return self;
}

// @f4 0x140124190  shared/pathfinding/navmesh/NavMeshArray.h:173
namespace ns_NavMeshArray_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct NavMeshArray { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
NavMeshArray* NavMeshArray_ctor(NavMeshArray* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_NavMeshArray_ctor

// @f4 0x1401241c0  game/ai/combat/Projectile.h:207
#pragma push_macro("LocalProjectileLaunchData")
namespace ns_ProjectileLaunchData_ctor_TESDataHandler {
// addr: 0x1401241c0
// src: reasoned from PC_PDB_2019 0x1401241c0

#define LocalProjectileLaunchData ProjectileLaunchData

class AlchemyItem;
class BGSProjectile;
class CombatController;
class MagicItem;
class TBO_InstanceData;
class TESAmmo;
class TESForm;
class TESObjectCELL;
class TESObjectREFR;

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

void* BGSObjectInstance_ctor_TESForm(void* self, TESForm*, TBO_InstanceData*);

struct LocalNP { float unk00; float unk04; float unk08; LocalNP(){unk00=NiPoint3_ZERO;unk04=NiPoint3_ZERO_y;unk08=NiPoint3_ZERO_z;} };

class LocalProjectileLaunchData
{
public:
    LocalProjectileLaunchData();

    LocalNP Origin;   // 00 NiPoint3
    LocalNP ContactNormal;   // 0C NiPoint3
    BGSProjectile* pProjectileBase;   // 18
    TESObjectREFR* pShooter;   // 20
    CombatController* pShooterCombatController;   // 28
    uint8_t FromWeapon[0x10];   // 30 BGSObjectInstanceT<TESObjectWEAP>
    TESAmmo* pFromAmmo;   // 40
    struct { uint32_t unk00; } EquipIndex;   // 48 BGSEquipIndex
    float fZAngle;   // 4C
    float fXAngle;   // 50
    float fYAngle;   // 54
    TESObjectREFR* pHomingTarget;   // 58
    TESObjectCELL* pParentCell;   // 60
    MagicItem* pSpell;   // 68
    struct { uint32_t unk00; uint8_t pad04[0x4]; } eCastingSource;   // 70 MagicSystem::CastingSource
    AlchemyItem* pPoison;   // 78
    int iArea;   // 80
    float fPower;   // 84
    float fScale;   // 88
    float fConeOfFireRadiusMult;   // 8C
    struct { uint32_t unk00; } eTargetLimb;   // 90 BGSBodyPartDefs::LIMB_ENUM
    bool bAlwaysHit;   // 94
    bool bNoDamageOutsideCombat;   // 95
    bool bAutoAim;   // 96
    bool bUseOrigin;   // 97
    bool bDeferInitialization;   // 98
    bool bTracer;   // 99
    bool bForceConeOfFire;   // 9A
    bool bIntentionalMiss;   // 9B
    bool bAllow3D;   // 9C
    bool bPenetrates;   // 9D
    bool bIgnoreNearCollisions;   // 9E
};

LocalProjectileLaunchData::LocalProjectileLaunchData()
    : Origin(), ContactNormal()
{
    pProjectileBase = 0;
    pShooter = 0;
    pShooterCombatController = 0;
    BGSObjectInstance_ctor_TESForm(&FromWeapon, 0, 0);
    pFromAmmo = 0;
    EquipIndex.unk00 = (uint32_t)0xffffffff;
    fZAngle = 0.0f;
    fXAngle = 0.0f;
    fYAngle = 0.0f;
    pHomingTarget = 0;
    pParentCell = 0;
    pSpell = 0;
    eCastingSource.unk00 = (uint32_t)0x4;
    pPoison = 0;
    iArea = 0;
    fPower = 1.0f;
    fScale = 1.0f;
    fConeOfFireRadiusMult = 1.0f;
    eTargetLimb.unk00 = (uint32_t)0xffffffff;
    bAlwaysHit = false;
    bNoDamageOutsideCombat = false;
    bAutoAim = false;
    bUseOrigin = false;
    bDeferInitialization = false;
    bTracer = false;
    bForceConeOfFire = false;
    bIntentionalMiss = false;
    bAllow3D = true;
    bPenetrates = false;
    bIgnoreNearCollisions = false;
}
}   // namespace ns_ProjectileLaunchData_ctor_TESDataHandler
#pragma pop_macro("LocalProjectileLaunchData")

// @f4 0x140124340  shared/fileio/TESFile.h:729
namespace ns_TESFileCollection_ctor {
// addr: 0x140124340
// src: reasoned from BSTArray pair layout and callee store widths

extern void BSTArrayBase_ctor(BSTArrayBase* self);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);

struct ArrayPairMember
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;

    void Init()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

struct TESFileCollection
{
    ArrayPairMember first;
    ArrayPairMember second;

    TESFileCollection* TESFileCollection_ctor();
};

TESFileCollection* TESFileCollection::TESFileCollection_ctor()
{
    first.Init();
    second.Init();
    return this;
}
}   // namespace ns_TESFileCollection_ctor

// @f4 0x1401243b0
namespace ns_BSScrapArray_NavMesh_dtor {
struct NavMesh;  // NavMesh
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<NavMesh*, BSScrapArrayAllocator>
struct NavMeshPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_NavMesh_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void NavMeshPtrArrayScrap::BSScrapArray_NavMesh_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_NavMesh_dtor

// @f4 0x1401243e0
namespace ns_BSScrapArray_TESFile_dtor {
struct TESFile;  // TESFile
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESFile*, BSScrapArrayAllocator>
struct TESFilePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_TESFile_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESFilePtrArrayScrap::BSScrapArray_TESFile_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_TESFile_dtor

// @f4 0x140124410
namespace ns_BSScrapArray_TESForm_dtor {
struct TESForm;  // TESForm
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESForm*, BSScrapArrayAllocator>
struct TESFormPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_TESForm_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESFormPtrArrayScrap::BSScrapArray_TESForm_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_TESForm_dtor

// @f4 0x140124440
namespace ns_BSScrapArray_TESObjectWEAP_dtor {
struct TESObjectWEAP;  // TESObjectWEAP
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);

// BSTArray<TESObjectWEAP*, BSScrapArrayAllocator>
struct TESObjectWEAPPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void BSScrapArray_TESObjectWEAP_dtor();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void TESObjectWEAPPtrArrayScrap::BSScrapArray_TESObjectWEAP_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
}
}   // namespace ns_BSScrapArray_TESObjectWEAP_dtor

// @f4 0x140124470  bscore/BSSimpleList.inl:40
namespace ns_BSSimpleList_TESFile_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_TESFile_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_TESFile_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_TESFile_dtor

// @f4 0x140124510  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BGSHotloadCompletedEvent {
struct BSTEventSinkBGSHotloadCompletedEvent;  // BSTEventSink<BGSHotloadCompletedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BGSHotloadCompletedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSHotloadCompletedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BGSHotloadCompletedEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBGSHotloadCompletedEventPtrArray::BSTArray_dtor_BGSHotloadCompletedEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BGSHotloadCompletedEvent

// @f4 0x140124550  bscore/BSTArray.inl:155
namespace ns_BSTArray_BGSStoryManagerNodeBase_BSTArrayHeapAllocator_dtor {
struct BGSStoryManagerNodeBase;  // BGSStoryManagerNodeBase
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSStoryManagerNodeBase*, BSTArrayHeapAllocator>
struct BGSStoryManagerNodeBasePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BGSStoryManagerNodeBase_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSStoryManagerNodeBasePtrArray::BSTArray_BGSStoryManagerNodeBase_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BGSStoryManagerNodeBase_BSTArrayHeapAllocator_dtor

// @f4 0x140124590  bscore/BSTArray.inl:155
namespace ns_BSTArray_NavMesh_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_NavMesh_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_NavMesh_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_NavMesh_BSScrapArrayAllocator_dtor

// @f4 0x1401245c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESFile_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_TESFile_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_TESFile_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_TESFile_BSScrapArrayAllocator_dtor

// @f4 0x1401245f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESFile_BSTArrayHeapAllocator_dtor {
struct TESFile;  // TESFile
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESFile*, BSTArrayHeapAllocator>
struct TESFilePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_TESFile_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESFilePtrArray::BSTArray_TESFile_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_TESFile_BSTArrayHeapAllocator_dtor

// @f4 0x140124630  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESForm_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_TESForm_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_TESForm_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_TESForm_BSScrapArrayAllocator_dtor

// @f4 0x140124660  bscore/BSTArray.inl:155
namespace ns_BSTArray_TESObjectWEAP_BSScrapArrayAllocator_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_TESObjectWEAP_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_TESObjectWEAP_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_TESObjectWEAP_BSScrapArrayAllocator_dtor

// @f4 0x140124690  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTSmartPointer_NavMesh {
// A NavMesh as the array sees it: a virtual destroyer and its intrusive reference count.
struct NavMesh  // src: PDB 1.10.155
{
    virtual void Destroy(int freeBlock);
    char pad28[0x28];
    long refCount;
};

// BSTArray<BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct NavMeshArray  // src: PDB 1.10.155
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

// BSTArray<BSTSmartPointer<NavMesh>, BSTArrayHeapAllocator>::~BSTArray  // src: PDB 1.10.155
void BSTArray_dtor_BSTSmartPointer_NavMesh(NavMeshArray* self)
{
    NavMesh** pBuffer = (NavMesh**)self->allocator.data;
    if (self->allocator.data != nullptr) {
        unsigned int size = self->base.size;
        if (size != 0) {
            __int64 remaining = size;
            do {
                NavMesh* mesh = *pBuffer;
                if (mesh != nullptr && _InterlockedDecrement(&mesh->refCount) == 0)
                    mesh->Destroy(1);
                ++pBuffer;
            } while (--remaining);
        }
        self->allocator.Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_dtor_BSTSmartPointer_NavMesh

// @f4 0x140124870
namespace ns_BSTEventSource_BGSHotloadCompletedEvent_dtor {
void BSTArrayHeapAllocator_Deallocate(void* alloc);
void BSTArrayBase_dtor(void* size);
void BSTArrayHeapAllocator_dtor(void* arr);

struct ArrayAlloc {  // src: reasoned
    void* data;
    uint32_t capacity;
};

struct SubArray {  // src: reasoned
    ArrayAlloc alloc;
    uint32_t count;

    ~SubArray() {
        if (alloc.data) {
            BSTArrayHeapAllocator_Deallocate(&alloc);
            count = 0;
        }
        BSTArrayBase_dtor(&count);
        BSTArrayHeapAllocator_dtor(this);
    }
};

struct Container {  // src: reasoned
    uint64_t unk00;
    SubArray arr1;
    SubArray arr2;
    SubArray arr3;

    void BSTEventSource_BGSHotloadCompletedEvent_dtor();  // src: reasoned
};

void Container::BSTEventSource_BGSHotloadCompletedEvent_dtor() {
    arr3.~SubArray();
    arr2.~SubArray();
    arr1.~SubArray();
}
}   // namespace ns_BSTEventSource_BGSHotloadCompletedEvent_dtor

// @f4 0x1401249a0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_uint_bool {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSTScatterTableKernel_NoOpFunctor_uint_bool(void* key, void* val);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void BSTScatterTableBase_dtor_uint_bool(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                BSTScatterTableKernel_NoOpFunctor_uint_bool(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_uint_bool

// @f4 0x140124a60  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSPointerHandle_char {
struct MapEntry
{
    uint32_t key;
    uint32_t unk04;
    uint64_t value;
    uint64_t unk10;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    void* allocator;
    MapEntry* buckets;
};

void BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_char(uint32_t* key, uint64_t* value);
void ScrapHeap_Deallocate(void* allocator, void* memory);

void BSTScatterTableBase_dtor_BSPointerHandle_char(HashMap* map)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->unk10 != 0) {
                    uint32_t key = entry->key;
                    BSTScatterTableKernel_NoOpFunctor_BSPointerHandle_char(&key, &entry->value);
                    entry->unk10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(map->allocator, map->buckets);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSPointerHandle_char

// @f4 0x140124b30
namespace ns_BSTScatterTableDefaultKVStorage_dtor_Stream {
extern "C" long _InterlockedCompareExchange(long* destination, long exchange, long comparand);

struct BSFixedString
{
    ~BSFixedString();
};

struct Stream
{
    virtual void unknown000(int);
    uint8_t unknown008[4];
    long uiFlags;
};

struct Object
{
    BSFixedString string;
    Stream* refCounted;
};

void BSTScatterTableDefaultKVStorage_dtor_Stream(Object* object)
{
    Stream* refCounted = object->refCounted;
    if (refCounted != NULL)
    {
        long value = refCounted->uiFlags;
        long comparand;
        long newRef;
        long result;
        do
        {
            comparand = value;
            newRef = comparand - 0x1000;
            result = _InterlockedCompareExchange(&refCounted->uiFlags, newRef, comparand);
            value = result;
        } while (result != comparand);
        if ((newRef & 0xfffff000) == 0)
            refCounted->unknown000(1);
    }
    object->string.~BSFixedString();
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_Stream

// @f4 0x140124bc0  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_Stream {
extern "C" long _InterlockedCompareExchange(long* destination, long exchange, long comparand);

struct BSFixedString
{
    ~BSFixedString();
};

struct Stream
{
    virtual void unknown000(int value);
    uint8_t unknown008[4];
    long refCount;
};

struct Object
{
    BSFixedString string;
    Stream* refCounted;
    uint64_t unknown010;
};

void BSTScatterTableEntry_dtor_Stream(Object* object)
{
    object->unknown010 = 0;
    Stream* refCounted = object->refCounted;
    if (refCounted != NULL)
    {
        long oldValue = refCounted->refCount;
        long newValue;
        long previous;
        do
        {
            previous = oldValue;
            newValue = oldValue - 0x1000;
            oldValue = _InterlockedCompareExchange(&refCounted->refCount, newValue, oldValue);
        } while (oldValue != previous);
        if ((newValue & 0xfffff000) == 0)
            refCounted->unknown000(1);
    }
    object->string.~BSFixedString();
}
}   // namespace ns_BSTScatterTableEntry_dtor_Stream

// @f4 0x140124c70  bscore/BSTScatterTable.h:753
void BSTScatterTableKernel_dtor_BSResource()
{
}

// @f4 0x140124c80  bscore/bstscraphashmap.h:33
// Does nothing (an empty override or callback).
void BSTScatterTableScrapAllocator_dtor_char()
{
}

// @f4 0x140124c90  bscore/bstscraphashmap.h:88
namespace ns_BSTScrapHashMap_dtor_char {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_dtor_BSPointerHandle_char(void*);

void BSTScrapHashMap_dtor_char(Object* apArg1)
{
    BSTScatterTableBase_dtor_BSPointerHandle_char(&apArg1->m8);
}
}   // namespace ns_BSTScrapHashMap_dtor_char

// @f4 0x140124ca0  bscore/bstsingleton.h:179
namespace ns_BSTSingletonSDM_TESDataHandler_BSTSingletonSDMOpStaticBuffer_dtor {
extern uint64_t BSTSingletonSDMBase_pinstanceS_TESDataHandler;

void BSTSingletonSDM_TESDataHandler_BSTSingletonSDMOpStaticBuffer_dtor()
{
    BSTSingletonSDMBase_pinstanceS_TESDataHandler = 0;
}
}   // namespace ns_BSTSingletonSDM_TESDataHandler_BSTSingletonSDMOpStaticBuffer_dtor

// @f4 0x140124cb0  bscore/bstsingleton.h:92
namespace ns_BSTSingletonSDMBase_dtor_TESDataHandler {
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

void BSTSingletonSDMBase_dtor_TESDataHandler()
{
    BSTSingletonSDMBase_pinstanceS_TESDataHandler = 0;
}
}   // namespace ns_BSTSingletonSDMBase_dtor_TESDataHandler

// @f4 0x140124cc0  bscore/bstsingleton.h:210
// Does nothing (an empty override or callback).
void BSTSingletonSDMOpStaticBuffer_TESDataHandler_dtor()
{
}

// @f4 0x140124cd0  bssystem/BSTSmartPointer.h:165
class BSTSmartPointer_dtor_IVirtualMachine_Object
{
public:
    virtual void DeleteThis(uint32_t flags) throw();
    volatile long refCount; // 0x08
};

// Reasoned: a NiPointer's destructor.
struct BSTSmartPointer_dtor_IVirtualMachine_Ptr
{
    void BSTSmartPointer_dtor_IVirtualMachine();
    BSTSmartPointer_dtor_IVirtualMachine_Object* object;
};

void BSTSmartPointer_dtor_IVirtualMachine_Ptr::BSTSmartPointer_dtor_IVirtualMachine()
{
    BSTSmartPointer_dtor_IVirtualMachine_Object* p = object;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
        p->DeleteThis(1);
}

// @f4 0x140124cf0  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_dtor {
struct RefCounted {
    void** vtable;
    uint8_t unk08[0x28];
    long refCount;
};


extern "C" void BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_dtor(RefCounted* rcx)
{
    RefCounted* self = rcx;
    RefCounted* obj = *reinterpret_cast<RefCounted**>(self);

    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            void** vtable = obj->vtable;
            void (*dtor)(RefCounted*, int) = (void (*)(RefCounted*, int))vtable[0];
            dtor(obj, 1);
        }
    }
}
}   // namespace ns_BSTSmartPointer_NavMesh_BSTSmartPointerIntrusiveRefCount_dtor

// @f4 0x140124d10  gamebryo/corelibs/nimain/NiTArray.inl:41
namespace ns_NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_dtor {
void NiFree(void* block); // src: the import's mangled name

extern void* NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_vftable[]; // ??_7?$NiTArray@PEAVBGSAddonNode@@V?$NiTMallocInterface@PEAVBGSAddonNode@@@@@@6B@

// src: RTTI (NiTArray<BGSAddonNode*, NiTMallocInterface<BGSAddonNode*>>)
struct LocalNiTArray
{
    void NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_dtor(); // destructor

    void** vtable; // 0x00
    void*  base;   // 0x08
};

void LocalNiTArray::NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_dtor()
{
    vtable = NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_vftable;
    NiFree(base);
}
}   // namespace ns_NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_dtor

// @f4 0x140124d30  gamebryo/corelibs/nimain/NiTArray.inl:41
namespace ns_NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_dtor {
// The vtable of NiTArray<TESObjectCELL*, NiTMallocInterface<TESObjectCELL*>>.
// src: RTTI
extern "C" char NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_vftable[];

// Frees a block through the engine allocator.  src: symbol (?NiFree@@YAXPEAX@Z)
extern "C" void NiFree_NiMemoryDefines(void* pBlock);

// The array's two leading fields: the vtable and the element block.
struct CellArray
{
    void* m_pVtable;   // +0x00
    void* m_pData;     // +0x08
};

// Destroys the array: restores the vtable and frees the block.  src: reasoned name
void NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_dtor(CellArray* self)
{
    self->m_pVtable = NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_vftable;
    NiFree_NiMemoryDefines(self->m_pData);
}
}   // namespace ns_NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_dtor

// @f4 0x140124d50
namespace ns_NiTList_TESForm_dtor {
extern "C" void NiTPointerListBase_DFALL_NiTListItem_TESForm_TESForm_RemoveAll(void* self);
// src: PC_PDB_2019 0x140124d50
void NiTList_TESForm_dtor(void* self) { NiTPointerListBase_DFALL_NiTListItem_TESForm_TESForm_RemoveAll(self); }
}   // namespace ns_NiTList_TESForm_dtor

// @f4 0x140124d60  gamebryo/corelibs/nimain/nitlistbase.inl:27
// Does nothing (an empty override or callback).
void NiTListBase_DFALL_NiTListItem_TESForm_TESForm_dtor()
{
}

// @f4 0x140124d70  gamebryo/corelibs/nimain/nitpointerlistbase.inl:33
namespace ns_NiTPointerListBase_DFALL_NiTListItem_TESForm_TESForm_dtor {
extern "C" void NiTPointerListBase_DFALL_NiTListItem_TESForm_TESForm_RemoveAll(void* self);
// src: PC_PDB_2019 0x140124d70
void NiTPointerListBase_DFALL_NiTListItem_TESForm_TESForm_dtor(void* self) { NiTPointerListBase_DFALL_NiTListItem_TESForm_TESForm_RemoveAll(self); }
}   // namespace ns_NiTPointerListBase_DFALL_NiTListItem_TESForm_TESForm_dtor

// @f4 0x140124d80
// src: RTTI (the class key names NiTArray<BGSAddonNode*, NiTMallocInterface<BGSAddonNode*>>)
class BGSAddonNode;


// src: RTTI (the class vftable; m_pBase is the first member after the vfptr)
template <class T, class Alloc>
class NiTArray {
public:
    virtual ~NiTArray();
    T* m_pBase;
};

// Releases memory through the engine's global allocator.  src: modding community
void NiFree_NiMemoryDefines(void* memory);

// Returns the array's heap block to the allocator.
template <class T, class Alloc>
NiTArray<T, Alloc>::~NiTArray()
{
    NiFree_NiMemoryDefines(m_pBase);
}

template class NiTArray<BGSAddonNode*, NiTMallocInterface<BGSAddonNode*> >;

// @f4 0x140124da0
namespace ns_NiTPrimitiveArray_TESObjectCELL_dtor {
void NiFree(void* block); // src: the import's mangled name

extern void* NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_vftable[]; // ??_7?$NiTArray@PEAVTESObjectCELL@@V?$NiTMallocInterface@PEAVTESObjectCELL@@@@@@6B@

// src: RTTI (NiTArray<TESObjectCELL*, NiTMallocInterface<TESObjectCELL*>>)
struct LocalNiTArray
{
    void NiTPrimitiveArray_TESObjectCELL_dtor(); // destructor

    void** vtable; // 0x00
    void*  base;   // 0x08
};

void LocalNiTArray::NiTPrimitiveArray_TESObjectCELL_dtor()
{
    vtable = NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_vftable;
    NiFree(base);
}
}   // namespace ns_NiTPrimitiveArray_TESObjectCELL_dtor

// @f4 0x140124dc0  VC/Memory:1398
namespace ns_std_unique_ptr_InitJL_std_default_delete_InitJL_dtor {
struct MemoryManager;
struct OwnedObject;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSJobs_JobList_dtor(OwnedObject* object);

// Owning pointer to a heap object (destroys and frees it when the holder goes away).
struct OwnedObjectHolder
{
    OwnedObject* object;

    void std_unique_ptr_InitJL_std_default_delete_InitJL_dtor();
};

// Destroys the held object and returns its memory to the game heap.
void OwnedObjectHolder::std_unique_ptr_InitJL_std_default_delete_InitJL_dtor()
{
    OwnedObject* held = object;
    if (held)
    {
        BSJobs_JobList_dtor(held);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, held, false);
    }
}
}   // namespace ns_std_unique_ptr_InitJL_std_default_delete_InitJL_dtor

// @f4 0x140124e60  shared/radiant story/BGSStoryManagerBranchNode.h:23
namespace ns_BGSStoryManagerBranchNode_dtor {
struct HeapArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class TESConditionItem;
struct BGSStoryManagerBranchNode
{
    void* vtable;
    uint8_t unk08[0x38];
    TESConditionItem* Conditions;
    HeapArray data;
};

extern void* BGSStoryManagerBranchNode_vftable[];
extern void* BGSStoryManagerNodeBase_vftable[];

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void BGSStoryManagerNodeBase_ClearData(BGSStoryManagerBranchNode* node);
void TESCondition_dtor(void* item);
void TESForm_dtor(BGSStoryManagerBranchNode* node);

static inline void ClearArray(HeapArray* array)
{
    if (array->allocator.data)
    {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
}

void BGSStoryManagerBranchNode_dtor(BGSStoryManagerBranchNode* node)
{
    node->vtable = BGSStoryManagerBranchNode_vftable;
    ClearArray(&node->data);
    ClearArray(&node->data);
    BSTArrayBase_dtor(&node->data.base);
    BSTArrayHeapAllocator_dtor(&node->data.allocator);
    node->vtable = BGSStoryManagerNodeBase_vftable;
    BGSStoryManagerNodeBase_ClearData(node);
    TESCondition_dtor(&node->Conditions);
    TESForm_dtor(node);
}
}   // namespace ns_BGSStoryManagerBranchNode_dtor

// @f4 0x140124ef0  shared/radiant story/BGSStoryManagerNodeBase.h:35
namespace ns_BGSStoryManagerNodeBase_dtor {

struct BGSStoryManagerNodeBase
{
	void** pVtable;
	char pad08[0x38];
	TESCondition Conditions;
};
extern void* BGSStoryManagerNodeBase_vftable[];
void BGSStoryManagerNodeBase_ClearData(BGSStoryManagerNodeBase* apThis);
void TESCondition_dtor(void* apThis);
void TESForm_dtor(BGSStoryManagerNodeBase* apThis);

void BGSStoryManagerNodeBase_dtor(BGSStoryManagerNodeBase* apThis)
{
	apThis->pVtable = BGSStoryManagerNodeBase_vftable;
	BGSStoryManagerNodeBase_ClearData(apThis);
	TESCondition_dtor(&apThis->Conditions);
	TESForm_dtor(apThis);
}
}   // namespace ns_BGSStoryManagerNodeBase_dtor

// @f4 0x140124f80
namespace ns_NEW_REFR_DATA_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

struct ExtraDataList
{
    volatile long refCount;     // 0x00
    char data[0x3c];

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
    }
};

void ClearEmbeddedList(ExtraDataList* record);

class NEW_REFR_DATA
{
public:
    void NEW_REFR_DATA_dtor();

    char pad00[0x50];
    ExtraDataList* spExtra;   // 0x50
};

void NEW_REFR_DATA::NEW_REFR_DATA_dtor()
{
    ExtraDataList* r = spExtra;
    if (r && _InterlockedDecrement(&r->refCount) == 0)
    {
        ClearEmbeddedList(r);
        delete r;
    }
}
}   // namespace ns_NEW_REFR_DATA_dtor

// @f4 0x140125010  shared/fileio/TESFile.h:735
namespace ns_TESFileCollection_dtor {
struct TESFileCollection_dtor_Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct TESFileCollection {
    TESFileCollection_dtor_Array FileA;
    TESFileCollection_dtor_Array SmallFileA;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destructor: tears down the second array and then the first.
void TESFileCollection_dtor(TESFileCollection* object)
{
    if (object->SmallFileA.allocator.data) {
        object->SmallFileA.allocator.Deallocate();
        object->SmallFileA.base.size = 0;
    }
    BSTArrayBase_dtor(&object->SmallFileA.base);
    BSTArrayHeapAllocator_dtor(&object->SmallFileA.allocator);
    if (object->FileA.allocator.data) {
        object->FileA.allocator.Deallocate();
        object->FileA.base.size = 0;
    }
    BSTArrayBase_dtor(&object->FileA.base);
    BSTArrayHeapAllocator_dtor(&object->FileA.allocator);
}
}   // namespace ns_TESFileCollection_dtor

// @f4 0x140125080  shared/tesforms/world/TESObjectREFR.h:389
namespace ns_TESObjectREFR_operator_new {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* TESObjectREFR_operator_new(uint64_t blocksize)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, blocksize, 16, true);
}
}   // namespace ns_TESObjectREFR_operator_new

// @f4 0x1401250f0  bscore/BSTScatterTable.h:75
namespace ns_BSTScatterTableEntry_operator_assign_BSResource {
extern "C" void BSFixedString_operator_assign(void* self);
extern "C" void BSTSmartPointer_operator_assign_BSResource_TESDataHandler(void* self, void* other);

extern "C" void* BSTScatterTableEntry_operator_assign_BSResource(void* self, void* aRhs)
{
    uint8_t* dst = reinterpret_cast<uint8_t*>(self);
    uint8_t* src = reinterpret_cast<uint8_t*>(aRhs);
    BSFixedString_operator_assign(self);
    BSTSmartPointer_operator_assign_BSResource_TESDataHandler(dst + 8, src + 8);
    *reinterpret_cast<uint64_t*>(dst + 0x10) = *reinterpret_cast<uint64_t*>(src + 0x10);
    return self;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_BSResource

// @f4 0x140125130  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_ExtraDataList_BSTSmartPointerIntrusiveRefCount_TESDataHandler {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void ExtraDataList_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_operator_assign_ExtraDataList_BSTSmartPointerIntrusiveRefCount_TESDataHandler(Handle* handle, Handle* aRhs)
{
    Counted* incoming = aRhs->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            ExtraDataList_dtor(previous);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace ns_BSTSmartPointer_operator_assign_ExtraDataList_BSTSmartPointerIntrusiveRefCount_TESDataHandler

// @f4 0x1401251b0  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_ExtraDataList_BSTSmartPointerIntrusiveRefCount_TESDataHandler_2 {
struct RefCountedObject {
    long referenceCount;
};

struct RefCountedObjectPtr {
    RefCountedObject* object;
};

struct ObjectAllocator;
extern ObjectAllocator MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

extern void ExtraDataList_dtor(RefCountedObject* object);
extern void MemoryManager_UpdateInitState(ObjectAllocator* allocator, int32_t* initializationState);
extern void MemoryManager_Deallocate(ObjectAllocator* allocator, RefCountedObject* object, unsigned int flags);

RefCountedObjectPtr* BSTSmartPointer_operator_assign_ExtraDataList_BSTSmartPointerIntrusiveRefCount_TESDataHandler_2(RefCountedObjectPtr* pointer, RefCountedObject* apRhs)
{
    RefCountedObject* previous = pointer->object;
    if (apRhs != previous) {
        if (apRhs) {
            _InterlockedIncrement(&apRhs->referenceCount);
        }
        pointer->object = apRhs;

        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            ExtraDataList_dtor(previous);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, previous, 0);
        }
    }

    return pointer;
}
}   // namespace ns_BSTSmartPointer_operator_assign_ExtraDataList_BSTSmartPointerIntrusiveRefCount_TESDataHandler_2

// @f4 0x140125220  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BSScript_TESDataHandler {
// A reference-counted object; slot 0 is its deleting destructor.
struct IVirtualMachine {
    virtual void DeleteThis(uint32_t flags);
    long uiRefCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    IVirtualMachine* object;

    SmartPointer* BSTSmartPointer_operator_assign_BSScript_TESDataHandler(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_BSScript_TESDataHandler(const SmartPointer& aRhs)
{
    IVirtualMachine* newObject = aRhs.object;
    IVirtualMachine* oldObject = object;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->uiRefCount);
        }
        object = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->uiRefCount) == 0)
        {
            oldObject->DeleteThis(1);
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSScript_TESDataHandler

// @f4 0x140125260  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BSResource_TESDataHandler {
namespace BSResource {
    class Stream {
    public:
        virtual ~Stream();
        unsigned totalSize;
        long flags;

        void IncRef() {
            long observed = flags;
            long previous;
            do {
                previous = observed;
                observed = _InterlockedCompareExchange(&flags, previous + 0x1000, previous);
            } while (observed != previous);
        }

        void DecRef() {
            long observed = flags;
            long previous;
            long updated;
            do {
                previous = observed;
                updated = previous - 0x1000;
                observed = _InterlockedCompareExchange(&flags, updated, previous);
            } while (observed != previous);
            if ((updated & 0xfffff000u) == 0)
                delete this;
        }
    };
}

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy>
class BSTSmartPointer {
    T* pPtr;
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs);
};

template<class T, class Policy>
// src: PC_PDB_2019 0x140125260
const BSTSmartPointer<T, Policy>& BSTSmartPointer<T, Policy>::operator=(const BSTSmartPointer& aRhs)
{
    T* incoming = aRhs.pPtr;
    T* outgoing = pPtr;
    if (incoming != outgoing) {
        if (incoming)
            incoming->IncRef();
        pPtr = incoming;
        if (outgoing)
            outgoing->DecRef();
    }
    return *this;
}

template class BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>;
}   // namespace ns_BSTSmartPointer_operator_assign_BSResource_TESDataHandler

// @f4 0x1401252d0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_PlayerCharacter_operator_assign {
struct FirstBase {
    virtual void unk00();

    char unk08[0x18];
};

// Reference-counted base; the count keeps its own 10-bit field, so dropping to zero is a masked test.
struct NiRefObject {
    virtual void unk00();
    virtual void release();

    long volatile refCount;    // 0x08

    void ReleaseReference()
    {
        if ((_InterlockedDecrement(&this->refCount) & 0x3ff) != 0)
            return;
        release();
    }
};

struct RefObject : FirstBase, NiRefObject {
};

struct PtrHolder {
    RefObject* ptr;

    PtrHolder* NiPointer_PlayerCharacter_operator_assign(RefObject* rhs);
};

PtrHolder* PtrHolder::NiPointer_PlayerCharacter_operator_assign(RefObject* apObject)
{
    RefObject* prev = this->ptr;
    if (prev != apObject) {
        if (apObject != 0) {
            _InterlockedIncrement(&apObject->refCount);
        }
        this->ptr = apObject;
        if (prev != 0) {
            prev->ReleaseReference();
        }
    }
    return this;
}
}   // namespace ns_NiPointer_PlayerCharacter_operator_assign

// @f4 0x140125320  bsresource/BSResourceEntryDB.h:353
namespace ns_BSResource_RHandleType_operator_assign_TESDataHandler {
// src: PC_PDB_2019 0x140125320

class NiTexture;
namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {

struct EntryBase {
    uint32_t uiNameFile;
    uint32_t uiNameExt;
    uint32_t uiNameDir;
    uint32_t uiCtrl;
    void* pStream;
};

struct EntryDBBaseUtil {
    static bool ReleaseEntryAction(EntryBase* apEntry);
};

template <class T, class CArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    T Data;
    uint32_t UserFlags;
};

template <class EntryT>
class EntryQueue {
public:
    void Push(EntryT* apEntry);
    EntryT* pHead;
    EntryT** ppTail;
    uint64_t uiLock;
};

template <class EntryT, uint32_t N>
struct EntryBucketQueue {
    EntryQueue<EntryT> Buckets[N];
    volatile uint32_t uiStep;

    __forceinline void Push(EntryT* apEntry) {
        uint32_t s = uiStep + (N - 1U);
        Buckets[s & (N - 1U)].Push(apEntry);
    }
};

template <class Traits, class DB>
struct EntryDBTraits {
    struct CArgs {};
};

struct StreamerSlot16 {
    uint64_t aWords[2];
};

class IEntryDB {
public:
    virtual ~IEntryDB();
    StreamerSlot16 aNotifyState[15];
    uint64_t uiNotifyTail;
};

template <class Traits>
class EntryDB : public IEntryDB {
public:
    typedef Entry<NiPointer<NiTexture>, typename EntryDBTraits<Traits, EntryDB<Traits> >::CArgs> EntryType;
    StreamerSlot16 aStreamerState[8800];
    EntryBucketQueue<EntryType, 64> ReleaseQueue;
};

template <class EntryT, class DB>
class RHandleType {
public:
    mutable EntryT* pEntry;
    RHandleType& operator=(EntryT* apRhs);
    RHandleType& operator=(const RHandleType& arRhs);
};

} // namespace BSResource

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSTextureDB;

namespace BSResource {

template <>
RHandleType<
    Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs>,
    EntryDB<BSTextureDB::DBTraits>
>& RHandleType<
    Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs>,
    EntryDB<BSTextureDB::DBTraits>
>::operator=(Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs>* apRhs) {
    typedef Entry<NiPointer<NiTexture>, EntryDBTraits<BSTextureDB::DBTraits, EntryDB<BSTextureDB::DBTraits> >::CArgs> EntryT;
    EntryT* old = pEntry;
    if (apRhs != old) {
        pEntry = apRhs;
        if (old) {
            EntryDB<BSTextureDB::DBTraits>* db = BSTSingletonSDMBase_pinstanceS_BSTextureDB;
            if (EntryDBBaseUtil::ReleaseEntryAction(old)) {
                db->ReleaseQueue.Push(old);
            }
        }
    }
    return *this;
}

} // namespace BSResource
}   // namespace ns_BSResource_RHandleType_operator_assign_TESDataHandler

// @f4 0x1401253a0  VC/Memory:1310
namespace ns_std_unique_ptr_InitJL_std_default_delete_InitJL_operator_assign {
extern "C" void BSJobs_JobList_dtor(void* ptr);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct std_unique_ptr_InitJL_std_default_delete_InitJL_operator_assign_Struct {
    void* ptr;
};

extern "C" std_unique_ptr_InitJL_std_default_delete_InitJL_operator_assign_Struct* std_unique_ptr_InitJL_std_default_delete_InitJL_operator_assign(std_unique_ptr_InitJL_std_default_delete_InitJL_operator_assign_Struct* self)
{
    void* ptr = self->ptr;
    if (ptr != nullptr) {
        BSJobs_JobList_dtor(ptr);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
        self->ptr = nullptr;
    }
    return self;
}
}   // namespace ns_std_unique_ptr_InitJL_std_default_delete_InitJL_operator_assign

// @f4 0x140125840  bscore/bstarrayalg.h:114
int BSContainer_ArrayElementDeleter_TESForm_operator_call(void* owner, Interface* object)
{
    if (object != NULL)
    {
        object->unknown000(1);
    }
    return 1;
}

// @f4 0x1401258d0  VC/functional:516
struct FuncBase {
    virtual void Copy() = 0;
    virtual void Move() = 0;
    virtual void DoCall(const char*& arFirst, const char*& arSecond) = 0;
};

struct FuncClass {
    uint8_t ucStorage[0x18];
    FuncBase* pImpl;

    void std_Func_class_operator_call_char(const char* apFirst, const char* apSecond) const;
};

void FuncClass::std_Func_class_operator_call_char(const char* apFirst, const char* apSecond) const {
    if (!pImpl) {
        std::_Xbad_function_call();
    }
    pImpl->DoCall(apFirst, apSecond);
}

// @f4 0x140125910  VC/Memory:1149
namespace ns_std_default_delete_InitJL_operator_call {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSJobs_JobList_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void std_default_delete_InitJL_operator_call(void* unused, void* _Ptr)
{
    if (_Ptr == nullptr)
        return;

    BSJobs_JobList_dtor(_Ptr);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, _Ptr, false);
}
}   // namespace ns_std_default_delete_InitJL_operator_call

// @f4 0x140125960  bscore/BSTScatterTable.h:137
namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_Stream {
void BSTSmartPointer_operator_assign_BSResource_TESDataHandler(void *object, void *value);

bool BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_Stream(void *object, void *, void *arValue) {
  BSTSmartPointer_operator_assign_BSResource_TESDataHandler(*reinterpret_cast<void **>(object), arValue);
  return true;
}
}   // namespace ns_BSTScatterTableKernel_AlwaysMatchExtractValueFunctor_operator_call_Stream

// @f4 0x140125980  shared/fileio/TESDataHandler.cpp:11275
namespace ns_BarterFindFunctor_operator_call_BGSInventoryItem {
// addr: 0x140125980
// src: reasoned; PC_PDB_2019 0x140125980 (BarterFindFunctor::operator())

struct TESBoundObject;

struct ObjectRefHandle {
    uint32_t iBits;
    bool operator==(const ObjectRefHandle& rhs) const { return iBits == rhs.iBits; }
};

// null handle value
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

struct ExtraDataList {
    // ExtraDataList::GetOriginalReference
    ObjectRefHandle ExtraDataList_GetOriginalReference() const;
};

struct LocalTESObjectREFR {
    uint8_t pad00[0xe0];
    TESBoundObject* objectReference;
    // TESObjectREFR::GetHandle
    ObjectRefHandle TESObjectREFR_GetHandle();
};

enum ForEachResult {
    kStop = 0,
    kContinue = 1
};

struct Stack {
    uint8_t pad00[0x10];
    Stack* nextStack;
    ExtraDataList* extra;
};

struct BGSInventoryItem {
    TESBoundObject* object;
    Stack* stackData;
};

struct LocalBarterFindFunctor {
    LocalTESObjectREFR& rRef;
    bool bFound;
    ObjectRefHandle hOriginal;

    bool Matches(Stack* pStack)
    {
        while (pStack) {
            hOriginal = pStack->extra->ExtraDataList_GetOriginalReference();
            pStack = pStack->nextStack;
            if (hOriginal.iBits == BSUntypedPointerHandle_21_5_hNull) continue;
            break;
        }
        ObjectRefHandle hCopy = hOriginal;
        return hCopy == rRef.TESObjectREFR_GetHandle();
    }
    ForEachResult BarterFindFunctor_operator_call(const BGSInventoryItem& arItem);
};

ForEachResult LocalBarterFindFunctor::BarterFindFunctor_operator_call(const BGSInventoryItem& arItem)
{
    bFound = arItem.object == rRef.objectReference && Matches(arItem.stackData);
    return bFound ? kStop : kContinue;
}
}   // namespace ns_BarterFindFunctor_operator_call_BGSInventoryItem

// @f4 0x140125a10  shared/fileio/TESDataHandler.cpp:11263
namespace ns_BarterFindFunctor_operator_call_ExtraDataList {
extern const uint32_t *ExtraDataList_GetOriginalReference(void *object, uint32_t *handle);
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// src: reasoned capture of a resolved handle and test for the invalid sentinel.
uint32_t StoreResolvedObjectHandle(void *capture, void *arExtra) {
  uint32_t handle;
  uint32_t value = *ExtraDataList_GetOriginalReference(arExtra, &handle);
  *reinterpret_cast<uint32_t *>(static_cast<uint8_t *>(capture) + 0xC) = value;
  return value == BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_BarterFindFunctor_operator_call_ExtraDataList

// @f4 0x140125a40  shared/fileio/TESDataHandler.cpp:9251
namespace ns_FormAdder_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
void TESDataHandler_AddFormToDataHandler(void*);

int FormAdder_operator_call()
{
    TESDataHandler_AddFormToDataHandler(BSTSingletonSDMBase_pinstanceS_TESDataHandler);
    return BSContainer::Continue;
}
}   // namespace ns_FormAdder_operator_call

// @f4 0x140125a60  shared/formcomponents/TESForm.h:403
namespace ns_TESForm_InitItemFunctor_operator_call {
void TESForm_InitItem(void*, void*);

int TESForm_InitItemFunctor_operator_call(void* apArg1, void* apForm)
{
    TESForm_InitItem(apForm, apForm);
    return BSContainer::Continue;
}
}   // namespace ns_TESForm_InitItemFunctor_operator_call

// @f4 0x140125a80  shared/fileio/TESDataHandler.cpp:5063
namespace ns_ObstacleAdder_operator_call {
void TESObjectCELL_AddObstaclesAndDoors(void*, void*);

int ObstacleAdder_operator_call(void* apArg1, void* arCell)
{
    TESObjectCELL_AddObstaclesAndDoors(arCell, arCell);
    return BSContainer::Continue;
}
}   // namespace ns_ObstacleAdder_operator_call

// @f4 0x140125aa0  shared/fileio/TESDataHandler.cpp:5069
namespace ns_ObstacleRemover_operator_call {
void TESObjectCELL_RemoveObstaclesAndDoors(void*, void*);

int ObstacleRemover_operator_call(void* apArg1, void* arCell)
{
    TESObjectCELL_RemoveObstaclesAndDoors(arCell, arCell);
    return BSContainer::Continue;
}
}   // namespace ns_ObstacleRemover_operator_call

// @f4 0x140125ac0
namespace ns_BSSimpleList_TESFile_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_TESFile_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls* BSSimpleList_TESFile_scalar_deleting_dtor(int flags);
};

Cls* Cls::BSSimpleList_TESFile_scalar_deleting_dtor(int flags)
{
    BSSimpleList_TESFile_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_TESFile_scalar_deleting_dtor

// @f4 0x140125b20
namespace ns_BSTEventSink_BSResource_Archive2_ClearRegistryEvent_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_BSResource_Archive2_ClearRegistryEvent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_BSResource_Archive2_ClearRegistryEvent_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_BSResource_Archive2_ClearRegistryEvent_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTEventSink_BSResource_Archive2_ClearRegistryEvent_scalar_deleting_dtor

// @f4 0x140125b70
namespace ns_BSTEventSink_BSStaticTriShapeDB_PSGRegisteredEvent_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_BSStaticTriShapeDB_PSGRegisteredEvent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_BSStaticTriShapeDB_PSGRegisteredEvent_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_BSStaticTriShapeDB_PSGRegisteredEvent_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTEventSink_BSStaticTriShapeDB_PSGRegisteredEvent_scalar_deleting_dtor

// @f4 0x140125bc0
namespace ns_BSTEventSink_BSResource_Archive2_RegisteredEvent_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_BSResource_Archive2_RegisteredEvent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_BSResource_Archive2_RegisteredEvent_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_BSResource_Archive2_RegisteredEvent_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTEventSink_BSResource_Archive2_RegisteredEvent_scalar_deleting_dtor

// @f4 0x140125c10
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESForm_BSTScatterTableDefaultKVStorage {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, TESForm*>: one slot of the hash table.
struct UintTESFormEntry {
    uint32_t key;
    void* value;
    UintTESFormEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintTESFormEntry* BSTScatterTableEntry_scalar_deleting_dtor_TESForm_BSTScatterTableDefaultKVStorage(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintTESFormEntry* UintTESFormEntry::BSTScatterTableEntry_scalar_deleting_dtor_TESForm_BSTScatterTableDefaultKVStorage(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESForm_BSTScatterTableDefaultKVStorage

// @f4 0x140125c60
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_bool_BSTScatterTableDefaultKVStorage {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<uint, bool>: one slot of the hash table.
struct UintBoolEntry {
    uint32_t key;
    bool value;
    UintBoolEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintBoolEntry* BSTScatterTableEntry_scalar_deleting_dtor_bool_BSTScatterTableDefaultKVStorage(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintBoolEntry* UintBoolEntry::BSTScatterTableEntry_scalar_deleting_dtor_bool_BSTScatterTableDefaultKVStorage(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_bool_BSTScatterTableDefaultKVStorage

// @f4 0x140125cb0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSPointerHandle_char {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, char*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry* BSTScatterTableEntry_scalar_deleting_dtor_BSPointerHandle_char(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215CharEntry::BSTScatterTableEntry_scalar_deleting_dtor_BSPointerHandle_char(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSPointerHandle_char

// @f4 0x140125db0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSRelationship {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void MemoryManager_Deallocate(void* block, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<unsigned___int64, BGSRelationship*>: one slot of the hash table.
struct Unsigned___int64BGSRelationshipEntry {
    uint64_t key;
    void* value;
    Unsigned___int64BGSRelationshipEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    Unsigned___int64BGSRelationshipEntry* BSTScatterTableEntry_scalar_deleting_dtor_BGSRelationship(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
Unsigned___int64BGSRelationshipEntry* Unsigned___int64BGSRelationshipEntry::BSTScatterTableEntry_scalar_deleting_dtor_BGSRelationship(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().MemoryManager_Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSRelationship

// @f4 0x140125e00
namespace ns_BSTSmartPointer_scalar_deleting_dtor_NavMesh {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Object with an intrusive reference count at 0x30 and a virtual destructor.
class NavMesh
{
public:
    virtual ~NavMesh();

    uint8_t unk08[0x28];
    volatile long refCount;  // 0x30
};

// Heap-allocated holder of one counted reference.
struct SharedHandle
{
    NavMesh* object;

    ~SharedHandle()
    {
        NavMesh* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }

    SharedHandle* BSTSmartPointer_scalar_deleting_dtor_NavMesh(uint32_t flags);
};

// Deleting destructor: drops the reference and frees the holder when asked to.
SharedHandle* SharedHandle::BSTSmartPointer_scalar_deleting_dtor_NavMesh(uint32_t flags)
{
    this->~SharedHandle();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_NavMesh

// @f4 0x140125e70
namespace ns_NiTArray_scalar_deleting_dtor_BGSAddonNode {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_vftable[];
void NiFree_NiMemoryDefines(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiTArray_scalar_deleting_dtor_BGSAddonNode(void** self, uint32_t flags) {
    self[0] = NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_vftable;
    NiFree_NiMemoryDefines(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiTArray_scalar_deleting_dtor_BGSAddonNode

// @f4 0x140125ee0
namespace ns_NiTArray_scalar_deleting_dtor_TESObjectCELL {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_vftable[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

class TESObjectCELL;
void NiFree_NiMemoryDefines(void* storage);

struct CellArray
{
    const void* const* dispatchTable;
    TESObjectCELL** cells;
};

CellArray* NiTArray_scalar_deleting_dtor_TESObjectCELL(CellArray* object, uint32_t deletionFlags)
{
    object->dispatchTable = NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_vftable;
    NiFree_NiMemoryDefines(object->cells);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiTArray_scalar_deleting_dtor_TESObjectCELL

// @f4 0x140125f50
namespace ns_NiTPrimitiveArray_BGSAddonNode_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_vftable[];
void NiFree_NiMemoryDefines(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiTPrimitiveArray_BGSAddonNode_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_vftable;
    NiFree_NiMemoryDefines(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiTPrimitiveArray_BGSAddonNode_scalar_deleting_dtor

// @f4 0x140125fc0
namespace ns_NiTPrimitiveArray_TESObjectCELL_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_vftable[];
void NiFree_NiMemoryDefines(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiTPrimitiveArray_TESObjectCELL_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_vftable;
    NiFree_NiMemoryDefines(self[1]);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiTPrimitiveArray_TESObjectCELL_scalar_deleting_dtor

// @f4 0x140126030
namespace ns_ArchiveClearRegistrationListener_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_BSResource_Archive2_ClearRegistryEvent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* ArchiveClearRegistrationListener_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_BSResource_Archive2_ClearRegistryEvent_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_ArchiveClearRegistrationListener_scalar_deleting_dtor

// @f4 0x140126080
namespace ns_TESDataHandler_ArchiveRegistrationListener_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_BSResource_Archive2_RegisteredEvent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESDataHandler_ArchiveRegistrationListener_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_BSResource_Archive2_RegisteredEvent_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_TESDataHandler_ArchiveRegistrationListener_scalar_deleting_dtor

// @f4 0x1401260d0
namespace ns_BGSCameraPathManager_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSCameraPathManager_dtor(void* object);

void* BGSCameraPathManager_scalar_deleting_dtor(void* object, unsigned int flags)
{
    BGSCameraPathManager_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BGSCameraPathManager_scalar_deleting_dtor

// @f4 0x140126130
namespace ns_BGSCreatedObjectManager_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSCreatedObjectManager_dtor(void* object);

void* BGSCreatedObjectManager_scalar_deleting_dtor(void* object, unsigned int flags)
{
    BGSCreatedObjectManager_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BGSCreatedObjectManager_scalar_deleting_dtor

// @f4 0x140126190
namespace ns_BGSLoadFormBuffer_scalar_deleting_dtor {
class BGSLoadFormBuffer {
public:
    void* BGSLoadFormBuffer_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSLoadGameBuffer_dtor(void* object);

void* BGSLoadFormBuffer::BGSLoadFormBuffer_scalar_deleting_dtor(unsigned int flags)
{
    BGSLoadGameBuffer_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BGSLoadFormBuffer_scalar_deleting_dtor

// @f4 0x1401261f0
namespace ns_BGSStoryManagerBranchNode_scalar_deleting_dtor {
class BGSStoryManagerBranchNode {
public:
    void* BGSStoryManagerBranchNode_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BGSStoryManagerBranchNode_dtor(void* object);

void* BGSStoryManagerBranchNode::BGSStoryManagerBranchNode_scalar_deleting_dtor(unsigned int flags)
{
    BGSStoryManagerBranchNode_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BGSStoryManagerBranchNode_scalar_deleting_dtor

// @f4 0x140126250
namespace ns_BGSStoryManagerNodeBase_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);


struct BGSStoryManagerNodeBase
{
	void** pVtable;
	char pad08[0x38];
	TESCondition Conditions;
};
extern void* BGSStoryManagerNodeBase_vftable[];
void BGSStoryManagerNodeBase_ClearData(BGSStoryManagerNodeBase* apThis);
void TESCondition_dtor(void* apThis);
void TESForm_dtor(BGSStoryManagerNodeBase* apThis);

BGSStoryManagerNodeBase* BGSStoryManagerNodeBase_scalar_deleting_dtor(BGSStoryManagerNodeBase* apThis, unsigned int auiFlags)
{
	apThis->pVtable = BGSStoryManagerNodeBase_vftable;
	BGSStoryManagerNodeBase_ClearData(apThis);
	TESCondition_dtor(&apThis->Conditions);
	TESForm_dtor(apThis);
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BGSStoryManagerNodeBase_scalar_deleting_dtor

// @f4 0x1401262c0
namespace ns_BGSStoryManagerTreeForm_scalar_deleting_dtor {
class BGSStoryManagerTreeForm {
public:
    void* BGSStoryManagerTreeForm_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void TESForm_dtor(void* object);

void* BGSStoryManagerTreeForm::BGSStoryManagerTreeForm_scalar_deleting_dtor(unsigned int flags)
{
    TESForm_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BGSStoryManagerTreeForm_scalar_deleting_dtor

// @f4 0x140126320
namespace ns_BSFixedStringCS_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSFixedStringCS_dtor(void* object);

void* BSFixedStringCS_scalar_deleting_dtor(void* object, unsigned int flags)
{
    BSFixedStringCS_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSFixedStringCS_scalar_deleting_dtor

// @f4 0x140126380
namespace ns_InitJL_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSJobs_JobList_dtor(void* object);

void* InitJL_scalar_deleting_dtor(void* object, unsigned int flags)
{
    BSJobs_JobList_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_InitJL_scalar_deleting_dtor

// @f4 0x1401263e0
namespace ns_TESDataHandler_PSGRegistrationListener_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_BSStaticTriShapeDB_PSGRegisteredEvent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* TESDataHandler_PSGRegistrationListener_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_BSStaticTriShapeDB_PSGRegisteredEvent_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_TESDataHandler_PSGRegistrationListener_scalar_deleting_dtor

// @f4 0x140126430
namespace ns_TESFile_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void TESFile_dtor(void* object);

void* TESFile_scalar_deleting_dtor(void* object, unsigned int flags)
{
    TESFile_dtor(object);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_TESFile_scalar_deleting_dtor

// @f4 0x140126500  bsresource/bsresourceentrycache.h:167
namespace ns_BSResource_REntryCache_AcquireWriteCtrl_BSAnimationDBData {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

void BSResource_REntryCache_AcquireWriteCtrl_BSAnimationDBData(Ctrl* apCtrl, BSSafeSleep& arSleeper)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleeper.Wait();
	_mm_mfence();
}
}   // namespace ns_BSResource_REntryCache_AcquireWriteCtrl_BSAnimationDBData

// @f4 0x140126580  bscore/BSTArray.inl:602
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_Add_TESDataHandler {
class ScrapHeap;

// BSTArray<uint, BSScrapArrayAllocator>
struct UintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(uint32_t&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t UintArrayScrap::Add(uint32_t&& amValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(uint32_t));
    new (&static_cast<uint32_t*>(data)[index]) uint32_t(amValue);
    return index;
}
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_Add_TESDataHandler

// @f4 0x1401265e0  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSTEventSink_BGSHotloadCompletedEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkBGSHotloadCompletedEvent;  // BSTEventSink<BGSHotloadCompletedEvent>

// BSTArray<BSTEventSink<BGSHotloadCompletedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSHotloadCompletedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_BSTEventSink_BGSHotloadCompletedEvent_BSTArrayHeapAllocator_Add(BSTEventSinkBGSHotloadCompletedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBGSHotloadCompletedEventPtrArray::BSTArray_BSTEventSink_BGSHotloadCompletedEvent_BSTArrayHeapAllocator_Add(BSTEventSinkBGSHotloadCompletedEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBGSHotloadCompletedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBGSHotloadCompletedEvent**>(data)[index]) BSTEventSinkBGSHotloadCompletedEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_BGSHotloadCompletedEvent_BSTArrayHeapAllocator_Add

// @f4 0x140126640  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_TESDataHandlerPostBuildFileListEvent {
struct BSTEventSinkTESDataHandlerPostBuildFileListEvent;  // BSTEventSink<TESDataHandlerPostBuildFileListEvent>

// BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_TESDataHandlerPostBuildFileListEvent(BSTEventSinkTESDataHandlerPostBuildFileListEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray::BSTArray_Add_TESDataHandlerPostBuildFileListEvent(BSTEventSinkTESDataHandlerPostBuildFileListEvent* const& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESDataHandlerPostBuildFileListEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESDataHandlerPostBuildFileListEvent**>(data)[index]) BSTEventSinkTESDataHandlerPostBuildFileListEvent*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_TESDataHandlerPostBuildFileListEvent

// @f4 0x1401266a0  bscore/BSTArray.inl:584
namespace ns_BSTArray_NavMesh_BSScrapArrayAllocator_Add {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_NavMesh_BSScrapArrayAllocator_Add(ScrapPointerArray* array, void* const& aValue)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(aValue));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(aValue);
    }
    return index;
}
}   // namespace ns_BSTArray_NavMesh_BSScrapArrayAllocator_Add

// @f4 0x140126700  bscore/BSTArray.inl:584
namespace ns_BSTArray_TESFile_BSScrapArrayAllocator_Add {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_TESFile_BSScrapArrayAllocator_Add(ScrapArray* array, void** aValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_TESFile_BSScrapArrayAllocator_Add

// @f4 0x140126760  bscore/BSTArray.inl:584
namespace ns_BSTArray_TESFile_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_TESFile_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_TESFile_BSTArrayHeapAllocator_Add

// @f4 0x1401267c0  bscore/BSTArray.inl:584
namespace ns_BSTArray_TESForm_BSScrapArrayAllocator_Add {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_TESForm_BSScrapArrayAllocator_Add(ScrapArray* array, void** aValue)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_TESForm_BSScrapArrayAllocator_Add

// @f4 0x140126820  bscore/BSTArray.inl:584
// An object with an intrusive reference count at +0x30.
struct CountedObject {
    void* m_unk00;
    void* m_unk08;
    void* m_unk10;
    void* m_unk18;
    void* m_unk20;
    void* m_unk28;
    volatile long m_refCount;
};

// A smart pointer to such an object: copying it takes a reference.
struct CountedPointer {
    CountedObject* m_object;

    CountedPointer(const CountedPointer& a_rhs) :
        m_object(a_rhs.m_object)
    {
        if (a_rhs.m_object)
            _InterlockedIncrement(&a_rhs.m_object->m_refCount);
    }
};

// A BSTArray of such smart pointers on the heap allocator.
struct CountedPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    uint32_t BSTArray_Add_BSTSmartPointer_NavMesh(const CountedPointer& a_item);
};

// Appends a copy of a_item (taking a reference); returns its index, or -1 when the array could not grow.
uint32_t CountedPointerArray::BSTArray_Add_BSTSmartPointer_NavMesh(const CountedPointer& a_item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(CountedPointer));
    if (index != 0xFFFFFFFF)
        new (static_cast<CountedPointer*>(allocator.data) + index) CountedPointer(a_item);
    return index;
}

// @f4 0x140126890  bscore/BSTArray.inl:602
namespace ns_BSTArray_BSFixedStringCS_BSScrapArrayAllocator_Add {
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
extern const void* BSTArrayBase_IAllocatorFunctor_vftable;

extern uint32_t BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void BSFixedStringCS_ctor_3(void* a1, const void* a2);

struct Functor {
    const void* vftable;
    void* allocator;
};

uint32_t BSTArray_BSFixedStringCS_BSScrapArrayAllocator_Add(void* self, const void* amValue) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = self;
    uint32_t idx = BSTArrayBase_AddUninitialized(static_cast<char*>(self) + 0x18, &functor, *reinterpret_cast<uint32_t*>(static_cast<char*>(self) + 0x10), 8);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
    char* elem = *reinterpret_cast<char**>(static_cast<char*>(self) + 8) + static_cast<uint64_t>(idx) * 8;
    if (elem) {
        BSFixedStringCS_ctor_3(elem, amValue);
    }
    return idx;
}
}   // namespace ns_BSTArray_BSFixedStringCS_BSScrapArrayAllocator_Add

// @f4 0x140126930  gamebryo/corelibs/nimain/NiTArray.inl:209
namespace ns_NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_AddFirstEmpty {
// A growable array of pointers. Freed slots hold null; size is the high-water mark of used slots,
// count the number of non-null slots.
struct PointerList {
    uint64_t header;
    void** items;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
    uint16_t growBy;
};

void NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_SetSize(PointerList* list, uint32_t minCapacity);

// Stores *item in the first free slot, or appends it. Returns the slot index, or -1 for a null item.
uint32_t NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_AddFirstEmpty(PointerList* list, void* const* element) {
    if (*element == nullptr) {
        return 0xffffffffu;
    }
    for (uint16_t i = 0; i < list->size; ++i) {
        if (list->items[i] == nullptr) {
            list->items[i] = *element;
            ++list->count;
            return i;
        }
    }
    uint32_t index = list->size;
    if (index >= list->capacity) {
        NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_SetSize(list, index + list->growBy);
    }
    if (index >= list->size) {
        list->size = static_cast<uint16_t>(index + 1);
        if (*element != nullptr) {
            ++list->count;
        }
    } else if (*element != nullptr) {
        if (list->items[index] == nullptr) {
            ++list->count;
        }
    } else {
        if (list->items[index] != nullptr) {
            --list->count;
        }
    }
    list->items[index] = *element;
    return index;
}
}   // namespace ns_NiTArray_BGSAddonNode_NiTMallocInterface_BGSAddonNode_AddFirstEmpty

// @f4 0x140126a20  bscore/BSSimpleList.inl:93
namespace ns_BSSimpleList_TESFile_AddHead {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_TESFile_AddHead(ValueChainNode* head, void** item, ValueChainNode* (*apAllocateFn)(void* value, void* apArg),
                   void* apArg)
{
    void* value = *item;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (apAllocateFn != 0) {
        node = apAllocateFn(head->value, apArg);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *item;
}
}   // namespace ns_BSSimpleList_TESFile_AddHead

// @f4 0x140126ac0  bscore/BSSimpleList.inl:93
namespace ns_BSSimpleList_TESRegion_AddHead {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool zeroed);
void MemoryManager_UpdateInitState(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void BSSimpleList_TESRegion_AddHead(ValueChainNode* head, void** item, ValueChainNode* (*apAllocateFn)(void* value, void* apArg),
                   void* apArg)
{
    void* value = *item;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (apAllocateFn != 0) {
        node = apAllocateFn(head->value, apArg);
    } else {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *item;
}
}   // namespace ns_BSSimpleList_TESRegion_AddHead

// @f4 0x140126b60  gamebryo/corelibs/nimain/nitpointerlistbase.inl:209
namespace ns_NiTPointerListBase_DFALL_NiTListItem_TESForm_TESForm_AddHead {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, bool a, bool b);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Node {
    Node* next;
    Node* prev;
    void* unk10;
};

struct List {
    Node* head;
    Node* tail;
    uint32_t count;
};

extern "C" void NiTPointerListBase_DFALL_NiTListItem_TESForm_TESForm_AddHead(List* self, void** element)
{
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, false, false));
    node->unk10 = *element;
    node->prev = nullptr;
    node->next = self->head;
    if (self->head != nullptr) {
        self->head->prev = node;
        ++self->count;
        self->head = node;
        return;
    }
    ++self->count;
    self->tail = node;
    self->head = node;
}
}   // namespace ns_NiTPointerListBase_DFALL_NiTListItem_TESForm_TESForm_AddHead

// @f4 0x140126bf0  shared/pathfinding/navmesh/NavMeshArray.h:193
namespace ns_NavMeshArray_AddNavMesh {
extern uint8_t NavMeshArray_ArrayAccessLock;
extern uint8_t BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable;
void BSReadWriteLock_LockForWrite(void*);
void BSReadWriteLock_UnlockWrite(void*);

struct NavMesh {
    virtual void Destroy(int flag);
    uint64_t SourceFiles;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint64_t e;
    uint32_t uiRefCount;
};

struct PtrHolder {
    NavMesh* ptr;
};

struct RawFunctor {
    void* vtbl;
    void* owner;
};

class ObjArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t Add(PtrHolder* src);
};

uint32_t ObjArray::Add(PtrHolder* apNavMesh)
{
    BSReadWriteLock_LockForWrite(&NavMeshArray_ArrayAccessLock);
    RawFunctor functor;
    functor.vtbl = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.owner = this;
    uint32_t index = AddUninitialized(*(IAllocatorFunctor*)&functor, capacity, 8);
    functor.vtbl = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != (uint32_t)-1) {
        NavMesh** dest = (NavMesh**)data + index;
        if (dest) {
            *dest = apNavMesh->ptr;
            NavMesh* p = apNavMesh->ptr;
            if (p) {
                _InterlockedIncrement((long*)&p->uiRefCount);
            }
        }
    }
    BSReadWriteLock_UnlockWrite(&NavMeshArray_ArrayAccessLock);
    NavMesh* q = apNavMesh->ptr;
    if (q) {
        if (_InterlockedDecrement((long*)&q->uiRefCount) == 0) {
            q->Destroy(1);
        }
    }
    return index;
}
}   // namespace ns_NavMeshArray_AddNavMesh

// @f4 0x140126ce0  shared/fileio/TESFile.h:762
namespace ns_TESFileCollection_AddNormalFile {
class TESFile;
// An array of pointers grown on demand: the element count lives in its base.
class TESFileCollection : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
public:
    uint32_t AddNormalFile(TESFile* value);
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t TESFileCollection::AddNormalFile(TESFile* apFile)
{
    const uint32_t available = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    const uint32_t index = base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(data) + index) void*(apFile);
    return index;
}
}   // namespace ns_TESFileCollection_AddNormalFile

// @f4 0x140126d40  shared/fileio/TESFile.h:782
namespace ns_TESFileCollection_AddSmallFile {
class TESFile;
// addr: 0x140126d40
// src: reasoned from disassembly and shared BSTArray RTTI

struct LocalA : public BSTArrayHeapAllocator { BSTArrayBase base; };

uint32_t TESFileCollection_AddSmallFile(char* bytes, TESFile* apFile)
{
    LocalA* arr = reinterpret_cast<LocalA*>(bytes + 0x18);
    uint32_t capacity = arr->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(arr);
    uint32_t index = arr->base.AddUninitialized(functor, capacity, 8);
    if (index != 0xffffffff)
    {
        void** element = (void**)arr->data + index;
        if (element)
            *element = apFile;
    }
    return index;
}
}   // namespace ns_TESFileCollection_AddSmallFile

// @f4 0x140126da0  bscore/BSSimpleList.inl:237
namespace ns_BSSimpleList_TESFile_AddTail {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode {
    explicit ListNode(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode* next;  // 08

    void BSSimpleList_TESFile_AddTail(void* const& value, ListNode* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode::BSSimpleList_TESFile_AddTail(void* const& value, ListNode* (*apAllocateFn)(void* value, void* apArg), void* apArg)
{
    if (value == NULL)
    {
        return;
    }
    ListNode* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (apAllocateFn != NULL)
        {
            node->next = apAllocateFn(value, apArg);
            return;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(ListNode), 0, false);
        node->next = memory ? new (memory) ListNode(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace ns_BSSimpleList_TESFile_AddTail

// @f4 0x140126e70  bscore/BSTArray.inl:731
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BGSHotloadCompletedEvent(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}

// @f4 0x140126eb0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESDataHandlerPostBuildFileListEvent {
struct BSTEventSinkTESDataHandlerPostBuildFileListEvent;  // BSTEventSink<TESDataHandlerPostBuildFileListEvent>

// BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESDataHandlerPostBuildFileListEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_TESDataHandlerPostBuildFileListEvent

// @f4 0x140126ef0  bscore/BSTArray.inl:731
namespace ns_BSTArray_NavMesh_BSScrapArrayAllocator_AddUninitialized {
struct NavMesh;  // NavMesh
class ScrapHeap;

// BSTArray<NavMesh*, BSScrapArrayAllocator>
struct NavMeshPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NavMeshPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NavMesh*));
}
}   // namespace ns_BSTArray_NavMesh_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140126f30  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESFile_BSScrapArrayAllocator_AddUninitialized {
struct TESFile;  // TESFile
class ScrapHeap;

// BSTArray<TESFile*, BSScrapArrayAllocator>
struct TESFilePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESFilePtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESFile*));
}
}   // namespace ns_BSTArray_TESFile_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140126f70  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESFile_BSTArrayHeapAllocator_AddUninitialized {
struct TESFile;  // TESFile

// BSTArray<TESFile*, BSTArrayHeapAllocator>
struct TESFilePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESFilePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESFile*));
}
}   // namespace ns_BSTArray_TESFile_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140126fb0  bscore/BSTArray.inl:731
namespace ns_BSTArray_TESForm_BSScrapArrayAllocator_AddUninitialized {
struct TESForm;  // TESForm
class ScrapHeap;

// BSTArray<TESForm*, BSScrapArrayAllocator>
struct TESFormPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESFormPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESForm*));
}
}   // namespace ns_BSTArray_TESForm_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140126ff0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_TESDataHandler {
struct BSTSmartPointerNavMeshBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerNavMeshBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerNavMeshBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_TESDataHandler

// @f4 0x140127030  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSFixedStringCS_BSScrapArrayAllocator_AddUninitialized {
struct BSFixedStringCS;  // BSFixedStringCS
class ScrapHeap;

// BSTArray<BSFixedStringCS, BSScrapArrayAllocator>
struct BSFixedStringCSArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSFixedStringCSArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSFixedStringCS) */);
}
}   // namespace ns_BSTArray_BSFixedStringCS_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140127070  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_bool_BSTScatterTableDefaultKVStorage {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_bool_BSTScatterTableDefaultKVStorage(void*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, static_cast<uint64_t>(auiCount) * 16, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_bool_BSTScatterTableDefaultKVStorage

// @f4 0x1401270c0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFixedString_TESForm {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSFixedString, TESForm*>: one slot of the hash table.
struct BSFixedStringTESFormEntry {
    void* key;
    void* value;
    BSFixedStringTESFormEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, TESForm*>>
struct BSFixedStringTESFormEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BSFixedString_TESForm(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSFixedStringTESFormEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BSFixedString_TESForm(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(BSFixedStringTESFormEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSFixedString_TESForm

// @f4 0x140127110  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_Stream {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResource::Stream,BSTSmartPointerIntrusiveRefCount>>>
struct BSFixedStringBSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_Stream(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSFixedStringBSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountEntryAllocator::BSTScatterTableHeapAllocator_Allocate_Stream(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(BSFixedStringBSTSmartPointerBSResource_StreamBSTSmartPointerIntrusiveRefCountEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_Stream

// @f4 0x140127180  gamebryo/corelibs/nimain/nitdefaultallocator.h:30
namespace ns_DFALL_NiTListItem_TESForm_Allocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* DFALL_NiTListItem_TESForm_Allocate()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 24, 0, false);
}
}   // namespace ns_DFALL_NiTListItem_TESForm_Allocate

// @f4 0x140127220  bscore/bsstring.h:223
char* BSstristr(char* apString1, const char* apString2);

// src: PC_PDB_2019 0x140127220
char* BSstristr(char* apString1, const char* apString2) {
    int iLength1 = static_cast<int>(strlen(apString1));
    int iLength2 = static_cast<int>(strlen(apString2));
    for (int i = 0; i < iLength1 - iLength2 + 1; ++i) {
        int j;
        for (j = 0; j < iLength2; ++j) {
            if (tolower(apString1[i + j]) != tolower(apString2[j]))
                break;
        }
        if (j == iLength2)
            return apString1 + i;
    }
    return 0;
}

// @f4 0x140127460  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BGSHotloadCompletedEvent {
struct BSTEventSinkBGSHotloadCompletedEvent;  // BSTEventSink<BGSHotloadCompletedEvent>

// BSTArray<BSTEventSink<BGSHotloadCompletedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSHotloadCompletedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBGSHotloadCompletedEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSHotloadCompletedEvent

// @f4 0x140127490  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_TESDataHandlerPostBuildFileListEvent {
struct BSTEventSinkTESDataHandlerPostBuildFileListEvent;  // BSTEventSink<TESDataHandlerPostBuildFileListEvent>

// BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_TESDataHandlerPostBuildFileListEvent

// @f4 0x1401274c0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BGSStoryManagerNodeBase_BSTArrayHeapAllocator_Clear {
struct BGSStoryManagerNodeBase;  // BGSStoryManagerNodeBase

// BSTArray<BGSStoryManagerNodeBase*, BSTArrayHeapAllocator>
struct BGSStoryManagerNodeBasePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSStoryManagerNodeBasePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSStoryManagerNodeBase_BSTArrayHeapAllocator_Clear

// @f4 0x1401274f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_NavMesh_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_NavMesh_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_NavMesh_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_NavMesh_BSScrapArrayAllocator_Clear

// @f4 0x140127520  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESFile_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_TESFile_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_TESFile_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_TESFile_BSScrapArrayAllocator_Clear

// @f4 0x140127550  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESFile_BSTArrayHeapAllocator_Clear {
struct TESFile;  // TESFile

// BSTArray<TESFile*, BSTArrayHeapAllocator>
struct TESFilePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESFilePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_TESFile_BSTArrayHeapAllocator_Clear

// @f4 0x140127580  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESForm_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_TESForm_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_TESForm_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_TESForm_BSScrapArrayAllocator_Clear

// @f4 0x1401275b0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_TESObjectWEAP_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_TESObjectWEAP_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_TESObjectWEAP_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_TESObjectWEAP_BSScrapArrayAllocator_Clear

// @f4 0x1401275e0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTSmartPointer_NavMesh {
struct NavMesh {
    virtual void Destroy(int freeMem);
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    volatile long refCount;
};

struct ScrapArr {
    NavMesh** data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear_BSTSmartPointer_NavMesh(bool freeMem);
};

// src: reasoned name (clear refcounted scrap array, optionally freeing buffer)
void ScrapArr::BSTArray_Clear_BSTSmartPointer_NavMesh(bool abFreeMemory) {
    NavMesh** p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                NavMesh* obj = *p;
                if (obj && _InterlockedDecrement(&obj->refCount) == 0) {
                    obj->Destroy(1);
                }
                ++p;
                --i;
            } while (i);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTSmartPointer_NavMesh

// @f4 0x140127660  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSFixedStringCS_BSScrapArrayAllocator_Clear {
extern "C" void BSFixedStringCS_dtor(void*);
extern "C" void BSScrapArrayAllocator_Deallocate(void*);
struct Elem {
    uint64_t v;
};
struct Arr {
    uint64_t u0;
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_BSFixedStringCS_BSScrapArrayAllocator_Clear(Arr* arr, bool abFreeMemory) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSFixedStringCS_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_BSFixedStringCS_BSScrapArrayAllocator_Clear

// @f4 0x140127750  bsresource/bsresourceentrycache.h:756
namespace ns_BSResource_REntryCache_Clear_BSAnimationDBData {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}

	long Exchange(volatile long aiValue)
	{
		return _InterlockedExchange(&iValue, aiValue);
	}
};

struct Cache
{
	Ctrl kCtrl;
	void** ppEntries;
	unsigned int uiCount;
	unsigned int uiA;
	unsigned int uiB;

	void AcquireWriteCtrl(BSSafeSleep& arSleep)
	{
		while (kCtrl.CompareExchange(0, 0x80000000) != 0)
			arSleep.Wait();
		_mm_mfence();
	}

	void ReleaseWriteCtrl()
	{
		_mm_mfence();
		kCtrl.Exchange(0);
	}
};

void BSResource_REntryCache_Clear_BSAnimationDBData(Cache* apThis)
{
	BSSafeSleep kSleep;
	kSleep.uiCount = 0;
	apThis->AcquireWriteCtrl(kSleep);
	for (unsigned int i = 0; i < apThis->uiCount; ++i)
		apThis->ppEntries[i] = 0;
	apThis->uiA = 0;
	apThis->uiB = 0;
	apThis->ReleaseWriteCtrl();
}
}   // namespace ns_BSResource_REntryCache_Clear_BSAnimationDBData

// @f4 0x140127810  shared/fileio/TESFile.h:755
namespace ns_TESFileCollection_Clear {
struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase { void Clear() { if (data) { Deallocate(); size = 0; } } };
struct TESFileCollection { HeapArray first; HeapArray second; void Clear(); };
void TESFileCollection::Clear() { first.Clear(); second.Clear(); }
}   // namespace ns_TESFileCollection_Clear

// @f4 0x140127920  shared/tesforms/character/BGSRelationship.h:143
// addr: 0x140127920
// src: public PDB name BGSRelationship::ClearRelationshipMap, PC_PDB_2019 0x140127920

struct RelationshipEntry {
    void* key;
    void* value;
    RelationshipEntry* next;
};

struct RelationshipMap {
    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    void* sentinel;
    void* pad20;
    RelationshipEntry* entries;
};

extern RelationshipMap BGSRelationship_RelationshipMap;
extern void BSTScatterTableKernel_NoOpFunctor_BGSRelationship(RelationshipEntry* entry, void** value);

void BGSRelationship_ClearRelationshipMap()
{
    RelationshipEntry* entry = BGSRelationship_RelationshipMap.entries;
    if (entry) {
        uint32_t count = BGSRelationship_RelationshipMap.capacity;
        while (count) {
            --count;
            if (entry->next) {
                BSTScatterTableKernel_NoOpFunctor_BGSRelationship(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
    } else {
        BGSRelationship_RelationshipMap.capacity = 0;
    }
    BGSRelationship_RelationshipMap.free = BGSRelationship_RelationshipMap.capacity;
    BGSRelationship_RelationshipMap.good = BGSRelationship_RelationshipMap.capacity;
}

// @f4 0x1401279c0  bsshader/shaders/BSImagespaceShaderLensFlare.h:90
namespace ns_BSLensFlareSpriteRenderData_ClearTexture {
extern "C" void BSResource_RHandleType_operator_assign_TESDataHandler(void* self, uint32_t value);

struct NiTexture {
    virtual void unused0();
    virtual void Release();
    long m_uiRefCount;
};

struct BSLensFlareSpriteRenderData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t TextureName;
    uint64_t hTexture;
    NiTexture* spLoadedTexture;
};

extern "C" void BSLensFlareSpriteRenderData_ClearTexture(BSLensFlareSpriteRenderData* self)
{
    NiTexture* ptr = self->spLoadedTexture;
    if (ptr != nullptr) {
        self->spLoadedTexture = nullptr;
        if (_InterlockedDecrement(&ptr->m_uiRefCount) == 0) {
            ptr->Release();
        }
    }
    BSResource_RHandleType_operator_assign_TESDataHandler(&self->hTexture, 0);
}
}   // namespace ns_BSLensFlareSpriteRenderData_ClearTexture

// @f4 0x140127b50  gamebryo/corelibs/nimain/NiTArray.inl:400
namespace ns_NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_Compact {
extern "C" void* NiMalloc_uint64(uint64_t size);
extern "C" void NiFree_NiMemoryDefines(void* ptr);

struct Cls {
    uint8_t unk00[8];
    void** data;
    uint16_t unk10;
    uint16_t unk12;
    uint16_t unk14;
};

extern "C" void NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_Compact(Cls* self)
{
    uint16_t ax = self->unk14;
    uint16_t dx = self->unk12;
    if (ax == dx) {
        return;
    }
    uint16_t di = 0;
    if (ax != 0) {
        uint16_t cx = di;
        uint16_t r8w = di;
        if (di < dx) {
            do {
                void** data2 = self->data;
                void* rdx = data2[cx];
                if (rdx != nullptr) {
                    if (data2[r8w] != rdx) {
                        data2[r8w] = rdx;
                    }
                    ++r8w;
                }
                ++cx;
            } while (cx < self->unk12);
        }
    }
    uint16_t ax2 = self->unk14;
    void** rsi = self->data;
    self->unk12 = ax2;
    self->unk10 = ax2;
    if (ax2 != 0) {
        void** rax = static_cast<void**>(NiMalloc_uint64(static_cast<uint64_t>(ax2) << 3));
        self->data = rax;
        if (di < self->unk12) {
            do {
                uint16_t idx = di;
                ++di;
                self->data[idx] = rsi[idx];
            } while (di < self->unk12);
        }
    } else {
        self->data = nullptr;
    }
    NiFree_NiMemoryDefines(rsi);
}
}   // namespace ns_NiTArray_TESObjectCELL_NiTMallocInterface_TESObjectCELL_Compact

// @f4 0x140127c70  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BSFixedString_TESForm {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct LinkTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor_2(LinkTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_BSFixedString_TESForm(LinkTarget* apEntry, void* apNext, void* aKey, void** aValue)
{
    if (apEntry == 0)
        return;
    BSFixedString_ctor_2(apEntry, aKey);
    apEntry->unk08 = *aValue;
    apEntry->unk10 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSFixedString_TESForm

// @f4 0x140127cc0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BSResource {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct RefCounted {
    uint8_t unk00[0xc];
    volatile long refCount;
};

struct Cls {
    void* unk00;
    void* unk08;
    void* unk10;
};

extern "C" void BSTScatterTableKernel_ConstructEntry_BSResource(Cls* apEntry, void* apNext, void* aKey, RefCounted** aValue)
{
    if (apEntry == nullptr) {
        return;
    }
    BSFixedString_ctor_2(apEntry, aKey);
    apEntry->unk08 = *aValue;
    RefCounted* r8 = *aValue;
    if (r8 != nullptr) {
        long eax = r8->refCount;
        long edx;
        do {
            edx = eax;
            long ecx = eax + 0x1000;
            eax = _InterlockedCompareExchange(&r8->refCount, ecx, eax);
        } while (eax != edx);
    }
    apEntry->unk10 = apNext;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSResource

// @f4 0x140127d70  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_TESForm {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate_uint_TESForm(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_TESForm

// @f4 0x140127db0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_bool {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate_uint_bool(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_uint_bool

// @f4 0x140127df0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedString_TESForm {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate_BSFixedString_TESForm(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSFixedString_TESForm

// @f4 0x140127e30  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_Stream {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate_Stream(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_Stream

// @f4 0x140127e70  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSRelationship {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void BSTScatterTableHeapAllocator_Deallocate_BGSRelationship(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSRelationship

// @f4 0x140127ec0  gamebryo/corelibs/nimain/nitdefaultallocator.h:34
namespace ns_DFALL_NiTListItem_TESForm_Deallocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);


void DFALL_NiTListItem_TESForm_Deallocate(void*, void* p)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
}
}   // namespace ns_DFALL_NiTListItem_TESForm_Deallocate

// @f4 0x140127f20  game/savegame/buffers/BGSLoadGameBuffer.h:44
namespace ns_BGSLoadGameBuffer_DeleteBuffer {
struct BGSLoadGameBuffer;

struct BGSLoadGameBuffer
{
	char pad00[0x8];
	unsigned __int64 Buffer_pBuffer;
	unsigned __int64 Buffer_pScrapHeap;
	unsigned int Buffer_uiSize;
	char pad1c[0x4];
	unsigned __int64 u20;
    void DeleteBuffer();
};

void ScrapHeap_Deallocate(unsigned __int64, unsigned __int64);

void BGSLoadGameBuffer::DeleteBuffer()
{
	ScrapHeap_Deallocate(Buffer_pScrapHeap, Buffer_pBuffer);
	Buffer_pBuffer = 0;
	Buffer_pScrapHeap = 0;
	Buffer_uiSize = 0;
	u20 = 0;
}
}   // namespace ns_BGSLoadGameBuffer_DeleteBuffer

// @f4 0x140127f50  game/savegame/buffers/BGSSaveLoadBuffer.h:86
namespace ns_BGSSaveLoadScrapBuffer_DeleteBuffer {
// A scrap-heap-backed array: the data block, the heap that owns it and the
// element count.  src: reasoned name (BSScrapArray layout)
struct BGSSaveLoadScrapBuffer
{
    void* pBuffer;        // 0x00
    ScrapHeap* pScrapHeap;        // 0x08
    uint32_t uiSize;    // 0x10
};

// Returns a block to a scrap heap.  src: reasoned name
extern "C" void ScrapHeap_Deallocate(void* heap, void* block);

// Releases the array's block and leaves the array empty.
extern "C" void BGSSaveLoadScrapBuffer_DeleteBuffer(BGSSaveLoadScrapBuffer* self)
{
    ScrapHeap_Deallocate(self->pScrapHeap, self->pBuffer);
    self->pBuffer = 0;
    self->pScrapHeap = 0;
    self->uiSize = 0;
}
}   // namespace ns_BGSSaveLoadScrapBuffer_DeleteBuffer

// @f4 0x140127f80  gamebryo/corelibs/nimain/nitpointerlistbase.inl:50
namespace ns_NiTPointerListBase_DFALL_NiTListItem_TESForm_TESForm_DeleteItem {
struct Obj { uint8_t unknown0[0x10]; void* f10; };
struct Cache;
extern int MemoryManager_Instance_uiinitFence;
extern Cache MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(Cache* cache, int* state);
void MemoryManager_Deallocate(Cache* cache, void* entry, int flag);
// Clears the slot and returns the object to the cache.
void NiTPointerListBase_DFALL_NiTListItem_TESForm_TESForm_DeleteItem(void* a, Obj* pkItem)
{
    pkItem->f10 = 0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pkItem, 0);
}
}   // namespace ns_NiTPointerListBase_DFALL_NiTListItem_TESForm_TESForm_DeleteItem

// @f4 0x140127fd0  bsmain/bspointerhandlemanager.h:338
namespace ns_BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESDataHandler {
// Handle table entry: 16 bytes. The first word chains the free entries in bits 0-20, holds
// the generation of the handle that owns the entry in bits 21-25 and an in-use bit.
struct HandleEntry
{
    union
    {
        struct
        {
            uint32_t index : 21;
            uint32_t generation : 5;
            uint32_t allocated : 1;
            uint32_t reserved : 5;
        };
        uint32_t packed;
    };
    uint32_t unk04;     // 04
    void* object;       // 08
};

// Object a handle refers to: a virtual interface and a reference count word.
class NiRefObject
{
public:
    virtual void unk00();
    virtual void DeleteThis();

    long m_uiRefCount;  // 08
};

// The table the handles index into.
struct HandleTable
{
    volatile uint32_t lastFreed;        // 00
    volatile uint32_t freeListHead;     // 04
    BSSpinLock lock;            // 08
    HandleEntry entries[1];     // 10
};

extern HandleTable BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead;

void BSReadWriteLock_LockForWrite(BSSpinLock* lock);
void BSReadWriteLock_UnlockWrite(BSSpinLock* lock);

void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESDataHandler(uint32_t* aHandle)
{
    if (*aHandle == 0)
        return;

    BSReadWriteLock_LockForWrite(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.lock);

    uint32_t id = *aHandle;
    uint32_t index = id & 0x1FFFFF;
    HandleEntry* entry = &BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.entries[index];

    uint32_t packed = entry->packed;
    if ((packed & 0x04000000) != 0 && ((packed ^ id) & 0x03E00000) == 0)
    {
        NiRefObject* first = (NiRefObject*)entry->object;
        entry->packed = packed & ~0x04000000u;
        first->m_uiRefCount &= 0x3FF;

        NiRefObject* object = (NiRefObject*)entry->object;
        if (object != 0)
        {
            entry->object = 0;
            if ((_InterlockedDecrement(&object->m_uiRefCount) & 0x3FF) == 0)
                object->DeleteThis();
        }

        uint32_t head = BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.freeListHead;
        if (head == 0xFFFFFFFF)
        {
            BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.lastFreed = index;
        }
        else
        {
            BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.entries[BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.freeListHead].index = index;
        }

        entry->index = index;
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.freeListHead = index;
    }

    BSReadWriteLock_UnlockWrite(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_iFreeListHead.lock);
}
}   // namespace ns_BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESDataHandler

// @f4 0x140128110  bscore/BSTScatterTable.h:211
namespace ns_BSTScatterTableKernel_DestructEntry_BSResource {
extern "C" long _InterlockedCompareExchange(long* destination, long exchange, long comparand);

struct BSFixedString
{
    ~BSFixedString();
};

struct Stream
{
    virtual void unknown000(int value);
    uint8_t unknown008[4];
    long uiFlags;
};

struct Object
{
    BSFixedString string;
    Stream* refCounted;
    uint64_t unknown010;
};

void BSTScatterTableKernel_DestructEntry_BSResource(Object* apEntry)
{
    apEntry->unknown010 = 0;
    Stream* refCounted = apEntry->refCounted;
    if (refCounted != NULL)
    {
        long oldValue = refCounted->uiFlags;
        long newValue;
        long previous;
        do
        {
            previous = oldValue;
            newValue = oldValue - 0x1000;
            oldValue = _InterlockedCompareExchange(&refCounted->uiFlags, newValue, oldValue);
        } while (oldValue != previous);
        if ((newValue & 0xfffff000) == 0)
            refCounted->unknown000(1);
    }
    apEntry->string.~BSFixedString();
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_BSResource

// @f4 0x140128200  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_TESDataHandler {
struct NavMesh {
    virtual ~NavMesh();
    uint64_t head[5];
    long uiRefCount;
};

struct PtrElem {
    NavMesh* ptr;
    ~PtrElem() {
        NavMesh* o = ptr;
        if (o && _InterlockedDecrement(&o->uiRefCount) == 0) {
            delete o;
        }
    }
};

struct Arr {
    PtrElem* data;
    uint32_t cap;
    uint32_t extra;
    uint32_t size;
    void DestructItems(uint32_t idx, uint32_t count);
};

// src: PC_PDB_2019 0x140128200
void Arr::DestructItems(uint32_t aiStartIndex, uint32_t aiCount) {
    PtrElem* p = &data[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i) {
        p->~PtrElem();
        ++p;
    }
}
}   // namespace ns_BSTArray_DestructItems_TESDataHandler

// @f4 0x140128250  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSFixedStringCS_BSScrapArrayAllocator_DestructItems {
class ScrapHeap;

class BSFixedStringCS;
extern void BSFixedStringCS_dtor(BSFixedStringCS* string);

class BSFixedStringCS {
    const char* text;
public:
    ~BSFixedStringCS() { BSFixedStringCS_dtor(this); }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x140128250
void BSTArray<BSFixedStringCS, BSScrapArrayAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    BSFixedStringCS* first = static_cast<BSFixedStringCS*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~BSFixedStringCS();
}
}   // namespace ns_BSTArray_BSFixedStringCS_BSScrapArrayAllocator_DestructItems

// @f4 0x140128290  shared/fileio/TESDataHandler.cpp:564
namespace ns_InitJL_DoCopyPhasesAndActions {
// addr: 0x140128290
// src: reasoned name

struct SceneBase {
    char pad[1];
};


struct InitJLPhaseList {
    char pad_0000[0xc38];
    BGSScene** items;
    char pad_0c40[0x8];
    uint32_t count;
};

struct InitJLState {
    char pad_0000[0x8];
    InitJLPhaseList* phases;
};

extern InitJLState* InitJL_spInitJL;

void InitJL_DoCopyPhasesAndActions(void*)
{
    InitJLPhaseList* list = InitJL_spInitJL->phases;
    BGSScene** cur = nullptr;
    if (list->count) cur = list->items;
    BGSScene** end = nullptr;
    if (list->count) {
        end = list->items;
        end = end + list->count;
    }
    for (; cur != end; cur++) {
        if (*cur != nullptr) {
            (*cur)->CopyInheritedPhasesAndActions();
        }
    }
}
}   // namespace ns_InitJL_DoCopyPhasesAndActions

// @f4 0x1401282f0  shared/fileio/TESDataHandler.cpp:604
namespace ns_InitJL_DoExtInit {

// src: PC_PDB_2019 0x1404969b0
class TESWorldSpace {
public:
    static void PutAllFullLODRefsInSky();
};

// src: reasoned from the form array iterator and contiguous pointer storage
class FormIterator {
public:
    FormIterator() : entry(nullptr) {}
    explicit FormIterator(TESForm* const* entry) : entry(entry) {}

    FormIterator& operator++()
    {
        ++entry;
        return *this;
    }

    FormIterator& operator+=(uint32_t count)
    {
        entry += count;
        return *this;
    }

    bool operator!=(const FormIterator& other) const { return entry != other.entry; }
    TESForm* const& operator*() const { return *entry; }

private:
    TESForm* const* entry;
};

// src: reasoned from the allocator and count fields of the form arrays
struct FormArray : BSTArrayHeapAllocator, BSTArrayBase {
    FormIterator begin() const
    {
        FormIterator result;
        if (size)
            result = FormIterator(static_cast<TESForm* const*>(data));
        return result;
    }

    FormIterator end() const
    {
        FormIterator result;
        if (size)
            result = FormIterator(static_cast<TESForm* const*>(data) + size);
        return result;
    }
};

// src: reasoned from the worldspace form type and the data handler's form table
struct TESObjectList; // src: TESDataHandler::ConstructObjectList

struct TESDataHandler {
    enum { kWorldSpace = 0x4A }; // src: RTTI for the worldspace form factory

    bool singletonInitialized;
    BSSpinLock eventLock;
    FormArray eventSinks;
    FormArray pendingRegistrations;
    FormArray pendingUnregistrations;
    bool notifyingSinks;
    TESObjectList* objectList;
    FormArray formArrays[kWorldSpace + 1];
};

namespace {
// src: PC_PDB_2019 0x1401282f0
class InitJL {
public:
    static void DoExtInit(void*);

    void* jobList; // src: reasoned from the initialization job context
    TESDataHandler* dataHandler;
};
}

extern std::unique_ptr<InitJL> InitJL_spInitJL; // src: spInitJL

namespace {
// src: PC_PDB_2019 0x1401282f0
void InitJL::DoExtInit(void*)
{
    const FormArray& forms = InitJL_spInitJL->dataHandler->formArrays[TESDataHandler::kWorldSpace];
    for (TESForm* form : forms) {
        if (form)
            form->InitItem();
    }
    return TESWorldSpace::PutAllFullLODRefsInSky();
}
}
}   // namespace ns_InitJL_DoExtInit

// @f4 0x140128350  shared/fileio/TESDataHandler.cpp:587
namespace ns_InitJL_DoGetNVInfoMap {
extern void* tes_2;

void* TES_GetNavMeshInfoMap(void*);
void TESForm_InitItem(void*);

void InitJL_DoGetNVInfoMap()
{
    TESForm_InitItem(TES_GetNavMeshInfoMap(tes_2));
}
}   // namespace ns_InitJL_DoGetNVInfoMap

// @f4 0x140128370  shared/fileio/TESDataHandler.cpp:573
namespace ns_InitJL_DoInitAV {
// Same code as 0x14019c020 (matched). Original name unknown.
void ActorValue_InitializeActorValues();

void InitJL_DoInitAV(void)
{
    ActorValue_InitializeActorValues();
    return;
}
}   // namespace ns_InitJL_DoInitAV

// @f4 0x140128380  shared/fileio/TESDataHandler.cpp:577
namespace ns_InitJL_DoInitStoryNodes {
// src: PC_PDB_2019 0x140128380 (Shared/FileIO/TESDataHandler.cpp)

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced to the iteration used here)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin()
    {
        T* p = 0;
        if (size)
            p = (T*)data;
        return p;
    }

    T* end() { return !size ? 0 : (T*)data + size; }

    template <class F>
    void ForEach(F& aFunctor)
    {
        for (T* it = begin(), *last = end(); it != last; ++it)
            aFunctor(*it);
    }
};


// src: PC_PDB_2019 (TESDataHandler, reduced to the story manager node arrays)
class TESDataHandler
{
public:
    char m_unk000[0xb48];
    BSTArray<BGSStoryManagerBranchNode*> BranchNodes;   // b48 (form type array)
    BSTArray<BGSStoryManagerQuestNode*> QuestNodes;     // b60
    BSTArray<BGSStoryManagerEventNode*> EventNodes;     // b78
};

namespace
{
    // calls InitItem on every form it is given  (reasoned name)
    struct InitItemFunctor
    {
        void operator()(TESForm* apForm)
        {
            if (apForm)
                apForm->InitItem();
        }
    };

    // src: PC_PDB_2019
    class InitJL
    {
    public:
        static void DoInitStoryNodes(void* apData);

        void* pJobList;                    // 00 (reasoned name)
        TESDataHandler* pDataHandler;      // 08 (reasoned name)
    };
}

extern std::unique_ptr<InitJL> InitJL_spInitJL;   // InitJL::spInitJL

void InitJL::DoInitStoryNodes(void* apData)
{
    InitItemFunctor functor;
    InitJL_spInitJL->pDataHandler->BranchNodes.ForEach(functor);
    InitJL_spInitJL->pDataHandler->QuestNodes.ForEach(functor);
    InitJL_spInitJL->pDataHandler->EventNodes.ForEach(functor);
}
}   // namespace ns_InitJL_DoInitStoryNodes

// @f4 0x140128480  shared/fileio/TESDataHandler.cpp:552
namespace ns_InitJL_DoInits {
void TESForm_InitItem(void* object);

struct Slot
{
    char pad00[0x68];
    void** data;                // 0x68
    char pad70[0x8];
    uint32_t size;              // 0x78
    char pad7c[0x4];

    void** begin() { return size == 0 ? 0 : data; }
    void** end() { return size == 0 ? 0 : data + size; }
};

struct Manager
{
    char pad00[0x8];
    char* slots;                // 0x08
};

extern Manager* InitJL_spInitJL;

void InitJL_DoInits(int apData)
{
    Slot* slot = (Slot*)(InitJL_spInitJL->slots + (int64_t)apData * 0x18);
    void** it = slot->begin();
    void** last = slot->end();
    for (; it != last; ++it)
    {
        if (*it)
            TESForm_InitItem(*it);
    }
}
}   // namespace ns_InitJL_DoInits

// @f4 0x1401284f0  shared/fileio/TESDataHandler.cpp:616
namespace ns_InitJL_DoIntInit {
struct Object2;

struct Object2
{
    uint8_t pad0[0xf60];
    void* mf60;
    uint8_t padf68[0x2];
    uint16_t mf6a;
};

struct StackObj20
{
    void* m0;
    void* m8;
    void* m10;
    int m18;
    uint8_t pad1c[0x4];
    void* m20;
    unsigned char m28[40]; // +0x28
};

extern unsigned char BGSLoadFormBuffer_vftable[];
extern uint8_t* InitJL_spInitJL;
void* TESObjectCELL_InitItem(void*, void*);
void* BGSLoadFormData_ctor(void*);
void* BGSLoadGameBuffer_ctor(void*);
void* BGSLoadGameBuffer_dtor(void*);
void* ScrapHeap_Deallocate(void*, void*);

void InitJL_DoIntInit()
{
    StackObj20 lfb;
    BGSLoadGameBuffer_ctor(&lfb);
    BGSLoadFormData_ctor(lfb.m28);
    lfb.m0 = BGSLoadFormBuffer_vftable;
    Object2* value8 = (Object2*)(*((uint64_t*)InitJL_spInitJL + 1));
    int count = value8->mf6a;
    if (count != 0)
    {
        Object2* value4 = value8;
        __int64 cur = 0;
        unsigned __int64 cur2 = (unsigned int)count;
        do
        {
            if ((*(void**)((uint8_t*)value4->mf60 + cur)) != 0)
            {
                TESObjectCELL_InitItem((*(void**)((uint8_t*)value4->mf60 + cur)), &lfb);
            }
            cur = cur + 8;
            cur2 = cur2 - 1;
        } while ((cur2) != 0);
    }
    ScrapHeap_Deallocate(lfb.m10, lfb.m8);
    lfb.m8 = 0;
    lfb.m10 = 0;
    lfb.m18 = 0;
    lfb.m20 = 0;
    BGSLoadGameBuffer_dtor(&lfb);
}
}   // namespace ns_InitJL_DoIntInit

// @f4 0x1401285c0  shared/fileio/TESDataHandler.cpp:521
namespace ns_InitJL_DoIt {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* InitJL_spInitJL;

void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSJobs_JobList_dtor(void*);
void BSJobs_JobList_Submit(void*, int, int);
void BSJobs_JobList_Wait(void*);

void InitJL_DoIt()
{
    BSJobs_JobList_Submit(InitJL_spInitJL, 0, 0);
    BSJobs_JobList_Wait(InitJL_spInitJL);
    void* value = InitJL_spInitJL;
    if (value != 0) {
        BSJobs_JobList_dtor(value);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        InitJL_spInitJL = 0;
    }
}
}   // namespace ns_InitJL_DoIt

// @f4 0x140128640  shared/fileio/TESDataHandler.cpp:583
namespace ns_InitJL_DoTemplateActorBaseCopy {
class TESDataHandler;

struct InitJobListData
{
    uint64_t unk00;                // the job list itself starts here
    TESDataHandler* dataHandler;   // 0x08
};
extern InitJobListData* InitJL_spInitJL;

void TESDataHandler_TemplateActorBaseCopy(TESDataHandler* dataHandler);

// Job "TemplateActorBC" that TESDataHandler::InitAllForms adds to its job list; the argument of the job is not used.
void InitJL_DoTemplateActorBaseCopy(void* jobData)
{
    TESDataHandler_TemplateActorBaseCopy(InitJL_spInitJL->dataHandler);
}
}   // namespace ns_InitJL_DoTemplateActorBaseCopy
