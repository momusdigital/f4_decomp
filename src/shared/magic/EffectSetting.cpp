// Functions of shared/magic/EffectSetting in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <wchar.h>
#include <stdarg.h>
#include <stdio.h>
#include "BSTArray.h"
#include "BSSimpleList.h"
#include <stdint.h>
#include <stdlib.h>
#include "TESForm.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>
#include "shared/ListNode.h"
#include "shared/ManagedObject.h"
#include "shared/TESCondition.h"
#include "shared/TESDataHandler.h"
#include "types/ScrapHeap.h"
#include "types/MemoryManager.h"
#include "types/TESFullName.h"
#include "types/TESEffectShader.h"
#include "types/BGSImpactDataSet.h"
#include "types/BGSReferenceEffect.h"
#include "types/BGSPerk.h"
#include "types/TESConditionItem.h"
#include "types/BGSKeyword.h"
#include "types/EffectSetting.h"

// @f4 0x14006e5e0  shared/magic/EffectSetting.cpp:198
namespace ns_EffectSetting_ctor {
// src: PC_PDB_2019 0x14006e5e0
struct TESForm {
    TESForm();
    virtual void Unknown();
    uint8_t reserved[0x1a - 8];
    uint8_t formType;
    uint8_t reserved2[0x20 - 0x1b];
};

struct BGSLocalizedString {
    BGSLocalizedString();
    void* data;
};

struct TESFullName {
    virtual void Unknown();
    BGSLocalizedString name;
};

struct BGSMenuDisplayObject {
    BGSMenuDisplayObject();
    virtual void Unknown();
    uint8_t reserved[8];
};

struct BaseFormComponent {
    virtual void Unknown();
};

struct IKeywordFormBase {
    virtual void Unknown();
};

struct BGSKeywordForm : BaseFormComponent, IKeywordFormBase {
    BGSKeywordForm();
    uint8_t reserved[16];
};

struct TESCondition {
    TESCondition();
    uint64_t reserved;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator); // 0x141b10fd0
void BSTArrayBase_ctor(BSTArrayBase* base);               // 0x141b10d00

class EffectSetting;
struct EffectSetting_CounterEffects : BSSimpleList<EffectSetting*> {
    EffectSetting_CounterEffects() { this->m_item = nullptr; this->m_pkNext = nullptr; }
};

struct EffectSetting_SoundPairArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    EffectSetting_SoundPairArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

class EffectSetting : public TESForm, public TESFullName, public BGSMenuDisplayObject, public BGSKeywordForm {
public:
    struct EffectSettingData {
        EffectSettingData();
        uint8_t reserved[0x100];
    };

    EffectSetting();

    virtual void Unknown();

    void* pFilterValidationFunction;
    void* pFilterValidationItem;
    EffectSettingData data;
    EffectSetting_CounterEffects counterEffects;
    EffectSetting_SoundPairArray EffectSounds;
    BGSLocalizedString strMagicItemDescription;
    int iEffectLoadedCount;
    int iAssociatedItemLoadedCount;
    TESCondition Conditions;
};

// src: PC_PDB_2019 0x14006e5e0
EffectSetting::EffectSetting()
    : pFilterValidationFunction(nullptr),
      pFilterValidationItem(nullptr),
      iEffectLoadedCount(0),
      iAssociatedItemLoadedCount(0) {
    formType = 0x15;
}
}   // namespace ns_EffectSetting_ctor

// @f4 0x14006e6d0  shared/magic/EffectSetting.cpp:207
namespace ns_EffectSetting_dtor {
// EffectSetting::~EffectSetting  // src: PDB 1.10.155

extern const unsigned char BaseFormComponent_vftable[];
extern const unsigned char EffectSetting_vftable_TESForm[];
extern const unsigned char EffectSetting_vftable_TESFullName[];
extern const unsigned char EffectSetting_vftable_BGSMenuDisplayObject[];
extern const unsigned char EffectSetting_vftable_BaseFormComponent[];
extern const unsigned char EffectSetting_vftable_IKeywordFormBase[];

extern "C" {
void BSSimpleList_EffectSetting_dtor(void*);   // BSSimpleList<EffectSetting*>::~BSSimpleList
void BGSKeywordForm_dtor(void*);   // BGSKeywordForm::~BGSKeywordForm
void BGSMenuDisplayObject_dtor(void*);   // BGSMenuDisplayObject::~BGSMenuDisplayObject
void TESForm_dtor(void*);   // TESForm::~TESForm
void TESCondition_dtor(void*);   // TESCondition::~TESCondition
void TESCondition_ClearAllConditionItems(void*);   // TESCondition::ClearAllConditionItems
void BSTArrayBase_dtor(void*);   // BSTArrayBase::~BSTArrayBase
void BSTArrayHeapAllocator_Deallocate(void*);   // BSTArrayHeapAllocator::Deallocate
void BSTArrayHeapAllocator_dtor(void*);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator
void BSFixedStringCS_dtor(void*);   // BSFixedStringCS::~BSFixedStringCS
}


struct SoundPairArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct EffectSetting {
    const unsigned char* TESForm_vftable;      // 0x00
    char pad08[0x18];                          // 0x08
    const unsigned char* TESFullName_vftable;  // 0x20
    void* strFullName;                         // 0x28
    const unsigned char* MenuDisplay_vftable;  // 0x30
    char pad38[8];                             // 0x38
    const unsigned char* KeywordForm_vftable;  // 0x40
    const unsigned char* KeywordForm_vftable2; // 0x48
    char pad50[0x120];                         // 0x50
    char counterEffects[0x10];                 // 0x170
    SoundPairArray EffectSounds;               // 0x180
    void* strMagicItemDescription;             // 0x198
    char pad1a0[8];                            // 0x1a0
    TESCondition Conditions;                   // 0x1a8

    void Destroy(int bDelete);  // EffectSetting::~EffectSetting  // src: PDB 1.10.155
};

void EffectSetting::Destroy(int bDelete)
{
    (void)bDelete;
    EffectSetting* pObj = this;

    pObj->TESForm_vftable = EffectSetting_vftable_TESForm;
    pObj->TESFullName_vftable = EffectSetting_vftable_TESFullName;
    pObj->MenuDisplay_vftable = EffectSetting_vftable_BGSMenuDisplayObject;
    pObj->KeywordForm_vftable = EffectSetting_vftable_BaseFormComponent;
    pObj->KeywordForm_vftable2 = EffectSetting_vftable_IKeywordFormBase;

    SoundPairArray* sounds = &pObj->EffectSounds;
    if (sounds->data != nullptr)
    {
        BSTArrayHeapAllocator_Deallocate(sounds);
        sounds->size = 0;
    }

    TESCondition_ClearAllConditionItems(&pObj->Conditions);
    TESCondition_dtor(&pObj->Conditions);
    BSFixedStringCS_dtor(&pObj->strMagicItemDescription);

    if (sounds->data != nullptr)
    {
        BSTArrayHeapAllocator_Deallocate(sounds);
        sounds->size = 0;
    }
    BSTArrayBase_dtor(static_cast<BSTArrayBase*>(sounds));
    BSTArrayHeapAllocator_dtor(sounds);

    BSSimpleList_EffectSetting_dtor(&pObj->counterEffects[0]);
    BGSKeywordForm_dtor(&pObj->KeywordForm_vftable);
    BGSMenuDisplayObject_dtor(&pObj->MenuDisplay_vftable);
    BSFixedStringCS_dtor(&pObj->strFullName);

    pObj->TESFullName_vftable = BaseFormComponent_vftable;
    TESForm_dtor(pObj);
}
}   // namespace ns_EffectSetting_dtor

// @f4 0x14006e7f0  shared/magic/EffectSetting.cpp:321
namespace ns_EffectSetting_Load {
// src: RTTI (EffectSetting, vtable slot 9). Loads a magic effect record from
// the plugin file: reads every chunk, converts old actor value indexes,
// collects counter effects and the effect's sounds.

class TESFile
{
public:
    uint64_t unk000[86];
    uint16_t version;            // +0x2b0
    uint16_t m_currentform_sVCVersion;
    uint32_t m_currentchunkID;
    uint32_t chunkSize;          // +0x2b8
};

extern __declspec(thread) uint32_t etMemContextS;

struct ContextSave
{
    explicit ContextSave(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

struct AutoScrapBuffer
{
    char* pPtr;
};


extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void  MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);
void* ScrapHeap_Allocate(ScrapHeap* heap, uint64_t size, uint32_t align);
void  ScrapHeap_Deallocate(ScrapHeap* heap, void* memory);


class TESForm
{
public:
    virtual void V00(); virtual void GetFormComponentType(); virtual void InitializeDataComponent(); virtual void ClearDataComponent(); virtual void InitComponent();
    virtual void V05(); virtual void V06(); virtual void InitializeData(); virtual void ClearData(); virtual void Load();
    virtual void LoadPartial(); virtual void LoadEdit(); virtual void CreateDuplicateForm(); virtual void AddChange(); virtual void RemoveChange();
    virtual void FindInFileFast(); virtual void CheckSaveGame(); virtual void SaveGame(); virtual void LoadGame(); virtual void InitLoadGame();
    virtual void FinishLoadGame(); virtual void Revert(); virtual void InitItemImpl(); virtual void GetRevertFile(); virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType(); virtual void GetFormDetailedString(); virtual void GetKnown(); virtual void GetRandomAnim(); virtual void GetPlayable();
    virtual void IsHeadingMarker(); virtual void IsHeadtrackMarker(); virtual void GetDangerous(); virtual void QHasCurrents(); virtual void GetObstacle();
    virtual void QIsLODLandObject(); virtual void GetOnLocalMap(); virtual void GetMustUpdate(); virtual void SetOnLocalMap(); virtual void GetIgnoredBySandbox();
    virtual void SetDelete(); virtual void SetAltered(); virtual void SaveObjectBound(); virtual void LoadBounds(TESFile* file); virtual void SavePreviewTransform();
    virtual void LoadPattern(TESFile* file); virtual void IsBoundObject(); virtual void IsObject(); virtual void IsMagicItem(); virtual void IsWater();
    virtual void V50(); virtual void V51(); virtual void GetRefCount(); virtual void GetTextForParsedSubTag(); virtual void Copy();
    virtual void BelongsInGroup(); virtual void CreateGroupData(); virtual void GetFormEditorIDLength(); virtual const char* GetFormEditorID(); virtual bool SetFormEditorID(const char* id);
    virtual void IsParentForm(); virtual void IsParentFormTree(); virtual void IsFormTypeChild(); virtual void LoopingActivate(); virtual void Activate();
    virtual void SetFormID(); virtual void GetObjectTypeName(); virtual void QAvailableInGame(); virtual void* GetObjectTemplate();

    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    void LoadVMData(TESFile* file);
    void LoadSoundTagComponent(TESFile* file);
    void LoadForm(TESFile* file);
    void SetKnownFlag(uint32_t value);

    uint64_t SourceFiles_pArray;
    uint32_t flags;              // +0x10
    uint32_t formID;             // +0x14
    uint64_t unk18;
};


class EffectSetting;

struct CounterEffectNode
{
    EffectSetting* item;
    CounterEffectNode* next;
};

struct SoundPair
{
    uint32_t type;
    uint32_t pad04;
    void* sound;                 // +0x08
};

struct SoundArray
{
    SoundPair* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;               // +0x10
    uint32_t pad14;
};

struct KeywordPart
{
    void BGSKeywordForm_Load(TESFile* file);
    uint64_t unk00[6];
};

struct EffectSettingData
{
    uint8_t  unk00[0x20];
    uint16_t counterEffectCount; // +0x20
    uint8_t  unk22[0xde];
};

struct FileDataHeader
{
    uint64_t value;
};

struct EffectSettingDataSaveStruct
{
    FileDataHeader header;
    uint32_t uiAssociatedForm;
    uint32_t uiAssociatedSkill;     // +0x0c
    uint32_t uiResistVariable;       // +0x10
    uint8_t  unk14[0x30];
    uint32_t uiPrimaryAV;        // +0x44
    uint8_t  unk48[0x10];
    uint32_t uiSecondaryAV;         // +0x58
    uint8_t  unk5c[0x3c];
};

class EffectSetting : public TESForm, public TESFullName
{
public:
    bool Load(TESFile* file);

    uint64_t unk30;
    uint64_t debrisValue;        // +0x38
    KeywordPart keywords;        // +0x40
    EffectSettingData data;      // +0x70
    CounterEffectNode counterEffects;  // +0x170
    SoundArray sounds;           // +0x180
    uint64_t description[2];     // +0x198
    uint64_t conditions[2];      // +0x1a8
};

int32_t  TESFile_GetTESForm(TESFile* file);
int32_t  TESFile_GetTESChunk(TESFile* file);
bool     TESFile_NextChunk(TESFile* file);
bool     TESFile_GetChunkData_uint(TESFile* file, void* buffer, uint32_t size);
void     MemoryManager_AutoScrapBuffer_ctor_uint64(AutoScrapBuffer* buffer, uint32_t size, uint32_t align);
void     MemoryManager_AutoScrapBuffer_dtor(AutoScrapBuffer* buffer);
void     BGSMod_Template_Items_Load(void* objectTemplate, TESFile* file);
void     TESFullName_LoadFullNameChunk(TESFullName* fullName, TESFile* file);
void     BGSLocalizedString_LoadChunk(void* description, TESFile* file);
void     TESCondition_Load(void* conditions, TESFile* file);
TESForm* ActorValue_RemapActorValueIndex(uint32_t index);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void     EffectSettingDataSaveStruct_CopyTo(EffectSettingDataSaveStruct* source, EffectSettingData* dest);
void     TESFile_GetChunkDataStructArrayStream_EffectSetting_SoundPair(TESFile* file, SoundPair* pairs, uint32_t count);
void     BSTArray_EffectSetting_SoundPair_BSTArrayHeapAllocator_Add(SoundArray* sounds, SoundPair* pair);

static inline uint32_t ValueFormID(uint32_t index)
{
    TESForm* form = ActorValue_RemapActorValueIndex(index);
    if (form)
        return form->formID;
    return 0;
}

bool EffectSetting::Load(TESFile* apFile)
{
    if (TESFile_GetTESForm(apFile) != 0x15)
        return false;
    LoadForm(apFile);
    int32_t chunk = TESFile_GetTESChunk(apFile);
    while (chunk) {
        switch (chunk) {
        case 'DAMV':
            LoadVMData(apFile);
            break;
        case 'BODM':
            {
                uint32_t uitempint = 0;
                TESFile_GetChunkData_uint(apFile, &uitempint, 4);
                debrisValue = uitempint;
            }
            break;
        case 'ATAD':
            {
                EffectSettingDataSaveStruct savedData;
                savedData.header = FileDataHeader();
                TESFile_GetChunkData_uint(apFile, &savedData, sizeof(savedData));
                memset(&data, 0, sizeof(data));
                if (apFile->version < 0x4e) {
                    savedData.uiPrimaryAV = ValueFormID(savedData.uiPrimaryAV);
                    savedData.uiSecondaryAV = ValueFormID(savedData.uiSecondaryAV);
                    savedData.uiResistVariable = ValueFormID(savedData.uiResistVariable);
                    savedData.uiAssociatedSkill = ValueFormID(savedData.uiAssociatedSkill);
                }
                EffectSettingDataSaveStruct_CopyTo(&savedData, &data);
                SetKnownFlag(0);
            }
            break;
        case 'ADTC':
            TESCondition_Load(conditions, apFile);
            break;
        case 'DDNS':
            {
                uint32_t count = apFile->chunkSize >> 3;
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                SoundPair* pairs = (SoundPair*)ScrapHeap_Allocate(MemoryManager_Instance_cbuffer.GetThreadScrapHeap(), uint64_t(count) << 4, 8);
                TESFile_GetChunkDataStructArrayStream_EffectSetting_SoundPair(apFile, pairs, count);
                for (uint32_t i = 0; i < count; ++i) {
                    uint32_t size = sounds.size;
                    void* found = 0;
                    uint32_t j = 0;
                    while (!found) {
                        if (j >= size)
                            break;
                        if (sounds.data[j].type == pairs[i].type)
                            found = sounds.data[j].sound;
                        ++j;
                    }
                    if (!found)
                        BSTArray_EffectSetting_SoundPair_BSTArrayHeapAllocator_Add(&sounds, &pairs[i]);
                }
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                ScrapHeap_Deallocate(MemoryManager_Instance_cbuffer.GetThreadScrapHeap(), pairs);
            }
            break;
        case 'DIDE':
            {
                ContextSave context(0x62);
                AutoScrapBuffer buffer;
                MemoryManager_AutoScrapBuffer_ctor_uint64(&buffer, apFile->chunkSize, 8);
                char* text = buffer.pPtr;
                TESFile_GetChunkData_uint(apFile, text, apFile->chunkSize);
                SetFormEditorID(text);
                MemoryManager_AutoScrapBuffer_dtor(&buffer);
                context.Restore();
            }
            break;
        case 'DNBO':
            LoadBounds(apFile);
            break;
        case 'ECSE':
            {
                uint32_t uiID;
                TESFile_GetChunkData_uint(apFile, &uiID, 4);
                TESForm::AddCompileIndex(uiID, apFile);
                EffectSetting* effect = dynamic_cast<EffectSetting*>(TESForm_GetFormByNumericID(uiID));
                if (effect) {
                    CounterEffectNode* list = &counterEffects;
                    if (list->item) {
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        CounterEffectNode* node = (CounterEffectNode*)MemoryManager_Instance_cbuffer.Allocate(sizeof(CounterEffectNode), 0, false);
                        if (node) {
                            EffectSetting* first = list->item;
                            node->next = 0;
                            node->item = first;
                        } else {
                            node = 0;
                        }
                        node->next = list->next;
                        list->next = node;
                        list->item = effect;
                    } else {
                        list->item = effect;
                    }
                    uint32_t total = 0;
                    for (CounterEffectNode* n = &counterEffects; n; n = n->next) {
                        if (n->item)
                            ++total;
                    }
                    data.counterEffectCount = (uint16_t)total;
                }
            }
            break;
        case 'ETBO':
        case 'LMBO':
        case 'TLBO':
            {
                void* objectTemplate = GetObjectTemplate();
                if (objectTemplate)
                    BGSMod_Template_Items_Load(objectTemplate, apFile);
            }
            break;
        case 'MAND':
            BGSLocalizedString_LoadChunk(description, apFile);
            break;
        case 'LLUF':
            TESFullName_LoadFullNameChunk(this, apFile);
            break;
        case 'NRTP':
            LoadPattern(apFile);
            break;
        case 'PCTS':
            LoadSoundTagComponent(apFile);
            break;
        case 'ZISK':
            keywords.BGSKeywordForm_Load(apFile);
            break;
        }
        if (!TESFile_NextChunk(apFile))
            break;
        chunk = TESFile_GetTESChunk(apFile);
    }
    return true;
}
}   // namespace ns_EffectSetting_Load

// @f4 0x14006ed90  shared/magic/EffectSetting.cpp:462
namespace ns_EffectSetting_InitItemImpl {
struct PluginFile;
struct SoundDescriptor;

class TESFileArray;
class TESForm
{
public:
    virtual ~TESForm();

    TESFileArray* sourceFiles;
    uint32_t flags;
    bool IsDeleted() const { return ((flags >> 3) & 1) != 0; }
    uint32_t formId;
    uint16_t loadOrder;
    uint8_t formType;
};

class TESObjectLIGH : public TESForm {};
class BGSExplosion : public TESForm {};
class BGSArtObject : public TESForm {};
class BGSDualCastData : public TESForm {};
class SpellItem : public TESForm {};
class TESImageSpaceModifier : public TESForm {};
class ActorValueInfo : public TESForm {};
class BGSProjectile : public TESForm {
public:
    char projectileData[0xa0];
    uint32_t projectileFlags;
};

PluginFile* TESForm_GetFile(TESForm* form, int index);
void TESForm_AddCompileIndex(uint32_t* id, PluginFile* file);
TESForm* TESForm_GetFormByNumericID(uint32_t id);
SoundDescriptor* BGSAudio_GetSoundDescriptor_uint(uint32_t id);

template <class T>
union FormLink
{
    uint32_t id;
    T* form;

    void Resolve(TESForm* owner, uint32_t& formId)
    {
        formId = id;
        if (formId)
        {
            TESForm_AddCompileIndex(&formId, TESForm_GetFile(owner, -1));
            form = dynamic_cast<T*>(TESForm_GetFormByNumericID(formId));
        }
    }

    void Resolve(TESForm* owner)
    {
        uint32_t formId;
        Resolve(owner, formId);
    }
};

bool EffectArchetypes_IsFlagSet(uint32_t archetype, uint32_t attribute);
ActorValueInfo* EffectArchetypes_GetFixedActorValue(uint32_t archetype);
void TESCondition_InitItem(TESCondition*, TESForm* owner);
void TESForm_SetInitialized(TESForm* form, bool linked);

struct EffectSound {
    uint32_t stage;
    FormLink<SoundDescriptor> descriptor;
};

struct SoundList {
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
    EffectSound& operator[](uint32_t index) {
        return static_cast<EffectSound*>(storage.data)[index];
    }
    void Remove(uint32_t index) {
        if (base.size == 1) {
            if (storage.data) base.size = 0;
        } else {
            base.MoveItems(storage.data, index, index + 1, base.size - index - 1, sizeof(EffectSound));
            --base.size;
        }
    }
};


class EffectSetting : public TESForm {
public:
    char formComponents[0x50];
    uint32_t effectFlags;
    float baseCost;
    FormLink<TESForm> associatedForm;
    FormLink<ActorValueInfo> magicSkill;
    FormLink<ActorValueInfo> resistance;
    uint64_t costSettings;
    FormLink<TESObjectLIGH> light;
    uint64_t taperSettings;
    FormLink<TESEffectShader> hitShader, enchantShader;
    char castingSettings[0x18];
    uint32_t archetype;
    uint32_t castingFlags;
    FormLink<ActorValueInfo> primaryValue;
    FormLink<BGSProjectile> projectile;
    FormLink<BGSExplosion> explosion;
    uint64_t deliverySettings;
    FormLink<ActorValueInfo> secondaryValue;
    FormLink<BGSArtObject> castingArt, hitArt;
    FormLink<BGSImpactDataSet> impactSet;
    uint64_t skillSettings;
    FormLink<BGSDualCastData> dualCast;
    uint64_t dualCastSettings;
    FormLink<BGSArtObject> enchantArt;
    FormLink<BGSReferenceEffect> hitReferenceEffect, enchantReferenceEffect;
    FormLink<SpellItem> equipAbility;
    FormLink<TESImageSpaceModifier> imageSpace;
    FormLink<BGSPerk> perk;
    char effectParameters[0x20];
    SoundList sounds;
    char effectDescription[0x10];
    TESCondition conditions;
};

void EffectSetting_InitItemImpl(EffectSetting* effect) {
    if (effect->IsDeleted())
        return;

    uint32_t id = effect->associatedForm.id;
    if (id) {
        TESForm_AddCompileIndex(&id, TESForm_GetFile(effect, -1));
        effect->associatedForm.form = TESForm_GetFormByNumericID(id);
    }
    effect->light.Resolve(effect, id);
    effect->hitShader.Resolve(effect, id);
    effect->enchantShader.Resolve(effect, id);
    effect->projectile.Resolve(effect, id);
    if (effect->projectile.form && (effect->projectile.form->projectileFlags & 0x200000))
        effect->effectFlags |= 0x2000000;
    else
        effect->effectFlags &= ~0x2000000;
    effect->explosion.Resolve(effect, id);
    effect->castingArt.Resolve(effect, id);
    effect->hitArt.Resolve(effect, id);
    effect->enchantArt.Resolve(effect, id);

    for (uint32_t i = 0; i < effect->sounds.base.size; ++i) {
        EffectSound& sound = effect->sounds[i];
        id = sound.descriptor.id;
        if (id) {
            TESForm_AddCompileIndex(&id, TESForm_GetFile(effect, -1));
            sound.descriptor.form = BGSAudio_GetSoundDescriptor_uint(id);
            if (!sound.descriptor.form) {
                effect->sounds.Remove(i);
                --i;
            }
        }
    }

    effect->impactSet.Resolve(effect, id);
    effect->dualCast.Resolve(effect, id);
    effect->hitReferenceEffect.Resolve(effect, id);
    effect->enchantReferenceEffect.Resolve(effect, id);
    effect->equipAbility.Resolve(effect, id);
    effect->perk.Resolve(effect, id);
    effect->imageSpace.Resolve(effect, id);
    effect->primaryValue.Resolve(effect, id);
    effect->secondaryValue.Resolve(effect, id);
    effect->resistance.Resolve(effect, id);
    effect->magicSkill.Resolve(effect, id);

    if (EffectArchetypes_IsFlagSet(effect->archetype, 2) && !effect->primaryValue.form)
        effect->primaryValue.form = EffectArchetypes_GetFixedActorValue(effect->archetype);
    if (effect->archetype == 0x11)
        effect->effectFlags |= 0x40000;
    else
        effect->effectFlags &= ~0x40000;
    TESCondition_InitItem(&effect->conditions, effect);
    TESForm_SetInitialized(effect, true);
}
}   // namespace ns_EffectSetting_InitItemImpl

// @f4 0x14006f530  shared/magic/EffectSetting.cpp:235
namespace ns_EffectSetting_Copy {
// Public layout reference: CommonLibF4 EffectSetting and TESForm.
class TESForm {
public:
    virtual ~TESForm();
    virtual void ReservedSlot01();
    virtual void ReservedSlot02();
    virtual void ReservedSlot03();
    virtual void ReservedSlot04();
    virtual void ReservedSlot05();
    virtual void ReservedSlot06();
    virtual void ReservedSlot07();
    virtual void ReservedSlot08();
    virtual void ReservedSlot09();
    virtual void ReservedSlot0A();
    virtual void ReservedSlot0B();
    virtual void ReservedSlot0C();
    virtual void ReservedSlot0D();
    virtual void ReservedSlot0E();
    virtual void ReservedSlot0F();
    virtual void ReservedSlot10();
    virtual void ReservedSlot11();
    virtual void ReservedSlot12();
    virtual void ReservedSlot13();
    virtual void ReservedSlot14();
    virtual void ReservedSlot15();
    virtual void ReservedSlot16();
    virtual void ReservedSlot17();
    virtual void ReservedSlot18();
    virtual void ReservedSlot19();
    virtual void ReservedSlot1A();
    virtual void ReservedSlot1B();
    virtual void ReservedSlot1C();
    virtual void ReservedSlot1D();
    virtual void ReservedSlot1E();
    virtual void ReservedSlot1F();
    virtual void ReservedSlot20();
    virtual void ReservedSlot21();
    virtual void ReservedSlot22();
    virtual void ReservedSlot23();
    virtual void ReservedSlot24();
    virtual void ReservedSlot25();
    virtual void ReservedSlot26();
    virtual void ReservedSlot27();
    virtual void ReservedSlot28();
    virtual void ReservedSlot29();
    virtual void ReservedSlot2A();
    virtual void ReservedSlot2B();
    virtual void ReservedSlot2C();
    virtual void ReservedSlot2D();
    virtual void ReservedSlot2E();
    virtual void ReservedSlot2F();
    virtual void ReservedSlot30();
    virtual void ReservedSlot31();
    virtual void ReservedSlot32();
    virtual void ReservedSlot33();
    virtual void ReservedSlot34();
    virtual void ReservedSlot35();
    virtual void ReservedSlot36();
    virtual void ReservedSlot37();
    virtual void ReservedSlot38();
    virtual void ReservedSlot39();
    virtual void ReservedSlot3A();
    virtual void ReservedSlot3B();
    virtual void ReservedSlot3C();
    virtual void ReservedSlot3D();
    virtual void ReservedSlot3E();
    virtual void ReservedSlot3F();
    virtual void ReservedSlot40();

    virtual void SetFormID(uint32_t id, bool updateFile);
    uint64_t sourceFiles;
    uint32_t formFlags;
    bool IsTemporary() const { return ((formFlags >> 14) & 1) != 0; }
    uint32_t formID;
    unsigned char formState[8];
};
class ActorValueInfo;
class ActorValueInfo;
class TESObjectLIGH;
class ActorValueInfo;
class BGSProjectile;
class BGSExplosion;
class ActorValueInfo;
class BGSArtObject;
class BGSArtObject;
class BGSDualCastData;
class BGSArtObject;
class SpellItem;
class TESImageSpaceModifier;

struct EffectSettingData {
    uint32_t flags;
    float baseCost;
    TESForm* associatedForm;
    ActorValueInfo* associatedSkill;
    ActorValueInfo* resistVariable;
    int16_t numCounterEffects;
    TESObjectLIGH* light;
    float taperWeight;
    TESEffectShader* effectShader;
    TESEffectShader* enchantEffect;
    int32_t minimumSkill;
    int32_t spellmakingArea;
    float spellmakingChargeTime;
    float taperCurve;
    float taperDuration;
    float secondaryAVWeight;
    uint32_t archetype;
    ActorValueInfo* primaryAV;
    BGSProjectile* projectileBase;
    BGSExplosion* explosion;
    uint32_t castingType;
    uint32_t delivery;
    ActorValueInfo* secondaryAV;
    BGSArtObject* castingArt;
    BGSArtObject* hitEffectArt;
    BGSImpactDataSet* impactDataSet;
    float skillUsageMult;
    BGSDualCastData* dualCastData;
    float dualCastScale;
    BGSArtObject* enchantEffectArt;
    BGSReferenceEffect* hitVisuals;
    BGSReferenceEffect* enchantVisuals;
    SpellItem* equipAbility;
    TESImageSpaceModifier* imageSpaceMod;
    BGSPerk* perk;
    int32_t castingSoundLevel;
    float aiScore;
    float aiDelayTime;

};
struct CounterEffects {
    const void* first;
    const void* next;
};
struct BGSLocalizedString {
    const char* text;
    void BSFixedStringCS_operator_assign(const BGSLocalizedString&) throw();
};
struct TESCondition {
    TESConditionItem* head;
    void Copy(const TESCondition&, void*) throw();
};
class EffectSetting : public TESForm {
public:
    void Copy(TESForm* form);
    unsigned char components[0x50];
    EffectSettingData data;
    CounterEffects counterEffects;
    unsigned char effectSounds[0x18];
    BGSLocalizedString description;
    uint32_t effectLoadedCount;
    uint32_t associatedItemLoadedCount;
    TESCondition conditions;
};
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
void TESForm_CopyAllComponents(TESForm*, TESForm*) throw();
void EffectArchetypes_GetEffectSettingFlags(uint32_t archetype, uint32_t* flags, uint32_t* settings) throw();
void EffectSetting_SetCounterEffects(EffectSetting*, const CounterEffects&) throw();
uint32_t TESDataHandler_GetNextID(TESDataHandler*) throw();

static_assert(sizeof(EffectSettingData) == 0x100, "Effect setting data layout");
static_assert(sizeof(EffectSetting) == 0x1b0, "Effect setting layout");

// src: CommonLibF4 EffectSetting and TESForm copy interface.
void EffectSetting::Copy(TESForm* apCopy)
{
    const auto* source = dynamic_cast<EffectSetting*>(apCopy);
    if (!source)
        return;

    TESForm_CopyAllComponents(this, apCopy);
    auto& target = data;
    const auto& from = source->data;
    const uint32_t noDurationOrMagnitude = (1u << 9) | (1u << 10);

    target.flags = from.flags;
    target.baseCost = from.baseCost;

    const float secondaryWeight = from.secondaryAV ? from.secondaryAVWeight : 0.0f;
    target.secondaryAVWeight = target.secondaryAV ? secondaryWeight : 0.0f;

    const uint32_t archetype = from.archetype;
    uint32_t archetypeFlags = 0;
    uint32_t archetypeSettings = 0;
    target.archetype = archetype;
    EffectArchetypes_GetEffectSettingFlags(archetype, &archetypeFlags, &archetypeSettings);
    if (archetypeFlags)
        target.flags |= archetypeFlags;

    target.castingType = from.castingType;
    target.delivery = from.delivery;
    const float taperDuration = !(from.flags & noDurationOrMagnitude) ? from.taperDuration : 0.0f;
    if (!(target.flags & noDurationOrMagnitude) && taperDuration >= 0.0f)
        target.taperDuration = taperDuration;

    const float taperWeight = !(from.flags & noDurationOrMagnitude) ? from.taperWeight : 0.0f;
    if (!(target.flags & noDurationOrMagnitude))
        target.taperWeight = taperWeight;

    const float taperCurve = !(from.flags & noDurationOrMagnitude) ? from.taperCurve : 0.0f;
    if (!(target.flags & noDurationOrMagnitude))
        target.taperCurve = taperCurve;

    target.minimumSkill = from.minimumSkill;
    target.spellmakingArea = from.spellmakingArea;
    target.spellmakingChargeTime = from.spellmakingChargeTime;
    target.dualCastScale = from.dualCastScale;
    target.skillUsageMult = from.skillUsageMult;
    target.castingSoundLevel = from.castingSoundLevel;
    target.aiScore = from.aiScore;
    target.aiDelayTime = from.aiDelayTime;
    target.primaryAV = from.primaryAV;
    target.secondaryAV = from.secondaryAV;
    target.resistVariable = from.resistVariable;
    target.associatedSkill = from.associatedSkill;
    target.associatedForm = from.associatedForm;
    target.light = from.light;
    target.effectShader = from.effectShader;
    target.enchantEffect = from.enchantEffect;
    target.projectileBase = from.projectileBase;
    target.explosion = from.explosion;
    target.castingArt = from.castingArt;
    target.hitEffectArt = from.hitEffectArt;
    target.impactDataSet = from.impactDataSet;
    target.dualCastData = from.dualCastData;
    target.enchantEffectArt = from.enchantEffectArt;
    target.hitVisuals = from.hitVisuals;
    target.enchantVisuals = from.enchantVisuals;
    target.equipAbility = from.equipAbility;
    target.perk = from.perk;
    target.imageSpaceMod = from.imageSpaceMod;

    EffectSetting_SetCounterEffects(this, source->counterEffects);
    description.BSFixedStringCS_operator_assign(source->description);
    conditions.Copy(source->conditions, nullptr);

    if (!IsTemporary() && formID == 0)
        SetFormID(TESDataHandler_GetNextID(BSTSingletonSDMBase_pinstanceS_TESDataHandler), true);
}
}   // namespace ns_EffectSetting_Copy

// @f4 0x14006f870  shared/magic/EffectSetting.cpp:571
namespace ns_EffectSetting_ClearData {
// Clears a magic effect form's data: frees its effect sounds, then clears its conditions.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; fields after CommonLibF4 TESForms.h.
// A BSTArray's layout over the shared headers: its heap block, then its element count.
struct SoundPairArray
{
    // Frees the heap block and empties the array.
    void FreeBlock()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};


// src: RTTI (EffectSetting)
class EffectSetting
{
public:
    void ClearData();

    unsigned char unknown000[0x180];
    SoundPairArray effectSounds;
    unsigned char unknown198[0x10];
    TESCondition conditions;
};

void EffectSetting::ClearData()
{
    effectSounds.FreeBlock();
    conditions.ClearAllConditionItems();
}
}   // namespace ns_EffectSetting_ClearData

// @f4 0x14006f8c0  shared/magic/EffectSetting.cpp:1023
namespace ns_EffectSetting_ShouldNegateMagnitude {
class ActorValueInfo
{
public:
    enum { kDamageIncreasesValue = 1u << 26 };

    unsigned char precedingData[0x16C];
    uint32_t flags;
};

class EffectSetting
{
public:
    enum { kDetrimental = 1u << 2 };

    unsigned char precedingData[0x70];
    uint32_t flags;

    bool ShouldNegateMagnitude(const ActorValueInfo& actorValue);
};

// src: PC_PDB_2019 0x14006f8c0
bool EffectSetting::ShouldNegateMagnitude(const ActorValueInfo& arActorValue)
{
    const bool detrimental = (flags & kDetrimental) != 0;
    const bool damageIncreasesValue = (arActorValue.flags & ActorValueInfo::kDamageIncreasesValue) != 0;
    return (detrimental && !damageIncreasesValue) || (!detrimental && damageIncreasesValue);
}
}   // namespace ns_EffectSetting_ShouldNegateMagnitude

// @f4 0x14006f8f0  shared/magic/EffectSetting.cpp:580
namespace ns_EffectSetting_SetEffectName {
struct EffectSetting;

struct EffectSetting
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
    void SetEffectName(void* apEffectName);
};

extern __declspec(thread) int etMemContextS;
void BGSLocalizedString_SetString(void*, void*);
unsigned char BGSLocalizedString_GetEquals_char(void*, void*);

void EffectSetting::SetEffectName(void* apEffectName)
{
    if (BGSLocalizedString_GetEquals_char(&m28, apEffectName) == 0)
    {
        int value = etMemContextS;
        etMemContextS = 0x62;
        BGSLocalizedString_SetString(&m28, apEffectName);
        etMemContextS = value;
    }
}
}   // namespace ns_EffectSetting_SetEffectName

// @f4 0x14006f970  shared/magic/EffectSetting.cpp:593
namespace ns_EffectSetting_SetCounterEffects {
// EffectSetting::SetCounterEffects  // src: PDB 1.10.155
struct BSSimpleList {
    void* m_item;
    BSSimpleList* m_pkNext;
};

struct EffectSetting {
    char pad0[0x90];
    volatile unsigned short iNumCounterEffects;
    char pad1[0xDE];
    BSSimpleList counterEffects;

    void EffectSetting_SetCounterEffects(const BSSimpleList* arCounterEffects);
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSSimpleList_EffectSetting_RemoveAll(void*, void*, void*);
void* MemoryManager_Allocate(void*, unsigned int, void*, bool);
void MemoryManager_Deallocate(void*, void*, bool);
void MemoryManager_UpdateInitState(void*, void*);

void EffectSetting::EffectSetting_SetCounterEffects(const BSSimpleList* arCounterEffects)
{
    BSSimpleList* node;
    BSSimpleList* next;
    void* item;
    void* mem;
    BSSimpleList* newNode;
    const BSSimpleList* list = arCounterEffects;

    if (counterEffects.m_pkNext != nullptr) {
        do {
            next = counterEffects.m_pkNext->m_pkNext;
            counterEffects.m_pkNext->m_pkNext = nullptr;
            node = counterEffects.m_pkNext;
            if (node != nullptr) {
                BSSimpleList_EffectSetting_RemoveAll(node, nullptr, nullptr);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
            }
            counterEffects.m_pkNext = next;
        } while (next != nullptr);
    }

    counterEffects.m_item = nullptr;
    iNumCounterEffects = 0;

    for (; list != nullptr; list = list->m_pkNext) {
        item = list->m_item;
        if (item == nullptr)
            break;
        if (counterEffects.m_item != nullptr) {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 16, nullptr, false);
            if (mem != nullptr) {
                void* oldTail = counterEffects.m_item;
                newNode = (BSSimpleList*)mem;
                newNode->m_pkNext = nullptr;
                newNode->m_item = oldTail;
            } else {
                newNode = nullptr;
            }
            newNode->m_pkNext = counterEffects.m_pkNext;
            counterEffects.m_pkNext = newNode;
        }
        counterEffects.m_item = item;
        ++iNumCounterEffects;
    }
}
}   // namespace ns_EffectSetting_SetCounterEffects

// @f4 0x14006fad0  shared/magic/EffectSetting.cpp:988
namespace ns_EffectSetting_GetResistanceVariable {
struct Other {
    char pad[0x20];
    void* field20;
};

class ActorValueInfo;
struct EffectSetting {
    char pad[0x78];
    Other* data_pAssociatedForm;
    char pad2[8];
    ActorValueInfo* data_pResistVariable;
    char pad3[0x40];
    int data_eArchetype;
    void* GetResistanceVariable();
};

void* EffectSetting::GetResistanceVariable()
{
    if (data_eArchetype == 0x2d) {
        Other* o = data_pAssociatedForm;
        if (o)
            return o->field20;
        return 0;
    }
    return data_pResistVariable;
}
}   // namespace ns_EffectSetting_GetResistanceVariable

// @f4 0x14006fb00  shared/magic/EffectSetting.cpp:619
namespace ns_EffectSetting_CreateFilter {
// src: PC_PDB_2019 0x14006fb00 (declaration types; members are read and written at byte offsets)

extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
uint8_t* EffectSetting_ctor(uint8_t*);
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

uint8_t* EffectSetting_CreateFilter()
{
    uint8_t* v0;
    uint8_t* allocate;
    uint8_t* r1;
    if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
    }
    allocate = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, (uint64_t)0x1b0, 0, false);
    if (((uint64_t)allocate != (uint64_t)0)) {
        r1 = EffectSetting_ctor(allocate);
        v0 = r1;
    } else {
        v0 = 0;
    }
    *(uint32_t*)(v0 + 0x70) = 0;
    *(uint64_t*)(v0 + 0x80) = (uint64_t)0;
    return v0;
}
}   // namespace ns_EffectSetting_CreateFilter

// @f4 0x14006fb70  shared/magic/EffectSetting.cpp:636
namespace ns_EffectSetting_FilterCompare {
struct EffectSetting;

struct EffectForm
{
    const void* methods;
    const void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t runtimeFlags;
    uint8_t type;
};

struct EffectName
{
    const void* methods;
    const char* text;
};

struct EffectMenuDisplay
{
    const void* methods;
    const void* displayObject;
};

struct EffectKeywords
{
    const void* methods;
    const void* keywordInterface;
    const void* keywords;
    uint32_t count;
};

struct EffectSettingData
{
    uint32_t iFlags;
    float fBaseCost;
    const void* pAssociatedForm;
    const void* pAssociatedSkill;
    const void* pResistVariable;
    uint16_t iNumCounterEffects;
    const void* pLight;
    float fTaperWeight;
    const void* pEffectShader;
    const void* pEnchantEffect;
    int32_t iMinimumSkill;
    int32_t iSpellmakingArea;
    float fSpellmakingChargeTime;
    float fTaperCurve;
    float fTaperDuration;
    float fSecondaryAVWeight;
    int32_t eArchetype;
    const void* pPrimaryAV;
    const void* pProjectileBase;
    const void* pExplosion;
    int32_t eCastingType;
    int32_t eDelivery;
};

struct EffectSetting
{
    EffectForm form;
    EffectName name;
    EffectMenuDisplay menu;
    EffectKeywords keywords;
    bool (*validateFilter)(EffectSetting* candidate, void* context);
    void* filterContext;
    EffectSettingData properties;
    uint8_t FilterCompare(EffectSetting* filter, bool matchAnyFlag, uint32_t excludedFlags);
};

// EffectSetting::FilterCompare (this = the candidate); the low byte of the 0/1 result is returned.
// src: PC_PDB_2019 0x14006fb70
uint8_t EffectSetting::FilterCompare(EffectSetting* apFilter,
                   bool abAnyFlags, uint32_t aiFlagsNotSet)
{
    if (!apFilter)
        return true;

    uint32_t accepted = 0;
    if (!apFilter->validateFilter || apFilter->validateFilter(this, apFilter->filterContext))
    {
        const uint32_t requiredFlags = apFilter->properties.iFlags;
        bool flagsMatch = true;
        if (requiredFlags)
        {
            if (abAnyFlags)
                flagsMatch = (properties.iFlags & requiredFlags) != 0;
            else
                flagsMatch = (properties.iFlags & requiredFlags) == requiredFlags;
        }

        if (flagsMatch)
        {
            uint32_t passesExclusion = 1;
            if (aiFlagsNotSet)
                passesExclusion = (properties.iFlags & aiFlagsNotSet) != aiFlagsNotSet;

            if (passesExclusion)
                accepted = properties.pAssociatedSkill == apFilter->properties.pAssociatedSkill &&
                    properties.eCastingType == apFilter->properties.eCastingType &&
                    properties.eDelivery == apFilter->properties.eDelivery;
        }
    }
    return static_cast<uint8_t>(accepted);
}
}   // namespace ns_EffectSetting_FilterCompare

// @f4 0x14006fc80  shared/magic/EffectSetting.cpp:1007
namespace ns_EffectSetting_SetEffectArchetype {
extern "C" void EffectArchetypes_GetEffectSettingFlags(uint32_t value, uint32_t* flags, uint32_t* secondaryFlags);

// src: reasoned name
void SetValueAndApplyFlags(void* object, uint32_t value)
{
    uint8_t* bytes = static_cast<uint8_t*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0xd0) = value;

    uint32_t flags = 0;
    uint32_t secondaryFlags = 0;
    EffectArchetypes_GetEffectSettingFlags(value, &flags, &secondaryFlags);

    if (flags != 0) {
        *reinterpret_cast<uint32_t*>(bytes + 0x70) |= flags;
    }
}
}   // namespace ns_EffectSetting_SetEffectArchetype

// @f4 0x14006fcd0  shared/magic/EffectSetting.cpp:782
extern const char* EffectArchetypes_GetArchetypeName(int32_t archetype);

const char* EffectSetting_GetObjectTypeName(const void* effectSetting)
{
    const char* record = static_cast<const char*>(effectSetting);
    const int32_t archetype = *reinterpret_cast<const int32_t*>(record + 0xD0);
    return EffectArchetypes_GetArchetypeName(archetype);
}

// @f4 0x14006fcf0  shared/magic/EffectSetting.cpp:859
namespace ns_EffectSetting_GetImpactData {
extern "C" void* BGSImpactDataSet_GetImpactData_uint(void* a, unsigned int b);

class BGSImpactDataSet;
struct BGSDualCastData {
    char pad[0x88];
    BGSImpactDataSet* Data_pImpactDataSet;
};

struct EffectSetting {
    char pad[0x110];
    BGSImpactDataSet* data_pImpactDataSet;
    char pad2[8];
    BGSDualCastData* data_pDualCastData;
    void* GetImpactData(bool useAlt, unsigned int c);
};

void* EffectSetting::GetImpactData(bool abDualCasting, unsigned int aehkMatType)
{
    void* result = data_pImpactDataSet;
    if (abDualCasting) {
        BGSDualCastData* o = data_pDualCastData;
        if (o) {
            void* alt = o->Data_pImpactDataSet;
            if (alt)
                result = alt;
        }
    }
    if (result)
        return BGSImpactDataSet_GetImpactData_uint(result, aehkMatType);
    return 0;
}
}   // namespace ns_EffectSetting_GetImpactData

// @f4 0x14006fd30  shared/magic/EffectSetting.cpp:788
namespace ns_EffectSetting_GetAssociatedKeyword {

struct EffectSetting {
    char pad[0x78];
    TESForm* data_pAssociatedForm;
    void* GetAssociatedKeyword();
};

void* EffectSetting::GetAssociatedKeyword()
{
    TESForm* o = data_pAssociatedForm;
    if (o && o->cFormType == 4)
        return o;
    return 0;
}
}   // namespace ns_EffectSetting_GetAssociatedKeyword

// @f4 0x14006fd50  shared/magic/EffectSetting.cpp:799
namespace ns_EffectSetting_HasKeyword {
struct PluginFileList;
struct KeywordQueryContext;


struct EffectSetting
{
    const BGSKeyword* GetAssociatedForm() const
    {
        const size_t associatedFormOffset = 0x30;
        return *reinterpret_cast<const BGSKeyword* const*>(reinterpret_cast<const char*>(this) + associatedFormOffset);
    }

    int32_t GetArchetype() const
    {
        const size_t archetypeOffset = 0x88;
        return *reinterpret_cast<const int32_t*>(reinterpret_cast<const char*>(this) + archetypeOffset);
    }

    bool HasKeyword(const BGSKeyword* keyword, const KeywordQueryContext* context) const;
};

bool BGSKeywordForm_HasKeyword(const EffectSetting* effect, const BGSKeyword* keyword, const KeywordQueryContext* context);
uint32_t EffectArchetypes_GetAssociatedFormType(int32_t archetype);

bool EffectSetting::HasKeyword(const BGSKeyword* apKeyword, const KeywordQueryContext* apData) const
{
    bool hasKeyword = BGSKeywordForm_HasKeyword(this, apKeyword, apData);
    if (!hasKeyword && EffectArchetypes_GetAssociatedFormType(GetArchetype()) == 4 && apKeyword)
    {
        const BGSKeyword* associated = GetAssociatedForm();
        if (!associated || associated->cFormType != 4)
            associated = 0;
        hasKeyword = apKeyword == associated;
    }
    return hasKeyword;
}
}   // namespace ns_EffectSetting_HasKeyword

// @f4 0x14006fdd0  shared/magic/EffectSetting.cpp:817
namespace ns_EffectSetting_GetSound {
struct EffectSetting {
    uint8_t unk00[0x180];
    uint8_t* EffectSounds_pBuffer;
    uint8_t unk188[8];
    uint32_t EffectSounds_iSize;
};

extern "C" void* EffectSetting_GetSound(const EffectSetting* self, uint32_t aeID)
{
    uint32_t count = self->EffectSounds_iSize;
    void* result = nullptr;
    uint32_t i = 0;
    do {
        if (i >= count) {
            break;
        }
        uint64_t idx = static_cast<uint64_t>(i) + static_cast<uint64_t>(i);
        if (*reinterpret_cast<uint32_t*>(self->EffectSounds_pBuffer + idx * 8) == aeID) {
            result = *reinterpret_cast<void**>(self->EffectSounds_pBuffer + idx * 8 + 8);
        }
        ++i;
    } while (result == nullptr);
    return result;
}
}   // namespace ns_EffectSetting_GetSound

// @f4 0x14006fe10  shared/magic/EffectSetting.cpp:831
namespace ns_EffectSetting_SetSound {
namespace MagicSystem {
enum SoundID { kSoundNone };
}

class BGSSoundDescriptorForm;

template <class T, class Allocator>
struct BSTArray : Allocator, BSTArrayBase {
    T* begin() { return static_cast<T*>(this->data); }
};

struct EffectSettingBase {
    void* formVtable;
    uint64_t formData[3];
    void* fullNameVtable;
    uint64_t fullName;
    void* displayVtable;
    uint64_t displayObject;
    void* keywordVtable;
    uint64_t keywords[3];
    void* pFilterValidationFunction;
    void* pFilterValidationItem;
    uint64_t data[32];
    uint64_t counterEffects[2];
};

class EffectSetting : public EffectSettingBase {
public:
    struct SoundPair {
        MagicSystem::SoundID id;
        BGSSoundDescriptorForm* sound;
    };
    void SetSound(MagicSystem::SoundID aeID, BGSSoundDescriptorForm* apSound);
    BSTArray<EffectSetting::SoundPair, BSTArrayHeapAllocator> EffectSounds;
};

uint32_t BSTArray_Add_EffectSetting(void* array, MagicSystem::SoundID id, BGSSoundDescriptorForm* sound);
void BSTArray_EffectSetting_SoundPair_BSTArrayHeapAllocator_Remove(void* array, uint32_t index, uint32_t count);

// src: PC_PDB_2019 0x14006fe10
void EffectSetting::SetSound(MagicSystem::SoundID aeID, BGSSoundDescriptorForm* apSound)
{
    uint32_t i = 0;
    bool found = false;
    while (!found && i < EffectSounds.size) {
        if (EffectSounds.begin()[i].id == aeID)
            found = true;
        else
            ++i;
    }
    if (apSound) {
        if (found)
            EffectSounds.begin()[i].sound = apSound;
        else
            BSTArray_Add_EffectSetting(&EffectSounds, aeID, apSound);
    } else if (found) {
        BSTArray_EffectSetting_SoundPair_BSTArrayHeapAllocator_Remove(&EffectSounds, i, 1);
    }
}
}   // namespace ns_EffectSetting_SetSound

// @f4 0x14006fea0  shared/magic/EffectSetting.cpp:875
namespace ns_EffectSetting_GetProjectile {
class BGSProjectile;
struct BGSDualCastData {
    char pad[0x68];
    BGSProjectile* Data_pProjectile;
};

struct EffectSetting {
    char pad[0xe0];
    BGSProjectile* data_pProjectileBase;
    char pad2[0x38];
    BGSDualCastData* data_pDualCastData;
    void* GetProjectile(bool useAlt);
};

void* EffectSetting::GetProjectile(bool abDualCasting)
{
    void* result = data_pProjectileBase;
    if (abDualCasting) {
        BGSDualCastData* o = data_pDualCastData;
        if (o) {
            void* alt = o->Data_pProjectile;
            if (alt)
                result = alt;
        }
    }
    return result;
}
}   // namespace ns_EffectSetting_GetProjectile

// @f4 0x14006fed0  shared/magic/EffectSetting.cpp:889
namespace ns_EffectSetting_GetExplosion {
class BGSExplosion;
struct BGSDualCastData {
    char pad[0x70];
    BGSExplosion* Data_pExplosion;
};

struct EffectSetting {
    char pad[0xe8];
    BGSExplosion* data_pExplosion;
    char pad2[0x30];
    BGSDualCastData* data_pDualCastData;
    void* GetExplosion(bool useAlt);
};

void* EffectSetting::GetExplosion(bool abDualCasting)
{
    void* result = data_pExplosion;
    if (abDualCasting) {
        BGSDualCastData* o = data_pDualCastData;
        if (o) {
            void* alt = o->Data_pExplosion;
            if (alt)
                result = alt;
        }
    }
    return result;
}
}   // namespace ns_EffectSetting_GetExplosion

// @f4 0x14006ff00  shared/magic/EffectSetting.cpp:903
namespace ns_EffectSetting_GetEffectShader {
struct BGSReferenceEffect {
    char pad[0x28];
    TESEffectShader* tData_pEffectShader;
};

struct BGSDualCastData {
    char pad[0x78];
    TESEffectShader* Data_pEffectShader;
};

struct EffectSetting {
    char pad[0xa8];
    TESEffectShader* data_pEffectShader;
    char pad2[0x70];
    BGSDualCastData* data_pDualCastData;
    char pad3[0x10];
    BGSReferenceEffect* data_pHitVisuals;
    void* GetEffectShader(bool useAlt);
};

void* EffectSetting::GetEffectShader(bool abDualCasting)
{
    void* result;
    if (data_pHitVisuals)
        result = data_pHitVisuals->tData_pEffectShader;
    else
        result = data_pEffectShader;
    if (abDualCasting) {
        BGSDualCastData* o = data_pDualCastData;
        if (o) {
            void* alt = o->Data_pEffectShader;
            if (alt)
                result = alt;
        }
    }
    return result;
}
}   // namespace ns_EffectSetting_GetEffectShader

// @f4 0x14006ff40  shared/magic/EffectSetting.cpp:917
namespace ns_EffectSetting_GetHitEffectArt {
class BGSArtObject;
struct BGSReferenceEffect {
    char pad[0x20];
    BGSArtObject* tData_pArtObject;
};

struct BGSDualCastData {
    char pad[0x80];
    BGSArtObject* Data_pHitEffectArt;
};

struct EffectSetting {
    char pad[0x108];
    BGSArtObject* data_pHitEffectArt;
    char pad2[0x10];
    BGSDualCastData* data_pDualCastData;
    char pad3[0x10];
    BGSReferenceEffect* data_pHitVisuals;
    void* GetHitEffectArt(bool useAlt);
};

void* EffectSetting::GetHitEffectArt(bool abDualCasting)
{
    void* result;
    if (data_pHitVisuals)
        result = data_pHitVisuals->tData_pArtObject;
    else
        result = data_pHitEffectArt;
    if (abDualCasting) {
        BGSDualCastData* o = data_pDualCastData;
        if (o) {
            void* alt = o->Data_pHitEffectArt;
            if (alt)
                result = alt;
        }
    }
    return result;
}
}   // namespace ns_EffectSetting_GetHitEffectArt

// @f4 0x14006ff80  shared/magic/EffectSetting.cpp:931
namespace ns_EffectSetting_GetImpactDataSet {
class BGSImpactDataSet;
struct BGSDualCastData {
    char pad[0x88];
    BGSImpactDataSet* Data_pImpactDataSet;
};

struct EffectSetting {
    char pad[0x110];
    BGSImpactDataSet* data_pImpactDataSet;
    char pad2[8];
    BGSDualCastData* data_pDualCastData;
    void* GetImpactDataSet(bool useAlt);
};

void* EffectSetting::GetImpactDataSet(bool abDualCasting)
{
    void* result = data_pImpactDataSet;
    if (abDualCasting) {
        BGSDualCastData* o = data_pDualCastData;
        if (o) {
            void* alt = o->Data_pImpactDataSet;
            if (alt)
                result = alt;
        }
    }
    return result;
}
}   // namespace ns_EffectSetting_GetImpactDataSet

// @f4 0x14006ffb0  shared/magic/EffectSetting.cpp:973
namespace ns_EffectSetting_DoesExplosionHandleMagicFindTargets {
struct BGSExplosion {
    char pad[0x134];
    unsigned int Data_uiFlags;
};

struct EffectSetting {
    char pad[0xe8];
    BGSExplosion* data_pExplosion;
    bool DoesExplosionHandleMagicFindTargets();
};

bool EffectSetting::DoesExplosionHandleMagicFindTargets()
{
    BGSExplosion* o = data_pExplosion;
    if (o) {
        unsigned int bits = o->Data_uiFlags;
        unsigned char bit = (unsigned char)(bits >> 7);
        if (bit & 1)
            return true;
    }
    return false;
}
}   // namespace ns_EffectSetting_DoesExplosionHandleMagicFindTargets

// @f4 0x14006ffe0  shared/magic/EffectSetting.cpp:943
struct ReferenceState
{
    uint8_t stateHeader[0x80];
    void* activeObject;
    void* auxiliaryObject;
    uint8_t flags;
};

struct ObjectReference
{
    uint8_t referenceHeader[0x120];
    ReferenceState* state;
};

bool EffectSetting_IsHitEffectArtScaleOverridden(const ObjectReference* reference)
{
    const ReferenceState* state = reference->state;
    if (state && state->activeObject && !(state->flags & 1))
        return true;
    return false;
}

// @f4 0x140070010  shared/magic/EffectSetting.cpp:949
namespace ns_EffectSetting_IsProjectileScaleOverridden {
class BGSProjectile;
struct BGSDualCastData {
    char pad[0x68];
    BGSProjectile* Data_pProjectile;
    char pad2[0x20];
    unsigned int Data_uiFlags;
};

struct EffectSetting {
    char pad[0x120];
    BGSDualCastData* data_pDualCastData;
    bool IsProjectileScaleOverridden();
};

bool EffectSetting::IsProjectileScaleOverridden()
{
    BGSDualCastData* o = data_pDualCastData;
    if (o) {
        if (o->Data_pProjectile) {
            unsigned int bits = o->Data_uiFlags;
            unsigned char bit = (unsigned char)(bits >> 1);
            if (!(bit & 1))
                return true;
        }
    }
    return false;
}
}   // namespace ns_EffectSetting_IsProjectileScaleOverridden

// @f4 0x140070040  shared/magic/EffectSetting.cpp:955
namespace ns_EffectSetting_IsExplosionScaleOverridden {
class BGSExplosion;
struct BGSDualCastData {
    char pad[0x70];
    BGSExplosion* Data_pExplosion;
    char pad2[0x18];
    unsigned int Data_uiFlags;
};

struct EffectSetting {
    char pad[0x120];
    BGSDualCastData* data_pDualCastData;
    bool IsExplosionScaleOverridden();
};

bool EffectSetting::IsExplosionScaleOverridden()
{
    BGSDualCastData* o = data_pDualCastData;
    if (o) {
        if (o->Data_pExplosion) {
            unsigned int bits = o->Data_uiFlags;
            unsigned char bit = (unsigned char)(bits >> 2);
            if (!(bit & 1))
                return true;
        }
    }
    return false;
}
}   // namespace ns_EffectSetting_IsExplosionScaleOverridden

// @f4 0x140070070  shared/magic/EffectSetting.cpp:961
namespace ns_EffectSetting_RewardsSkillUseWithoutTarget {
bool EffectArchetypes_IsFlagSet(int index, int mask);

// Stand-in for the owner class until include/ defines it.
struct EffectSetting {
    uint8_t unknown0[0xd0];
    int data_eArchetype; // selects an entry in the global flag array
    bool RewardsSkillUseWithoutTarget();
};

// Tests whether flag 0x100 is set on the entry this object indexes.
bool EffectSetting::RewardsSkillUseWithoutTarget()
{
    return EffectArchetypes_IsFlagSet(data_eArchetype, 0x100);
}
}   // namespace ns_EffectSetting_RewardsSkillUseWithoutTarget

// @f4 0x140070090  shared/magic/EffectSetting.cpp:967
namespace ns_EffectSetting_CheckConditions {
struct EffectSetting;

struct EffectSetting
{
    uint8_t pad0[0x1a8];
    unsigned char m8; // +0x8
    void CheckConditions();
};

void TESCondition_IsTrue_TESObjectREFR(void*);

void EffectSetting::CheckConditions()
{
    TESCondition_IsTrue_TESObjectREFR(&m8);
}
}   // namespace ns_EffectSetting_CheckConditions

// @f4 0x1400700b0  shared/magic/EffectSetting.cpp:707
namespace ns_EffectSetting_IsAssociatedItemLoaded {

uint32_t EffectSetting_IsAssociatedItemLoaded(EffectSetting* setting)
{
    return setting->iAssociatedItemLoadedCount > 0;
}
}   // namespace ns_EffectSetting_IsAssociatedItemLoaded

// @f4 0x1400700d0  shared/magic/EffectSetting.cpp:714
namespace ns_EffectSetting_IsAssociatedItemQueued {

uint32_t EffectSetting_IsAssociatedItemQueued(EffectSetting* setting)
{
    return setting->iAssociatedItemLoadedCount < 0;
}
}   // namespace ns_EffectSetting_IsAssociatedItemQueued

// @f4 0x1400700f0  shared/magic/EffectSetting.cpp:658
struct S1A4 { char pad[0x1a4]; int v; };

int FUN_1400700F0(S1A4* self)
{
    int v = self->v;
    if (v < 0) { v--; self->v = v; return v; }
    v++; self->v = v; return v;
}

// @f4 0x140070120  shared/magic/EffectSetting.cpp:671
namespace ns_EffectSetting_DecAssociatedItemLoadedCount {
    struct EffectSetting { char pad[0x1a4]; int v;
    int DecAssociatedItemLoadedCount();
};

int EffectSetting::DecAssociatedItemLoadedCount()
{
    int v = this->v;
    if (v < 0) { v++; this->v = v; return v; }
    if (v > 0) { v--; this->v = v; }
    return v;
}
}   // namespace ns_EffectSetting_DecAssociatedItemLoadedCount

// @f4 0x140070150  shared/magic/EffectSetting.cpp:687
// Decrements the signed 32-bit counter stored at offset 0x1a4 when it is not positive.
void EffectSetting_QueueAssociatedItem(char* self)
{
    int32_t* counter = reinterpret_cast<int32_t*>(self + 0x1a4);
    if (*counter <= 0) {
        --*counter;
    }
}

// @f4 0x140070170  shared/magic/EffectSetting.cpp:699
namespace ns_EffectSetting_QueueAssociatedItemFinished {
    struct EffectSetting { char pad[0x1a4]; int v;
    int QueueAssociatedItemFinished();
};

int EffectSetting::QueueAssociatedItemFinished()
{
    int v = this->v;
    v = abs(v);
    this->v = v;
    return v;
}
}   // namespace ns_EffectSetting_QueueAssociatedItemFinished

// @f4 0x140070190  shared/magic/EffectSetting.cpp:767
namespace ns_EffectSetting_IsEffectLoaded {

uint32_t EffectSetting_IsEffectLoaded(EffectSetting* setting)
{
    return setting->iEffectLoadedCount > 0;
}
}   // namespace ns_EffectSetting_IsEffectLoaded

// @f4 0x1400701b0  shared/magic/EffectSetting.cpp:774
namespace ns_EffectSetting_IsEffectQueued {

uint32_t EffectSetting_IsEffectQueued(EffectSetting* setting)
{
    return setting->iEffectLoadedCount < 0;
}
}   // namespace ns_EffectSetting_IsEffectQueued

// @f4 0x1400701d0  shared/magic/EffectSetting.cpp:721
struct S1A0 { char pad[0x1a0]; int v; };

int FUN_1400701D0(S1A0* self)
{
    int v = self->v;
    if (v < 0) { v--; self->v = v; return v; }
    v++; self->v = v; return v;
}

// @f4 0x140070200  shared/magic/EffectSetting.cpp:734
namespace ns_EffectSetting_DecEffectLoadedCount {
    struct EffectSetting { char pad[0x1a0]; int v;
    int DecEffectLoadedCount();
};

int EffectSetting::DecEffectLoadedCount()
{
    int v = this->v;
    if (v < 0) { v++; this->v = v; return v; }
    if (v > 0) { v--; this->v = v; }
    return v;
}
}   // namespace ns_EffectSetting_DecEffectLoadedCount

// @f4 0x140070230  shared/magic/EffectSetting.cpp:746
namespace ns_EffectSetting_QueueEffect {
    struct EffectSetting { char pad[0x1a0]; int v;
    int QueueEffect();
};

int EffectSetting::QueueEffect()
{
    int v = this->v;
    if (v <= 0) { v--; this->v = v; }
    return v;
}
}   // namespace ns_EffectSetting_QueueEffect

// @f4 0x140070250  shared/magic/EffectSetting.cpp:758
namespace ns_EffectSetting_QueueEffectFinished {
    struct EffectSetting { char pad[0x1a0]; int v;
    int QueueEffectFinished();
};

int EffectSetting::QueueEffectFinished()
{
    int v = this->v;
    v = abs(v);
    this->v = v;
    return v;
}
}   // namespace ns_EffectSetting_QueueEffectFinished

// @f4 0x140070270  shared/magic/EffectSetting.cpp:980
struct Reader { char pad[0x10]; uint8_t* cur; };

struct Dest {
    uint8_t b0, b1, b2, b3;
    char gap[4];
    uint64_t q8;
};

union U32 { uint32_t v; uint8_t b[4]; };

void EffectSetting_SoundPair_LoadFrom(Dest* dst, Reader* r)
{
    dst->b0 = *r->cur++;
    dst->b1 = *r->cur++;
    dst->b2 = *r->cur++;
    dst->b3 = *r->cur++;
    U32 tmp;
    tmp.v = 0;
    tmp.b[0] = *r->cur++;
    tmp.b[1] = *r->cur++;
    tmp.b[2] = *r->cur++;
    tmp.b[3] = *r->cur++;
    dst->q8 = tmp.v;
}

// @f4 0x140070310  shared/magic/EffectSetting.cpp:56
// src: reasoned name; clears an eight-byte value and returns its storage.
void* ClearValueStorage(void* storage)
{
    return memset(storage, 0, sizeof(uint64_t));
}

// @f4 0x140070320  shared/magic/EffectSetting.cpp:61
namespace ns_EffectSettingDataSaveStruct_ctor_EffectSetting {
struct EffectForm {
    unsigned char formHeader[0x14];
    unsigned formID;
};

struct EffectSettingData {
    unsigned flags;
    float baseCost;
    EffectForm* associatedForm;
    EffectForm* associatedSkill;
    EffectForm* resistVariable;
    short numCounterEffects;
    EffectForm* light;
    float taperWeight;
    EffectForm* effectShader;
    EffectForm* enchantEffect;
    unsigned minimumSkill;
    unsigned spellmakingArea;
    float spellmakingChargeTime;
    float taperCurve;
    float taperDuration;
    float secondaryAVWeight;
    unsigned archetype;
    EffectForm* primaryAV;
    EffectForm* projectileBase;
    EffectForm* explosion;
    unsigned castingType;
    unsigned delivery;
    EffectForm* secondaryAV;
    EffectForm* castingArt;
    EffectForm* hitEffectArt;
    EffectForm* impactDataSet;
    float skillUsageMult;
    EffectForm* dualCastData;
    float dualCastScale;
    EffectForm* enchantEffectArt;
    EffectForm* hitVisuals;
    EffectForm* enchantVisuals;
    EffectForm* equipAbility;
    EffectForm* imageSpaceMod;
    EffectForm* perk;
    unsigned castingSoundLevel;
    float aiScore;
    float aiDelayTime;
};

struct EffectSettingDataSaveStruct {
    unsigned iFlags;
    float fBaseCost;
    unsigned uiAssociatedForm;
    unsigned uiAssociatedSkill;
    unsigned uiResistVariable;
    short iNumCounterEffects;
    unsigned uiLight;
    float fTaperWeight;
    unsigned uiEffectShader;
    unsigned uiEnchantEffect;
    unsigned iMinimumSkill;
    unsigned iSpellmakingArea;
    float fSpellmakingChargeTime;
    float fTaperCurve;
    float fTaperDuration;
    float fSecondaryAVWeight;
    unsigned eArchetype;
    unsigned uiPrimaryAV;
    unsigned uiProjectileBase;
    unsigned uiExplosion;
    unsigned eCastingType;
    unsigned eDelivery;
    unsigned uiSecondaryAV;
    unsigned uiCastingArt;
    unsigned uiHitEffectArt;
    unsigned uiImpactDataSet;
    float fSkillUsageMult;
    unsigned uiDualCastData;
    float fDualCastScale;
    unsigned uiEnchantEffectArt;
    unsigned uiHitVisuals;
    unsigned uiEnchantVisuals;
    unsigned uiEquipAbility;
    unsigned uiImageSpaceMod;
    unsigned uiPerk;
    unsigned eCastingSoundLevel;
    float fAIScore;
    float fAIDelayTime;
};

EffectSettingDataSaveStruct* EffectSettingDataSaveStruct_ctor(EffectSettingDataSaveStruct* record, const EffectSettingData* apData)
{
    record->iFlags = apData->flags;
    record->fBaseCost = apData->baseCost;
    record->uiAssociatedForm = apData->associatedForm ? apData->associatedForm->formID : 0;
    record->uiAssociatedSkill = apData->associatedSkill ? apData->associatedSkill->formID : 0;
    record->uiResistVariable = apData->resistVariable ? apData->resistVariable->formID : 0;
    record->iNumCounterEffects = apData->numCounterEffects;
    record->uiLight = apData->light ? apData->light->formID : 0;
    record->fTaperWeight = apData->taperWeight;
    record->uiEffectShader = apData->effectShader ? apData->effectShader->formID : 0;
    record->uiEnchantEffect = apData->enchantEffect ? apData->enchantEffect->formID : 0;
    record->iMinimumSkill = apData->minimumSkill;
    record->iSpellmakingArea = apData->spellmakingArea;
    record->fSpellmakingChargeTime = apData->spellmakingChargeTime;
    record->fTaperCurve = apData->taperCurve;
    record->fTaperDuration = apData->taperDuration;
    record->fSecondaryAVWeight = apData->secondaryAVWeight;
    record->eArchetype = apData->archetype;
    record->uiPrimaryAV = apData->primaryAV ? apData->primaryAV->formID : 0;
    record->uiProjectileBase = apData->projectileBase ? apData->projectileBase->formID : 0;
    record->uiExplosion = apData->explosion ? apData->explosion->formID : 0;
    record->eCastingType = apData->castingType;
    record->eDelivery = apData->delivery;
    record->uiSecondaryAV = apData->secondaryAV ? apData->secondaryAV->formID : 0;
    record->uiCastingArt = apData->castingArt ? apData->castingArt->formID : 0;
    record->uiHitEffectArt = apData->hitEffectArt ? apData->hitEffectArt->formID : 0;
    record->uiImpactDataSet = apData->impactDataSet ? apData->impactDataSet->formID : 0;
    record->fSkillUsageMult = apData->skillUsageMult;
    record->uiDualCastData = apData->dualCastData ? apData->dualCastData->formID : 0;
    record->fDualCastScale = apData->dualCastScale;
    record->uiEnchantEffectArt = apData->enchantEffectArt ? apData->enchantEffectArt->formID : 0;
    record->uiHitVisuals = apData->hitVisuals ? apData->hitVisuals->formID : 0;
    record->uiEnchantVisuals = apData->enchantVisuals ? apData->enchantVisuals->formID : 0;
    record->uiEquipAbility = apData->equipAbility ? apData->equipAbility->formID : 0;
    record->uiImageSpaceMod = apData->imageSpaceMod ? apData->imageSpaceMod->formID : 0;
    record->uiPerk = apData->perk ? apData->perk->formID : 0;
    record->eCastingSoundLevel = apData->castingSoundLevel;
    record->fAIScore = apData->aiScore;
    record->fAIDelayTime = apData->aiDelayTime;
    return record;
}
}   // namespace ns_EffectSettingDataSaveStruct_ctor_EffectSetting

// @f4 0x140070580  shared/magic/EffectSetting.cpp:103
namespace ns_EffectSettingDataSaveStruct_CopyTo {
void EffectSettingDataSaveStruct_CopyTo(uint32_t *self,uint32_t *apData)

{

  *apData = *self;

  apData[1] = self[1];

  *(uint64_t *)(apData + 2) = (uint64_t)(uint32_t)self[2];

  *(uint64_t *)(apData + 4) = (uint64_t)(uint32_t)self[3];

  *(uint64_t *)(apData + 6) = (uint64_t)(uint32_t)self[4];

  *(uint16_t *)(apData + 8) = *(uint16_t *)(self + 5);

  *(uint64_t *)(apData + 10) = (uint64_t)(uint32_t)self[6];

  apData[0xc] = self[7];

  *(uint64_t *)(apData + 0xe) = (uint64_t)(uint32_t)self[8];

  *(uint64_t *)(apData + 0x10) = (uint64_t)(uint32_t)self[9];

  apData[0x12] = self[10];

  apData[0x13] = self[0xb];

  apData[0x14] = self[0xc];

  apData[0x15] = self[0xd];

  apData[0x16] = self[0xe];

  apData[0x17] = self[0xf];

  apData[0x18] = self[0x10];

  *(uint64_t *)(apData + 0x1a) = (uint64_t)(uint32_t)self[0x11];

  *(uint64_t *)(apData + 0x1c) = (uint64_t)(uint32_t)self[0x12];

  *(uint64_t *)(apData + 0x1e) = (uint64_t)(uint32_t)self[0x13];

  apData[0x20] = self[0x14];

  apData[0x21] = self[0x15];

  *(uint64_t *)(apData + 0x22) = (uint64_t)(uint32_t)self[0x16];

  *(uint64_t *)(apData + 0x24) = (uint64_t)(uint32_t)self[0x17];

  *(uint64_t *)(apData + 0x26) = (uint64_t)(uint32_t)self[0x18];

  *(uint64_t *)(apData + 0x28) = (uint64_t)(uint32_t)self[0x19];

  apData[0x2a] = self[0x1a];

  *(uint64_t *)(apData + 0x2c) = (uint64_t)(uint32_t)self[0x1b];

  apData[0x2e] = self[0x1c];

  *(uint64_t *)(apData + 0x30) = (uint64_t)(uint32_t)self[0x1d];

  *(uint64_t *)(apData + 0x32) = (uint64_t)(uint32_t)self[0x1e];

  *(uint64_t *)(apData + 0x34) = (uint64_t)(uint32_t)self[0x1f];

  *(uint64_t *)(apData + 0x36) = (uint64_t)(uint32_t)self[0x20];

  *(uint64_t *)(apData + 0x38) = (uint64_t)(uint32_t)self[0x21];

  *(uint64_t *)(apData + 0x3a) = (uint64_t)(uint32_t)self[0x22];

  apData[0x3c] = self[0x23];

  apData[0x3d] = self[0x24];

  apData[0x3e] = self[0x25];

  return;

}
}   // namespace ns_EffectSettingDataSaveStruct_CopyTo

// @f4 0x1400706d0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* EffectSetting_lambda_eec18c97_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1400706e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_EffectSetting_lambda_eec18c97_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool EffectSetting_lambda_eec18c97_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_EffectSetting_lambda_eec18c97_operator_call

// @f4 0x140070760  bsmain/BSQueuedResourceCollection.h:216
namespace ns_EffectSetting_lambda_b83466ef_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool EffectSetting_lambda_b83466ef_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_EffectSetting_lambda_b83466ef_operator_call

// @f4 0x1400707f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_EffectSetting_lambda_df349516_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool EffectSetting_lambda_df349516_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_EffectSetting_lambda_df349516_operator_call

// @f4 0x140070810  bsmain/BSQueuedResourceCollection.h:251
namespace ns_EffectSetting_lambda_df349516_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool EffectSetting_lambda_df349516_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_EffectSetting_lambda_df349516_helper_func_cdecl

// @f4 0x140070840  bsmain/BSQueuedResourceCollection.h:251
namespace ns_EffectSetting_lambda_eb52168d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool EffectSetting_lambda_eb52168d_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_EffectSetting_lambda_eb52168d_operator_call

// @f4 0x140070890  bsmain/BSQueuedResourceCollection.h:251
namespace ns_EffectSetting_lambda_eb52168d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool EffectSetting_lambda_eb52168d_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_EffectSetting_lambda_eb52168d_helper_func_cdecl

// @f4 0x140070940  bscore/BSTArray.inl:641
namespace ns_BSTArray_Add_EffectSetting {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

unsigned int BSTArray_Add_EffectSetting(Object* apThis, unsigned int aP0, unsigned __int64 aP1)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, capacity2, 0x10);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = (unsigned int)aP0;
	v1->u8 = aP1;
	}
	}
	return r0;
}
}   // namespace ns_BSTArray_Add_EffectSetting

// @f4 0x140070bd0  shared/fileio/TESFile.h:665
namespace ns_TESFile_GetChunkDataStructArrayStream_EffectSetting_SoundPair {
struct PluginFile;

struct ScratchBuffer
{
    uint8_t* data;
    uint32_t size;
};

struct SubrecordHeader
{
    uint16_t recordTag;
    uint32_t compressionFlags;
    uint32_t size;
};

struct SubrecordReader
{
    const uint8_t* cursor;
    uint16_t recordTag;

    void ReadByte(uint8_t& destination)
    {
        uint8_t byte = *cursor;
        ++cursor;
        destination = byte;
    }

    void ReadWord(void* destination)
    {
        uint8_t* bytes = static_cast<uint8_t*>(destination);
        ReadByte(bytes[0]);
        ReadByte(bytes[1]);
        ReadByte(bytes[2]);
        ReadByte(bytes[3]);
    }
};

struct SoundPair
{
    uint8_t payload[4];
    uint64_t pSound;
};

struct BufferedSubrecord
{
    ScratchBuffer storage;
    SubrecordReader reader;
};

void BSStreamer_ScrapAllocator_Allocate(BufferedSubrecord* buffer);
void BSStreamer_ScrapAllocator_Free(BufferedSubrecord* buffer);
bool TESFile_GetChunkData_uint(PluginFile* file, void* buffer, uint32_t size);

bool TESFile_GetChunkDataStructArrayStream_EffectSetting_SoundPair(PluginFile* file, SoundPair* apData, uint32_t auiCount)
{
    const SubrecordHeader& subrecord = *reinterpret_cast<const SubrecordHeader*>(
        reinterpret_cast<const uint8_t*>(file) + 0x2b0);
    BufferedSubrecord streamer;
    streamer.storage.size = subrecord.size;
    BSStreamer_ScrapAllocator_Allocate(&streamer);

    streamer.reader.cursor = streamer.storage.data;
    streamer.reader.recordTag = subrecord.recordTag;
    bool loaded = TESFile_GetChunkData_uint(file, streamer.storage.data, subrecord.size);
    if (loaded)
    {
        for (uint32_t index = 0; index < auiCount; ++index)
        {
            uint32_t identifier = 0;
            streamer.reader.ReadWord(apData[index].payload);
            streamer.reader.ReadWord(&identifier);
            apData[index].pSound = identifier;
        }
    }

    BSStreamer_ScrapAllocator_Free(&streamer);
    return loaded;
}
}   // namespace ns_TESFile_GetChunkDataStructArrayStream_EffectSetting_SoundPair

// @f4 0x140070dc0  shared/formcomponents/TESForm.h:1236
extern "C" {
void* TESForm_GetFile(void* context, int32_t index);
void TESForm_AddCompileIndex(uint32_t* id, void* mapping);
void* TESForm_GetFormByNumericID(uint32_t id);
}

// src: reasoned name
bool ResolveStoredFormID(void* context, uint64_t* storedForm, uint32_t* formID)
{
    *formID = static_cast<uint32_t>(*storedForm);
    if (*formID && context) {
        TESForm_AddCompileIndex(formID, TESForm_GetFile(context, -1));
        void* form = TESForm_GetFormByNumericID(*formID);
        *storedForm = reinterpret_cast<uint64_t>(form);
        return form != nullptr;
    }
    return true;
}

// @f4 0x140070e20  shared/formcomponents/TESForm.h:1195
namespace ns_TESForm_InitItemT_TESForm_EffectSetting_2 {
void* TESForm_GetFile(void* form, int32_t index);     // TESForm::GetFile
void TESForm_AddCompileIndex(uint32_t& index, void* file);    // TESForm::AddCompileIndex
void* TESForm_GetFormByNumericID(uint32_t formId);

// A slot that holds either the form id read from it or the form resolved into it.
union FormIdSlot
{
    void* form;       // 00
    uint32_t formId;  // 00
};

// The form stored in the slot is looked up through its own file's compile index,
// which the caller also gets back. Returns false when nothing was found, true when
// there was nothing to look up.
bool TESForm_InitItemT_TESForm(FormIdSlot* apData, uint32_t* auiID, void* apOwner)
{
    uint32_t index = apData->formId;
    *auiID = index;
    if (index == 0 || apOwner == nullptr)
        return true;

    void* file = TESForm_GetFile(apOwner, -1);
    TESForm_AddCompileIndex(*auiID, file);
    void* result = TESForm_GetFormByNumericID(*auiID);
    apData->form = result;
    return result != 0;
}
}   // namespace ns_TESForm_InitItemT_TESForm_EffectSetting_2

// @f4 0x140070ee0  shared/formcomponents/TESForm.h:1165
namespace ns_TESForm_InitItemTT_ActorValueInfo {
class ActorValueInfo : public TESForm {};
struct PluginFile;

PluginFile* TESForm_GetFile(PluginFile* file, int32_t masterIndex);
void TESForm_AddCompileIndex(uint32_t* formId, PluginFile* file);
TESForm* TESForm_GetFormByNumericID(uint32_t formId);

union ActorValueReference
{
    uint32_t formId;
    ActorValueInfo* value;
};

bool TESForm_InitItemTT_ActorValueInfo(ActorValueReference* apData, uint32_t* auiID, PluginFile* apOwner)
{
    *auiID = apData->formId;
    if (*auiID && apOwner)
    {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        ActorValueInfo* resolved = dynamic_cast<ActorValueInfo*>(TESForm_GetFormByNumericID(*auiID));
        apData->value = resolved;
        return resolved ? true : false;
    }
    return true;
}
}   // namespace ns_TESForm_InitItemTT_ActorValueInfo

// @f4 0x140070f60  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSDualCastData_DEFINED")
namespace ns_TESForm_InitItemTT_BGSDualCastData {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSDualCastData_DEFINED
#define F4_FORM_REFERENCE_BGSDualCastData_DEFINED
class BGSDualCastData : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSDualCastData(FormReference<BGSDualCastData>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool resolved = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<BGSDualCastData*>(form);
        resolved = apData.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_BGSDualCastData
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSDualCastData_DEFINED")

// @f4 0x140070fe0  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSPerk_DEFINED")
namespace ns_TESForm_InitItemTT_BGSPerk_TESForm_DefaultFormIDResolver_BGSPerk {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSPerk_DEFINED
#define F4_FORM_REFERENCE_BGSPerk_DEFINED
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSPerk_TESForm_DefaultFormIDResolver_BGSPerk(FormReference<BGSPerk>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool resolved = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<BGSPerk*>(form);
        resolved = apData.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_BGSPerk_TESForm_DefaultFormIDResolver_BGSPerk
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSPerk_DEFINED")

// @f4 0x140071060  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSReferenceEffect_DEFINED")
namespace ns_TESForm_InitItemTT_BGSReferenceEffect {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSReferenceEffect_DEFINED
#define F4_FORM_REFERENCE_BGSReferenceEffect_DEFINED
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSReferenceEffect(FormReference<BGSReferenceEffect>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool resolved = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<BGSReferenceEffect*>(form);
        resolved = apData.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_BGSReferenceEffect
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSReferenceEffect_DEFINED")

// @f4 0x1400710e0  shared/formcomponents/TESForm.h:1165
namespace ns_TESForm_InitItemTT_TESForm_TESForm_DefaultFormIDResolver_TESForm {
struct Form;
struct LoadBuffer;
struct LoadContext;

union TESForm
{
    uint32_t serializedId;
    Form* form;

    bool TESForm_InitItemTT_TESForm_TESForm_DefaultFormIDResolver_TESForm(uint32_t& id, LoadContext* context);
};

LoadBuffer* TESForm_GetFile(LoadContext* context, int32_t sourceIndex);
void TESForm_AddCompileIndex(uint32_t* id, LoadBuffer* buffer);
Form* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm::TESForm_InitItemTT_TESForm_TESForm_DefaultFormIDResolver_TESForm(uint32_t& auiID, LoadContext* apOwner)
{
    auiID = serializedId;
    if (auiID && apOwner)
    {
        TESForm_AddCompileIndex(&auiID, TESForm_GetFile(apOwner, -1));
        Form* resolved = TESForm_GetFormByNumericID(auiID);
        form = resolved;
        return resolved != 0;
    }
    return true;
}
}   // namespace ns_TESForm_InitItemTT_TESForm_TESForm_DefaultFormIDResolver_TESForm

// @f4 0x140071140  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESImageSpaceModifier_DEFINED")
namespace ns_TESForm_InitItemTT_TESImageSpaceModifier {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESImageSpaceModifier_DEFINED
#define F4_FORM_REFERENCE_TESImageSpaceModifier_DEFINED
class TESImageSpaceModifier : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_TESImageSpaceModifier(FormReference<TESImageSpaceModifier>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool resolved = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<TESImageSpaceModifier*>(form);
        resolved = apData.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_TESImageSpaceModifier
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESImageSpaceModifier_DEFINED")

// @f4 0x1400711c0  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESObjectLIGH_DEFINED")
namespace ns_TESForm_InitItemTT_TESObjectLIGH {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESObjectLIGH_DEFINED
#define F4_FORM_REFERENCE_TESObjectLIGH_DEFINED
class TESObjectLIGH : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_TESObjectLIGH(FormReference<TESObjectLIGH>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool resolved = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<TESObjectLIGH*>(form);
        resolved = apData.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_TESObjectLIGH
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESObjectLIGH_DEFINED")

// @f4 0x140071270  bscore/BSTArray.inl:43
namespace ns_BSTArray_EffectSetting_SoundPair_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_EffectSetting_SoundPair_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_EffectSetting_SoundPair_BSTArrayHeapAllocator_ctor

// @f4 0x140071290  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_EffectSetting_21_ctor {
// ConcreteFormFactory<EffectSetting, 21> constructor: 42 bytes
// (src: RTTI). The stored pointer lands at offset 8 through the
// base, this class's vtable is installed next, and the body hands
// the form type and the object to IFormFactory_RegisterFormFactory. Neither type is in
// the shared headers yet, so only what this function needs is
// declared here.

class EffectSetting;

template <typename T, int N>
struct ConcreteFormFactory;

void IFormFactory_RegisterFormFactory(unsigned char formType, void* factory);

struct FactoryStoredPointer
{
    void* stored;

    FactoryStoredPointer(void* value)
        : stored(value)
    {
    }
};

template <>
struct ConcreteFormFactory<EffectSetting, 21> : FactoryStoredPointer
{
    virtual ~ConcreteFormFactory();

    ConcreteFormFactory(void* value);
};

ConcreteFormFactory<EffectSetting, 21>::ConcreteFormFactory(void* value)
    : FactoryStoredPointer(value)
{
    IFormFactory_RegisterFormFactory(21, this);
}
}   // namespace ns_ConcreteFormFactory_EffectSetting_21_ctor

// @f4 0x1400712c0  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_EffectSetting_21_67_2_ctor {
class EffectSetting;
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

// src: RTTI for the EffectSetting object factory specialization.
template <>
ConcreteObjectFormFactory<EffectSetting, 21, 67, 2>::ConcreteObjectFormFactory(const char* name)
    : ConcreteFormFactory<EffectSetting, 21>(name)
{}
}   // namespace ns_ConcreteObjectFormFactory_EffectSetting_21_67_2_ctor

// @f4 0x140071300  shared/magic/EffectSetting.h:593
struct S1300 {
    uint64_t a00, a08, a10, a18;
    uint16_t a20;
    char pad22[6];
    uint64_t a28;
    uint32_t a30;
    char pad34[4];
    uint64_t a38, a40, a48, a50, a58;
    uint32_t a60;
    char pad64[4];
    uint64_t a68, a70, a78;
    uint32_t a80, a84;
    uint64_t a88, a90, a98, aA0;
    uint32_t aA8;
    char padAC[4];
    uint64_t aB0;
    uint32_t aB8;
    char padBC[4];
    uint64_t aC0, aC8, aD0, aD8, aE0, aE8;
    uint64_t aF0;
    uint32_t aF8;
};

S1300* EffectSetting_EffectSettingData_ctor(S1300* self)
{
    self->a80 = 3;
    self->a84 = 5;
    self->a00 = 0;
    self->a08 = 0;
    self->a10 = 0;
    self->a18 = 0;
    self->a20 = 0;
    self->a28 = 0;
    self->a30 = 0;
    self->a38 = 0;
    self->a40 = 0;
    self->a48 = 0;
    self->a50 = 0;
    self->a58 = 0;
    self->a60 = 0;
    self->a68 = 0;
    self->a70 = 0;
    self->a78 = 0;
    self->a88 = 0;
    self->a90 = 0;
    self->a98 = 0;
    self->aA0 = 0;
    self->aA8 = 0;
    self->aB0 = 0;
    self->aC0 = 0;
    self->aC8 = 0;
    self->aD0 = 0;
    self->aD8 = 0;
    self->aE0 = 0;
    self->aE8 = 0;
    self->aF8 = 0;
    self->aB8 = 0x3f800000u;
    self->aF0 = 1;
    return self;
}

// @f4 0x1400713d0  shared/magic/EffectSetting.h:607
// src: reasoned name (stores an id and a pointer into a node and returns it)
struct TaggedNode
{
    int unk00;
    int unk04;
    void* unk08;
};

TaggedNode* EffectSetting_SoundPair_ctor(TaggedNode* node, int id, void* payload)
{
    node->unk00 = id;
    node->unk08 = payload;
    return node;
}

// @f4 0x1400713e0  bscore/BSSimpleList.inl:40
namespace ns_BSSimpleList_EffectSetting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Releases every node of a singly linked list, recursively releasing each node's own list.
void BSSimpleList_EffectSetting_dtor(ListNode* list)
{
    while (list->next) {
        ListNode* next = list->next->next;
        list->next->next = 0;
        ListNode* node = list->next;
        if (node) {
            BSSimpleList_EffectSetting_dtor(node);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, 0);
        }
        list->next = next;
    }
    list->field_0 = 0;
}
}   // namespace ns_BSSimpleList_EffectSetting_dtor

// @f4 0x140071480  bscore/BSTArray.inl:155
namespace ns_BSTArray_EffectSetting_SoundPair_BSTArrayHeapAllocator_dtor {
struct EffectSetting_SoundPair;  // EffectSetting::SoundPair
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<EffectSetting::SoundPair, BSTArrayHeapAllocator>
struct EffectSetting_SoundPairArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_EffectSetting_SoundPair_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void EffectSetting_SoundPairArray::BSTArray_EffectSetting_SoundPair_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_EffectSetting_SoundPair_BSTArrayHeapAllocator_dtor

// @f4 0x1400714c0  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_EffectSetting_21_dtor {
class EffectSetting;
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

// src: RTTI for ConcreteFormFactory<EffectSetting, 21>; unregisters the form factory.
template <>
ConcreteFormFactory<EffectSetting, 21>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(21);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_EffectSetting_21_dtor

// @f4 0x1400714f0
namespace ns_ConcreteObjectFormFactory_EffectSetting_21_67_2_dtor {
class EffectSetting;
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

// src: RTTI for the EffectSetting object factory specialization; destroys its form-factory base.
template <>
ConcreteObjectFormFactory<EffectSetting, 21, 67, 2>::~ConcreteObjectFormFactory()
{}
}   // namespace ns_ConcreteObjectFormFactory_EffectSetting_21_67_2_dtor

// @f4 0x140071540  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_ActorValueInfo_operator_call {
class ActorValueInfo : public TESForm {};
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and ActorValueInfo; looks up a form and checks the requested type.
ActorValueInfo* LookupActorValueInfo(void* context, const uint32_t* auiID)
{
    (void)context;
    return dynamic_cast<ActorValueInfo*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_ActorValueInfo_operator_call

// @f4 0x140071570  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSDualCastData_operator_call {
class BGSDualCastData : public TESForm {};
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and BGSDualCastData; looks up a form and checks the requested type.
BGSDualCastData* LookupDualCastData(void* context, const uint32_t* auiID)
{
    (void)context;
    return dynamic_cast<BGSDualCastData*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSDualCastData_operator_call

// @f4 0x1400715a0  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSPerk_operator_call {
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and BGSPerk; looks up a form and checks the requested type.
BGSPerk* LookupPerk(void* context, const uint32_t* auiID)
{
    (void)context;
    return dynamic_cast<BGSPerk*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSPerk_operator_call

// @f4 0x1400715d0  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSReferenceEffect_operator_call {

struct FormID
{
    uint32_t value;
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);

BGSReferenceEffect* TESForm_DefaultFormIDResolver_BGSReferenceEffect_operator_call(const void* resolver, const FormID& auiID)
{
    return dynamic_cast<BGSReferenceEffect*>(TESForm_GetFormByNumericID(auiID.value));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSReferenceEffect_operator_call

// @f4 0x140071610  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_TESImageSpaceModifier_operator_call {
class TESImageSpaceModifier : public TESForm {};
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and TESImageSpaceModifier; looks up a form and checks the requested type.
TESImageSpaceModifier* LookupImageSpaceModifier(void* context, const uint32_t* auiID)
{
    (void)context;
    return dynamic_cast<TESImageSpaceModifier*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_TESImageSpaceModifier_operator_call

// @f4 0x140071640  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_TESObjectLIGH_operator_call {
class TESObjectLIGH : public TESForm {};
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and TESObjectLIGH; looks up a form and checks the requested type.
TESObjectLIGH* LookupLightForm(void* context, const uint32_t* auiID)
{
    (void)context;
    return dynamic_cast<TESObjectLIGH*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_TESObjectLIGH_operator_call

// @f4 0x1400716a0
namespace ns_BSSimpleList_EffectSetting_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);
extern void BSSimpleList_EffectSetting_RemoveAll(void*, int, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00 (unused here; shape-compatible)

    Cls* BSSimpleList_EffectSetting_scalar_deleting_dtor(int flags);
};

Cls* Cls::BSSimpleList_EffectSetting_scalar_deleting_dtor(int flags)
{
    BSSimpleList_EffectSetting_RemoveAll(this, 0, 0);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_BSSimpleList_EffectSetting_scalar_deleting_dtor

// @f4 0x140071700
namespace ns_ConcreteFormFactory_EffectSetting_21_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// The form factory for EffectSetting (form type 0x15).
struct EffectSettingFormFactory {
    const void* vtable;
};

extern const void* const ConcreteFormFactory_EffectSetting_21_vftable; // ConcreteFormFactory<EffectSetting, 21> vtable
void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(EffectSettingFormFactory* factory);

// src: RTTI ConcreteFormFactory<EffectSetting,21> (scalar deleting destructor)
EffectSettingFormFactory* EffectSettingFormFactory_DeletingDestructor(EffectSettingFormFactory* factory, unsigned int flags)
{
    factory->vtable = &ConcreteFormFactory_EffectSetting_21_vftable;
    IFormFactory_UnregisterFormFactory(0x15);
    IFormFactory_dtor(factory);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, factory, 0);
    }
    return factory;
}
}   // namespace ns_ConcreteFormFactory_EffectSetting_21_scalar_deleting_dtor

// @f4 0x140071770
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_EffectSetting_21_67_2_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class EffectSetting;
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

ConcreteFormFactory<EffectSetting, 21>* ConcreteObjectFormFactory_EffectSetting_21_67_2_scalar_deleting_dtor(ConcreteFormFactory<EffectSetting, 21>* object, unsigned int flags)
{
    object->ConcreteFormFactory<EffectSetting, 21>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_EffectSetting_21_67_2_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1400717e0
namespace ns_EffectSetting_scalar_deleting_dtor {
class EffectSetting {
public:
    void* EffectSetting_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void EffectSetting_dtor(void* object);

void* EffectSetting::EffectSetting_scalar_deleting_dtor(unsigned int flags)
{
    EffectSetting_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_EffectSetting_scalar_deleting_dtor

// @f4 0x140071840  shared/formcomponents/TESForm.h:894
// Always false (a trivial override).
bool TESForm_Activate()
{
    return false;
}

// @f4 0x140071850  bscore/BSTArray.inl:584
namespace ns_BSTArray_EffectSetting_SoundPair_BSTArrayHeapAllocator_Add {
// One element of the array: two words.  src: reasoned name
struct SoundPair
{
    void* first;
    void* pSound;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_EffectSetting_SoundPair_BSTArrayHeapAllocator_Add(PairEntryArray* array, const SoundPair& aValue)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(aValue));
    if (index != uint32_t(-1))
        ::new (static_cast<SoundPair*>(array->data) + index) SoundPair(aValue);
    return index;
}
}   // namespace ns_BSTArray_EffectSetting_SoundPair_BSTArrayHeapAllocator_Add

// @f4 0x1400718c0  bscore/BSSimpleList.inl:93
namespace ns_BSSimpleList_EffectSetting_AddHead {
struct Effect;
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void* MemoryManager_Allocate(MemoryManager*, size_t, uint32_t, bool);

struct EffectNode
{
    Effect* effect;
    EffectNode* next;

    explicit EffectNode(Effect* value) : effect(value), next(0) {}
};

inline void* AllocateEffectNode()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(EffectNode), 0, false);
}

typedef EffectNode* (*MakeEffectNode)(Effect* previous, void* context);

void BSSimpleList_EffectSetting_AddHead(EffectNode* head, const EffectNode& item,
                    MakeEffectNode apAllocateFn, void* apArg)
{
    Effect* incoming = item.effect;
    if (incoming)
    {
        if (head->effect)
        {
            EffectNode* saved;
            if (apAllocateFn)
                saved = apAllocateFn(head->effect, apArg);
            else
                saved = new (AllocateEffectNode()) EffectNode(head->effect);
            saved->next = head->next;
            head->next = saved;
            incoming = item.effect;
        }
        head->effect = incoming;
    }
}
}   // namespace ns_BSSimpleList_EffectSetting_AddHead

// @f4 0x140071960  bscore/BSTArray.inl:731
namespace ns_BSTArray_EffectSetting_SoundPair_BSTArrayHeapAllocator_AddUninitialized {
struct EffectSetting_SoundPair;  // EffectSetting::SoundPair

// BSTArray<EffectSetting::SoundPair, BSTArrayHeapAllocator>
struct EffectSetting_SoundPairArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t EffectSetting_SoundPairArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(EffectSetting::SoundPair) */);
}
}   // namespace ns_BSTArray_EffectSetting_SoundPair_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1400719a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_EffectSetting_SoundPair_BSTArrayHeapAllocator_Clear {
struct EffectSetting_SoundPair;  // EffectSetting::SoundPair

// BSTArray<EffectSetting::SoundPair, BSTArrayHeapAllocator>
struct EffectSetting_SoundPairArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void EffectSetting_SoundPairArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_EffectSetting_SoundPair_BSTArrayHeapAllocator_Clear

// @f4 0x1400719d0  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_EffectSetting_21_Create {
class MemoryManager;
class EffectSetting;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern EffectSetting* EffectSetting_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<EffectSetting, static_cast<ENUM_FORM_ID>(21)> {
public:
    virtual EffectSetting* Create();
};

// src: RTTI identifies the form factory specialization.
EffectSetting* ConcreteFormFactory<EffectSetting, static_cast<ENUM_FORM_ID>(21)>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x1b0;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return EffectSetting_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_EffectSetting_21_Create

// @f4 0x140071a30  shared/formcomponents/BGSKeywordForm.h:134
namespace ns_BGSKeywordForm_GetDefaultKeyword {
// EffectSetting, virtual function slot 7. src: RTTI
class EffectSetting {
public:
    virtual int BGSKeywordForm_GetDefaultKeyword();
};

int EffectSetting::BGSKeywordForm_GetDefaultKeyword() {
    return 0;
}
}   // namespace ns_BGSKeywordForm_GetDefaultKeyword

// @f4 0x140071a40  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_EffectSetting_21_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: EffectSetting factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetEffectSettingFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x15);
}
}   // namespace ns_ConcreteFormFactory_EffectSetting_21_GetFormID

// @f4 0x140071a50  shared/formcomponents/TESForm.h:215
// Virtual slot 2 of the factory: hands back the pointer held at offset 8.
struct Holder
{
    int32_t unk00;
    void *unk08;
};

void *ConcreteFormFactory_EffectSetting_21_GetFormName(Holder *self)
{
    return self->unk08;
}

// @f4 0x140071a60  shared/tesforms/objects/BGSExplosion.h:216
namespace ns_BGSExplosion_GetHandlesMagicFindTargets {
class EffectSetting;

uint32_t BGSExplosion_GetHandlesMagicFindTargets(const EffectSetting* setting)
{
    uint32_t flags = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(setting) + 0x134);
    return (flags >> 7) & 1;
}
}   // namespace ns_BGSExplosion_GetHandlesMagicFindTargets

// @f4 0x140071a70  bscore/BSSimpleList.inl:80
// Returns the object it is given unchanged.
void* BSSimpleList_EffectSetting_GetItem(void* object)
{
    return object;
}

// @f4 0x140071a80  shared/formcomponents/BGSMenuDisplayObject.h:46
struct HolderB
{
    uint64_t unk00;
    void*    unk08;
};

void* BGSMenuDisplayObject_GetMenuDisplayObject(HolderB* self)
{
    return self->unk08;
}

// @f4 0x140071a90  shared/tesforms/objects/BGSProjectile.h:198
namespace ns_BGSProjectile_GetMotionType {
class EffectSetting;

uint32_t BGSProjectile_GetMotionType(const EffectSetting* setting)
{
    return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(setting) + 0xc0) & 0x7f0000;
}
}   // namespace ns_BGSProjectile_GetMotionType

// @f4 0x140071aa0  bscore/BSSimpleList.inl:86
struct HolderC
{
    uint64_t unk00;
    void*    unk08;
};

void* BSSimpleList_EffectSetting_GetNext(HolderC* self)
{
    return self->unk08;
}

// @f4 0x140071ab0  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_EffectSetting_21_67_2_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: EffectSetting factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetEffectSettingFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x2);
}
}   // namespace ns_ConcreteObjectFormFactory_EffectSetting_21_67_2_GetObjectCategory

// @f4 0x140071ac0  shared/formcomponents/TESForm.h:233
struct HolderD
{
    void* unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_EffectSetting_21_67_2_GetObjectName(HolderD* self)
{
    return self->unk08;
}

// @f4 0x140071ad0  shared/formcomponents/TESForm.h:914
// Returns zero.
int TESForm_GetObjectTemplate() { return 0; }

// @f4 0x140071ae0  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_EffectSetting_21_67_2_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: EffectSetting factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetEffectSettingFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x43);
}
}   // namespace ns_ConcreteObjectFormFactory_EffectSetting_21_67_2_GetObjectType

// @f4 0x140071af0  shared/formcomponents/TESForm.h:916
// Returns zero.
int TESForm_GetPreviewTransform() { return 0; }

// @f4 0x140071b00  shared/formcomponents/TESForm.h:664
// Returns zero.
int TESForm_GetRefCount() { return 0; }

// @f4 0x140071b10  shared/magic/EffectSetting.h:288
// Object with an optional attachment at 0xf8 and a value at 0xcc that only counts while attached.
struct AttachedValueOwner
{
    uint8_t header[0xcc];
    float value;       // 0xcc
    uint8_t padd0[0x28];
    void* attachment;  // 0xf8

    float EffectSetting_GetSecondaryAVWeight() const;
};

// Returns the value when something is attached, otherwise zero.
float AttachedValueOwner::EffectSetting_GetSecondaryAVWeight() const
{
    if (attachment)
        return value;
    return 0.0f;
}

// @f4 0x140071b30  shared/formcomponents/TESForm.h:917
namespace ns_TESForm_GetSoundTagComponent {
class EffectSetting;
class BGSSoundTagComponent;

// src: RTTI and CommonLibF4, TESForm::GetSoundTagComponent, slot 0x46.
extern "C" BGSSoundTagComponent* TESForm_GetSoundTagComponent(EffectSetting*)
{
    return nullptr;
}
}   // namespace ns_TESForm_GetSoundTagComponent

// @f4 0x140071b40  shared/magic/EffectSetting.h:318
struct SB40 { char pad[0x70]; uint32_t f70; char pad2[0xc4 - 0x74]; float fC4; };

float FUN_140071B40(SB40* self)
{
    if (!(self->f70 & 0x600)) return self->fC4;
    return 0.0f;
}

// @f4 0x140071b60  shared/magic/EffectSetting.h:300
struct SB60 { char pad[0x70]; uint32_t f70; char pad2[0xc8 - 0x74]; float fC8; };

float FUN_140071B60(SB60* self)
{
    if (!(self->f70 & 0x600)) return self->fC8;
    return 0.0f;
}

// @f4 0x140071b80  shared/magic/EffectSetting.h:309
struct SB80 { char pad[0x70]; uint32_t f70; char pad2[0xa0 - 0x74]; float fA0; };

float FUN_140071B80(SB80* self)
{
    if (!(self->f70 & 0x600)) return self->fA0;
    return 0.0f;
}

// @f4 0x140071ba0  shared/tesforms/objects/BGSExplosion.h:210
class EffectSetting;

uint32_t BGSExplosion_GetType(const EffectSetting* setting)
{
    uint32_t flags = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(setting) + 0x134);
    return (flags >> 7) & 1;
}

// @f4 0x140071bb0  shared/magic/EffectSetting.h:672
namespace ns_EffectSetting_IsAssociatedActorValueUsed {
bool EffectArchetypes_IsFlagSet(uint32_t index, uint32_t mask);

struct EffectSetting {
    uint8_t unk000[0xd0];
    uint32_t data_eArchetype;
    bool IsAssociatedActorValueUsed();
};

// Whether the entry this object's type index points at has flag 2 set.
bool EffectSetting::IsAssociatedActorValueUsed()
{
    return EffectArchetypes_IsFlagSet(data_eArchetype, 2);
}
}   // namespace ns_EffectSetting_IsAssociatedActorValueUsed

// @f4 0x140071bc0  shared/formcomponents/TESForm.h:653
// Always false (a trivial override).
bool TESForm_IsBoundObject()
{
    return false;
}

// @f4 0x140071bd0  shared/magic/BGSDualCastData.h:107
namespace ns_BGSDualCastData_IsFlagSet {
class EffectSetting;

bool BGSDualCastData_IsFlagSet(const EffectSetting* setting, uint32_t aeFlag)
{
    return (*reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(setting) + 0x90) & aeFlag) != 0;
}
}   // namespace ns_BGSDualCastData_IsFlagSet

// @f4 0x140071be0  shared/tesforms/objects/BGSExplosion.h:196
namespace ns_BGSExplosion_IsFlagSet {
class EffectSetting;

bool BGSExplosion_IsFlagSet(const EffectSetting* setting, uint32_t aeFlag)
{
    return (*reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(setting) + 0x134) & aeFlag) != 0;
}
}   // namespace ns_BGSExplosion_IsFlagSet

// @f4 0x140071bf0  shared/magic/EffectSetting.h:206
namespace ns_EffectSetting_IsFlagSetAll {
class EffectSetting;

// src: reasoned name; requires every requested base-effect flag.
bool HasAllEffectFlags(const EffectSetting* setting, uint32_t aiFlags)
{
    uint32_t flags = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(setting) + 0x70);
    return (flags & aiFlags) == aiFlags;
}
}   // namespace ns_EffectSetting_IsFlagSetAll

// @f4 0x140071c00  shared/magic/EffectSetting.h:232


extern uint32_t EffectArchetypes_GetAssociatedFormType(uint32_t archetype);

bool EffectSetting::IsKeywordUsed() const
{
    uint32_t archetype = *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0xd0);
    return EffectArchetypes_GetAssociatedFormType(archetype) == 4;
}


// @f4 0x140071c20  shared/formcomponents/TESForm.h:654
// Always false (a trivial override).
bool TESForm_IsObject()
{
    return false;
}

// @f4 0x140071c30  shared/magic/EffectSetting.h:230
bool EffectSetting_IsSecondaryActorValueUsed(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<const uint32_t *>(bytes + 0xd0) == 5;
}

// @f4 0x140071c40  bscore/BSSimpleList.inl:218
struct Node { uint64_t data; Node* next; };

int FUN_140071C40(Node* p)
{
    int n = 0;
    while (p) {
        if (p->data) ++n;
        p = p->next;
    }
    return n;
}

// @f4 0x140071c60  shared/formcomponents/TESForm.h:649
// Does nothing (an empty override or callback).
void TESForm_LoadObjectBound()
{
}

// @f4 0x140071c70  shared/formcomponents/TESForm.h:651
// Does nothing (an empty override or callback).
void TESForm_LoadPreviewTransform()
{
}

// @f4 0x140071c80  bscore/BSTArray.inl:1478
namespace ns_BSTArray_EffectSetting_SoundPair_BSTArrayHeapAllocator_MoveItems {
struct EffectSetting_SoundPair;  // EffectSetting::SoundPair

// BSTArray<EffectSetting::SoundPair, BSTArrayHeapAllocator>
struct EffectSetting_SoundPairArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void EffectSetting_SoundPairArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 16  /* sizeof(EffectSetting::SoundPair) */);
}
}   // namespace ns_BSTArray_EffectSetting_SoundPair_BSTArrayHeapAllocator_MoveItems

// @f4 0x140071e80  bscore/BSTArray.inl:1040
namespace ns_BSTArray_EffectSetting_SoundPair_BSTArrayHeapAllocator_Remove {
void BSTArray_EffectSetting_SoundPair_BSTArrayHeapAllocator_Remove(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (aiHowMany == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, aiIndex, aiIndex + aiHowMany,
                                  array->elements.size - aiIndex - aiHowMany, 16);
        array->elements.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_EffectSetting_SoundPair_BSTArrayHeapAllocator_Remove

// @f4 0x140071ee0  bscore/BSSimpleList.inl:19
namespace ns_BSSimpleList_EffectSetting_RemoveAll {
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

void BSSimpleList_EffectSetting_RemoveAll(void** self, void (*apDeallocateFn)(void*, void*), void* apArg) {
    if (self[1] != nullptr) {
        void* next;
        do {
            void** node = static_cast<void**>(self[1]);
            next = node[1];
            node[1] = nullptr;
            if (apDeallocateFn != nullptr) {
                apDeallocateFn(self[1], apArg);
            } else {
                void* p = self[1];
                if (p != nullptr) {
                    BSSimpleList_EffectSetting_RemoveAll(static_cast<void**>(p), nullptr, nullptr);
                    HeapFree(p);
                }
            }
            self[1] = next;
        } while (next != nullptr);
    }
    self[0] = nullptr;
}
}   // namespace ns_BSSimpleList_EffectSetting_RemoveAll

// @f4 0x1429a4100  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EffectSetting {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EffectSetting();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EffectSetting()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EffectSetting);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EffectSetting

// @f4 0x1429a4110  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EffectSetting {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EffectSetting();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EffectSetting()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EffectSetting);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EffectSetting

// @f4 0x1429a4120  shared/magic/EffectSetting.cpp:52
namespace ns_init_sEffectSettingFactory {
extern void* sEffectSettingFactory;
extern void* ConcreteObjectFormFactory_EffectSetting_21_67_2_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sEffectSettingFactory();
int atexit_atonexit(void (*apFunc)());

void init_sEffectSettingFactory()
{
	IFormFactory_RegisterFormFactory(0x15, &sEffectSettingFactory);
	sEffectSettingFactory = ConcreteObjectFormFactory_EffectSetting_21_67_2_vftable;
	atexit_atonexit(atexit_sEffectSettingFactory);
}
}   // namespace ns_init_sEffectSettingFactory

// @f4 0x142b53080
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EffectSetting {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EffectSetting()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_EffectSetting

// @f4 0x142b53090
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_EffectSetting()
{
}
