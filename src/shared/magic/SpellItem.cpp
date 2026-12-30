// Functions of shared/magic/SpellItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "shared/ManagedObject.h"
#include "shared/MatchContext.h"
#include "shared/PointerList.h"
#include "Actor.h"
#include "TESForm.h"
#include "BaseFormComponent.h"
#include "fields/SpellItem.h"
#include "types/BGSEquipSlot.h"
#include "enums/BSContainer.h"
#include "enums/MagicSystem.h"

// @f4 0x14007d200  bsmain/BSModelDB.h:365
namespace ns_SpellItem_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* SpellItem_lambda_3763db3e_ctor(PairB220* self, void* _ArHandle, void* _Pres)
{
    self->first = _ArHandle;
    self->second = _Pres;
    return self;
}
}   // namespace ns_SpellItem_lambda_3763db3e_ctor

// @f4 0x14007d220  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool SpellItem_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::SpellItem_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x14007d260  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SpellItem_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* SpellItem_lambda_3917b636_ctor(unsigned int* self, const unsigned int* _AeNewPriority)
{
    *self = *_AeNewPriority;
    return self;
}
}   // namespace ns_SpellItem_lambda_3917b636_ctor

// @f4 0x14007d270  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SpellItem_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool SpellItem_lambda_3917b636_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_SpellItem_lambda_3917b636_operator_call

// @f4 0x14007d2c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SpellItem_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SpellItem_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_SpellItem_lambda_4b841932_operator_call

// @f4 0x14007d490  shared/magic/SpellItem.cpp:62
namespace ns_SpellItem_dtor {
struct FormVTable;

struct SpellItem
{
    const FormVTable* spellVtable;
    uint64_t SourceFiles;
    uint64_t unidentified10;
    uint64_t unidentified18;
    uint64_t unidentified20;
    uint64_t unidentified28;
    uint64_t unidentified30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unidentified40;
    uint64_t unidentified48;
    uint64_t unidentified50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    const FormVTable* nameVtable;
    uint64_t strFullName;
    const FormVTable* keywordVtable;
    const FormVTable* keywordInterfaceVtable;
    uint64_t pKeywordsA;
    uint64_t unidentified90;
    uint64_t listOfEffects_pBuffer;
    uint64_t unidentifieda0;
    uint64_t unidentifieda8;
    uint64_t unidentifiedb0;
    uint64_t pAVEffectSetting;
    uint64_t unidentifiedc0;
    uint64_t spPreloadedItem;
    const FormVTable* componentVtable;
    uint64_t pEquipSlot;
    const FormVTable* equipSlotVtable;
    uint64_t pMenuDispObject;
    const FormVTable* descriptionVtable;
};

extern const FormVTable SpellItem_vftable_TESBoundObject;
extern const FormVTable SpellItem_vftable_TESFullName;
extern const FormVTable SpellItem_vftable_BaseFormComponent;
extern const FormVTable SpellItem_vftable_IKeywordFormBase;
extern const FormVTable SpellItem_vftable_BGSEquipType;
extern const FormVTable SpellItem_vftable_BGSMenuDisplayObject;
extern const FormVTable SpellItem_vftable_TESDescription;
extern const FormVTable BaseFormComponent_vftable;

void MagicItem_RemoveAllEffects(SpellItem* spell);
void BGSMenuDisplayObject_dtor(const FormVTable** equipSlot);
void MagicItem_dtor(SpellItem* spell);

void SpellItem_dtor(SpellItem* spell)
{
    spell->spellVtable = &SpellItem_vftable_TESBoundObject;
    spell->nameVtable = &SpellItem_vftable_TESFullName;
    spell->keywordVtable = &SpellItem_vftable_BaseFormComponent;
    spell->keywordInterfaceVtable = &SpellItem_vftable_IKeywordFormBase;
    spell->componentVtable = &SpellItem_vftable_BGSEquipType;
    spell->equipSlotVtable = &SpellItem_vftable_BGSMenuDisplayObject;
    spell->descriptionVtable = &SpellItem_vftable_TESDescription;
    MagicItem_RemoveAllEffects(spell);
    spell->descriptionVtable = &BaseFormComponent_vftable;
    BGSMenuDisplayObject_dtor(&spell->equipSlotVtable);
    spell->componentVtable = &BaseFormComponent_vftable;
    return MagicItem_dtor(spell);
}
}   // namespace ns_SpellItem_dtor

// @f4 0x14007d540  shared/magic/SpellItem.cpp:68
namespace ns_SpellItem_InitializeData {
extern "C" void MagicItem_InitializeData(void*);
extern void* SpellEquipSlot_pForm;

struct SpellItem {
    char pad[0xd0];
    void** comp_vtbl;
    char pad2[0x38];
};

void* SpellItem_InitializeData(SpellItem* self)
{
    *(uint32_t *)&((fields::SpellItem *)self)->data_iCostOverride = 0xffffffff;
    *(uint32_t *)&((fields::SpellItem *)self)->data_eCastingType = 3;
    *(uint64_t*)((char*)self + 0x11c) = 5;
    *(uint64_t*)((char*)self + 0x10c) = 0;
    *(uint32_t *)&((fields::SpellItem *)self)->data_fChargeTime = 0;
    *(uint32_t *)&((fields::SpellItem *)self)->data_fRange = 0;
    *(uint64_t *)&((fields::SpellItem *)self)->data_pCastingPerk = 0;
    MagicItem_InitializeData(self);
    void** vt = self->comp_vtbl;
    return ((void* (*)(void*, void*))vt[8])((char*)self + 0xd0, SpellEquipSlot_pForm);
}
}   // namespace ns_SpellItem_InitializeData

// @f4 0x14007d5b0  shared/magic/SpellItem.cpp:79
namespace ns_SpellItem_ClearData {
class SpellItem;
extern "C" void MagicItem_RemoveAllEffects(void* self);
// src: PC_PDB_2019 0x14007d5b0
void SpellItem_ClearData(SpellItem* self) { MagicItem_RemoveAllEffects(self); }
}   // namespace ns_SpellItem_ClearData

// @f4 0x14007d5c0  shared/magic/SpellItem.cpp:86
namespace ns_SpellItem_InitItemImpl {
class MagicItem;
class SpellItem;
class TESFile;
class TESForm;
class MagicItem {
public:
    virtual void InitItemImpl();
};
class SpellItem {
public:
    virtual void InitItemImpl();
};
class TESForm {
public:
    static TESForm * GetFormByNumericID(unsigned int);
    TESFile * GetFile(int);
    static void AddCompileIndex(unsigned int &, TESFile *);
};

extern uint8_t TESForm_RTTI_Type_Descriptor;
extern uint8_t BGSPerk_RTTI_Type_Descriptor;
extern uint64_t SpellEquipSlot_pForm;

uint64_t RTDynamicCast(uint8_t *, uint64_t, uint8_t * *, uint8_t * *, uint32_t);
inline bool bit_3(uint32_t f) { return (f >> 3) & 1; }

// src: PC_PDB_2019 0x14007d5c0
void SpellItem::InitItemImpl()
{
    uint8_t *self = (uint8_t *)this;
    int64_t v1;
    uint8_t *v2;
    uint8_t *v3;
    uint64_t v4;
    uint32_t uiID;

    if (!bit_3(*(uint32_t *)(self + 0x10))) {
        ((MagicItem *)(self))->MagicItem::InitItemImpl();
        v1 = (*(int64_t (**)(uint8_t *, uint32_t))(*(int64_t *)(self + 0xd0) + 0x38))(self + 0xd0,0);
        if (v1 == 0) {
            (*(void (**)(uint8_t *, uint64_t))(*(int64_t *)(self + 0xd0) + 0x40))(self + 0xd0,SpellEquipSlot_pForm);
        }
        v4 = *(uint64_t *)(self + 0x128);
        uiID = (uint32_t)v4;
        if (uiID != 0) {
            v2 = ((uint8_t *)(((TESForm *)(self))->GetFile(-1)));
            TESForm::AddCompileIndex(*(unsigned int *)(&uiID), (TESFile *)(v2));
            v3 = ((uint8_t *)(TESForm::GetFormByNumericID(uiID)));
            v4 = RTDynamicCast(v3,0,(uint8_t **)(&TESForm_RTTI_Type_Descriptor), (uint8_t **)(&BGSPerk_RTTI_Type_Descriptor),0);
        }
        *(uint64_t *)(self + 0x128) = v4;
    }
    return;
}
}   // namespace ns_SpellItem_InitItemImpl

// @f4 0x14007d680  shared/magic/SpellItem.cpp:141
namespace ns_SpellItem_GetMenuDisplayObject {
class TESBoundObject;
class TESFileArray;
struct SpellItem {
    uint64_t unk00;
    TESFileArray* SourceFiles;
};

void* SpellItem_GetMenuDisplayObject(const SpellItem* self) {
    return self->SourceFiles;
}
}   // namespace ns_SpellItem_GetMenuDisplayObject

// @f4 0x14007d690  shared/magic/SpellItem.cpp:238
struct I {
    virtual void* f0();
    virtual void* f1();
    virtual void* f2();
    virtual void* f3();
    virtual void* f4();
    virtual void* f5();
    virtual void* f6();
    virtual void* f7();
    virtual void* f8();
    virtual void* f9();
    virtual void* f10();
    virtual void* f11();
    virtual void* f12();
    virtual void* f13();
    virtual void* f14();
    virtual void* f15();
    virtual void* f16();
    virtual void* f17();
    virtual void* f18();
    virtual void* f19();
    virtual void* f20();
    virtual void* f21();
    virtual void* f22();
    virtual void* f23();
    virtual void* f24();
    virtual void* f25();
    virtual void* f26();
    virtual void* f27();
    virtual void* f28();
    virtual void* f29();
    virtual void* f30();
    virtual void* f31();
    virtual void* f32();
    virtual void* f33();
    virtual void* f34();
    virtual void* f35();
    virtual void* f36();
    virtual void* f37();
    virtual void* f38();
    virtual void* f39();
    virtual void* f40();
    virtual void* f41();
    virtual void* f42();
    virtual void* f43();
    virtual void* f44();
    virtual void* f45();
    virtual void* f46();
    virtual void* f47();
    virtual void* f48();
    virtual void* f49();
    virtual void* f50();
    virtual void* f51();
    virtual void* f52();
    virtual void* f53();
    virtual void* f54();
    virtual void* f55();
    virtual void* f56();
    virtual void* f57();
    virtual void* f58();
    virtual void* f59();
    virtual void* f60();
    virtual void* f61();
    virtual void* f62();
    virtual void* f63();
    virtual void* f64();
    virtual void* f65();
    virtual void* f66();
    virtual void* f67();
    virtual void* f68();
    virtual void* f69();
    virtual void* f70();
    virtual void* f71();
    virtual void* f72();
    virtual void* f73();
    virtual void* f74();
    virtual void* f75();
    virtual void* f76();
    virtual void* f77();
    virtual void* f78();
    virtual void* f79();
    virtual void* f80();
    virtual void* f81();
    virtual void* f82();
    virtual void* f83();
    virtual void* f84();
    virtual void* f85();
    virtual void* f86();
    virtual void* f87();
    virtual void* f88();
    virtual void* f89();
    virtual void* f90();
    virtual void* f91();
    virtual void* f92();
    virtual void* f93();
    virtual void* f94();
    virtual void* f95();
    virtual void* f96();
    virtual void* f97();
    virtual void* f98();
    virtual void* f99();
    virtual void* f100();
    virtual void* f101();
    virtual void* f102();
    virtual void* f103();
    virtual void* f104();
    virtual void* f105();
    virtual void* f106();
    virtual void* f107();
    virtual void* f108();
    virtual void* f109();
    virtual void* f110();
    virtual void* f111();
    virtual void* f112();
    virtual void* f113();
    virtual void* f114();
    virtual void* f115();
    virtual void* f116();
    virtual void* f117();
    virtual void* f118();
    virtual void* f119();
    virtual void* f120();
    virtual void* f121();
    virtual void* f122();
    virtual void* f123();
    virtual void* f124();
    virtual void* f125();
    virtual void* f126();
    virtual void* f127();
    virtual void* f128();
};

uint32_t SpellItem_IgnoreResistance(I* self)
{
    void* p = self->f128();
    uint32_t bits = *(uint32_t*)((char*)p + 4);
    return (bits >> 20) & 1;
}

// @f4 0x14007d6c0  shared/magic/SpellItem.cpp:245
namespace ns_SpellItem_IgnoreLOS {
struct SpellItem {
    virtual void* f0();
    virtual void* GetFormComponentType();
    virtual void* InitializeDataComponent();
    virtual void* ClearDataComponent();
    virtual void* InitComponent();
    virtual void* f5();
    virtual void* f6();
    virtual void* InitializeData();
    virtual void* ClearData();
    virtual void* Load();
    virtual void* LoadPartial();
    virtual void* LoadEdit();
    virtual void* CreateDuplicateForm();
    virtual void* AddChange();
    virtual void* RemoveChange();
    virtual void* FindInFileFast();
    virtual void* CheckSaveGame();
    virtual void* SaveGame();
    virtual void* LoadGame();
    virtual void* InitLoadGame();
    virtual void* FinishLoadGame();
    virtual void* Revert();
    virtual void* InitItemImpl();
    virtual void* GetRevertFile();
    virtual void* GetDescriptionOwnerFile();
    virtual void* GetSavedFormType();
    virtual void* GetFormDetailedString();
    virtual void* GetKnown();
    virtual void* GetRandomAnim();
    virtual void* GetPlayable();
    virtual void* IsHeadingMarker();
    virtual void* IsHeadtrackMarker();
    virtual void* GetDangerous();
    virtual void* QHasCurrents();
    virtual void* GetObstacle();
    virtual void* QIsLODLandObject();
    virtual void* GetOnLocalMap();
    virtual void* GetMustUpdate();
    virtual void* SetOnLocalMap();
    virtual void* GetIgnoredBySandbox();
    virtual void* SetDelete();
    virtual void* SetAltered();
    virtual void* SaveObjectBound();
    virtual void* LoadObjectBound();
    virtual void* SavePreviewTransform();
    virtual void* LoadPreviewTransform();
    virtual void* IsBoundObject();
    virtual void* IsObject();
    virtual void* IsMagicItem();
    virtual void* IsWater();
    virtual void* f50();
    virtual void* f51();
    virtual void* GetRefCount();
    virtual void* GetTextForParsedSubTag();
    virtual void* Copy();
    virtual void* BelongsInGroup();
    virtual void* CreateGroupData();
    virtual void* GetFormEditorIDLength();
    virtual void* GetFormEditorID();
    virtual void* SetFormEditorID();
    virtual void* IsParentForm();
    virtual void* IsParentFormTree();
    virtual void* IsFormTypeChild();
    virtual void* LoopingActivate();
    virtual void* Activate();
    virtual void* SetFormID();
    virtual void* GetObjectTypeName();
    virtual void* QAvailableInGame();
    virtual void* GetObjectTemplate();
    virtual void* GetPreviewTransform();
    virtual void* GetSoundTagComponent();
    virtual void* GetFilledSlots();
    virtual void* GetFilledSlotsImpl();
    virtual void* GetDesirability();
    virtual void* IsBoundAnimObject();
    virtual void* GetWaterType();
    virtual void* IsAutoCalc();
    virtual void* SetAutoCalc();
    virtual void* f78();
    virtual void* UnClone3D();
    virtual void* IsMarker();
    virtual void* IsOcclusionMarker();
    virtual void* f82();
    virtual void* IncRef();
    virtual void* DecRef();
    virtual void* LoadGraphics();
    virtual void* CreateInstanceData();
    virtual void* GetBaseInstanceData();
    virtual void* GetAttachedMarkersVisible();
    virtual void* SetAttachedMarkersVisible();
    virtual void* QSupportsCountPerInstance();
    virtual void* SetObjectVoiceType();
    virtual void* GetObjectVoiceType();
    virtual void* GetSoundForTag();
    virtual void* f94();
    virtual void* f95();
    virtual void* GetActivateText();
    virtual void* CalculateDoFavor();
    virtual void* HandleRemoveItemFromContainer();
    virtual void* OnRemove3D();
    virtual void* OnCheckModels();
    virtual void* OnCopyReference();
    virtual void* OnFinishScale();
    virtual void* GetSpellType();
    virtual void* SetCastingType();
    virtual void* GetCastingType();
    virtual void* SetDelivery();
    virtual void* GetDelivery();
    virtual void* IsValidDelivery();
    virtual void* GetFixedCastDuration();
    virtual void* GetRange();
    virtual void* IgnoreResistance();
    virtual void* IgnoreLOS();
    virtual void* IsFood();
    virtual void* GetNoAbsorb();
    virtual void* GetNoDualCastModifications();
    virtual void* GetSkillUsageData();
    virtual void* IsPoison();
    virtual void* IsMedicine();
    virtual void* AdjustCost();
    virtual void* GetChargeTime();
    virtual void* GetMaxEffectCount();
    virtual void* GetAssociatedSkill();
    virtual void* IsTwoHanded();
    virtual void* GetChunkID();
    virtual void* CopyMagicItemData();
    virtual void* LoadMagicItemChunk();
    virtual void* LoadChunkDataPostProcess();
    virtual void* f128();
};

uint32_t SpellItem_IgnoreLOS(SpellItem* self)
{
    void* p = self->f128();
    uint32_t bits = *(uint32_t*)((char*)p + 4);
    return (bits >> 19) & 1;
}
}   // namespace ns_SpellItem_IgnoreLOS

// @f4 0x14007d6f0  shared/magic/SpellItem.cpp:253
namespace ns_SpellItem_GetNoAbsorb {
struct SpellItem {
    virtual void* f0();
    virtual void* GetFormComponentType();
    virtual void* InitializeDataComponent();
    virtual void* ClearDataComponent();
    virtual void* InitComponent();
    virtual void* f5();
    virtual void* f6();
    virtual void* InitializeData();
    virtual void* ClearData();
    virtual void* Load();
    virtual void* LoadPartial();
    virtual void* LoadEdit();
    virtual void* CreateDuplicateForm();
    virtual void* AddChange();
    virtual void* RemoveChange();
    virtual void* FindInFileFast();
    virtual void* CheckSaveGame();
    virtual void* SaveGame();
    virtual void* LoadGame();
    virtual void* InitLoadGame();
    virtual void* FinishLoadGame();
    virtual void* Revert();
    virtual void* InitItemImpl();
    virtual void* GetRevertFile();
    virtual void* GetDescriptionOwnerFile();
    virtual void* GetSavedFormType();
    virtual void* GetFormDetailedString();
    virtual void* GetKnown();
    virtual void* GetRandomAnim();
    virtual void* GetPlayable();
    virtual void* IsHeadingMarker();
    virtual void* IsHeadtrackMarker();
    virtual void* GetDangerous();
    virtual void* QHasCurrents();
    virtual void* GetObstacle();
    virtual void* QIsLODLandObject();
    virtual void* GetOnLocalMap();
    virtual void* GetMustUpdate();
    virtual void* SetOnLocalMap();
    virtual void* GetIgnoredBySandbox();
    virtual void* SetDelete();
    virtual void* SetAltered();
    virtual void* SaveObjectBound();
    virtual void* LoadObjectBound();
    virtual void* SavePreviewTransform();
    virtual void* LoadPreviewTransform();
    virtual void* IsBoundObject();
    virtual void* IsObject();
    virtual void* IsMagicItem();
    virtual void* IsWater();
    virtual void* f50();
    virtual void* f51();
    virtual void* GetRefCount();
    virtual void* GetTextForParsedSubTag();
    virtual void* Copy();
    virtual void* BelongsInGroup();
    virtual void* CreateGroupData();
    virtual void* GetFormEditorIDLength();
    virtual void* GetFormEditorID();
    virtual void* SetFormEditorID();
    virtual void* IsParentForm();
    virtual void* IsParentFormTree();
    virtual void* IsFormTypeChild();
    virtual void* LoopingActivate();
    virtual void* Activate();
    virtual void* SetFormID();
    virtual void* GetObjectTypeName();
    virtual void* QAvailableInGame();
    virtual void* GetObjectTemplate();
    virtual void* GetPreviewTransform();
    virtual void* GetSoundTagComponent();
    virtual void* GetFilledSlots();
    virtual void* GetFilledSlotsImpl();
    virtual void* GetDesirability();
    virtual void* IsBoundAnimObject();
    virtual void* GetWaterType();
    virtual void* IsAutoCalc();
    virtual void* SetAutoCalc();
    virtual void* f78();
    virtual void* UnClone3D();
    virtual void* IsMarker();
    virtual void* IsOcclusionMarker();
    virtual void* f82();
    virtual void* IncRef();
    virtual void* DecRef();
    virtual void* LoadGraphics();
    virtual void* CreateInstanceData();
    virtual void* GetBaseInstanceData();
    virtual void* GetAttachedMarkersVisible();
    virtual void* SetAttachedMarkersVisible();
    virtual void* QSupportsCountPerInstance();
    virtual void* SetObjectVoiceType();
    virtual void* GetObjectVoiceType();
    virtual void* GetSoundForTag();
    virtual void* f94();
    virtual void* f95();
    virtual void* GetActivateText();
    virtual void* CalculateDoFavor();
    virtual void* HandleRemoveItemFromContainer();
    virtual void* OnRemove3D();
    virtual void* OnCheckModels();
    virtual void* OnCopyReference();
    virtual void* OnFinishScale();
    virtual void* GetSpellType();
    virtual void* SetCastingType();
    virtual void* GetCastingType();
    virtual void* SetDelivery();
    virtual void* GetDelivery();
    virtual void* IsValidDelivery();
    virtual void* GetFixedCastDuration();
    virtual void* GetRange();
    virtual void* IgnoreResistance();
    virtual void* IgnoreLOS();
    virtual void* IsFood();
    virtual void* GetNoAbsorb();
    virtual void* GetNoDualCastModifications();
    virtual void* GetSkillUsageData();
    virtual void* IsPoison();
    virtual void* IsMedicine();
    virtual void* AdjustCost();
    virtual void* GetChargeTime();
    virtual void* GetMaxEffectCount();
    virtual void* GetAssociatedSkill();
    virtual void* IsTwoHanded();
    virtual void* GetChunkID();
    virtual void* CopyMagicItemData();
    virtual void* LoadMagicItemChunk();
    virtual void* LoadChunkDataPostProcess();
    virtual void* f128();
};

uint32_t SpellItem_GetNoAbsorb(SpellItem* self)
{
    void* p = self->f128();
    uint32_t bits = *(uint32_t*)((char*)p + 4);
    return (bits >> 21) & 1;
}
}   // namespace ns_SpellItem_GetNoAbsorb

// @f4 0x14007d720  shared/magic/SpellItem.cpp:260
namespace ns_SpellItem_GetNoDualCastModifications {
struct SpellItem {
    virtual void* f0();
    virtual void* GetFormComponentType();
    virtual void* InitializeDataComponent();
    virtual void* ClearDataComponent();
    virtual void* InitComponent();
    virtual void* f5();
    virtual void* f6();
    virtual void* InitializeData();
    virtual void* ClearData();
    virtual void* Load();
    virtual void* LoadPartial();
    virtual void* LoadEdit();
    virtual void* CreateDuplicateForm();
    virtual void* AddChange();
    virtual void* RemoveChange();
    virtual void* FindInFileFast();
    virtual void* CheckSaveGame();
    virtual void* SaveGame();
    virtual void* LoadGame();
    virtual void* InitLoadGame();
    virtual void* FinishLoadGame();
    virtual void* Revert();
    virtual void* InitItemImpl();
    virtual void* GetRevertFile();
    virtual void* GetDescriptionOwnerFile();
    virtual void* GetSavedFormType();
    virtual void* GetFormDetailedString();
    virtual void* GetKnown();
    virtual void* GetRandomAnim();
    virtual void* GetPlayable();
    virtual void* IsHeadingMarker();
    virtual void* IsHeadtrackMarker();
    virtual void* GetDangerous();
    virtual void* QHasCurrents();
    virtual void* GetObstacle();
    virtual void* QIsLODLandObject();
    virtual void* GetOnLocalMap();
    virtual void* GetMustUpdate();
    virtual void* SetOnLocalMap();
    virtual void* GetIgnoredBySandbox();
    virtual void* SetDelete();
    virtual void* SetAltered();
    virtual void* SaveObjectBound();
    virtual void* LoadObjectBound();
    virtual void* SavePreviewTransform();
    virtual void* LoadPreviewTransform();
    virtual void* IsBoundObject();
    virtual void* IsObject();
    virtual void* IsMagicItem();
    virtual void* IsWater();
    virtual void* f50();
    virtual void* f51();
    virtual void* GetRefCount();
    virtual void* GetTextForParsedSubTag();
    virtual void* Copy();
    virtual void* BelongsInGroup();
    virtual void* CreateGroupData();
    virtual void* GetFormEditorIDLength();
    virtual void* GetFormEditorID();
    virtual void* SetFormEditorID();
    virtual void* IsParentForm();
    virtual void* IsParentFormTree();
    virtual void* IsFormTypeChild();
    virtual void* LoopingActivate();
    virtual void* Activate();
    virtual void* SetFormID();
    virtual void* GetObjectTypeName();
    virtual void* QAvailableInGame();
    virtual void* GetObjectTemplate();
    virtual void* GetPreviewTransform();
    virtual void* GetSoundTagComponent();
    virtual void* GetFilledSlots();
    virtual void* GetFilledSlotsImpl();
    virtual void* GetDesirability();
    virtual void* IsBoundAnimObject();
    virtual void* GetWaterType();
    virtual void* IsAutoCalc();
    virtual void* SetAutoCalc();
    virtual void* f78();
    virtual void* UnClone3D();
    virtual void* IsMarker();
    virtual void* IsOcclusionMarker();
    virtual void* f82();
    virtual void* IncRef();
    virtual void* DecRef();
    virtual void* LoadGraphics();
    virtual void* CreateInstanceData();
    virtual void* GetBaseInstanceData();
    virtual void* GetAttachedMarkersVisible();
    virtual void* SetAttachedMarkersVisible();
    virtual void* QSupportsCountPerInstance();
    virtual void* SetObjectVoiceType();
    virtual void* GetObjectVoiceType();
    virtual void* GetSoundForTag();
    virtual void* f94();
    virtual void* f95();
    virtual void* GetActivateText();
    virtual void* CalculateDoFavor();
    virtual void* HandleRemoveItemFromContainer();
    virtual void* OnRemove3D();
    virtual void* OnCheckModels();
    virtual void* OnCopyReference();
    virtual void* OnFinishScale();
    virtual void* GetSpellType();
    virtual void* SetCastingType();
    virtual void* GetCastingType();
    virtual void* SetDelivery();
    virtual void* GetDelivery();
    virtual void* IsValidDelivery();
    virtual void* GetFixedCastDuration();
    virtual void* GetRange();
    virtual void* IgnoreResistance();
    virtual void* IgnoreLOS();
    virtual void* IsFood();
    virtual void* GetNoAbsorb();
    virtual void* GetNoDualCastModifications();
    virtual void* GetSkillUsageData();
    virtual void* IsPoison();
    virtual void* IsMedicine();
    virtual void* AdjustCost();
    virtual void* GetChargeTime();
    virtual void* GetMaxEffectCount();
    virtual void* GetAssociatedSkill();
    virtual void* IsTwoHanded();
    virtual void* GetChunkID();
    virtual void* CopyMagicItemData();
    virtual void* LoadMagicItemChunk();
    virtual void* LoadChunkDataPostProcess();
    virtual void* f128();
};

uint32_t SpellItem_GetNoDualCastModifications(SpellItem* self)
{
    void* p = self->f128();
    uint32_t bits = *(uint32_t*)((char*)p + 4);
    return (bits >> 23) & 1;
}
}   // namespace ns_SpellItem_GetNoDualCastModifications

// @f4 0x14007d750  shared/magic/SpellItem.cpp:266
// An object whose state value at +0x118 is set and then acted on (its earlier fields are not known here).
struct StatefulObject
{
	void* unk00;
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
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	void* unk90;
	void* unk98;
	void* unkA0;
	void* unkA8;
	void* unkB0;
	void* unkB8;
	void* unkC0;
	void* unkC8;
	void* unkD0;
	void* unkD8;
	void* unkE0;
	void* unkE8;
	void* unkF0;
	void* unkF8;
	void* unk100;
	void* unk108;
	void* unk110;
	int m_state;

	void MagicItem_SetCastingType();
	void SpellItem_SetCastingType(int a_state);
};

// Sets the state, then lets the object react to it.
void StatefulObject::SpellItem_SetCastingType(int a_state)
{
	m_state = a_state;
	MagicItem_SetCastingType();
}

// @f4 0x14007d770  shared/magic/SpellItem.cpp:273
namespace ns_SpellItem_SetDelivery {
extern void MagicItem_SetDelivery(void*, uint32_t);

struct SpellItem {
    virtual bool f0();
    virtual bool GetFormComponentType();
    virtual bool InitializeDataComponent();
    virtual bool ClearDataComponent();
    virtual bool InitComponent();
    virtual bool f5();
    virtual bool f6();
    virtual bool InitializeData();
    virtual bool ClearData();
    virtual bool Load();
    virtual bool LoadPartial();
    virtual bool LoadEdit();
    virtual bool CreateDuplicateForm();
    virtual bool AddChange();
    virtual bool RemoveChange();
    virtual bool FindInFileFast();
    virtual bool CheckSaveGame();
    virtual bool SaveGame();
    virtual bool LoadGame();
    virtual bool InitLoadGame();
    virtual bool FinishLoadGame();
    virtual bool Revert();
    virtual bool InitItemImpl();
    virtual bool GetRevertFile();
    virtual bool GetDescriptionOwnerFile();
    virtual bool GetSavedFormType();
    virtual bool GetFormDetailedString();
    virtual bool GetKnown();
    virtual bool GetRandomAnim();
    virtual bool GetPlayable();
    virtual bool IsHeadingMarker();
    virtual bool IsHeadtrackMarker();
    virtual bool GetDangerous();
    virtual bool QHasCurrents();
    virtual bool GetObstacle();
    virtual bool QIsLODLandObject();
    virtual bool GetOnLocalMap();
    virtual bool GetMustUpdate();
    virtual bool SetOnLocalMap();
    virtual bool GetIgnoredBySandbox();
    virtual bool SetDelete();
    virtual bool SetAltered();
    virtual bool SaveObjectBound();
    virtual bool LoadObjectBound();
    virtual bool SavePreviewTransform();
    virtual bool LoadPreviewTransform();
    virtual bool IsBoundObject();
    virtual bool IsObject();
    virtual bool IsMagicItem();
    virtual bool IsWater();
    virtual bool f50();
    virtual bool f51();
    virtual bool GetRefCount();
    virtual bool GetTextForParsedSubTag();
    virtual bool Copy();
    virtual bool BelongsInGroup();
    virtual bool CreateGroupData();
    virtual bool GetFormEditorIDLength();
    virtual bool GetFormEditorID();
    virtual bool SetFormEditorID();
    virtual bool IsParentForm();
    virtual bool IsParentFormTree();
    virtual bool IsFormTypeChild();
    virtual bool LoopingActivate();
    virtual bool Activate();
    virtual bool SetFormID();
    virtual bool GetObjectTypeName();
    virtual bool QAvailableInGame();
    virtual bool GetObjectTemplate();
    virtual bool GetPreviewTransform();
    virtual bool GetSoundTagComponent();
    virtual bool GetFilledSlots();
    virtual bool GetFilledSlotsImpl();
    virtual bool GetDesirability();
    virtual bool IsBoundAnimObject();
    virtual bool GetWaterType();
    virtual bool IsAutoCalc();
    virtual bool SetAutoCalc();
    virtual bool f78();
    virtual bool UnClone3D();
    virtual bool IsMarker();
    virtual bool IsOcclusionMarker();
    virtual bool f82();
    virtual bool IncRef();
    virtual bool DecRef();
    virtual bool LoadGraphics();
    virtual bool CreateInstanceData();
    virtual bool GetBaseInstanceData();
    virtual bool GetAttachedMarkersVisible();
    virtual bool SetAttachedMarkersVisible();
    virtual bool QSupportsCountPerInstance();
    virtual bool SetObjectVoiceType();
    virtual bool GetObjectVoiceType();
    virtual bool GetSoundForTag();
    virtual bool f94();
    virtual bool f95();
    virtual bool GetActivateText();
    virtual bool CalculateDoFavor();
    virtual bool HandleRemoveItemFromContainer();
    virtual bool OnRemove3D();
    virtual bool OnCheckModels();
    virtual bool OnCopyReference();
    virtual bool OnFinishScale();
    virtual bool GetSpellType();
    virtual bool SetCastingType();
    virtual bool GetCastingType();
    virtual bool SetDelivery();
    virtual bool GetDelivery();
    virtual bool IsValidDelivery();
    char pad[0x11c - 8];
    uint32_t data_eDelivery;
};

void SpellItem_SetDelivery(SpellItem* self, uint32_t aeDelivery)
{
    if (self->IsValidDelivery()) {
        self->data_eDelivery = aeDelivery;
        MagicItem_SetDelivery(self, aeDelivery);
    }
}
}   // namespace ns_SpellItem_SetDelivery

// @f4 0x14007d7b0  shared/magic/SpellItem.cpp:304
extern uint8_t *MagicItem_GetCostliestEffect(const void *spell, uint32_t effectKind,
                              uint32_t flags);

// src: RTTI SpellItem; reasoned selection of an associated effect object.
void *GetSpellEffectAssociation(const void *spell) {
  uint32_t kind = *reinterpret_cast<const uint32_t *>(
      static_cast<const uint8_t *>(spell) + 0x110);
  void *association = 0;
  switch (kind) {
  case 2:
  case 3:
  case 11:
    break;
  default: {
    uint8_t *effect = MagicItem_GetCostliestEffect(spell, MagicSystem::DELIVERY_COUNT, 0);
    if (effect) {
      uint8_t *definition = *reinterpret_cast<uint8_t **>(effect + 0x10);
      association = *reinterpret_cast<void **>(definition + 0x80);
    }
    break;
  }
  }
  return association;
}

// @f4 0x14007d830  shared/magic/SpellItem.cpp:161
namespace ns_SpellItem_AdjustCost {
extern float ActorValueOwner_GetClampedActorValue(void *component, const void *property);
extern float MagicFormulas_AdjustMagicSpellCost(void *component, float value, int32_t index);

// src: RTTI ScrollItem; reasoned adjustment using an actor property index.
void ApplyScrollPropertyAdjustment(void *scroll, float *arfCost, void *apActor) {
  typedef const uint8_t *(*Query)(void *);
  const uint8_t *property = reinterpret_cast<Query>(
      (*static_cast<void ***>(scroll))[122])(scroll);
  if (apActor && property &&
      *reinterpret_cast<const uint32_t *>(property + 0x170) == 2) {
    void *component = static_cast<uint8_t *>(apActor) + 0x58;
    int32_t index = static_cast<int32_t>(ActorValueOwner_GetClampedActorValue(component, property));
    *arfCost = MagicFormulas_AdjustMagicSpellCost(component, *arfCost, index);
  }
}
}   // namespace ns_SpellItem_AdjustCost

// @f4 0x14007d890  shared/magic/SpellItem.cpp:171
namespace ns_SpellItem_GetSkillUsageData {
struct EffectSetting;
namespace MagicSystem
{
enum SpellType
{
    DISEASE      = 1,
    POWER        = 2,
    LESSER_POWER = 3,
    ADDICTION    = 10
};

enum Delivery
{
    DELIVERY_SELF     = 0,
    DELIVERY_TOUCH    = 1,
    DELIVERY_AIMED    = 2,
    DELIVERY_TARGET_ACTOR    = 3,
    DELIVERY_TARGET_LOCATION = 4,
    DELIVERY_COUNT    = 5
};
} // namespace MagicSystem

namespace ActorValue
{
enum AVType
{
    DERIVED_ATTRIBUTE = 0,
    ATTRIBUTE         = 1,
    SKILL             = 2,
    AI_ATTRIBUTE      = 3,
    RESISTANCE        = 4,
    CONDITION         = 5,
    INT_VALUE         = 7,
    VARIABLE          = 8,
    RESOURCE          = 9
};
} // namespace ActorValue

namespace EffectArchetypes
{
enum ArchetypeID
{
    ARCHETYPE_NONE = 0
};

bool IsFlagSet(ArchetypeID aeArchetype, unsigned int auiFlags);
} // namespace EffectArchetypes

struct ActorValueInfo;

// ActorValueInfo, the tail this function reads // src: CommonLibF4
struct ActorValueInfo
{
    char _pad000[0x170];
    ActorValue::AVType eAVType;             // 0x170
};

// EffectItem // src: PDB 1.10.155
class EffectItem
{
public:
    char _pad00[0x10];
    struct EffectSetting* pEffectSetting;   // 0x10

    float GetCost(Actor* apActor) const;
};

// EffectSetting::EffectSettingData // src: CommonLibF4
struct EffectSettingData
{
    char _pad00[0x10];
    ActorValueInfo* pAssociatedSkill;                  // 0x10
    char _pad18[0x48];
    EffectArchetypes::ArchetypeID eArchetype;          // 0x60
    char _pad64[0x44];
    float fSkillUsageMult;                             // 0xA8
};

// EffectSetting // src: CommonLibF4
struct EffectSetting
{
    char _pad00[0x70];
    EffectSettingData data;                 // 0x70
};

// MagicItem : TESBoundObject, TESFullName, BGSKeywordForm // src: PDB 1.10.155
class MagicItem
{
public:
    // MagicItem::SkillUsageData // src: PDB 1.10.155
    struct SkillUsageData
    {
        EffectItem* pEffect;                // 0x00
        const ActorValueInfo* pSkill;       // 0x08
        float fMagnitude;                   // 0x10
        bool bCustom;                       // 0x14
    };

    // MagicItem::Data // src: PDB 1.10.155
    struct Data
    {
        int iCostOverride;                  // 0x00
        unsigned int iFlags;                // 0x04
    };

    virtual void pad_00();   virtual void pad_01();   virtual void pad_02();   virtual void pad_03();
    virtual void pad_04();   virtual void pad_05();   virtual void pad_06();   virtual void pad_07();
    virtual void pad_08();   virtual void pad_09();   virtual void pad_10();   virtual void pad_11();
    virtual void pad_12();   virtual void pad_13();   virtual void pad_14();   virtual void pad_15();
    virtual void pad_16();   virtual void pad_17();   virtual void pad_18();   virtual void pad_19();
    virtual void pad_20();   virtual void pad_21();   virtual void pad_22();   virtual void pad_23();
    virtual void pad_24();   virtual void pad_25();   virtual void pad_26();   virtual void pad_27();
    virtual void pad_28();   virtual void pad_29();   virtual void pad_30();   virtual void pad_31();
    virtual void pad_32();   virtual void pad_33();   virtual void pad_34();   virtual void pad_35();
    virtual void pad_36();   virtual void pad_37();   virtual void pad_38();   virtual void pad_39();
    virtual void pad_40();   virtual void pad_41();   virtual void pad_42();   virtual void pad_43();
    virtual void pad_44();   virtual void pad_45();   virtual void pad_46();   virtual void pad_47();
    virtual void pad_48();   virtual void pad_49();   virtual void pad_50();   virtual void pad_51();
    virtual void pad_52();   virtual void pad_53();   virtual void pad_54();   virtual void pad_55();
    virtual void pad_56();   virtual void pad_57();   virtual void pad_58();   virtual void pad_59();
    virtual void pad_60();   virtual void pad_61();   virtual void pad_62();   virtual void pad_63();
    virtual void pad_64();   virtual void pad_65();   virtual void pad_66();   virtual void pad_67();
    virtual void pad_68();   virtual void pad_69();   virtual void pad_70();   virtual void pad_71();
    virtual void pad_72();   virtual void pad_73();   virtual void pad_74();   virtual void pad_75();
    virtual bool IsAutoCalc() const;                          // slot 76 (+0x260)
    virtual void pad_77();   virtual void pad_78();   virtual void pad_79();   virtual void pad_80();
    virtual void pad_81();   virtual void pad_82();   virtual void pad_83();   virtual void pad_84();
    virtual void pad_85();   virtual void pad_86();   virtual void pad_87();   virtual void pad_88();
    virtual void pad_89();   virtual void pad_90();   virtual void pad_91();   virtual void pad_92();
    virtual void pad_93();   virtual void pad_94();   virtual void pad_95();   virtual void pad_96();
    virtual void pad_97();   virtual void pad_98();   virtual void pad_99();   virtual void pad_100();
    virtual void pad_101();  virtual void pad_102();  virtual void pad_103();  virtual void pad_104();
    virtual void pad_105();  virtual void pad_106();  virtual void pad_107();  virtual void pad_108();
    virtual void pad_109();  virtual void pad_110();  virtual void pad_111();  virtual void pad_112();
    virtual void pad_113();  virtual void pad_114();  virtual void pad_115();  virtual void pad_116();
    virtual void pad_117();  virtual void pad_118();  virtual void pad_119();  virtual void pad_120();
    virtual void pad_121();  virtual void pad_122();  virtual void pad_123();  virtual void pad_124();
    virtual void pad_125();  virtual void pad_126();  virtual void pad_127();
    virtual Data* GetData() const;                            // slot 128 (+0x400)

    EffectItem* GetCostliestEffect(MagicSystem::Delivery aeDelivery, bool abNoOverrides) const;
};

// SpellItem::Data : MagicItem::Data // src: PDB 1.10.155
struct SpellItemData : MagicItem::Data
{
    MagicSystem::SpellType eSpellType;      // 0x08
    char _pad0C[0x1C];
};

// SpellItem : MagicItem, BGSEquipType, BGSMenuDisplayObject, TESDescription // src: PDB 1.10.155
class SpellItem : public MagicItem
{
public:
    char _pad0[0x100];
    SpellItemData data;                     // 0x108

    virtual bool GetSkillUsageData(MagicItem::SkillUsageData& arData) const;  // src: PC_PDB_2019 0x14007d890
};

bool SpellItem::GetSkillUsageData(MagicItem::SkillUsageData& arData) const
{
    bool bHasSkillUsage = false;

    // Power, lesser power and voice power spells carry no skill usage; addictions never do.
    MagicSystem::SpellType eSpellType = this->data.eSpellType;
    if (((eSpellType - 2) & 0xFFFFFFF6) != 0 || eSpellType == MagicSystem::ADDICTION)
    {
        if (arData.pEffect == nullptr)
            arData.pEffect = GetCostliestEffect(MagicSystem::DELIVERY_COUNT, false);

        if (arData.pEffect != nullptr)
        {
            EffectSetting* pEffectSetting = arData.pEffect->pEffectSetting;
            float fCost = arData.pEffect->GetCost(nullptr);

            if (!this->IsAutoCalc())
            {
                float fCostOverride = (float)this->GetData()->iCostOverride;
                if (fCost >= fCostOverride)
                    fCost = fCostOverride;
            }

            arData.fMagnitude = fCost * pEffectSetting->data.fSkillUsageMult;
            arData.pSkill = pEffectSetting->data.pAssociatedSkill;
            arData.bCustom = EffectArchetypes::IsFlagSet(pEffectSetting->data.eArchetype, 0x80);

            const ActorValueInfo* pSkill = arData.pSkill;
            bHasSkillUsage = pSkill != nullptr && pSkill->eAVType == ActorValue::SKILL;
        }
    }
    return bHasSkillUsage;
}
}   // namespace ns_SpellItem_GetSkillUsageData

// @f4 0x14007d990  shared/magic/SpellItem.cpp:207
namespace ns_SpellItem_GetChargeTime {
// src: PC_PDB_2019 0x14007d990

class SpellItem;
class EffectSetting;

class EffectItem
{
public:
    uint64_t m_unk00;
    uint64_t m_unk08;
    EffectSetting* m_pSetting;   // +0x10
};

class EffectSetting
{
public:
    uint64_t m_unk00;
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
    uint64_t m_unk40;
    uint64_t m_unk48;
    uint64_t m_unk50;
    uint64_t m_unk58;
    uint64_t m_unk60;
    uint64_t m_unk68;
    uint8_t m_unk70;
    uint8_t m_unk71;
    uint8_t m_unk72;
    uint8_t m_uiFlags73;          // +0x73
    uint32_t m_unk74;
    uint64_t m_unk78;
    uint64_t m_unk80;
    uint64_t m_unk88;
    uint64_t m_unk90;
    uint64_t m_unk98;
    uint64_t m_unkA0;
    uint64_t m_unkA8;
    uint64_t m_unkB0;
    uint64_t m_unkB8;
    float data_fSpellmakingChargeTime;                  // +0xc0
};

struct SpellItemVTable
{
    void* m_slot00;
    void* m_slot01;
    void* m_slot02;
    void* m_slot03;
    void* m_slot04;
    void* m_slot05;
    void* m_slot06;
    void* m_slot07;
    void* m_slot08;
    void* m_slot09;
    void* m_slot0A;
    void* m_slot0B;
    void* m_slot0C;
    void* m_slot0D;
    void* m_slot0E;
    void* m_slot0F;
    void* m_slot10;
    void* m_slot11;
    void* m_slot12;
    void* m_slot13;
    void* m_slot14;
    void* m_slot15;
    void* m_slot16;
    void* m_slot17;
    void* m_slot18;
    void* m_slot19;
    void* m_slot1A;
    void* m_slot1B;
    void* m_slot1C;
    void* m_slot1D;
    void* m_slot1E;
    void* m_slot1F;
    void* m_slot20;
    void* m_slot21;
    void* m_slot22;
    void* m_slot23;
    void* m_slot24;
    void* m_slot25;
    void* m_slot26;
    void* m_slot27;
    void* m_slot28;
    void* m_slot29;
    void* m_slot2A;
    void* m_slot2B;
    void* m_slot2C;
    void* m_slot2D;
    void* m_slot2E;
    void* m_slot2F;
    void* m_slot30;
    void* m_slot31;
    void* m_slot32;
    void* m_slot33;
    void* m_slot34;
    void* m_slot35;
    void* m_slot36;
    void* m_slot37;
    void* m_slot38;
    void* m_slot39;
    void* m_slot3A;
    void* m_slot3B;
    void* m_slot3C;
    void* m_slot3D;
    void* m_slot3E;
    void* m_slot3F;
    void* m_slot40;
    void* m_slot41;
    void* m_slot42;
    void* m_slot43;
    void* m_slot44;
    void* m_slot45;
    void* m_slot46;
    void* m_slot47;
    void* m_slot48;
    void* m_slot49;
    void* m_slot4A;
    void* m_slot4B;
    bool (*m_pfn260)(const SpellItem*);   // +0x260
};

class SpellItem
{
public:
    float GetChargeTime() const;

    const SpellItemVTable* m_pVTable;   // +0x00
    uint64_t m_unk08;
    uint64_t m_unk10;
    uint64_t m_unk18;
    uint64_t m_unk20;
    uint64_t m_unk28;
    uint64_t m_unk30;
    uint64_t m_unk38;
    uint64_t m_unk40;
    uint64_t m_unk48;
    uint64_t m_unk50;
    uint64_t m_unk58;
    uint64_t m_unk60;
    uint64_t m_unk68;
    uint64_t m_unk70;
    uint64_t m_unk78;
    uint64_t m_unk80;
    uint64_t m_unk88;
    uint64_t m_unk90;
    EffectItem** m_pEffects;      // +0x98
    uint64_t m_unkA0;             // +0xa0
    uint32_t m_uiEffectCount;     // +0xa8
    uint32_t m_unkAC;             // +0xac
    uint64_t m_unkB0;
    uint64_t m_unkB8;
    uint64_t m_unkC0;
    uint64_t m_unkC8;
    uint64_t m_unkD0;
    uint64_t m_unkD8;
    uint64_t m_unkE0;
    uint64_t m_unkE8;
    uint64_t m_unkF0;
    uint64_t m_unkF8;
    uint64_t m_unk100;
    uint64_t m_unk108;
    uint32_t m_unk110;            // +0x110
    float m_fChargeTime;          // +0x114
};

// src: PC_PDB_2019 0x14007d990
float SpellItem::GetChargeTime() const
{
    float chargeTime = m_fChargeTime;
    if (m_pVTable->m_pfn260(this))
    {
        float maxMagnitude = 0.0f;
        for (uint32_t i = 0; i < m_uiEffectCount; ++i)
        {
            EffectSetting* pSetting = m_pEffects[i]->m_pSetting;
            if (!(pSetting->m_uiFlags73 & 1))
            {
                if (pSetting->data_fSpellmakingChargeTime > maxMagnitude)
                    maxMagnitude = pSetting->data_fSpellmakingChargeTime;
            }
        }
        return maxMagnitude;
    }
    return chargeTime;
}
}   // namespace ns_SpellItem_GetChargeTime

// @f4 0x14007dae0  shared/magic/SpellItem.cpp:321
struct Obj {
    char m_pad_0x0[0x124];
    float m_value;
};

float SpellItem_GetRange(Obj* self) { return self->m_value; }

// @f4 0x14007daf0  shared/magic/SpellItem.cpp:326
struct VT { char pad[0x38]; void* (*fn)(void*, uint32_t); };
bool SpellItem_IsTwoHanded(char* self)
{
    void* o = self + 0xd0;
    VT* vt = *(VT**)o;
    void* r = vt->fn(o, 0);
    return r && (*(uint8_t*)((char*)r + 0x38) & 1);
}

// @f4 0x14007db30  shared/magic/SpellItem.cpp:335
namespace ns_SpellItem_InitFromChunk {
class SpellItem;
extern "C" void TESFile_GetChunkDataStructStream_SpellItem_Data(void* a, void* b);
struct TESFile { char pad[0x108]; };

void SpellItem_InitFromChunk(SpellItem* a, TESFile* apFile)
{
    TESFile_GetChunkDataStructStream_SpellItem_Data(apFile, (char*)a + 0x108);
}
}   // namespace ns_SpellItem_InitFromChunk

// @f4 0x14007db50  shared/magic/SpellItem.cpp:107
namespace ns_SpellItem_LoadMagicItemChunk {
// src: PC_PDB_2019 0x14007db50

// Chunk IDs hold the four header bytes as the little-endian 32-bit value the
// file reader gets.
enum CHUNK_ID
{
    CHUNK_ID_ETYP = 0x50595445,
    CHUNK_ID_DESC = 0x43534544,
    CHUNK_ID_MDOB = 0x424f444d
};

class TESFile
{
public:
    bool GetChunkData(void* apData, unsigned int auiSize);
};


class BGSEquipType
{
public:
    virtual ~BGSEquipType();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void v05();
    virtual void CopyComponent(BaseFormComponent* apComponent);
    virtual void* GetEquipType();
    virtual void SetEquipTypeID(unsigned int auiEquipType);

    BGSEquipSlot* equipType; // 0x08
};

class BGSMenuDisplayObject
{
public:
    virtual ~BGSMenuDisplayObject();

    TESForm* menuDisplayObject; // 0x08
};

class TESDescription
{
public:
    static void LoadDescriptionData(TESDescription* apDescription, TESFile* apFile);
};

class SpellItem
{
public:
    // 0x00 vtable

protected:
    virtual void LoadMagicItemChunk(TESFile* apFile, CHUNK_ID apChunkID);

public:
    unsigned long long unk008; // 0x008
    unsigned long long unk010; // 0x010
    unsigned long long unk018; // 0x018
    unsigned long long unk020; // 0x020
    unsigned long long unk028; // 0x028
    unsigned long long unk030; // 0x030
    unsigned long long unk038; // 0x038
    unsigned long long unk040; // 0x040
    unsigned long long unk048; // 0x048
    unsigned long long unk050; // 0x050
    unsigned long long unk058; // 0x058
    unsigned long long unk060; // 0x060
    unsigned long long unk068; // 0x068
    unsigned long long unk070; // 0x070
    unsigned long long unk078; // 0x078
    unsigned long long unk080; // 0x080
    unsigned long long unk088; // 0x088
    unsigned long long unk090; // 0x090
    unsigned long long unk098; // 0x098
    unsigned long long unk0A0; // 0x0A0
    unsigned long long unk0A8; // 0x0A8
    unsigned long long unk0B0; // 0x0B0
    unsigned long long unk0B8; // 0x0B8
    unsigned long long unk0C0; // 0x0C0
    unsigned long long unk0C8; // 0x0C8
    BGSEquipType equipType;                 // 0x0D0
    BGSMenuDisplayObject menuDisplayObject; // 0x0E0
    TESDescription description;             // 0x0F0
};

void SpellItem::LoadMagicItemChunk(TESFile* apFile, CHUNK_ID apChunkID)
{
    switch (apChunkID)
    {
    case CHUNK_ID_ETYP:
        {
            unsigned int uitempint = 0;
            apFile->GetChunkData(&uitempint, sizeof(uitempint));
            equipType.SetEquipTypeID(uitempint);
        }
        break;
    case CHUNK_ID_DESC:
        {
            TESDescription* pDescription = this ? &this->description : 0;
            TESDescription::LoadDescriptionData(pDescription, apFile);
        }
        break;
    case CHUNK_ID_MDOB:
        {
            unsigned int uitempint = 0;
            apFile->GetChunkData(&uitempint, sizeof(uitempint));
            menuDisplayObject.menuDisplayObject =
                reinterpret_cast<TESForm*>(static_cast<uintptr_t>(uitempint));
        }
        break;
    }
}
}   // namespace ns_SpellItem_LoadMagicItemChunk

// @f4 0x14007dc00  shared/magic/SpellItem.cpp:123
namespace ns_SpellItem_LoadChunkDataPostProcess {
struct SpellItem { char pad[0x128]; void* field; };
struct TESFile { char pad[0x2b0]; uint16_t code; };

void SpellItem_LoadChunkDataPostProcess(SpellItem* a, TESFile* apFile)
{
    if (apFile->code < 0x22) a->field = 0;
}
}   // namespace ns_SpellItem_LoadChunkDataPostProcess

// @f4 0x14007dc20  shared/magic/SpellItem.cpp:133
struct SDC20 {
    char pad0[0x1a];
    unsigned char tag;
    char pad1[0xed];
    int f108, f10c, f110, f114, f118, f11c, f120, f124;
    void* p128;
};

void SpellItem_CopyMagicItemData(SDC20* dst, SDC20* src)
{
    if (!src) return;
    if (src->tag != dst->tag) return;
    dst->f108 = src->f108;
    dst->f10c = src->f10c;
    dst->f110 = src->f110;
    dst->f118 = src->f118;
    dst->f114 = src->f114;
    dst->f11c = src->f11c;
    dst->f120 = src->f120;
    dst->f124 = src->f124;
    dst->p128 = src->p128;
}

// @f4 0x14007dcb0  shared/magic/SpellItem.cpp:342
namespace ns_SpellItem_Data_LoadFrom {
namespace packed_record {
struct Reader {
    uintptr_t unknown00;
    uintptr_t unknown08;
    const uint8_t* cursor;

    void ReadWord(void* value) {
        uint8_t* output = static_cast<uint8_t*>(value);
        for (unsigned i = 0; i < sizeof(uint32_t); ++i) {
            *output++ = *cursor;
            ++cursor;
        }
    }
};

struct Record {
    uint32_t first;
    uint32_t second;
    uint32_t words[6];
    uint64_t last;
};
}

// src: reasoned from nine sequential four-byte reads and the widened final field.
void ReadWidenedRecord(packed_record::Record* output, packed_record::Reader* arStreamer) {
    uint32_t first = 0;
    uint32_t uiflags = 0;
    uint32_t uicastingPerk = 0;
    arStreamer->ReadWord(&first);
    arStreamer->ReadWord(&uiflags);
    arStreamer->ReadWord(&output->words[0]);
    arStreamer->ReadWord(&output->words[1]);
    arStreamer->ReadWord(&output->words[2]);
    arStreamer->ReadWord(&output->words[3]);
    arStreamer->ReadWord(&output->words[4]);
    arStreamer->ReadWord(&output->words[5]);
    arStreamer->ReadWord(&uicastingPerk);
    output->first = first;
    output->second = uiflags;
    output->last = uicastingPerk;
}
}   // namespace ns_SpellItem_Data_LoadFrom

// @f4 0x14007df00  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* SpellItem_lambda_f66419c3_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x14007df10  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SpellItem_lambda_f66419c3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool SpellItem_lambda_f66419c3_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_SpellItem_lambda_f66419c3_operator_call

// @f4 0x14007df90  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SpellItem_lambda_32545ab8_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool SpellItem_lambda_32545ab8_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_SpellItem_lambda_32545ab8_operator_call

// @f4 0x14007e010  bsmain/BSQueuedResourceCollection.h:216
namespace ns_SpellItem_lambda_8ac13456_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool SpellItem_lambda_8ac13456_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_SpellItem_lambda_8ac13456_operator_call

// @f4 0x14007e0a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SpellItem_lambda_6df4946c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager (the first argument is not used); always returns true.
bool SpellItem_lambda_6df4946c_operator_call(void* context, void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_SpellItem_lambda_6df4946c_operator_call

// @f4 0x14007e0c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SpellItem_lambda_6df4946c_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool SpellItem_lambda_6df4946c_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_SpellItem_lambda_6df4946c_helper_func_cdecl

// @f4 0x14007e0f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SpellItem_lambda_f4465f32_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SpellItem_lambda_f4465f32_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_SpellItem_lambda_f4465f32_operator_call

// @f4 0x14007e140  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SpellItem_lambda_f4465f32_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SpellItem_lambda_f4465f32_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_SpellItem_lambda_f4465f32_helper_func_cdecl

// @f4 0x14007e1c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SpellItem_lambda_5a5863c5_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SpellItem_lambda_5a5863c5_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_SpellItem_lambda_5a5863c5_operator_call

// @f4 0x14007e210  bsmain/BSQueuedResourceCollection.h:251
namespace ns_SpellItem_lambda_5a5863c5_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool SpellItem_lambda_5a5863c5_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_SpellItem_lambda_5a5863c5_helper_func_cdecl

// @f4 0x14007e300  bscore/BSTArray.h:712
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_4a756c42 {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_f6816733_lambda_aac571ce(void* element, void* first, void* second);

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_4a756c42(PointerList* list, MatchContext* functor) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_f6816733_lambda_aac571ce(element, functor->first, functor->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_4a756c42

// @f4 0x14007e380  shared/tesforms/character/BGSEquipSlot.h:126
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_f6816733_lambda_aac571ce {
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
uint32_t BGSEquipSlot_ForEachBaseSlot_lambda_f6816733_lambda_aac571ce(BGSEquipSlot* list, void* arCheckSlotFunctor, Key** arFunctor)
{
    if (list->ParentSlotA.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (BGSEquipSlot* item : list->ParentSlotA) {
                result = BGSEquipSlot_ForEachBaseSlot_lambda_f6816733_lambda_aac571ce(item, arCheckSlotFunctor, arFunctor);
                if (result != 1)
                    break;
            }
            return result;
        }
        return BSContainer::Continue;
    }
    return list->pConditionActorValue != *reinterpret_cast<Key**>(*arFunctor);
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_f6816733_lambda_aac571ce

// @f4 0x14007e4d0  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_SpellItem_25_ctor {
class SpellItem;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    const char* name;
};

// src: RTTI for ConcreteFormFactory<SpellItem, 25>; registers the named form factory.
template <>
ConcreteFormFactory<SpellItem, 25>::ConcreteFormFactory(const char* name) : name(name)
{
    IFormFactory_RegisterFormFactory(25, this);
}
}   // namespace ns_ConcreteFormFactory_SpellItem_25_ctor

// @f4 0x14007e500  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_SpellItem_25_15_2_ctor {
class SpellItem;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name) : name(name) { IFormFactory_RegisterFormFactory(static_cast<uint8_t>(Type), this); }
    virtual ~ConcreteFormFactory();
    const char* name;
};

template <class Form, uint32_t Type, uint32_t Kind, uint32_t Category>
class ConcreteObjectFormFactory : public ConcreteFormFactory<Form, Type> {
public:
    ConcreteObjectFormFactory(const char* name);
    virtual ~ConcreteObjectFormFactory();
};

// src: RTTI for the SpellItem object factory specialization.
template <>
ConcreteObjectFormFactory<SpellItem, 25, 15, 2>::ConcreteObjectFormFactory(const char* name)
    : ConcreteFormFactory<SpellItem, 25>(name)
{}
}   // namespace ns_ConcreteObjectFormFactory_SpellItem_25_15_2_ctor

// @f4 0x14007e570  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_SpellItem_25_dtor {
class SpellItem;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    const char* name;
};

// src: RTTI for ConcreteFormFactory<SpellItem, 25>; unregisters the form factory.
template <>
ConcreteFormFactory<SpellItem, 25>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(25);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_SpellItem_25_dtor

// @f4 0x14007e5a0
namespace ns_ConcreteObjectFormFactory_SpellItem_25_15_2_dtor {
class SpellItem;
extern void IFormFactory_RegisterFormFactory(uint8_t type, void* factory);
extern void IFormFactory_UnregisterFormFactory(uint8_t type);
extern void IFormFactory_dtor(void* factory);

template <class Form, uint32_t Type>
class ConcreteFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory() {
        IFormFactory_UnregisterFormFactory(static_cast<uint8_t>(Type));
        IFormFactory_dtor(this);
    }
    const char* name;
};

template <class Form, uint32_t Type, uint32_t Kind, uint32_t Category>
class ConcreteObjectFormFactory : public ConcreteFormFactory<Form, Type> {
public:
    ConcreteObjectFormFactory(const char* name);
    virtual ~ConcreteObjectFormFactory();
};

// src: RTTI for the SpellItem object factory specialization; destroys its form-factory base.
template <>
ConcreteObjectFormFactory<SpellItem, 25, 15, 2>::~ConcreteObjectFormFactory()
{}
}   // namespace ns_ConcreteObjectFormFactory_SpellItem_25_15_2_dtor

// @f4 0x14007e660
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_SpellItem_25_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class SpellItem;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<SpellItem, 25>* ConcreteFormFactory_SpellItem_25_scalar_deleting_dtor(ConcreteFormFactory<SpellItem, 25>* object, unsigned int flags)
{
    object->ConcreteFormFactory<SpellItem, 25>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_SpellItem_25_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14007e6d0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_SpellItem_25_15_2_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class SpellItem;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<SpellItem, 25>* ConcreteObjectFormFactory_SpellItem_25_15_2_scalar_deleting_dtor(ConcreteFormFactory<SpellItem, 25>* object, unsigned int flags)
{
    object->ConcreteFormFactory<SpellItem, 25>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_SpellItem_25_15_2_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14007e740
namespace ns_SpellItem_scalar_deleting_dtor {
class SpellItem {
public:
    void* SpellItem_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void SpellItem_dtor(void* object);

void* SpellItem::SpellItem_scalar_deleting_dtor(unsigned int flags)
{
    SpellItem_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_SpellItem_scalar_deleting_dtor

// @f4 0x14007e7a0  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_SpellItem_25_Create {
class MemoryManager;
class SpellItem;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern SpellItem* SpellItem_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<SpellItem, static_cast<ENUM_FORM_ID>(25)> {
public:
    virtual SpellItem* Create();
};

// src: RTTI identifies the form factory specialization.
SpellItem* ConcreteFormFactory<SpellItem, static_cast<ENUM_FORM_ID>(25)>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x130;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return SpellItem_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_SpellItem_25_Create

// @f4 0x14007e7f0  shared/magic/SpellItem.h:120
namespace ns_SpellItem_GetCastingType {
struct SpellItem {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    unsigned int data_eCastingType;
};

unsigned int SpellItem_GetCastingType(const SpellItem* self)
{
    return self->data_eCastingType;
}
}   // namespace ns_SpellItem_GetCastingType

// @f4 0x14007e800  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_SpellItem_25_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: SpellItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetSpellItemFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x19);
}
}   // namespace ns_ConcreteFormFactory_SpellItem_25_GetFormID

// @f4 0x14007e810  shared/formcomponents/TESForm.h:215
struct ValueBox {
    void* unk00;   // 0x00
    void* value;   // 0x08
};

void* ConcreteFormFactory_SpellItem_25_GetFormName(ValueBox* self)
{
    return self->value;
}

// @f4 0x14007e820  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_SpellItem_25_15_2_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: SpellItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetSpellItemFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x2);
}
}   // namespace ns_ConcreteObjectFormFactory_SpellItem_25_15_2_GetObjectCategory

// @f4 0x14007e830  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_SpellItem_25_15_2_GetObjectName {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_SpellItem_25_15_2_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_ConcreteObjectFormFactory_SpellItem_25_15_2_GetObjectName

// @f4 0x14007e840  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_SpellItem_25_15_2_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: SpellItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetSpellItemFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0xf);
}
}   // namespace ns_ConcreteObjectFormFactory_SpellItem_25_15_2_GetObjectType

// @f4 0x14007e850  shared/magic/SpellItem.h:115
namespace ns_SpellItem_GetSpellType {
class SpellItem
{
public:
    enum class SpellType : int32_t;
    SpellType GetSpellType() const;

private:
    struct Data
    {
        int32_t costOverride;
        uint32_t flags;
        SpellType spellType;
    };
};

SpellItem::SpellType SpellItem::GetSpellType() const
{
    const uint8_t* record = reinterpret_cast<const uint8_t*>(this);
    const Data* data = reinterpret_cast<const Data*>(record + 0x108);
    return data->spellType;
}
}   // namespace ns_SpellItem_GetSpellType

// @f4 0x14007e860  shared/magic/SpellItem.h:213
namespace ns_SpellItem_Data_Initialize {
#pragma pack(push, 1)
struct Data
{
	unsigned int iCostOverride;
	unsigned __int64 u4;
	unsigned int fChargeTime;
	unsigned int eCastingType;
	unsigned __int64 u14;
	unsigned int fRange;
	unsigned __int64 pCastingPerk;
    void Initialize();
};
#pragma pack(pop)

void Data::Initialize()
{
	iCostOverride = 0xffffffff;
	eCastingType = 3;
	u4 = 0;
	fChargeTime = 0;
	fRange = 0;
	pCastingPerk = 0;
	u14 = 5;
}
}   // namespace ns_SpellItem_Data_Initialize

// @f4 0x14007e890  shared/magic/SpellItem.h:278
namespace ns_SpellItem_Data_QCastingPerk {
class BGSPerk;
struct Data {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* pCastingPerk;
    void* QCastingPerk();
};

void* Data::QCastingPerk() {
    return pCastingPerk;
}
}   // namespace ns_SpellItem_Data_QCastingPerk

// @f4 0x14007e8a0  shared/magic/SpellItem.h:273
namespace ns_SpellItem_Data_QCastingType {
// An object holding an integer value at offset 0x10.
struct Data
{
    int iCostOverride;                       // 0x00
    int iFlags;                       // 0x04
    int eSpellType;                       // 0x08
    int fChargeTime;                       // 0x0c
    int eCastingType;                       // 0x10
    int QCastingType() const;
};

// Returns the value stored at offset 0x10 of the object.
int Data::QCastingType() const
{
    return eCastingType;
}
}   // namespace ns_SpellItem_Data_QCastingType

// @f4 0x14007e8b0  shared/magic/SpellItem.h:274
namespace ns_SpellItem_Data_QChargeTime {
// src: reasoned name (reads a float member). A small object that keeps a float
// at offset 0x0c.
struct Data {
    uint64_t unk00;
    uint32_t eSpellType;
    float fChargeTime;
    float QChargeTime();
};

// Returns the float at offset 0x0c.
float Data::QChargeTime()
{
    return fChargeTime;
}
}   // namespace ns_SpellItem_Data_QChargeTime

// @f4 0x14007e8c0  shared/magic/SpellItem.h:277
// src: reasoned name (reads a float member). A small object that keeps a float
// at offset 0x1c.
struct FloatValueAt1c {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    float value1c;
};

// Returns the float at offset 0x1c.
float SpellItem_Data_QRange(FloatValueAt1c* self)
{
    return self->value1c;
}

// @f4 0x14007e8d0  shared/magic/SpellItem.h:272
namespace ns_SpellItem_Data_QSpellType {
// Holds a value a visitor reported.
struct Data
{
    int iCostOverride;                       // 0x00
    int iFlags;                       // 0x04
    int eSpellType;                       // 0x08
    int QSpellType() const;
};

// Returns the stored value.
int Data::QSpellType() const
{
    return eSpellType;
}
}   // namespace ns_SpellItem_Data_QSpellType

// @f4 0x14007e8e0  shared/tesforms/character/BGSEquipSlot.h:48
namespace ns_BGSEquipSlot_QUseAllParents {
// Stand-in for the object whose flag word at 0x38 is tested.
struct BGSEquipSlot
{
    uint8_t unk00[0x38];
    uint32_t uiFlags;                 // 0x38
    int32_t QUseAllParents() const;
};

// Reports whether the low flag bit is set.
int32_t BGSEquipSlot::QUseAllParents() const
{
    return uiFlags & 1;
}
}   // namespace ns_BGSEquipSlot_QUseAllParents

// @f4 0x14007e8f0  shared/magic/SpellItem.h:287
namespace ns_SpellItem_Data_SetCastingPerk {
class BGSPerk;
struct Data {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* pCastingPerk;
    void SetCastingPerk(BGSPerk* value);
};

void Data::SetCastingPerk(BGSPerk* apPerk) {
    pCastingPerk = apPerk;
}
}   // namespace ns_SpellItem_Data_SetCastingPerk

// @f4 0x14007e900  shared/magic/SpellItem.h:282
namespace ns_SpellItem_Data_SetCastingType {
// A node a visitor walks over.
struct Data
{
    int iCostOverride;                       // 0x00
    int iFlags;                       // 0x04
    int eSpellType;                       // 0x08
    int fChargeTime;                       // 0x0c
    int eCastingType;                       // 0x10
    void SetCastingType(int depth);
};

// Records the depth the walk reached.
void Data::SetCastingType(int aeCastingType)
{
    eCastingType = aeCastingType;
}
}   // namespace ns_SpellItem_Data_SetCastingType

// @f4 0x14007e910  shared/magic/SpellItem.h:284
// A node a visitor walks over.
struct VisitNode
{
    int unk00;                       // 0x00
    int unk04;                       // 0x04
    int unk08;                       // 0x08
    int unk0c;                       // 0x0c
    int unk10;                       // 0x10
    int index;                       // 0x14
};

// Records the index the walk reached.
void SpellItem_Data_SetDelivery(VisitNode* node, int index)
{
    node->index = index;
}

// @f4 0x1429a5c50  bscore/bscoremath.h:47
namespace ns_init_DEG_15_SpellItem {
extern float DEG_1_SpellItem;
extern float DEG_15_SpellItem;

// Derives one global setting from another at startup.
void init_DEG_15_SpellItem()
{
    DEG_15_SpellItem = DEG_1_SpellItem * 15.0f;
}
}   // namespace ns_init_DEG_15_SpellItem

// @f4 0x1429a5c70  bscore/bscoremath.h:44
namespace ns_init_DEG_1_SpellItem {
extern float DEG_TO_RAD_SpellItem;
extern float DEG_1_SpellItem;

void init_DEG_1_SpellItem()
{
    DEG_1_SpellItem = DEG_TO_RAD_SpellItem;
}
}   // namespace ns_init_DEG_1_SpellItem

// @f4 0x1429a5c90  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_SpellItem[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_SpellItem()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_SpellItem, 0);
}

// @f4 0x1429a5ca0  shared/magic/SpellItem.cpp:45
namespace ns_init_NukaColaSpell_DO {
extern unsigned char NukaColaSpell_DO[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_NukaColaSpell_DO();

void init_NukaColaSpell_DO()
{
    BGSDefaultObject_ctor(NukaColaSpell_DO, "NukaColaSpell_DO", 0x19, "Dummy spell indicating the effect of a nuka cola");
    atexit_atonexit(atexit_NukaColaSpell_DO);
}
}   // namespace ns_init_NukaColaSpell_DO

// @f4 0x1429a5ce0  shared/magic/SpellItem.cpp:42
namespace ns_init_SpellEquipSlot {
extern unsigned char SpellEquipSlot[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_SpellEquipSlot();

void init_SpellEquipSlot()
{
    BGSDefaultObject_ctor(SpellEquipSlot, "Spell Equip Slot", 0x7c, "Default Equip Slot for spells");
    atexit_atonexit(atexit_SpellEquipSlot);
}
}   // namespace ns_init_SpellEquipSlot

// @f4 0x1429a5d20  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_SpellItem {
extern float fHk2BSScaleSC_SpellItem;
extern float fBS2HkScaleSC_SpellItem;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_SpellItem()
{
    fBS2HkScaleSC_SpellItem = 1.0f / fHk2BSScaleSC_SpellItem;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_SpellItem

// @f4 0x1429a5d40  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_SpellItem {
extern float DEG_15_SpellItem;
extern float fMaxAngleToConsiderForwardC_SpellItem;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_SpellItem()
{
    fMaxAngleToConsiderForwardC_SpellItem = DEG_15_SpellItem;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_SpellItem

// @f4 0x1429a5d60  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_SpellItem {
extern float DEG_1_SpellItem;
extern float fSmallAngleS_SpellItem;

void init_Movement_Constants_fSmallAngleS_SpellItem()
{
    fSmallAngleS_SpellItem = DEG_1_SpellItem;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_SpellItem

// @f4 0x1429a5d80  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_SpellItem {
extern float DEG_1_SpellItem;
extern float fSmallAngleSpeedS_SpellItem;

void init_Movement_Constants_fSmallAngleSpeedS_SpellItem()
{
    fSmallAngleSpeedS_SpellItem = DEG_1_SpellItem;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_SpellItem

// @f4 0x1429a5da0  shared/magic/SpellItem.cpp:49
namespace ns_init_sSpellItemFactory {
extern void* sSpellItemFactory;
extern void* ConcreteObjectFormFactory_SpellItem_25_15_2_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sSpellItemFactory();
int atexit_atonexit(void (*apFunc)());

void init_sSpellItemFactory()
{
	IFormFactory_RegisterFormFactory(0x19, &sSpellItemFactory);
	sSpellItemFactory = ConcreteObjectFormFactory_SpellItem_25_15_2_vftable;
	atexit_atonexit(atexit_sSpellItemFactory);
}
}   // namespace ns_init_sSpellItemFactory

// @f4 0x1429a5dd0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_SpellItem {
extern "C" float fBS2HkScaleSC_SpellItem;
extern "C" float vBS2HkScaleSC_SpellItem;
extern "C" float vBS2HkScaleSC_m128_f32_1_SpellItem;
extern "C" float vBS2HkScaleSC_m128_f32_2_SpellItem;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_SpellItem()
{
    float v = fBS2HkScaleSC_SpellItem;
    vBS2HkScaleSC_SpellItem = v;
    vBS2HkScaleSC_m128_f32_1_SpellItem = v;
    vBS2HkScaleSC_m128_f32_2_SpellItem = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_SpellItem

// @f4 0x1429a5e00  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_SpellItem {
extern "C" float fHk2BSScaleSC_SpellItem;
extern "C" float vHk2BSScaleSC_SpellItem;
extern "C" float vHk2BSScaleSC_m128_f32_1_SpellItem;
extern "C" float vHk2BSScaleSC_m128_f32_2_SpellItem;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_SpellItem()
{
    float v = fHk2BSScaleSC_SpellItem;
    vHk2BSScaleSC_SpellItem = v;
    vHk2BSScaleSC_m128_f32_1_SpellItem = v;
    vHk2BSScaleSC_m128_f32_2_SpellItem = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_SpellItem

// @f4 0x142b54230
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SpellItem {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    volatile long referenceCountAndFlags;
};

struct ObjectHandleSlot {
    BSHandleRefObject* object;
    uint64_t handleState;
};

const int objectHandleSlotCount = 1 << 21;
extern ObjectHandleSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[objectHandleSlotCount];

// src: reasoned name from releasing every object reference in the global handle table.
void ReleaseObjectHandleTable()
{
    const long referenceCountMask = 0x3ff;
    int remaining = objectHandleSlotCount - 1;
    ObjectHandleSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + objectHandleSlotCount;
    do {
        BSHandleRefObject* object = (--slot)->object;
        if (object && (_InterlockedDecrement(&object->referenceCountAndFlags) & referenceCountMask) == 0) {
            object->DeleteThis();
        }
    } while (--remaining >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_SpellItem

// @f4 0x142b542c0
namespace ns_atexit_NukaColaSpell_DO {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NukaColaSpell_DO;
void BGSDefaultObject_dtor(void *object);

void atexit_NukaColaSpell_DO() { BGSDefaultObject_dtor(&NukaColaSpell_DO); }
}   // namespace ns_atexit_NukaColaSpell_DO

// @f4 0x142b542d0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SpellEquipSlot;
void BGSDefaultObject_dtor(void *object);

void atexit_SpellEquipSlot() { BGSDefaultObject_dtor(&SpellEquipSlot); }
