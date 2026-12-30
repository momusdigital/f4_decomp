// Functions of shared/magic/AlchemyItem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include <cstdint>
#include "BaseFormComponent.h"
#include "IKeywordFormBase.h"
#include <string.h>
#include "shared/ManagedObject.h"
#include "shared/NameString.h"
#include "shared/BGSDefaultObjectManager.h"
#include "types/BGSEquipSlot.h"
#include "types/TESFullName.h"
#include "types/BGSKeywordForm.h"
#include "types/BGSModelMaterialSwap.h"
#include "types/TESIcon.h"
#include "types/BGSMessageIcon.h"
#include "types/TESWeightForm.h"
#include "types/BGSEquipType.h"
#include "types/BGSDestructibleObjectForm.h"
#include "types/BGSPickupPutdownSounds.h"
#include "types/BGSCraftingUseSound.h"
#include "types/TBO_InstanceData.h"
#include "types/BGSSoundDescriptorForm.h"
#include "shared/BGSLocalizedString.h"
#include "types/BGSMaterialSwap.h"

// @f4 0x140069b10  shared/magic/AlchemyItem.cpp:72
namespace ns_AlchemyItem_dtor {
// AlchemyItem::~AlchemyItem // src: PDB 1.10.155
// Restores the AlchemyItem subobject vftables, releases owned data, then destroys each base in reverse order.

extern void MagicItem_RemoveAllEffects(void* self);   // MagicItem::RemoveAllEffects
extern void TESForm_ClearData(void* self);   // TESForm::ClearData
extern void TESTexture_dtor(void* self);   // TESTexture::~TESTexture
extern void BSFixedStringCS_dtor(void* self);   // BSFixedStringCS::~BSFixedStringCS
extern void BGSCraftingUseSound_dtor(void* self);   // BGSCraftingUseSound::~BGSCraftingUseSound
extern void BGSPickupPutdownSounds_dtor(void* self);   // BGSPickupPutdownSounds::~BGSPickupPutdownSounds
extern void BGSDestructibleObjectForm_dtor(void* self);   // BGSDestructibleObjectForm::~BGSDestructibleObjectForm
extern void TESWeightForm_dtor(void* self);   // TESWeightForm::~TESWeightForm
extern void BGSMessageIcon_dtor(void* self);   // BGSMessageIcon::~BGSMessageIcon
extern void BGSModelMaterialSwap_dtor(void* self);   // BGSModelMaterialSwap::~BGSModelMaterialSwap
extern void MagicItem_dtor(void* self);   // MagicItem::~MagicItem

extern const unsigned char BaseFormComponent_vftable[];  // BaseFormComponent vftable
extern const unsigned char AlchemyItem_vftable_TESBoundObject[];
extern const unsigned char AlchemyItem_vftable_TESFullName[];
extern const unsigned char AlchemyItem_vftable_BaseFormComponent[];
extern const unsigned char AlchemyItem_vftable_IKeywordFormBase[];
extern const unsigned char AlchemyItem_vftable_BGSModelMaterialSwap[];
extern const unsigned char AlchemyItem_vftable_TESIcon[];
extern const unsigned char AlchemyItem_vftable_BGSMessageIcon[];
extern const unsigned char AlchemyItem_vftable_TESWeightForm[];
extern const unsigned char AlchemyItem_vftable_BGSEquipType[];
extern const unsigned char AlchemyItem_vftable_BGSDestructibleObjectForm[];
extern const unsigned char AlchemyItem_vftable_BGSPickupPutdownSounds[];
extern const unsigned char AlchemyItem_vftable_BGSCraftingUseSound[];
extern const unsigned char AlchemyItem_vftable_TESDescription[];

struct VftHolder {
    void* vftable;
};



struct AlchemyItem {
    VftHolder magicItem;              // 0x000
    char pad008[0x60];                // 0x008
    VftHolder fullName;               // 0x068
    char pad070[0x8];                 // 0x070
    VftHolder keywordForm;            // 0x078
    VftHolder keywordBase;            // 0x080
    char pad088[0x48];                // 0x088
    VftHolder materialSwap;           // 0x0d0
    char pad0d8[0x38];                // 0x0d8
    VftHolder icon;                   // 0x110
    char pad118[0x8];                 // 0x118
    VftHolder messageIconForm;        // 0x120
    char pad128[0x10];                // 0x128
    VftHolder weightForm;             // 0x138
    char pad140[0x8];                 // 0x140
    VftHolder equipType;              // 0x148
    char pad150[0x8];                 // 0x150
    VftHolder destructible;           // 0x158
    char pad160[0x8];                 // 0x160
    VftHolder pickupPutdown;          // 0x168
    char pad170[0x10];                // 0x170
    VftHolder craftingUseSound;       // 0x180
    char pad188[0x8];                 // 0x188
    VftHolder description;            // 0x190
    char pad198[0x30];                // 0x198
    BGSLocalizedString strAddictionNameStringData; // 0x1c8
    TESIcon messageIcon;        // 0x1d0
};

void AlchemyItem_dtor(AlchemyItem* self)
{
    self->magicItem.vftable = (void*)AlchemyItem_vftable_TESBoundObject;
    self->fullName.vftable = (void*)AlchemyItem_vftable_TESFullName;
    self->keywordForm.vftable = (void*)AlchemyItem_vftable_BaseFormComponent;
    self->keywordBase.vftable = (void*)AlchemyItem_vftable_IKeywordFormBase;
    self->materialSwap.vftable = (void*)AlchemyItem_vftable_BGSModelMaterialSwap;
    self->icon.vftable = (void*)AlchemyItem_vftable_TESIcon;
    self->messageIconForm.vftable = (void*)AlchemyItem_vftable_BGSMessageIcon;
    self->weightForm.vftable = (void*)AlchemyItem_vftable_TESWeightForm;
    self->equipType.vftable = (void*)AlchemyItem_vftable_BGSEquipType;
    self->destructible.vftable = (void*)AlchemyItem_vftable_BGSDestructibleObjectForm;
    self->pickupPutdown.vftable = (void*)AlchemyItem_vftable_BGSPickupPutdownSounds;
    self->craftingUseSound.vftable = (void*)AlchemyItem_vftable_BGSCraftingUseSound;
    self->description.vftable = (void*)AlchemyItem_vftable_TESDescription;

    MagicItem_RemoveAllEffects(self);
    TESForm_ClearData(self);
    TESTexture_dtor(&self->messageIcon);
    BSFixedStringCS_dtor(&self->strAddictionNameStringData);

    self->description.vftable = (void*)BaseFormComponent_vftable;
    BGSCraftingUseSound_dtor(&self->craftingUseSound);
    BGSPickupPutdownSounds_dtor(&self->pickupPutdown);
    BGSDestructibleObjectForm_dtor(&self->destructible);

    self->equipType.vftable = (void*)BaseFormComponent_vftable;
    TESWeightForm_dtor(&self->weightForm);
    BGSMessageIcon_dtor(&self->messageIconForm);
    TESTexture_dtor(&self->icon);
    BGSModelMaterialSwap_dtor(&self->materialSwap);

    return MagicItem_dtor(self);
}
}   // namespace ns_AlchemyItem_dtor

// @f4 0x140069ca0  shared/magic/AlchemyItem.cpp:78
namespace ns_AlchemyItem_InitializeData {
extern "C" void MagicItem_InitializeData(void*);

struct AlchemyItem {
    char unk00[0x1a8];
    int data_iCostOverride;
    int data_iFlags;
    uint64_t data_pAddictionItem;
    int data_fAddictionChance;
    char unk1bc[4];
    uint64_t data_pConsumptionSound;
};

void AlchemyItem_InitializeData(AlchemyItem* self)
{
    self->data_iCostOverride = -1;
    self->data_iFlags = 0;
    self->data_pAddictionItem = 0;
    self->data_fAddictionChance = 0;
    self->data_pConsumptionSound = 0;
    MagicItem_InitializeData(self);
}
}   // namespace ns_AlchemyItem_InitializeData

// @f4 0x140069ce0  shared/magic/AlchemyItem.cpp:89
namespace ns_AlchemyItem_ClearData {
class AlchemyItem;
void MagicItem_RemoveAllEffects(void* object);
void TESForm_ClearData(void* object);

void AlchemyItem_ClearData(AlchemyItem* object)
{
    MagicItem_RemoveAllEffects(object);
    TESForm_ClearData(object);
}
}   // namespace ns_AlchemyItem_ClearData

// @f4 0x140069d10  shared/magic/AlchemyItem.cpp:99
namespace ns_AlchemyItem_InitItemImpl {
class TESFile;

// The base of every game form.  src: modding community (layout), shared symbol map (member names)
class TESFileArray;
class TESForm {
public:
    virtual void Unknown0();

    // Whether the form has already been through its post-load step.
    bool IsInitialized() const { return (formFlags >> 3) & 1; }

    TESFile* GetFile(int index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

class SpellItem : public TESForm {
};

class BGSSoundDescriptorForm;

// An ingestible item.  src: RTTI (the class owning this virtual function)
class AlchemyItem : public TESForm {
public:
    void InitItemImpl();

    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t PreviewTransform_pTransform;
    uint64_t SoundTagComponent;
    uint64_t unk68;
    uint64_t strFullName_StringData_pData;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t pKeywordsA;
    uint64_t unk90;
    uint64_t listOfEffects_pBuffer;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t pAVEffectSetting;
    uint64_t unkC0;
    uint64_t spPreloadedItem_pPtr;
    uint64_t unkD0;
    uint64_t cModel_pData;
    uint64_t pTexturesA;
    uint64_t pMaterialsA;
    uint64_t pAddonsA;
    uint64_t unkF8;
    uint64_t pSwapForm;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t TextureName_pData;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t Icon_TextureName_pData;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t pEquipSlot;
    uint64_t unk158;
    uint64_t pData;
    uint64_t unk168;
    uint64_t pPickupSound;
    uint64_t pPutdownSound;
    uint64_t unk180;
    uint64_t pCraftingUseSound;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    SpellItem* addiction;
    uint64_t unk1B8;
    BGSSoundDescriptorForm* consumptionSound;
};

void MagicItem_InitItemImpl(AlchemyItem* item);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);
BGSSoundDescriptorForm* BGSAudio_GetSoundDescriptor_uint(uint32_t formID);

// Finishes loading the item: after the base class's step, the addiction spell and the consumption sound, which the
// record holds as form ids, are replaced by the forms they name.
// src: modding community (TESForm virtual function 0x16, InitItemImpl)
void AlchemyItem::InitItemImpl()
{
    if (IsInitialized()) {
        return;
    }
    MagicItem_InitItemImpl(this);

    uint32_t uitempID;

    SpellItem* spell = addiction;
    uitempID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(spell));
    if (uitempID) {
        AddCompileIndex(uitempID, GetFile(-1));
        spell = dynamic_cast<SpellItem*>(TESForm_GetFormByNumericID(uitempID));
    }
    addiction = spell;

    BGSSoundDescriptorForm* sound = consumptionSound;
    uitempID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sound));
    if (uitempID) {
        AddCompileIndex(uitempID, GetFile(-1));
        sound = BGSAudio_GetSoundDescriptor_uint(uitempID);
    }
    consumptionSound = sound;
}
}   // namespace ns_AlchemyItem_InitItemImpl

// @f4 0x140069dd0  shared/magic/AlchemyItem.cpp:191
namespace ns_AlchemyItem_GetDefaultKeyword {
class AlchemyItem : public TESForm {
public:
    bool TESForm_QHasCurrents() const;
    const void* GetDefaultKeyword() const;
};

struct AlchemySharedDefaults;
extern AlchemySharedDefaults* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();

// src: RTTI for AlchemyItem, virtual slot 7.
const void* AlchemyItem::GetDefaultKeyword() const
{
    AlchemySharedDefaults* defaults = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    return *reinterpret_cast<void* const*>(reinterpret_cast<const uint8_t*>(defaults) + 0x790);
}
}   // namespace ns_AlchemyItem_GetDefaultKeyword

// @f4 0x140069df0  shared/magic/AlchemyItem.cpp:205
namespace ns_AlchemyItem_GetAssociatedSkill {
class AlchemyItem : public TESForm {
public:
    void* GetAssociatedSkill() const;
};
struct SharedEffectResources;
extern SharedEffectResources* BSTSingletonImplicit_ActorValue_QInstance();

// src: RTTI for AlchemyItem, virtual slot 122.
void* AlchemyItem::GetAssociatedSkill() const
{
    SharedEffectResources* resources = BSTSingletonImplicit_ActorValue_QInstance();
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(resources) + 0x28);
}
}   // namespace ns_AlchemyItem_GetAssociatedSkill

// @f4 0x140069e10  shared/magic/AlchemyItem.cpp:198
namespace ns_AlchemyItem_InitFromChunk {
class TESFile;
extern "C" void TESFile_GetChunkDataStructStream_AlchemyItem_Data(void*, void*);

struct AlchemyItem {
    char unk00[0x1a8];
    int data_iCostOverride;
};

void AlchemyItem_InitFromChunk(AlchemyItem* a, TESFile* apFile)
{
    TESFile_GetChunkDataStructStream_AlchemyItem_Data(apFile, &a->data_iCostOverride);
}
}   // namespace ns_AlchemyItem_InitFromChunk

// @f4 0x140069e30  shared/magic/AlchemyItem.cpp:123
namespace ns_AlchemyItem_LoadMagicItemChunk {
enum CHUNK_ID {
  DATA = 'ATAD',
  MODC = 'CDOM',
  DAMC = 'CMAD',
  DESC = 'CSED',
  MODD = 'DDOM',
  MOSD = 'DSOM',
  CUSD = 'DSUC',
  DSTD = 'DTSD',
  MODL = 'LDOM',
  DNAM = 'MAND',
  YNAM = 'MANY',
  ZNAM = 'MANZ',
  ICON = 'NOCI',
  MICO = 'OCIM',
  ETYP = 'PYTE',
  MODS = 'SDOM',
  MODT = 'TDOM',
  DEST = 'TSED'
};
class TESFile {
public:
  bool GetChunkData(void *, unsigned);
};
class TESForm {
public:
  virtual ~TESForm();
  void LoadData(TESFile *, void *, unsigned short);
};
class MagicItem : public TESForm {
  char formState[200];
};
class TESModel {
public:
  static void LoadModelChunk(TESModel *, TESFile *);
  void *methods;
  const char *cModel;
  void *pTexturesA;
  void *pMaterialsA;
  unsigned *pAddonsA;
  unsigned char uiNumTextures, uiNumTexturesSRGB, uiNumAddons, NumMaterials,
      cFlags;
};
class BGSModelMaterialSwap : public TESModel {
public:
  class BGSMaterialSwap *pSwapForm;
  float fColorRemappingIndex;
};
class TESTexture {
public:
  void *methods;
  const char *texture;
  static void LoadTextureChunk(TESTexture *, TESFile *);
};
class TESIcon : public TESTexture {};
class BGSMessageIcon {
public:
  void *methods;
  TESIcon icon;
  static void LoadMessageIcon(BGSMessageIcon *, TESFile *);
};
class TESWeightForm {
  void *methods;
  float weight;
};
class BGSEquipType {
public:
  struct Methods {
    void *slots[8];
    void (*SetEquipSlot)(BGSEquipType *, size_t);
  } *methods;
  BGSEquipSlot* equipSlot;
  void setEquipSlot(size_t value) { methods->SetEquipSlot(this, value); }
};
class DestructibleObjectData;
class BGSDestructibleObjectForm {
  void *methods;
  DestructibleObjectData* destructibleData;

public:
  static void LoadChunk(BGSDestructibleObjectForm *, TESFile *);
};
class BGSPickupPutdownSounds {
public:
  void *methods;
  class BGSSoundDescriptorForm *pPickupSound, *pPutdownSound;
};
class BGSCraftingUseSound {
public:
  void *methods;
  size_t craftingUseSound;
};
class TESDescription {
  void *methods;
  unsigned uiFileOffset, uiChunkOffset;
  void *DescriptionText;

public:
  static void LoadDescriptionData(TESDescription *, TESFile *);
};
class BGSLocalizedString {
  void *text;

public:
  void LoadChunk(TESFile &);
};
extern bool ReadWidenedUnsignedValue(void *, unsigned __int64 *);
class AlchemyItem : public MagicItem,
                    public BGSModelMaterialSwap,
                    public TESIcon,
                    public BGSMessageIcon,
                    public TESWeightForm,
                    public BGSEquipType,
                    public BGSDestructibleObjectForm,
                    public BGSPickupPutdownSounds,
                    public BGSCraftingUseSound,
                    public TESDescription {
  struct Data {
    unsigned value, flags;
    class SpellItem *pAddictionItem;
    float fAddictionChance;
    BGSSoundDescriptorForm *pConsumptionSound;
    BGSLocalizedString strAddictionName;
  } data;
  TESIcon MessageIcon;

protected:
  virtual void LoadMagicItemChunk(TESFile *, CHUNK_ID);
};

// src: PC_PDB_2019 0x140069e30
void AlchemyItem::LoadMagicItemChunk(TESFile *apFile, CHUNK_ID apChunkID) {
  switch (apChunkID) {
  case DATA:
    LoadData(apFile, 0, 0);
    break;
  case MODC: {
    float fval = 0;
    apFile->GetChunkData(&fval, sizeof(fval));
    static_cast<BGSModelMaterialSwap *>(this)->fColorRemappingIndex = fval;
    break;
  }
  case MODD:
  case MOSD:
  case MODL:
  case MODT:
    TESModel::LoadModelChunk(this, apFile);
    break;
  case MODS: {
    unsigned uiid = 0;
    apFile->GetChunkData(&uiid, sizeof(uiid));
    static_cast<BGSModelMaterialSwap *>(this)->pSwapForm =
        reinterpret_cast<BGSMaterialSwap *>(size_t(uiid));
    break;
  }
  case ICON:
    TESTexture::LoadTextureChunk(this, apFile);
    break;
  case MICO:
    BGSMessageIcon::LoadMessageIcon(this, apFile);
    break;
  case DAMC:
  case DSTD:
  case DEST:
    BGSDestructibleObjectForm::LoadChunk(this, apFile);
    break;
  case DESC:
    TESDescription::LoadDescriptionData(this, apFile);
    break;
  case DNAM:
    data.strAddictionName.LoadChunk(*apFile);
    break;
  case CUSD:
    ReadWidenedUnsignedValue(apFile, &craftingUseSound);
    break;
  case YNAM: {
    unsigned uipickupTemp = 0;
    apFile->GetChunkData(&uipickupTemp, sizeof(uipickupTemp));
    pPickupSound =
        reinterpret_cast<BGSSoundDescriptorForm *>(size_t(uipickupTemp));
    break;
  }
  case ZNAM: {
    unsigned uiputdownTemp = 0;
    apFile->GetChunkData(&uiputdownTemp, sizeof(uiputdownTemp));
    pPutdownSound =
        reinterpret_cast<BGSSoundDescriptorForm *>(size_t(uiputdownTemp));
    break;
  }
  case ETYP: {
    unsigned uitempint = 0;
    apFile->GetChunkData(&uitempint, sizeof(uitempint));
    setEquipSlot(uitempint);
    break;
  }
  }
}
}   // namespace ns_AlchemyItem_LoadMagicItemChunk

// @f4 0x14006a180  shared/magic/AlchemyItem.cpp:155
namespace ns_AlchemyItem_CopyMagicItemData {
// CopyMagicItemData: AlchemyItem, virtual function slot 125. Copies the potion data and the name
// string from another form of the same type.


void BSFixedStringCS_operator_assign(NameString* a_dst, NameString* a_src);

struct Data
{
    unsigned int iCostOverride;
    unsigned int iFlags;
    void* pAddictionItem;
    unsigned int fAddictionChance;
    void* pConsumptionSound;
};

class AlchemyItem
{
public:
    virtual void Unk_00();

    void CopyMagicItemData(AlchemyItem* a_other);

    unsigned char pad008[0x12];
    unsigned char formType;
    unsigned char pad01b[0x18d];
    Data data;
    NameString name;
};

void AlchemyItem::CopyMagicItemData(AlchemyItem* apCopy)
{
    if (apCopy && apCopy->formType == formType) {
        data.iCostOverride = apCopy->data.iCostOverride;
        data.iFlags = apCopy->data.iFlags;
        data.pAddictionItem = apCopy->data.pAddictionItem;
        data.fAddictionChance = apCopy->data.fAddictionChance;
        data.pConsumptionSound = apCopy->data.pConsumptionSound;
        BSFixedStringCS_operator_assign(&name, &apCopy->name);
    }
}
}   // namespace ns_AlchemyItem_CopyMagicItemData

// @f4 0x14006a1d0  shared/magic/AlchemyItem.cpp:212
namespace ns_AlchemyItem_Data_LoadFrom {
// src: PC_PDB_2019 0x14006a1d0
// src: PC_PDB_2019 0x14006a1d0

struct ScrapStreamer {
    uint64_t BufferA;
    uint64_t f8;
    uint8_t* pLoc;

    void Read(void* dst, uint32_t size) {
        for (uint32_t i = 0; i < size; ++i) {
            ((uint8_t*)dst)[i] = *pLoc++;
        }
    }
};

struct Data {
    int32_t iCostOverride;
    uint32_t iFlags;
    uint64_t pAddictionItem;
    float fAddictionChance;
    uint32_t f14;
    uint64_t pConsumptionSound;

    void LoadFrom(ScrapStreamer* buf);
};

void Data::LoadFrom(ScrapStreamer* arStreamer) {
    uint32_t ivalue = 0;
    uint32_t uivalue = 0;
    uint32_t uiaddictionItem = 0;
    uint32_t uiconsumptionSound = 0;
    arStreamer->Read(&ivalue, 4);
    arStreamer->Read(&uivalue, 4);
    arStreamer->Read(&uiaddictionItem, 4);
    arStreamer->Read(&fAddictionChance, 4);
    arStreamer->Read(&uiconsumptionSound, 4);
    iCostOverride = (int32_t)ivalue;
    iFlags = uivalue;
    pAddictionItem = uiaddictionItem;
    pConsumptionSound = uiconsumptionSound;
}
}   // namespace ns_AlchemyItem_Data_LoadFrom

// @f4 0x14006a330  shared/magic/AlchemyItem.cpp:47
namespace ns_GetComponentsALCH {
class TESBoundObject : public TESForm
{
public:
    uint64_t unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t SoundTagComponent;
};











class MagicItem :
    public TESBoundObject,
    public TESFullName,
    public BGSKeywordForm
{
public:
    uint64_t unk98, unkA0, unkA8, unkB0, unkB8, unkC0, unkC8;
};

// The first part of the class: up to the component this function returns.
class AlchemyItem :
    public MagicItem,
    public BGSModelMaterialSwap,
    public TESIcon,
    public BGSMessageIcon,
    public TESWeightForm,
    public BGSEquipType,
    public BGSDestructibleObjectForm,
    public BGSPickupPutdownSounds,
    public BGSCraftingUseSound
{
};

enum COMPONENT_ID
{
    COMPONENT_ID_CCUS = 0x53554343   // the sound of using it for crafting
};

// src: reasoned name (the callback table holds one such function per form type; its sibling for furniture is GetComponentsFURN).
// Returns the component with the given id of an ingestible, or null.
BaseFormComponent* GetComponentsALCH(TESForm* apForm, unsigned int auiType)
{
    AlchemyItem* const item = static_cast<AlchemyItem*>(apForm);
    if (auiType == COMPONENT_ID_CCUS)
        return static_cast<BGSCraftingUseSound*>(item);
    return 0;
}
}   // namespace ns_GetComponentsALCH

// @f4 0x14006a360  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AlchemyItem_lambda_501d91a8_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool AlchemyItem_lambda_501d91a8_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_AlchemyItem_lambda_501d91a8_operator_call

// @f4 0x14006a3e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AlchemyItem_lambda_6c94efec_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool AlchemyItem_lambda_6c94efec_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_AlchemyItem_lambda_6c94efec_operator_call

// @f4 0x14006a470  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AlchemyItem_lambda_93f128c3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool AlchemyItem_lambda_93f128c3_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_AlchemyItem_lambda_93f128c3_operator_call

// @f4 0x14006a490  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AlchemyItem_lambda_93f128c3_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool AlchemyItem_lambda_93f128c3_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_AlchemyItem_lambda_93f128c3_helper_func_cdecl

// @f4 0x14006a4c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AlchemyItem_lambda_b0dcce42_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AlchemyItem_lambda_b0dcce42_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_AlchemyItem_lambda_b0dcce42_operator_call

// @f4 0x14006a510  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AlchemyItem_lambda_b0dcce42_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AlchemyItem_lambda_b0dcce42_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_AlchemyItem_lambda_b0dcce42_helper_func_cdecl

// @f4 0x14006a690  shared/fileio/TESFile.h:600
namespace ns_TESFile_GetChunkFormID_BGSSoundDescriptorForm {
extern bool TESFile_GetChunkData_uint(void* stream, void* destination, uint32_t bytes);

// src: reasoned name; reads a 32-bit value and widens it when the stream read succeeds.
bool ReadWidenedUnsignedValue(void* stream, uint64_t* arpFormPtr)
{
    uint32_t uiformID = 0;
    bool result = TESFile_GetChunkData_uint(stream, &uiformID, sizeof(uiformID));
    if (result)
        *arpFormPtr = uiformID;
    return result;
}
}   // namespace ns_TESFile_GetChunkFormID_BGSSoundDescriptorForm

// @f4 0x14006a700  shared/formcomponents/TESForm.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_SpellItem_DEFINED")
namespace ns_TESForm_InitItemTT_SpellItem_TESForm_DefaultFormIDResolver_SpellItem {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_SpellItem_DEFINED
#define F4_FORM_REFERENCE_SpellItem_DEFINED
class SpellItem : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_SpellItem_TESForm_DefaultFormIDResolver_SpellItem(FormReference<SpellItem>& apData, uint32_t& auiID, TESForm* apOwner)
{
    bool resolved = true;
    auiID = apData.id;
    if (auiID && apOwner) {
        TESForm_AddCompileIndex(auiID, TESForm_GetFile(apOwner, -1));
        TESForm* form = TESForm_GetFormByNumericID(auiID);
        apData.form = dynamic_cast<SpellItem*>(form);
        resolved = apData.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_SpellItem_TESForm_DefaultFormIDResolver_SpellItem
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_SpellItem_DEFINED")

// @f4 0x14006a780  shared/formcomponents/TESForm.h:206
namespace ns_ConcreteFormFactory_AlchemyItem_48_ctor {
class AlchemyItem;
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

// src: RTTI for ConcreteFormFactory<AlchemyItem, 48>; registers the named form factory.
template <>
ConcreteFormFactory<AlchemyItem, 48>::ConcreteFormFactory(const char* name) : name(name)
{
    IFormFactory_RegisterFormFactory(48, this);
}
}   // namespace ns_ConcreteFormFactory_AlchemyItem_48_ctor

// @f4 0x14006a7b0  shared/formcomponents/TESForm.h:231
namespace ns_ConcreteObjectFormFactory_AlchemyItem_48_17_2_ctor {
class AlchemyItem;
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

// src: RTTI for the alchemy-item object factory specialization.
template <>
ConcreteObjectFormFactory<AlchemyItem, 48, 17, 2>::ConcreteObjectFormFactory(const char* name)
    : ConcreteFormFactory<AlchemyItem, 48>(name)
{}
}   // namespace ns_ConcreteObjectFormFactory_AlchemyItem_48_17_2_ctor

// @f4 0x14006a7f0  shared/magic/AlchemyItem.h:200
namespace ns_AlchemyItem_Data_ctor {
void BGSLocalizedString_ctor(void*);
struct Data {
    uint32_t iCostOverride;
    uint32_t iFlags;
    uint64_t pAddictionItem;
    uint32_t fAddictionChance;
    char pad14[4];
    uint64_t pConsumptionSound;
};
Data* AlchemyItem_Data_ctor(Data* self)
{
    uint32_t z = 0;
    self->iCostOverride = 0xffffffff;
    self->iFlags = z;
    BGSLocalizedString_ctor((char*)self + 0x20);
    self->iCostOverride = 0xffffffff;
    self->iFlags = z;
    self->pAddictionItem = z;
    self->fAddictionChance = z;
    self->pConsumptionSound = z;
    return self;
}
}   // namespace ns_AlchemyItem_Data_ctor

// @f4 0x14006a870  shared/formcomponents/TESForm.h:207
namespace ns_ConcreteFormFactory_AlchemyItem_48_dtor {
class AlchemyItem;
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

// src: RTTI for ConcreteFormFactory<AlchemyItem, 48>; unregisters the form factory.
template <>
ConcreteFormFactory<AlchemyItem, 48>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(48);
    IFormFactory_dtor(this);
}
}   // namespace ns_ConcreteFormFactory_AlchemyItem_48_dtor

// @f4 0x14006a8a0
namespace ns_ConcreteObjectFormFactory_AlchemyItem_48_17_2_dtor {
class AlchemyItem;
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

// src: RTTI for the alchemy-item object factory specialization; destroys its form-factory base.
template <>
ConcreteObjectFormFactory<AlchemyItem, 48, 17, 2>::~ConcreteObjectFormFactory()
{}
}   // namespace ns_ConcreteObjectFormFactory_AlchemyItem_48_17_2_dtor

// @f4 0x14006a910
namespace ns_BGSLocalizedString_operator_assign {
struct InternedStringStorage;
extern void BSFixedStringCS_operator_assign(InternedStringStorage* target, const InternedStringStorage* source);

InternedStringStorage* BGSLocalizedString_operator_assign(InternedStringStorage* target, const InternedStringStorage* source)
{
    BSFixedStringCS_operator_assign(target, source);
    return target;
}
}   // namespace ns_BGSLocalizedString_operator_assign

// @f4 0x14006a930  shared/magic/AlchemyItem.h:239
namespace ns_AlchemyItem_Data_operator_assign {
struct InternedStringStorage {
    const char* text;
};
struct FormRecord {
    uint32_t type;
    uint32_t flags;
    void* primaryObject;
    uint32_t count;
    void* secondaryObject;
    InternedStringStorage name;
};
extern void BSFixedStringCS_operator_assign(InternedStringStorage* target, const InternedStringStorage* source);

FormRecord* AlchemyItem_Data_operator_assign(FormRecord* target, const FormRecord* aCopy)
{
    target->type = aCopy->type;
    target->flags = aCopy->flags;
    target->primaryObject = aCopy->primaryObject;
    target->count = aCopy->count;
    target->secondaryObject = aCopy->secondaryObject;
    BSFixedStringCS_operator_assign(&target->name, &aCopy->name);
    return target;
}
}   // namespace ns_AlchemyItem_Data_operator_assign

// @f4 0x14006a980  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_SpellItem_operator_call {
class SpellItem : public TESForm {};
extern TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// src: RTTI for TESForm and SpellItem; looks up a form and checks the requested type.
SpellItem* LookupSpellItem(void* context, const uint32_t* auiID)
{
    (void)context;
    return dynamic_cast<SpellItem*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_SpellItem_operator_call

// @f4 0x14006aa10
namespace ns_AlchemyItem_vector_deleting_dtor {
struct ThunkPrimaryBase {
    virtual ~ThunkPrimaryBase();
    virtual void AlchemyItem_scalar_deleting_dtor();
    char pad[0x60];
};

struct ThunkSecondaryBase {
    virtual void AlchemyItem_scalar_deleting_dtor();
};

class AlchemyItem : public ThunkPrimaryBase, public ThunkSecondaryBase {
public:
    // src: RTTI 0x14006aa10
    virtual void AlchemyItem_scalar_deleting_dtor();
};

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<AlchemyItem>();
}   // namespace ns_AlchemyItem_vector_deleting_dtor

// @f4 0x14006aa1c
namespace ns_AlchemyItem_vector_deleting_dtor_2 {
// src: RTTI AlchemyItem bases and reasoned component layout
class TESBoundObject : public TESForm
{
public:
    struct Bounds
    {
        short xMin, yMin, zMin;
        short xMax, yMax, zMax;
    } bounds;

    struct ObjectTemplate
    {
        void* items;
        unsigned int capacity;
        unsigned int count;
        void* defaultInstance;
    } objectTemplate;

    struct PreviewTransform : BaseFormComponent
    {
        TESForm* transform;
    } previewTransform;

    struct SoundTag : BaseFormComponent
    {
        const char* tag;
    } soundTag;
};


// src: RTTI AlchemyItem, slot zero represented by its deleting destructor signature
class AlchemyItem;
class MagicItem : public TESBoundObject
{
public:
    MagicItem();
    TESFullName name;
    virtual AlchemyItem* AlchemyItem_scalar_deleting_dtor(unsigned int flags);
};

class BGSKeywordForm
{
public:
    virtual AlchemyItem* AlchemyItem_scalar_deleting_dtor(unsigned int flags);
};

// src: PC_PDB_2019 0x14006aa1c
// The keyword form shares the deleting destructor with the primary base.
class AlchemyItem : public MagicItem, public BGSKeywordForm
{
public:
    AlchemyItem() {}
    virtual ~AlchemyItem();
    virtual AlchemyItem* AlchemyItem_scalar_deleting_dtor(unsigned int flags);
};

// src: reasoned form factory instantiation for the AlchemyItem virtual tables
template <class Form>
struct FormFactory
{
    static Form* Create() { return new Form; }
};

template struct FormFactory<AlchemyItem>;
}   // namespace ns_AlchemyItem_vector_deleting_dtor_2

// @f4 0x14006aa40
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteFormFactory_AlchemyItem_48_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class AlchemyItem;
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

ConcreteFormFactory<AlchemyItem, 48>* ConcreteFormFactory_AlchemyItem_48_scalar_deleting_dtor(ConcreteFormFactory<AlchemyItem, 48>* object, unsigned int flags)
{
    object->ConcreteFormFactory<AlchemyItem, 48>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteFormFactory_AlchemyItem_48_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14006aab0
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace ns_ConcreteObjectFormFactory_AlchemyItem_48_17_2_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class AlchemyItem;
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

ConcreteFormFactory<AlchemyItem, 48>* ConcreteObjectFormFactory_AlchemyItem_48_17_2_scalar_deleting_dtor(ConcreteFormFactory<AlchemyItem, 48>* object, unsigned int flags)
{
    object->ConcreteFormFactory<AlchemyItem, 48>::~ConcreteFormFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_ConcreteObjectFormFactory_AlchemyItem_48_17_2_scalar_deleting_dtor
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x14006ab20
namespace ns_AlchemyItem_scalar_deleting_dtor {
class AlchemyItem {
public:
    void* AlchemyItem_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void AlchemyItem_dtor(void* object);

void* AlchemyItem::AlchemyItem_scalar_deleting_dtor(unsigned int flags)
{
    AlchemyItem_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_AlchemyItem_scalar_deleting_dtor

// @f4 0x14006ab80
namespace ns_IFormFactory_scalar_deleting_dtor {
class IFormFactory {
public:
    void* IFormFactory_scalar_deleting_dtor(unsigned int flags);
};

extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_dtor(void* object);

void* IFormFactory::IFormFactory_scalar_deleting_dtor(unsigned int flags)
{
    IFormFactory_dtor(this);
    if (flags & 1u) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_IFormFactory_scalar_deleting_dtor

// @f4 0x14006abe0  shared/formcomponents/TESForm.h:210
namespace ns_ConcreteFormFactory_AlchemyItem_48_Create {
class MemoryManager;
class AlchemyItem;
enum class ENUM_FORM_ID : int;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern AlchemyItem* AlchemyItem_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<AlchemyItem, static_cast<ENUM_FORM_ID>(48)> {
public:
    virtual AlchemyItem* Create();
};

// src: RTTI identifies the form factory specialization.
AlchemyItem* ConcreteFormFactory<AlchemyItem, static_cast<ENUM_FORM_ID>(48)>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t formSize = 0x1e0;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, formSize, 0, false);
    if (storage) {
        return AlchemyItem_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_ConcreteFormFactory_AlchemyItem_48_Create

// @f4 0x14006ac30  shared/tesforms/objects/TESObject.h:218
// Returns zero.
int TESBoundObject_CreateInstanceData()
{
    return 0;
}

// @f4 0x14006ac40  shared/tesforms/objects/TESObject.h:118
// Reports failure: the call always yields zero.
int TESObject_DecRef()
{
    return 0;
}

// @f4 0x14006ac50  shared/tesforms/objects/TESObject.h:219
// Returns zero.
int TESBoundObject_GetBaseInstanceData()
{
    return 0;
}

// @f4 0x14006ac60  shared/magic/AlchemyItem.h:112
class AlchemyItem;

unsigned int AlchemyItem_GetCastingType(const AlchemyItem*)
{
    return 0x1u;
}

// @f4 0x14006ac70  shared/magic/MagicItem.h:334
// Returns a zero-valued option or vector component.
float MagicItem_GetChargeTime()
{
    return 0.0f;
}

// @f4 0x14006ac80  shared/magic/AlchemyItem.h:161
namespace ns_AlchemyItem_GetChunkID {
class AlchemyItem;

unsigned int AlchemyItem_GetChunkID(const AlchemyItem*)
{
    return ENIT_ID;
}
}   // namespace ns_AlchemyItem_GetChunkID

// @f4 0x14006ac90  shared/formcomponents/TESForm.h:514
namespace ns_TESForm_GetDangerous {
// Tells whether the form is dangerous: form flag bit 17.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (TESForm); the target is its GetDangerous (src: CommonLibF4 TESForms.h, slot 20).
class TESForm
{
public:
    bool GetDangerous() const;

    unsigned char unknown000[0x10];
    uint32_t formFlags;                  // src: CommonLibF4 TESForms.h
};

bool TESForm::GetDangerous() const
{
    return ((formFlags >> 17) & 1) ? true : false;
}
}   // namespace ns_TESForm_GetDangerous

// @f4 0x14006aca0  shared/magic/AlchemyItem.h:165
namespace ns_AlchemyItem_GetData {
// An object with an embedded member at offset 0x1A8.
struct AlchemyItem {
    uint8_t unk000[0x1A8];
    uint8_t unk1A8[8];

    void* AlchemyItem_GetData();
};

// Returns the address of the embedded member at 0x1A8.
void* AlchemyItem::AlchemyItem_GetData()
{
    return unk1A8;
}
}   // namespace ns_AlchemyItem_GetData

// @f4 0x14006acb0  shared/magic/AlchemyItem.h:166
namespace ns_AlchemyItem_GetData_2 {
struct AlchemyItem { char m_pad[1]; };
AlchemyItem* AlchemyItem_GetData_2(const AlchemyItem* self) { return (AlchemyItem*)(self + 0x1a8); }
}   // namespace ns_AlchemyItem_GetData_2

// @f4 0x14006acc0  shared/magic/AlchemyItem.h:170
namespace ns_AlchemyItem_GetDataSize {
class AlchemyItem;

unsigned int AlchemyItem_GetDataSize(const AlchemyItem*)
{
    return 0x28u;
}
}   // namespace ns_AlchemyItem_GetDataSize

// @f4 0x14006acd0  shared/tesforms/gameplay/BGSDefaultObjectManager.h:547
namespace ns_BGSDefaultObjectManager_GetDefaultObject {
extern void* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
// src: reasoned — retrieves a signed-index entry from the registry's pointer table.
void* GetIndexedRegistryEntry(int32_t aeObject)
{
    void* registry = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    return reinterpret_cast<void**>(static_cast<uint8_t*>(registry) + 0x20)[aeObject];
}
}   // namespace ns_BGSDefaultObjectManager_GetDefaultObject

// @f4 0x14006acf0  shared/magic/AlchemyItem.h:115
// Returns zero.
int AlchemyItem_GetDelivery()
{
    return 0;
}

// @f4 0x14006ad00  shared/formcomponents/TESForm.h:455
namespace ns_TESForm_GetDescriptionOwnerFile {
// src: RTTI (vtable of AlchemyItem); this slot forwards to the base-class implementation with index -1.
class TESFile;

class TESForm {
public:
    TESFile* GetFile(int fileIndex);
};

class AlchemyItem : public TESForm {
public:
    TESFile* GetFile(int fileIndex);
};

TESFile* AlchemyItem::GetFile(int) {
    return TESForm::GetFile(-1);
}
}   // namespace ns_TESForm_GetDescriptionOwnerFile

// @f4 0x14006ad10  shared/formcomponents/BGSEquipType.h:71
namespace ns_BGSEquipType_GetEquipSlot_TBO_InstanceData {
struct BGSEquipType
{
    uint8_t unk00[0x8];
    uint64_t pEquipSlot; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t BGSEquipType_GetEquipSlot_TBO_InstanceData(const BGSEquipType* object)
{
    return object->pEquipSlot;
}
}   // namespace ns_BGSEquipType_GetEquipSlot_TBO_InstanceData

// @f4 0x14006ad20  shared/formcomponents/TESForm.h:714
namespace ns_TESForm_GetFormEditorID {
// src: reasoned name

extern unsigned char str_empty[];

void* TESForm_GetFormEditorID()
{
    return str_empty;
}
}   // namespace ns_TESForm_GetFormEditorID

// @f4 0x14006ad30  shared/formcomponents/TESForm.h:702
namespace ns_TESForm_GetFormEditorIDLength {
extern bool TESForm_GetFormEditorIDLength_bcheckingLength;

class TESForm {
public:
    virtual void UnusedSlot0();
    virtual void UnusedSlot1();
    virtual void UnusedSlot2();
    virtual void UnusedSlot3();
    virtual void UnusedSlot4();
    virtual void UnusedSlot5();
    virtual void UnusedSlot6();
    virtual void UnusedSlot7();
    virtual void UnusedSlot8();
    virtual void UnusedSlot9();
    virtual void UnusedSlot10();
    virtual void UnusedSlot11();
    virtual void UnusedSlot12();
    virtual void UnusedSlot13();
    virtual void UnusedSlot14();
    virtual void UnusedSlot15();
    virtual void UnusedSlot16();
    virtual void UnusedSlot17();
    virtual void UnusedSlot18();
    virtual void UnusedSlot19();
    virtual void UnusedSlot20();
    virtual void UnusedSlot21();
    virtual void UnusedSlot22();
    virtual void UnusedSlot23();
    virtual void UnusedSlot24();
    virtual void UnusedSlot25();
    virtual void UnusedSlot26();
    virtual void UnusedSlot27();
    virtual void UnusedSlot28();
    virtual void UnusedSlot29();
    virtual void UnusedSlot30();
    virtual void UnusedSlot31();
    virtual void UnusedSlot32();
    virtual void UnusedSlot33();
    virtual void UnusedSlot34();
    virtual void UnusedSlot35();
    virtual void UnusedSlot36();
    virtual void UnusedSlot37();
    virtual void UnusedSlot38();
    virtual void UnusedSlot39();
    virtual void UnusedSlot40();
    virtual void UnusedSlot41();
    virtual void UnusedSlot42();
    virtual void UnusedSlot43();
    virtual void UnusedSlot44();
    virtual void UnusedSlot45();
    virtual void UnusedSlot46();
    virtual void UnusedSlot47();
    virtual void UnusedSlot48();
    virtual void UnusedSlot49();
    virtual void UnusedSlot50();
    virtual void UnusedSlot51();
    virtual void UnusedSlot52();
    virtual void UnusedSlot53();
    virtual void UnusedSlot54();
    virtual void UnusedSlot55();
    virtual void UnusedSlot56();
    virtual void UnusedSlot57();
    virtual const char* GetName() const;
};

size_t TESForm_GetFormEditorIDLength(const TESForm* form) {
    if (!TESForm_GetFormEditorIDLength_bcheckingLength) {
        TESForm_GetFormEditorIDLength_bcheckingLength = true;
        const char* name = form->GetName();
        TESForm_GetFormEditorIDLength_bcheckingLength = false;
        if (name) {
            return strlen(name);
        }
    }
    return 0;
}
}   // namespace ns_TESForm_GetFormEditorIDLength

// @f4 0x14006ad80  shared/formcomponents/TESForm.h:219
namespace ns_ConcreteFormFactory_AlchemyItem_48_GetFormID {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: AlchemyItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetAlchemyItemFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x30);
}
}   // namespace ns_ConcreteFormFactory_AlchemyItem_48_GetFormID

// @f4 0x14006ad90  shared/formcomponents/TESForm.h:215
namespace ns_ConcreteFormFactory_AlchemyItem_48_GetFormName {
struct Object
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t ConcreteFormFactory_AlchemyItem_48_GetFormName(const Object* object)
{
    return object->value;
}
}   // namespace ns_ConcreteFormFactory_AlchemyItem_48_GetFormName

// @f4 0x14006ada0  shared/formcomponents/TESForm.h:546
// Always false (a trivial override).
bool TESForm_GetIgnoredBySandbox()
{
    return false;
}

// @f4 0x14006adb0  shared/formcomponents/TESForm.h:491
namespace ns_TESForm_GetKnown {
// Tells whether the form is known: form flag bit 6.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (TESForm); the target is its GetKnown (src: CommonLibF4 TESForms.h, slot 1B).
class TESForm
{
public:
    bool GetKnown() const;

    unsigned char unknown000[0x10];
    uint32_t formFlags;                  // src: CommonLibF4 TESForms.h
};

bool TESForm::GetKnown() const
{
    return ((formFlags >> 6) & 1) ? true : false;
}
}   // namespace ns_TESForm_GetKnown

// @f4 0x14006adc0  shared/formcomponents/TESTexture.h:57
// Returns zero.
int TESTexture_GetMaxAllowedSize()
{
    return 0;
}

// @f4 0x14006add0  shared/magic/MagicItem.h:340
// Returns zero.
int MagicItem_GetMaxEffectCount()
{
    return 0;
}

// @f4 0x14006ade0  shared/formcomponents/TESForm.h:533
namespace ns_TESForm_GetMustUpdate {
// Tells whether the form must update: form flag bit 8.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (TESForm); the target is its GetMustUpdate (src: CommonLibF4 TESForms.h, slot 25).
class TESForm
{
public:
    bool GetMustUpdate() const;

    unsigned char unknown000[0x10];
    uint32_t formFlags;                  // src: CommonLibF4 TESForms.h
};

bool TESForm::GetMustUpdate() const
{
    return ((formFlags >> 8) & 1) ? true : false;
}
}   // namespace ns_TESForm_GetMustUpdate

// @f4 0x14006adf0  shared/formcomponents/TESForm.h:235
namespace ns_ConcreteObjectFormFactory_AlchemyItem_48_17_2_GetObjectCategory {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: AlchemyItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetAlchemyItemFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x2);
}
}   // namespace ns_ConcreteObjectFormFactory_AlchemyItem_48_17_2_GetObjectCategory

// @f4 0x14006ae00  shared/formcomponents/TESForm.h:233
namespace ns_ConcreteObjectFormFactory_AlchemyItem_48_17_2_GetObjectName {
struct Object
{
    uint8_t unk00[0x8];
    uint64_t value; // 0x08
};

// Returns the 64-bit field at offset 0x8.
uint64_t ConcreteObjectFormFactory_AlchemyItem_48_17_2_GetObjectName(const Object* object)
{
    return object->value;
}
}   // namespace ns_ConcreteObjectFormFactory_AlchemyItem_48_17_2_GetObjectName

// @f4 0x14006ae10  shared/tesforms/objects/TESObject.h:270
namespace ns_TESBoundObject_GetObjectTemplate {
struct TESBoundObject {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* TESBoundObject_GetObjectTemplate(TESBoundObject* self) {
    return &self->unk30;
}
}   // namespace ns_TESBoundObject_GetObjectTemplate

// @f4 0x14006ae20  shared/formcomponents/TESForm.h:234
namespace ns_ConcreteObjectFormFactory_AlchemyItem_48_17_2_GetObjectType {
class IFormFactory;
enum class OBJECT_TYPE;

// src: AlchemyItem factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetAlchemyItemFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x11);
}
}   // namespace ns_ConcreteObjectFormFactory_AlchemyItem_48_17_2_GetObjectType

// @f4 0x14006ae30  shared/formcomponents/TESForm.h:910
namespace ns_TESForm_GetObjectTypeName {
// src: reasoned name

extern unsigned char str_empty[];

void* TESForm_GetObjectTypeName()
{
    return str_empty;
}
}   // namespace ns_TESForm_GetObjectTypeName

// @f4 0x14006ae40  shared/tesforms/objects/TESObject.h:268
// Returns zero.
int TESBoundObject_GetObjectVoiceType()
{
    return 0;
}

// @f4 0x14006ae50  shared/formcomponents/TESForm.h:518
namespace ns_TESForm_GetObstacle {
// Tells whether the form is an obstacle: form flag bit 25.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (TESForm); the target is its GetObstacle (src: CommonLibF4 TESForms.h, slot 22).
class TESForm
{
public:
    bool GetObstacle() const;

    unsigned char unknown000[0x10];
    uint32_t formFlags;                  // src: CommonLibF4 TESForms.h
};

bool TESForm::GetObstacle() const
{
    return ((formFlags >> 25) & 1) ? true : false;
}
}   // namespace ns_TESForm_GetObstacle

// @f4 0x14006ae60  shared/formcomponents/TESForm.h:530
namespace ns_TESForm_GetOnLocalMap {
// Tells whether the form shows on the local map: form flag bit 9 clear.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (TESForm); the target is its GetOnLocalMap (src: CommonLibF4 TESForms.h, slot 24).
class TESForm
{
public:
    bool GetOnLocalMap() const;

    unsigned char unknown000[0x10];
    uint32_t formFlags;                  // src: CommonLibF4 TESForms.h
};

bool TESForm::GetOnLocalMap() const
{
    return ((formFlags >> 9) & 1) ? false : true;
}
}   // namespace ns_TESForm_GetOnLocalMap

// @f4 0x14006ae70  shared/formcomponents/TESForm.h:496
namespace ns_TESForm_GetPlayable {
// Tells whether the form is playable: form flag bit 2 clear.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (TESForm); the target is its GetPlayable (src: CommonLibF4 TESForms.h, slot 1D).
class TESForm
{
public:
    bool GetPlayable(const TBO_InstanceData* data) const;

    unsigned char unknown000[0x10];
    uint32_t formFlags;                  // src: CommonLibF4 TESForms.h
};

bool TESForm::GetPlayable(const TBO_InstanceData* data) const
{
    return ((formFlags >> 2) & 1) ? false : true;
}
}   // namespace ns_TESForm_GetPlayable

// @f4 0x14006ae80  shared/tesforms/objects/TESObject.h:271
namespace ns_TESBoundObject_GetPreviewTransform {
class BGSPreviewTransform;
struct TESBoundObject {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t ObjectTemplate_ItemA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint8_t unk50;
};

void* TESBoundObject_GetPreviewTransform(TESBoundObject* self) {
    return &self->unk50;
}
}   // namespace ns_TESBoundObject_GetPreviewTransform

// @f4 0x14006ae90  shared/formcomponents/TESForm.h:494
namespace ns_TESForm_GetRandomAnim {
struct TESForm {
    void* f000; void* f008; short f010;
    unsigned char value;
};

// src: reasoned - low bit of the byte at 0x12
bool TESForm_GetRandomAnim(const TESForm* self)
{
    if (self->value & 1)
        return true;
    return false;
}
}   // namespace ns_TESForm_GetRandomAnim

// @f4 0x14006aea0  shared/tesforms/objects/TESObject.h:89
// Returns zero.
int TESObject_GetRefCount()
{
    return 0;
}

// @f4 0x14006aeb0  shared/formcomponents/TESForm.h:475
namespace ns_TESForm_GetSavedFormType {
struct TESForm {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

unsigned int TESForm_GetSavedFormType(const TESForm* self) {
    return self->cFormType;
}
}   // namespace ns_TESForm_GetSavedFormType

// @f4 0x14006aec0  shared/magic/AlchemyItem.h:109
class AlchemyItem;

unsigned int AlchemyItem_GetSpellType(const AlchemyItem*)
{
    return 0x7u;
}

// @f4 0x14006aed0  shared/tesforms/objects/TESObject.h:98
// Returns zero.
int TESObject_GetWaterType()
{
    return 0;
}

// @f4 0x14006aee0  shared/tesforms/objects/TESObject.h:308
// Does nothing (an empty override or callback).
void TESBoundObject_HandleRemoveItemFromContainer()
{
}

// @f4 0x14006aef0  shared/tesforms/objects/TESObject.h:117
// Returns zero.
int TESObject_IncRef()
{
    return 0;
}

// @f4 0x14006af00  shared/magic/AlchemyItem.h:205
struct HandleSlot {
    int32_t index;
    uint32_t count;
    void* data;
    uint32_t flags;
    void* next;

    void Reset();
};

// src: reasoned name (returns the slot to its empty state)
void HandleSlot::Reset()
{
    index = -1;
    count = 0;
    data = 0;
    flags = 0;
    next = 0;
}

// @f4 0x14006af20  shared/magic/MagicItem.h:87
namespace ns_MagicItem_Data_Initialize {
struct Data
{
	unsigned int iCostOverride;
	unsigned int iFlags;
    void Initialize();
};


void Data::Initialize()
{
	iCostOverride = 0xffffffff;
	iFlags = 0;
}
}   // namespace ns_MagicItem_Data_Initialize

// @f4 0x14006af30  shared/magic/MagicItem.h:195
namespace ns_MagicItem_IsAutoCalc {
// src: PC_PDB_2019 0x14006af30 (declaration types; members are read and written at byte offsets)

struct Data
{
    int32_t costOverride;
    uint32_t flags;
    bool IsFlagSet(uint32_t bit) const { return bit < 32 && (flags & (1u << bit)) != 0; }
};

bool MagicItem_IsAutoCalc(uint8_t* self)
{
    uint64_t t0;
    Data* data;
    t0 = *(uint64_t*)(self);
    data = ((Data* (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)t0 + 0x400))(self);
    return !data->IsFlagSet(0);
}
}   // namespace ns_MagicItem_IsAutoCalc

// @f4 0x14006af50  shared/tesforms/objects/TESObject.h:97
// Always false (a trivial override).
bool TESObject_IsBoundAnimObject()
{
    return false;
}

// @f4 0x14006af60  shared/tesforms/objects/TESObject.h:213
// Always true (a trivial override).
bool TESBoundObject_IsBoundObject()
{
    return true;
}

// @f4 0x14006af70  shared/magic/MagicItem.h:127
struct S {
    char unk00[4];
    uint32_t flags;
};

bool MagicItem_Data_IsFlagSet(S* self, uint32_t bit)
{
    if (bit >= 32)
        goto fail;
    if ((self->flags & (1u << bit)) == 0)
        goto fail;
    return true;
fail:
    return false;
}

// @f4 0x14006af90  shared/magic/MagicItem.h:172
// src: reasoned bounds-checked lookup of one of 32 virtual property flags.
bool HasIndexedVirtualFlag(void *object, uint32_t index) {
  typedef const uint8_t *(*Query)(void *);
  const uint8_t *property = reinterpret_cast<Query>(
      (*static_cast<void ***>(object))[128])(object);
  if (index < 32 &&
      (*reinterpret_cast<const uint32_t *>(property + 4) & (1u << index)))
    return true;
  return false;
}

// @f4 0x14006afc0  shared/magic/AlchemyItem.h:98
namespace ns_AlchemyItem_IsFood {
struct AlchemyItem { void* vtbl; };

bool AlchemyItem_IsFood(AlchemyItem* self)
{
    void** vt = *(void***)self;
    void* r = ((void*(*)(void*))vt[0x400/8])(self);
    if (!(*(uint8_t*)((char*)r + 4) & 2)) goto fail;
    void** vt2 = *(void***)self;
    if (((bool(*)(void*))vt2[0x3a8/8])(self)) goto fail;
    return true;
fail:
    return false;
}
}   // namespace ns_AlchemyItem_IsFood

// @f4 0x14006b000  shared/formcomponents/TESForm.h:722
// Always false (a trivial override).
bool TESForm_IsFormTypeChild()
{
    return false;
}

// @f4 0x14006b010  shared/formcomponents/TESForm.h:499
// Always false (a trivial override).
bool TESForm_IsHeadingMarker()
{
    return false;
}

// @f4 0x14006b020  shared/formcomponents/TESForm.h:500
// Always false (a trivial override).
bool TESForm_IsHeadtrackMarker()
{
    return false;
}

// @f4 0x14006b030  shared/magic/MagicItem.h:250
// Always true (a trivial override).
bool MagicItem_IsMagicItem()
{
    return true;
}

// @f4 0x14006b040  shared/magic/AlchemyItem.h:104
namespace ns_AlchemyItem_IsMedicine {
// addr: 0x14006b040
// src: reasoned name

struct Result { uint32_t field0; volatile uint32_t flags; };

struct Vtable {
    char pad[0x400];
    Result* (*getResult)(void*);
};

struct AlchemyItem {
    Vtable* vtable;
};

uint32_t AlchemyItem_IsMedicine(AlchemyItem* self)
{
    Result* result = self->vtable->getResult(self);
    return (result->flags >> 16) & 1u;
}
}   // namespace ns_AlchemyItem_IsMedicine

// @f4 0x14006b060  shared/tesforms/objects/TESObject.h:96
// Always true (a trivial override).
bool TESObject_IsObject()
{
    return true;
}

// @f4 0x14006b070  shared/magic/AlchemyItem.h:118
namespace ns_AlchemyItem_IsPoison {
struct AlchemyItem {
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

uint32_t AlchemyItem_IsPoison(AlchemyItem* self)
{
    void* p = self->f128();
    uint32_t bits = *(uint32_t*)((char*)p + 4);
    return (bits >> 0x11) & 1;
}
}   // namespace ns_AlchemyItem_IsPoison

// @f4 0x14006b090  shared/formcomponents/TESForm.h:661
// Returns zero.
int TESForm_IsReference_AlchemyItem()
{
    return 0;
}

// @f4 0x14006b0a0  shared/formcomponents/TESForm.h:662
// Returns zero.
int TESForm_IsReference_AlchemyItem_2()
{
    return 0;
}

// @f4 0x14006b0b0  shared/formcomponents/TESForm.h:660
// Always false (a trivial override).
bool TESForm_IsWater()
{
    return false;
}

// @f4 0x14006b0c0  shared/magic/AlchemyItem.h:262
namespace ns_AlchemyItem_Data_LoadAddictionName {
struct Data;

struct Data
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
    void LoadAddictionName();
};

void BGSLocalizedString_LoadChunk(void*);

void Data::LoadAddictionName()
{
    BGSLocalizedString_LoadChunk(&m20);
}
}   // namespace ns_AlchemyItem_Data_LoadAddictionName

// @f4 0x14006b0d0  shared/formcomponents/TESForm.h:298
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
};


void TESForm_LoadEdit(__int64 self)
{
    (*(__int64*)((char*)((__int64)(self))));
    ((vc0*)((__int64)(self)))->s9();
    return;
}

// @f4 0x14006b0e0  shared/formcomponents/TESForm.h:290
// Always true (a trivial override).
bool TESForm_LoadPartial()
{
    return true;
}

// @f4 0x14006b0f0  shared/formcomponents/TESForm.h:890
namespace ns_TESForm_LoopingActivate {
class TESObjectREFR;
// TESForm_LoopingActivate: 29 bytes, AlchemyItem, virtual function slot 63.
// Forwards its arguments to virtual slot 64 with the last two arguments set to 0 and 1.
// AlchemyItem is not in include/ yet, so it is declared here by name only (Q5).

struct AlchemyItem;

typedef void* (*AlchemyItemSlot64)(AlchemyItem* self, void* a, void* b, uint32_t c, uint32_t d);

void* TESForm_LoopingActivate(AlchemyItem* self, TESObjectREFR* apItemActivated, TESObjectREFR* apActionRef)
{
    void** vtable = *reinterpret_cast<void***>(self);
    return reinterpret_cast<AlchemyItemSlot64>(vtable[64])(self, apItemActivated, apActionRef, 0, 1);
}
}   // namespace ns_TESForm_LoopingActivate

// @f4 0x14006b120  shared/tesforms/objects/TESObject.h:314
// Does nothing (an empty override or callback).
void TESBoundObject_OnCheckModels()
{
}

// @f4 0x14006b130  shared/tesforms/objects/TESObject.h:317
// Does nothing (an empty override or callback).
void TESBoundObject_OnCopyReference()
{
}

// @f4 0x14006b140  shared/tesforms/objects/TESObject.h:320
// Does nothing (an empty override or callback).
void TESBoundObject_OnFinishScale()
{
}

// @f4 0x14006b150  shared/tesforms/objects/TESObject.h:311
// Does nothing (an empty override or callback).
void TESBoundObject_OnRemove3D()
{
}

// @f4 0x14006b160  shared/ai/ActorValue.h:196
namespace ns_ActorValue_QALCHEMY {
struct SharedEffectResources;
extern SharedEffectResources* BSTSingletonImplicit_ActorValue_QInstance();

void* ActorValue_QALCHEMY()
{
    SharedEffectResources* resources = BSTSingletonImplicit_ActorValue_QInstance();
    return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(resources) + 0x28);
}
}   // namespace ns_ActorValue_QALCHEMY

// @f4 0x14006b1a0  shared/formcomponents/TESForm.h:911
// Always true (a trivial override).
bool TESForm_QAvailableInGame()
{
    return true;
}

// @f4 0x14006b1b0  shared/magic/AlchemyItem.h:135
namespace ns_AlchemyItem_QConsumptionSound {
class BGSSoundDescriptorForm;
struct SharedEffectResources;

void* AlchemyItem_QConsumptionSound(const SharedEffectResources* resources)
{
    return *reinterpret_cast<void* const*>(reinterpret_cast<const uint8_t*>(resources) + 0x1c0);
}
}   // namespace ns_AlchemyItem_QConsumptionSound

// @f4 0x14006b1c0  shared/magic/AlchemyItem.h:253
namespace ns_AlchemyItem_Data_QConsumptionSound {
struct Data
{
    uint8_t unk00[0x18];
    uint64_t pConsumptionSound; // 0x18
    uint64_t QConsumptionSound() const;
};

// Returns the 64-bit field at offset 0x18.
uint64_t Data::QConsumptionSound() const
{
    return pConsumptionSound;
}
}   // namespace ns_AlchemyItem_Data_QConsumptionSound

// @f4 0x14006b1d0  shared/tesforms/gameplay/BGSDefaultObjectManager.h:546
namespace ns_BGSDefaultObjectManager_QDefaultObject {
struct SharedEffectResources;

// src: reasoned name; selects a resource from the indexed pointer table.
void* GetEffectResourceByIndex(const SharedEffectResources* resources, int32_t aeObject)
{
    void* const* entries = reinterpret_cast<void* const*>(reinterpret_cast<const uint8_t*>(resources) + 0x20);
    return entries[aeObject];
}
}   // namespace ns_BGSDefaultObjectManager_QDefaultObject

// @f4 0x14006b1e0  shared/formcomponents/TESForm.h:515
namespace ns_TESForm_QHasCurrents {
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    TESFileArray* sourceFiles;      // 0x08
    unsigned int formFlags; // 0x10
    unsigned int formID;    // 0x14
};

class AlchemyItem : public TESForm {
public:
    bool IsFlagged() const;
};

// src: RTTI â€” AlchemyItem, virtual function slot 33: tests formFlags bit 19.
bool AlchemyItem::IsFlagged() const
{
    if (formFlags & 0x80000)
        return true;
    return false;
}
}   // namespace ns_TESForm_QHasCurrents

// @f4 0x14006b1f0  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_ActorValue_QInstance {
struct LS { volatile long v; };
extern LS BSTSingletonImplicit_ActorValue_QInstance_initBarrier;
extern "C" {
    extern int BSTSingletonImplicit_ActorValue_QInstance_local_static_guard;
    extern char BSTSingletonImplicit_ActorValue_QInstance_instance;
    extern char atexit_BSTSingletonImplicit_instance_ActorValue;
    void ActorValue_ctor(void*);
    void atexit_atonexit(void*);
    __declspec(dllimport) void __stdcall Sleep(uint32_t);
}

class Factory {
public:
    void* BSTSingletonImplicit_ActorValue_QInstance();
};

void* Factory::BSTSingletonImplicit_ActorValue_QInstance()
{
    long state = BSTSingletonImplicit_ActorValue_QInstance_initBarrier.v;
    if (state != 2) {
        long old = _InterlockedCompareExchange(&BSTSingletonImplicit_ActorValue_QInstance_initBarrier.v, 1, 0);
        state = old;
        if (old == 1) {
            for (uint32_t i = 0; ; ) {
                if (i < 10000) { ++i; Sleep(0); }
                else Sleep(1);
                state = BSTSingletonImplicit_ActorValue_QInstance_initBarrier.v;
                if (state != 1) break;
            }
        }
    }
    int flags = BSTSingletonImplicit_ActorValue_QInstance_local_static_guard;
    void* obj = &BSTSingletonImplicit_ActorValue_QInstance_instance;
    if (!(flags & 1)) {
        flags |= 1;
        BSTSingletonImplicit_ActorValue_QInstance_local_static_guard = flags;
        ActorValue_ctor(obj);
        atexit_atonexit(&atexit_BSTSingletonImplicit_instance_ActorValue);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_ActorValue_QInstance_initBarrier.v = 2;
    }
    return obj;
}
}   // namespace ns_BSTSingletonImplicit_ActorValue_QInstance

// @f4 0x14006b2a0  bscore/bstsingleton.h:412
namespace ns_BSTSingletonImplicit_BGSDefaultObjectManager_QInstance {

extern "C" {
    // src: PDB 1.10.155 BGSDefaultObjectManager::BGSDefaultObjectManager
    void __fastcall BGSDefaultObjectManager_ctor(BGSDefaultObjectManager* instance);
    // Register a cleanup callback to run at process exit.
    int __cdecl atexit_atonexit(void (__cdecl* cleanup)());
    // src: PDB 1.10.155 `dynamic atexit destructor for 'instance'`
    void __cdecl atexit_BSTSingletonImplicit_instance_BGSDefaultObjectManager();
    __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
}

// Thread-safe initialization state of the function-local static.
extern "C" volatile long BSTSingletonImplicit_BGSDefaultObjectManager_QInstance_initBarrier;                // init barrier: 0 idle, 1 initializing, 2 ready
extern "C" int BSTSingletonImplicit_local_static_guard_BGSDefaultObjectManager;                          // local static guard
extern "C" BGSDefaultObjectManager BSTSingletonImplicit_BGSDefaultObjectManager_QInstance_instance;      // the singleton instance

// src: PDB 1.10.155 BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance
extern "C" BGSDefaultObjectManager* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()
{
    long state = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance_initBarrier;
    if (state != 2)
    {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_BGSDefaultObjectManager_QInstance_initBarrier, 1, 0);
        if (state == 1)
        {
            unsigned int spin = 0;
            do
            {
                Sleep(spin < 10000 ? (++spin, 0u) : 1u);
                state = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance_initBarrier;
            } while (state == 1);
        }
    }

    int guard = BSTSingletonImplicit_local_static_guard_BGSDefaultObjectManager;
    if ((guard & 1) == 0)
    {
        BSTSingletonImplicit_local_static_guard_BGSDefaultObjectManager = guard | 1;
        BGSDefaultObjectManager_ctor(&BSTSingletonImplicit_BGSDefaultObjectManager_QInstance_instance);
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_BGSDefaultObjectManager);
    }

    BGSDefaultObjectManager* instance = &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance_instance;
    if (state == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_BGSDefaultObjectManager_QInstance_initBarrier = 2;
    }
    return instance;
}
}   // namespace ns_BSTSingletonImplicit_BGSDefaultObjectManager_QInstance

// @f4 0x14006b350  shared/formcomponents/TESForm.h:520
// Always false (a trivial override).
bool TESForm_QIsLODLandObject()
{
    return false;
}

// @f4 0x14006b360  shared/tesforms/objects/TESObject.h:258
// Always false (a trivial override).
bool TESBoundObject_QSupportsCountPerInstance()
{
    return false;
}

// @f4 0x14006b370  shared/formcomponents/TESForm.h:648
// Does nothing (an empty override or callback).
void TESForm_SaveObjectBound()
{
}

// @f4 0x14006b380  shared/formcomponents/TESForm.h:650
// Does nothing (an empty override or callback).
void TESForm_SavePreviewTransform()
{
}

// @f4 0x14006b390  shared/magic/AlchemyItem.h:122
namespace ns_AlchemyItem_SetAddictionItem {
class SpellItem;
struct AlchemyItem {
    char m_pad_0x0[0x1b0];
    void* data_pAddictionItem;
    void SetAddictionItem(SpellItem* v);
};

void AlchemyItem::SetAddictionItem(SpellItem* apObject) { data_pAddictionItem = apObject; }
}   // namespace ns_AlchemyItem_SetAddictionItem

// @f4 0x14006b3a0  shared/magic/AlchemyItem.h:256
namespace ns_AlchemyItem_Data_SetAddictionItem {
class SpellItem;
struct Data
{
    uint64_t unk00;
    void*    pAddictionItem;
    void SetAddictionItem(SpellItem* value);
};

void Data::SetAddictionItem(SpellItem* apAddictionItem)
{
    pAddictionItem = apAddictionItem;
}
}   // namespace ns_AlchemyItem_Data_SetAddictionItem

// @f4 0x14006b3b0  shared/tesforms/objects/TESObject.h:101
class TESObject;

// src: RTTI and CommonLibF4, TESObject::SetAutoCalc, slot 0x4D.
extern "C" void TESObject_SetAutoCalc(TESObject*, bool)
{
}

// @f4 0x14006b3c0  shared/formcomponents/BGSModelMaterialSwap.h:64
// BGSModelMaterialSwap_SetColorRemappingIndex: float setter at offset 0x38.
// src: reasoned â€” movss setter shape.
void BGSModelMaterialSwap::SetColorRemappingIndex(float v) { fColorRemappingIndex = v; }

// @f4 0x14006b3d0  shared/magic/AlchemyItem.h:138
namespace ns_AlchemyItem_SetConsumptionSound {
class BGSSoundDescriptorForm;
struct AlchemyItem {
    char m_pad_0x0[0x1c0];
    void* data_pConsumptionSound;
    void SetConsumptionSound(BGSSoundDescriptorForm* v);
};

void AlchemyItem::SetConsumptionSound(BGSSoundDescriptorForm* apObject) { data_pConsumptionSound = apObject; }
}   // namespace ns_AlchemyItem_SetConsumptionSound

// @f4 0x14006b3e0  shared/magic/AlchemyItem.h:259
namespace ns_AlchemyItem_Data_SetConsumptionSound {
class BGSSoundDescriptorForm;
struct Data {
    uint64_t unk00;
    uint64_t pAddictionItem;
    uint64_t unk10;
    void* pConsumptionSound;
    void SetConsumptionSound(BGSSoundDescriptorForm* value);
};

void Data::SetConsumptionSound(BGSSoundDescriptorForm* apConsumptionSound) {
    pConsumptionSound = apConsumptionSound;
}
}   // namespace ns_AlchemyItem_Data_SetConsumptionSound

// @f4 0x14006b3f0  shared/magic/MagicItem.h:148
// Writes a 32-bit value through the given pointer.
void MagicItem_Data_SetCostOverride(int* target, int value)
{
    *target = value;
}

// @f4 0x14006b400  shared/formcomponents/BGSEquipType.h:74

void BGSEquipType_SetEquipSlot(BGSEquipType* self, BGSEquipSlot* value)
{
    self->pEquipSlot = value;
}

// @f4 0x14006b410  shared/magic/MagicItem.h:137
// Stores a 32-bit value in the field after the first one in the object.
void MagicItem_Data_SetFlags(int* object, unsigned int value)
{
    object[1] = value;
}

// @f4 0x14006b420  shared/formcomponents/TESForm.h:716
// Always true (a trivial override).
bool TESForm_SetFormEditorID()
{
    return true;
}

// @f4 0x14006b430  shared/formcomponents/TESForm.h:474
// Stores a byte flag in the object's field at offset 0x1A.
void TESForm_SetFormType(uint8_t* object, uint8_t value)
{
    object[0x1A] = value;
}

// @f4 0x14006b440  shared/formcomponents/BGSModelMaterialSwap.h:61

void BGSModelMaterialSwap::SetMaterialSwapForm(BGSMaterialSwap* value) {
    pSwapForm = value;
}

// @f4 0x14006b450  shared/tesforms/objects/TESObject.h:267
// Does nothing (an empty override or callback).
void TESBoundObject_SetObjectVoiceType()
{
}

// @f4 0x14006b460  shared/formcomponents/BGSPickupPutdownSounds.h:59

void BGSPickupPutdownSounds::SetPickupSound(BGSSoundDescriptorForm* value)
{
    pPickupSound = value;
}

// @f4 0x14006b470  shared/formcomponents/BGSPickupPutdownSounds.h:60

void BGSPickupPutdownSounds::SetPutdownSound(BGSSoundDescriptorForm* value) {
    pPutdownSound = value;
}

// @f4 0x1429a2f90  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AlchemyItem {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AlchemyItem();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AlchemyItem()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AlchemyItem);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AlchemyItem

// @f4 0x1429a2fa0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AlchemyItem {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AlchemyItem();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AlchemyItem()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AlchemyItem);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AlchemyItem

// @f4 0x1429a2fb0  shared/magic/AlchemyItem.cpp:58
namespace ns_init_ALCHregister {
extern char GetComponentsALCH;
extern char ALCHregister;
void RegisterComponentAccessFunction_ctor(void *text, uint8_t value, void *data);

void init_ALCHregister() { RegisterComponentAccessFunction_ctor(&ALCHregister, 0x30, &GetComponentsALCH); }
}   // namespace ns_init_ALCHregister

// @f4 0x1429a2fd0  shared/magic/AlchemyItem.cpp:57
namespace ns_init_sAlchemyFactory {
extern void* sAlchemyFactory;
extern void* ConcreteObjectFormFactory_AlchemyItem_48_17_2_vftable[];
void IFormFactory_RegisterFormFactory(unsigned char aucType, void* apFactory);
void atexit_sAlchemyFactory();
int atexit_atonexit(void (*apFunc)());

void init_sAlchemyFactory()
{
	IFormFactory_RegisterFormFactory(0x30, &sAlchemyFactory);
	sAlchemyFactory = ConcreteObjectFormFactory_AlchemyItem_48_17_2_vftable;
	atexit_atonexit(atexit_sAlchemyFactory);
}
}   // namespace ns_init_sAlchemyFactory

// @f4 0x142b52a60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AlchemyItem {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AlchemyItem()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_AlchemyItem

// @f4 0x142b52a70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AlchemyItem {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AlchemyItem()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_AlchemyItem

// @f4 0x142b52a80
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSTSingletonImplicit_ActorValue_QInstance_instance;
void ActorValue_dtor(void *object);

void atexit_BSTSingletonImplicit_instance_ActorValue() { ActorValue_dtor(&BSTSingletonImplicit_ActorValue_QInstance_instance); }

// @f4 0x142b52a90
namespace ns_atexit_BSTSingletonImplicit_instance_BGSDefaultObjectManager {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSTSingletonImplicit_BGSDefaultObjectManager_QInstance_instance;
void BGSDefaultObjectManager_dtor(void *object);

void atexit_BSTSingletonImplicit_instance_BGSDefaultObjectManager() { BGSDefaultObjectManager_dtor(&BSTSingletonImplicit_BGSDefaultObjectManager_QInstance_instance); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_BGSDefaultObjectManager
